#!/usr/bin/env python3
"""Render the Wild OS start-up animation and disk unlock artwork.

Plymouth cannot blur, draw soft gradients or render text reliably inside the
initramfs, so every frame of the boot screen is drawn here, from the logo
masters in branding/logo, the gradients and keyframes in
design/BootPace.dc.html (BootPaceTarget.dc.html has the exact timings) and the
Albert Sans typeface, and shipped as PNGs. The sign-in screen and the session splash
load the same files to open on Plymouth's last frame, so all three draw from
one set of pixels.

Needs python3 and librsvg2-bin; the font is the copy in files/fonts. The
package build runs it:

    python3 tools/render-boot-assets.py DEST HANDOFF SHUTDOWN

DEST (the Plymouth theme) receives one folder per screen scale (s080 ...
s240); HANDOFF receives the same folders with the frames only the sign-in
screen plays (the final trace), and SHUTDOWN those of the shutdown screen,
both kept out of the initramfs. Every number below
is in the artboards' 1440x900 CSS pixels, measured from the centre of the
screen, and every canvas edge is a multiple of 5 so it lands on a whole device
pixel at every scale; wildos.script and BootHandoff.qml use the same canvases.

The W appears in two places: bare above the disk unlock prompt, and lower
down, where it lands after gliding from the prompt (AfterUnlockD.dc.html).
Assets for the second end in -u. The opening of BootPace.dc.html is drawn in
that second place too, not in the board's larger 240px box, and without the
board's name under it, so a PC starts up looking the same with an encrypted
disk or without.

The unlock screen's sentences each fill a canvas centred on the screen. Its
labels (the keys along the bottom, the list, the corner) sit beside other
things, so each is cut to its own width and wildos.script lays them out.
"""

import atexit
import concurrent.futures
import math
import os
import re
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
PKG = os.path.dirname(HERE)
REPO = os.path.dirname(os.path.dirname(PKG))
# The package build copies the repo's branding folder into the package.
LOGOS = next(p for p in (os.path.join(PKG, "branding", "logo"), os.path.join(REPO, "branding", "logo"))
             if os.path.isdir(p))
MARK = os.path.join(LOGOS, "wild-os-mark.svg")

# Albert Sans is not in Debian, so rsvg finds the copy wildos-branding ships
# through a font configuration of its own.
FONTS = os.path.join(PKG, "files", "fonts", "albert-sans")
_fontconf = tempfile.NamedTemporaryFile("w", suffix=".conf", delete=False)
_fontconf.write('<?xml version="1.0"?>\n<fontconfig><include ignore_missing="yes">/etc/fonts/fonts.conf</include>'
                f"<dir>{FONTS}</dir></fontconfig>\n")
_fontconf.close()
atexit.register(os.unlink, _fontconf.name)
os.environ["FONTCONFIG_FILE"] = _fontconf.name

SCALES = (0.8, 1.0, 1.2, 1.6, 2.0, 2.4)

# Frames that play on a fixed clock are drawn for 50 frames a second.
FPS = 50


def bezier(u, x1=0.4, y1=0.0, x2=0.2, y2=1.0):
    """CSS cubic-bezier(.4,0,.2,1), the design's timing for every keyframe."""
    if u <= 0:
        return 0.0
    if u >= 1:
        return 1.0
    lo, hi = 0.0, 1.0
    for _ in range(30):
        mid = (lo + hi) / 2
        x = 3 * (1 - mid) ** 2 * mid * x1 + 3 * (1 - mid) * mid ** 2 * x2 + mid ** 3
        if x < u:
            lo = mid
        else:
            hi = mid
    s = (lo + hi) / 2
    return 3 * (1 - s) ** 2 * s * y1 + 3 * (1 - s) * s ** 2 * y2 + s ** 3


def segment(d, d0, d1):
    return bezier((d - d0) / (d1 - d0))


def stops(spec, steps=12):
    """SVG stops for a CSS gradient. CSS blends colour stops with premultiplied
    alpha, SVG without, which darkens a colour fading to transparent; extra
    stops computed the CSS way make the two agree."""
    out = []
    for (o0, c0), (o1, c1) in zip(spec, spec[1:]):
        for i in range(steps):
            f = i / steps
            a = c0[3] + (c1[3] - c0[3]) * f
            rgb = [(c0[j] * c0[3] + (c1[j] * c1[3] - c0[j] * c0[3]) * f) / a if a > 0 else c1[j]
                   for j in range(3)]
            out.append((o0 + (o1 - o0) * f, rgb, a))
    o, c = spec[-1]
    out.append((o, c[:3], c[3]))
    return "".join(f'<stop offset="{o:.4f}" stop-color="rgb({r:.1f},{g:.1f},{b:.1f})" '
                   f'stop-opacity="{a:.4f}"/>' for o, (r, g, b), a in out)


# Albert Sans's ascender and descender give CSS "normal" line height of
# 1.2em, with the baseline 0.95em below the top of the line box.
LINE = 1.2
ASC = 0.95
# Albert Sans is set a touch tighter than drawn, as Style.tracking.
TRACKING = -0.006

INK = "#ffffff"
LABEL = "rgba(255,255,255,0.85)"
MUTED = "rgba(255,255,255,0.786)"
ACCENT = "#8fb4ff"
ON_ACCENT = "#0f1530"

# The bare mark's paths and gradient, read from the master so a logo change
# is a one-file edit.
with open(MARK, encoding="utf-8") as f:
    _mark = f.read()
W_PATH, SPARK_PATH = re.findall(r'<path d="([^"]+)"', _mark)[:2]
STOPS = re.search(r'<linearGradient id="ka".*?</linearGradient>', _mark, re.S).group(0)
STOPS = "".join(re.findall(r"<stop [^>]*>(?:</stop>)?", STOPS))
GRADIENT = ('<linearGradient id="bia" gradientUnits="userSpaceOnUse" x1="0" y1="17" '
            f'x2="0" y2="113">{STOPS}</linearGradient>')

# The spark's centre inside the mark, in its 150 unit viewBox.
SPARK_CX, SPARK_CY = 148.5, 40


def at(pose, body, opacity=1.0):
    """Mark-space content at a pose (scale, dx, dy)."""
    s, dx, dy = pose
    op = "" if opacity >= 1 else f' opacity="{opacity:.4f}"'
    return f'<g transform="translate({dx:.4f} {dy:.4f}) scale({s:.6f})"{op}>{body}</g>'


# The light's gradient across the mark and its two-step glow, as the design's
# chained drop-shadows: a tight bright one, then a wide soft one around both.
LIGHT_DEFS = ('<linearGradient id="lt" gradientUnits="userSpaceOnUse" x1="20" y1="0" x2="165" y2="0">'
              '<stop offset="0" stop-color="#cfdcff"/><stop offset="0.5" stop-color="#ffffff"/>'
              '<stop offset="1" stop-color="#ffd2c8"/></linearGradient>')


def glow(name, near, far, far_colour="#8fb4ff", far_opacity=0.6):
    out = (f'<filter id="{name}" filterUnits="userSpaceOnUse" x="-20" y="-40" width="230" height="200" '
           f'color-interpolation-filters="sRGB">'
           f'<feDropShadow dx="0" dy="0" stdDeviation="{near}" flood-color="#b9cfff" flood-opacity="0.95" result="a"/>')
    if far:
        out += (f'<feDropShadow in="a" dx="0" dy="0" stdDeviation="{far}" flood-color="{far_colour}" '
                f'flood-opacity="{far_opacity}"/>')
    return out + '</filter>'


def light_path(width, dasharray, offset, filt):
    return (f'<path d="{W_PATH}" fill="none" stroke="url(#lt)" stroke-width="{width}" '
            f'stroke-linecap="round" stroke-linejoin="round" stroke-dasharray="{dasharray}" '
            f'stroke-dashoffset="{offset:.3f}" filter="url(#{filt})"/>')


# Canvases: (x, y, width, height) from the screen centre.
FLASH_SIZE = 150

# Where the mark's own units land on screen: x' = scale * x + dx. POSE_U is the
# W in the opening and the wait; POSE_P the W above the unlock prompt, 134px
# wide for the mark's 146 units, where the glide starts.
POSE_U = (1.1287, 615.22 - 720, 367.04 - 450)
POSE_P = (134 / 146, -93 * 134 / 146, -126 - 65 * 134 / 146)

# The W and its running light, with room for the glow.
GLASS_CANVAS = (-100, -85, 190, 150)
SPARK_CANVAS = (40, -75, 75, 75)
# The stroke widths and glow, in the mark's units: CSS drop-shadow(0 0 3px) is
# a Gaussian with a 1.5 unit deviation. wildos-cooler's render-hold.py reads
# LIGHT and BASE_WIDTH too, by this name.
LIGHT = {"u": (1.8, 1.5, 4.5)}
BASE_WIDTH = {"u": 1.2}
# The line that draws the W: the board's 1 unit is 1.6px in its larger W, and
# this keeps it as thick on screen.
OUTLINE_WIDTH = 1.4
# One lap of the light takes 1.2 s, at 50 frames a second.
LAP_FRAMES = 60
DASH = 64

# "Starting securely" under the W, at artboard 548.
STATUS_TOP = 548 - 450
STATUS_CANVAS = (-100, 95, 200, 25)

# The glide from the prompt to the glass W: 1 s at 50 frames a second. The
# canvas spans where the W ends up (78px either side of centre), or its left
# side was cut off until the finished W took over.
GLIDE_CANVAS = (-85, -180, 170, 230)
GLIDE_FRAMES = 50

MARK_CANVAS = (-70, -175, 140, 100)
PROMPT_CANVAS = (-200, -35, 400, 25)
FIELD_CANVAS = (-160, 0, 320, 50)
FIELD_WIDE_CANVAS = (-230, 0, 460, 50)
BULLET_CANVAS = (0, 0, 10, 15)
HINT_CANVAS = (-200, 70, 400, 20)

# The corner and the keys along the bottom are 12.5px, the list 14px.
SMALL, ROW = 12.5, 14
# The list: rows 40px high inside a border and 8px of padding, up to nine.
PANEL_W, ROW_H, PANEL_PAD, PANEL_ROWS = 360, 40, 10, 9
# The recovery key's letters (wildos-protect's ALPHABET) and its dash, each
# in a cell of one width.
KEY_LETTERS = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789"
KEY_CELL = (0, 15, 10, 25)

# The spark's arrival (0 to 0.26 s), one frame per 50th of a second. The W's
# outline is drawn per step of its eased progress instead, so the player picks
# a frame from its own clock.
SPARK_FRAMES = 14
STROKE_FRAMES = 46
# The flash, drawn at its largest (1.9 times the 34 unit circle).
FLASH_GROW = 1.9
STROKE_DASH = 441


# Icons, from a 24 unit grid.
ICONS = {
    "caps": '<path d="M12 4l7 8h-4v4H9v-4H5zM9 20h6"/>',
    "keyboard": '<rect x="2" y="6" width="20" height="12" rx="2"/>'
                '<path d="M6 10h.01M10 10h.01M14 10h.01M18 10h.01M7 14h10"/>',
    "battery": '<rect x="2.5" y="7" width="17" height="10" rx="2"/>'
               '<path d="M22 10.500v3M6.500 10.500v3M10 10.500v3M13.500 10.500v3"/>',
}

# The labels: file, words, size and colour. boot-words (wildos-ui) draws the
# same ones in other languages.
LABELS = (
    ("label-caps", "Caps Lock is on", SMALL, INK),
    ("label-show", "Show what you typed", SMALL, MUTED),
    ("label-hide", "Hide what you typed", SMALL, MUTED),
    ("label-other", "Other ways to start", SMALL, MUTED),
    ("label-back", "Back", SMALL, MUTED),
    ("label-unlock", "Unlock", SMALL, MUTED),
    ("label-password", "Back to password", SMALL, MUTED),
    ("menu-recovery", "Use your recovery key", ROW, INK),
    ("menu-layout", "Change keyboard layout", ROW, INK),
    ("menu-restart", "Restart", ROW, INK),
    ("menu-shutdown", "Shut down", ROW, INK),
    ("menu-inuse", "In use", ROW, MUTED),
)
LABEL_H = 20

# The shutdown screen: a 44px ring centred 37px below the middle, 3 s of its
# motion at 50 frames a second, and the words under it. boot-words (wildos-ui)
# draws the same ones in other languages.
RING_CANVAS = (-25, 10, 50, 55)
RING_Y, RING_R, RING_WIDTH = 37, 16.72, 4.05
RING_FRAMES = 150
ENDING_CANVAS = (-200, 90, 400, 30)
REASON_CANVAS = (-200, 120, 400, 25)
ENDINGS = (
    ("ending-shutdown", "Shutting down"),
    ("ending-restart", "Restarting"),
    ("ending-firmware", "Restarting to firmware settings"),
    ("ending-menu", "Restarting to the boot menu"),
)
REASONS = (
    ("ending-program", "Waiting for a program to close"),
    ("ending-updating", "Installing updates. Keep your PC on"),
    ("ending-slow", "This is taking longer than usual"),
)


def svg_doc(canvas, scale, body, defs=""):
    x, y, w, h = canvas
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{round(w * scale)}" '
            f'height="{round(h * scale)}" viewBox="{x} {y} {w} {h}"><defs>{defs}</defs>{body}</svg>')


def rsvg(svg, path):
    with tempfile.NamedTemporaryFile("w", suffix=".svg", delete=False, encoding="utf-8") as f:
        f.write(svg)
        src = f.name
    try:
        subprocess.run(["rsvg-convert", "-o", path, src], check=True)
    finally:
        os.unlink(src)


def text_el(text, size, weight, fill, top, tracking=0.0, anchor="middle", x=0.0):
    """Text laid out like a CSS block: a line box from `top`, centred on x.

    rsvg centres glyphs plus the spacing between them, CSS also counts the
    spacing after the last glyph, so the run sits half a gap to the left.
    """
    spacing = (tracking + TRACKING) * size
    base = top + size * ASC + (round(size * LINE) - size * LINE) / 2
    if anchor == "middle":
        x -= spacing / 2
    attr = f' letter-spacing="{spacing:.3f}"' if spacing else ""
    return (f'<text x="{x:.3f}" y="{base:.3f}" font-family="Albert Sans" font-size="{size}" '
            f'font-weight="{weight}" fill="{fill}" text-anchor="{anchor}"{attr}>{text}</text>')


def spark_state(t):
    """The spark at t seconds: in from nothing, turned an eighth, past full
    size by 0.14 s, settled at 0.26 s (the board's "dia" keyframes)."""
    if t < 0.14:
        e = segment(t, 0.0, 0.14)
        return e, 1.3 * e, -45.0 * (1 - e)
    if t < 0.26:
        return 1.0, 1.3 - 0.3 * segment(t, 0.14, 0.26), 0.0
    return 1.0, 1.0, 0.0


def spark_svg(opacity, scale_, rotate):
    t = (f"translate({SPARK_CX} {SPARK_CY}) rotate({rotate:.4f}) scale({scale_:.5f}) "
         f"translate({-SPARK_CX} {-SPARK_CY})")
    return at(POSE_U, f'<path d="{SPARK_PATH}" fill="url(#bia)" opacity="{opacity:.4f}" transform="{t}"/>')


def jobs_for_scale(scale, dest):
    out = os.path.join(dest, f"s{round(scale * 100):03d}")
    os.makedirs(out, exist_ok=True)
    jobs = []

    def add(name, canvas, body, defs=""):
        jobs.append((svg_doc(canvas, scale, body, defs), os.path.join(out, name + ".png")))

    # The W's outline traced from its first corner, as the design's
    # stroke-dashoffset animation draws it: frame k shows k/(n-1) of it, so
    # the first frame is empty.
    for k in range(STROKE_FRAMES):
        offset = STROKE_DASH * (1 - k / (STROKE_FRAMES - 1))
        add(f"stroke-{k:02d}", GLASS_CANVAS, at(POSE_U,
            f'<path d="{W_PATH}" fill="none" stroke="#c9d8ff" stroke-width="{OUTLINE_WIDTH}" '
            f'stroke-linejoin="round" stroke-dasharray="{STROKE_DASH}" '
            f'stroke-dashoffset="{offset:.3f}"/>'))

    for k in range(SPARK_FRAMES):
        add(f"spark-{k:02d}", SPARK_CANVAS, spark_svg(*spark_state(k / FPS)), GRADIENT)

    # One flash at its largest, the board's 34 unit circle grown 1.9 times;
    # the players shrink it per frame, which is harmless for a glow with no
    # edges.
    half = FLASH_SIZE / 2
    r = 34 * POSE_U[0] * FLASH_GROW
    add("flash", (-half, -half, FLASH_SIZE, FLASH_SIZE),
        f'<circle cx="0" cy="0" r="{r:.3f}" fill="url(#fl)"/>',
        f'<radialGradient id="fl" cx="0" cy="0" r="{r:.3f}" gradientUnits="userSpaceOnUse">'
        + stops([(0, (255, 255, 255, 0.95)), (0.45, (185, 207, 255, 0.4)), (1, (185, 207, 255, 0))])
        + '</radialGradient>')

    # The glass W and its running light.
    width, near, far = LIGHT["u"]
    add("fill-u", GLASS_CANVAS, at(POSE_U, f'<path d="{W_PATH}" fill="url(#bia)"/>'), GRADIENT)
    add("base-u", GLASS_CANVAS, at(POSE_U,
        f'<path d="{W_PATH}" fill="none" stroke="rgb(201,216,255)" stroke-opacity="0.22" '
        f'stroke-width="{BASE_WIDTH["u"]}" stroke-linejoin="round"/>'))
    # One lap: the 64 unit dash moves round the whole outline.
    for k in range(LAP_FRAMES):
        offset = STROKE_DASH * (1 - k / LAP_FRAMES)
        add(f"light-u-{k:02d}", GLASS_CANVAS,
            at(POSE_U, light_path(width, f"{DASH} {STROKE_DASH - DASH}", offset, "lg")),
            LIGHT_DEFS + glow("lg", near, far))
    add("status-u", STATUS_CANVAS, text_el("Starting securely", 14, 400, LABEL, STATUS_TOP))

    # The glide from above the unlock prompt (AfterUnlockD, 1.6 s to 2.6 s):
    # the W dims to glass as its outline comes up, and the whole mark, spark
    # included, moves to its place.
    for k in range(GLIDE_FRAMES):
        d = 1.6 + k / (GLIDE_FRAMES - 1)
        e = bezier((d - 1.6) / 1.0, 0.5, 0.0, 0.15, 1.0)
        pose = tuple(a + (b - a) * e for a, b in zip(POSE_P, POSE_U))
        fill_op = 1 - 0.86 * segment(d, 1.6, 2.4)
        base_op = segment(d, 2.0, 2.6)
        body = (f'<path d="{W_PATH}" fill="url(#bia)" opacity="{fill_op:.4f}"/>'
                + f'<path d="{W_PATH}" fill="none" stroke="rgb(201,216,255)" stroke-opacity="{0.22 * base_op:.4f}" '
                  f'stroke-width="{BASE_WIDTH["u"]}" stroke-linejoin="round"/>'
                + f'<path d="{SPARK_PATH}" fill="url(#bia)"/>')
        add(f"glide-{k:02d}", GLIDE_CANVAS, at(pose, body), GRADIENT)

    # The disk unlock column.
    add("mark", MARK_CANVAS, at(POSE_P, f'<path d="{W_PATH}" fill="url(#bia)"/>'
                                        f'<path d="{SPARK_PATH}" fill="url(#bia)"/>'), GRADIENT)
    add("prompt", PROMPT_CANVAS, text_el("Enter your disk password to start", 14, 400, LABEL, -31))
    add("prompt-retry", PROMPT_CANVAS,
        text_el("That password did not work. Try again.", 14, 400, LABEL, -31))
    # The other ways in that Protect this PC sets up (wildos.script picks one
    # from the words systemd-cryptsetup asks with).
    add("prompt-pin", PROMPT_CANVAS, text_el("Enter your PIN to start", 14, 400, LABEL, -31))
    add("prompt-pin-retry", PROMPT_CANVAS,
        text_el("That PIN did not work. Try again.", 14, 400, LABEL, -31))
    add("prompt-key", PROMPT_CANVAS, text_el("Enter your security key's PIN", 14, 400, LABEL, -31))
    add("prompt-key-retry", PROMPT_CANVAS,
        text_el("That PIN did not work. Try again.", 14, 400, LABEL, -31))
    add("prompt-touch", PROMPT_CANVAS, text_el("Touch your security key", 14, 400, LABEL, -31))
    add("prompt-lockdown", PROMPT_CANVAS, text_el("Enter your lockdown password", 14, 400, LABEL, -31))
    add("prompt-lockdown-retry", PROMPT_CANVAS,
        text_el("That password did not work. Try again.", 14, 400, LABEL, -31))
    add("prompt-other", PROMPT_CANVAS, text_el("Other ways to start", 14, 400, LABEL, -31))
    add("prompt-layout", PROMPT_CANVAS, text_el("Keyboard layout", 14, 400, LABEL, -31))
    add("prompt-recovery", PROMPT_CANVAS, text_el("Enter your recovery key", 14, 400, LABEL, -31))
    add("prompt-recovery-retry", PROMPT_CANVAS,
        text_el("That key did not work. Try again.", 14, 400, LABEL, -31))
    for name, canvas in (("field", FIELD_CANVAS), ("field-wide", FIELD_WIDE_CANVAS)):
        half = canvas[2] / 2
        add(name, canvas,
            f'<rect x="{-half + 0.5}" y="4.5" width="{2 * half - 1}" height="45" rx="9.5" '
            'fill="#ffffff" fill-opacity="0.07" stroke="#ffffff" stroke-opacity="0.18"/>'
            f'<rect x="{half - 42}" y="9" width="36" height="36" rx="8" fill="{ACCENT}"/>'
            f'<g transform="translate({half - 32} 19) scale(0.6667)" fill="none" '
            f'stroke="{ON_ACCENT}" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round">'
            '<path d="M5 12h14M13 6l6 6-6 6"/></g>')
    add("caret", (0, 0, 5, 20), '<rect width="1" height="20" fill="#ffffff"/>')
    add("bullet", BULLET_CANVAS, '<circle cx="5" cy="7" r="3" fill="#ffffff"/>')

    # The first start after encryption is turned on in Settings.
    add("prompt-begin", PROMPT_CANVAS,
        text_el("Enter your new disk password to start encrypting", 14, 400, LABEL, -31))
    add("prompt-begin-retry", PROMPT_CANVAS,
        text_el("That password did not work. Try again.", 14, 400, LABEL, -31))
    add("hint-begin", HINT_CANVAS,
        text_el("Leave it empty to start without encrypting", 12, 400, MUTED, 74))

    hint = "Your files are encrypted until this is entered"
    row = 14 + 8 + text_width(hint, 12, 400)
    x0 = -row / 2
    add("hint", HINT_CANVAS,
        f'<g transform="translate({x0:.3f} {74 + (round(12 * LINE) - 14) / 2:.3f}) scale({14 / 24})" '
        f'fill="none" stroke="{ACCENT}" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">'
        '<rect x="5" y="11" width="14" height="10" rx="2"/><path d="M8 11V8a4 4 0 0 1 8 0v3"/></g>'
        + text_el(hint, 12, 400, MUTED, 74, anchor="start", x=x0 + 22))
    add("hint-forgotten", HINT_CANVAS,
        text_el("Forgotten it? Press Esc to use your recovery key", 12, 400, MUTED, 74))
    add("hint-recovery", HINT_CANVAS,
        text_el("The long key you saved when you protected this PC", 12, 400, MUTED, 74))

    # Labels, icons and keycaps, each in a canvas as wide as it is.
    for name, words, size, colour in LABELS:
        add(name, (0, 0, math.ceil(text_width(words, size, 400)) + 1, LABEL_H),
            text_el(words, size, 400, colour, (LABEL_H - round(size * LINE)) / 2, anchor="start"))
    for level in range(101):
        add(f"battery-{level}", (0, 0, 31, LABEL_H),
            text_el(f"{level}%", SMALL, 400, MUTED, (LABEL_H - round(SMALL * LINE)) / 2, anchor="end", x=30))
    for name, body in ICONS.items():
        add(f"icon-{name}", (0, 0, 20, LABEL_H),
            f'<g transform="translate(1.875 1.875) scale({16.25 / 24})" fill="none" stroke="#ffffff" '
            f'stroke-opacity="0.786" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">{body}</g>')
    for name, words in (("tab", "Tab"), ("esc", "Esc"), ("enter", "Enter")):
        add(f"cap-{name}", *keycap(words, SMALL * 0.92))
    for n in range(1, PANEL_ROWS + 1):
        add(f"cap-{n}", *keycap(str(n), ROW * 0.92))
        # The list's ground for n rows.
        height = n * ROW_H + 2 * PANEL_PAD
        add(f"panel-{n}", (-PANEL_W / 2, 0, PANEL_W, height),
            f'<rect x="{-PANEL_W / 2 + 0.5}" y="0.5" width="{PANEL_W - 1}" height="{height - 1}" rx="11.5" '
            'fill="#14161a" stroke="#ffffff" stroke-opacity="0.12"/>')
    row = PANEL_W - 2 * PANEL_PAD + 2
    add("row-picked", (0, 0, row, ROW_H), f'<rect width="{row}" height="{ROW_H}" rx="7" fill="{ACCENT}" fill-opacity="0.16"/>')
    for k, letter in enumerate(KEY_LETTERS + "-"):
        add(f"key-{k:02d}", KEY_CELL,
            f'<text x="5" y="31.7" font-family="DejaVu Sans Mono" font-size="13.5" fill="{INK}" '
            f'text-anchor="middle">{letter}</text>')
    return jobs


_widths = {}


def keycap(words, size):
    """An outlined key: 6.3px either side of its name, at least 1.9em wide."""
    width = math.ceil(max(text_width(words, size, 500) + 2 * 0.55 * size + 2, 1.9 * size))
    height = min(round(size * (LINE + 0.24) + 2), LABEL_H)
    top = (LABEL_H - height) / 2
    return ((0, 0, width, LABEL_H),
            f'<rect x="0.5" y="{top + 0.5}" width="{width - 1}" height="{height - 1}" rx="{0.45 * size:.2f}" '
            'fill="none" stroke="#ffffff" stroke-opacity="0.3"/>'
            + text_el(words, size, 500, INK, (LABEL_H - round(size * LINE)) / 2, x=width / 2))


def text_width(text, size, weight):
    """Advance width of a run, from where rsvg centres it."""
    key = (text, size, weight)
    if key not in _widths:
        doc = svg_doc((-400, 0, 800, 40), 1, '<rect x="-400" width="800" height="40" fill="#000"/>'
                      + text_el(text, size, weight, "#fff", 5))
        with tempfile.TemporaryDirectory() as d:
            png = os.path.join(d, "m.png")
            rsvg(doc, png)
            left = int(subprocess.run(["convert", png, "-trim", "-format", "%X", "info:"],
                                      check=True, capture_output=True, text=True).stdout.lstrip("+"))
        _widths[key] = 2 * (400 - left)
    return _widths[key]


def shutdown_jobs_for_scale(scale, dest):
    """The shutdown screen: the ring under the W, and what it says. The W is
    the unlock prompt's, from the theme."""
    out = os.path.join(dest, f"s{round(scale * 100):03d}")
    os.makedirs(out, exist_ok=True)
    jobs = []

    def add(name, canvas, body):
        jobs.append((svg_doc(canvas, scale, body), os.path.join(out, name + ".png")))

    # The Updates ring's motion before it has any progress (wildos-ui's
    # UpdateOrbit.qml), turned 5% slower so that one breath of the arcs is
    # three half turns and the frames repeat without a jump.
    for k in range(RING_FRAMES):
        a = 2 * math.pi * k / RING_FRAMES
        span = 0.5 + 0.22 * math.sin(a + 1.2)
        start = 1.5 * a + 0.6 * math.sin(a) - math.pi / 2 - span / 2
        arcs = "".join(
            f"M{RING_R * math.cos(b):.4f} {RING_Y + RING_R * math.sin(b):.4f}"
            f"A{RING_R} {RING_R} 0 0 1 {RING_R * math.cos(b + span):.4f} {RING_Y + RING_R * math.sin(b + span):.4f}"
            for b in (start, start + math.pi))
        add(f"ring-{k}", RING_CANVAS,
            f'<g fill="none" stroke="#ffffff" stroke-width="{RING_WIDTH}" stroke-linecap="round">'
            f'<circle cx="0" cy="{RING_Y}" r="{RING_R}" stroke-opacity="0.16"/><path d="{arcs}"/></g>')
    for name, words in ENDINGS:
        add(name, ENDING_CANVAS, text_el(words, 17, 400, INK, 93))
    for name, words in REASONS:
        add(name, REASON_CANVAS, text_el(words, 13, 400, "rgba(255,255,255,0.72)", 126))
    return jobs


def handoff_jobs_for_scale(scale, dest):
    """Frames only the sign-in screen and the session splash play. The
    finish needs none of its own, so the folders stay empty."""
    os.makedirs(os.path.join(dest, f"s{round(scale * 100):03d}"), exist_ok=True)
    return []


def main():
    if len(sys.argv) != 4:
        print(__doc__, file=sys.stderr)
        return 2
    dest, handoff, shutdown = sys.argv[1:]
    jobs = []
    for scale in SCALES:
        jobs += jobs_for_scale(scale, dest)
        jobs += handoff_jobs_for_scale(scale, handoff)
        jobs += shutdown_jobs_for_scale(scale, shutdown)
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count() or 2) as pool:
        for future in [pool.submit(rsvg, svg, path) for svg, path in jobs]:
            future.result()
    print(f"{len(jobs)} boot frames written to {dest}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
