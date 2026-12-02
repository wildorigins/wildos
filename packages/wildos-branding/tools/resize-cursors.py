#!/usr/bin/env python3
"""Draws the resize pointers as Windows has them, over Breeze Light's.

Usage: resize-cursors.py THEME_DIR

Breeze shows a window's edges and corners as two small triangles with a dot
between them. Windows shows one long double-headed arrow, white with a dark
edge, and that is what people coming from it look for at a window's edge.
These are written into THEME_DIR (a copy of Breeze Light's layout) in both
forms KWin and apps read: the SVG cursors (cursors_scalable/NAME/NAME.svg
with its metadata.json, which KWin draws at any size) and X cursor files
(cursors/NAME, for X11 apps under Xwayland), at Breeze's own sizes.

Breeze's other names for these shapes (ew-resize, nwse-resize,
h_double_arrow and the rest) are links to the ones written here.
"""

import io
import json
import os
import struct
import subprocess
import sys

from PIL import Image

# Breeze draws its pointers on a 32 px canvas for a nominal 24 px pointer.
CANVAS = 32
NOMINAL = 24
SIZES = [12, 18, 24, 30, 36, 42, 48, 54, 60, 66, 72]
CENTRE = 16

# The arrow lying left to right, centred on the canvas, measured from
# Windows 11's own aero_ew at 32 px: 23 px tip to tip and 9 px across the
# heads with their edge, 5 px long heads, and a shaft one white pixel wide
# between two black ones. The edge is drawn outside these points, which sit
# on whole pixels at the 32 px size so the lines stay sharp.
ARROW = [(5, 15.5), (9, 12), (9, 15), (23, 15), (23, 12), (27, 15.5),
         (23, 19), (23, 16), (9, 16), (9, 19)]

# The corner arrow is drawn on its own rather than turned: Windows gives it
# right-angled heads whose sides run along the window edges (aero_nwse at
# 32 px is 17 px square), joined by a slim shaft. Top left to bottom right.
DIAGONAL = [(8, 8), (14, 8), (11.7, 10.3), (21.7, 20.3), (24, 18), (24, 24),
            (18, 24), (20.3, 21.7), (10.3, 11.7), (8, 14)]

# Each shape and how far the arrow is turned for it. The sides and corners
# get the same arrows, as on Windows.
SHAPES = {
    "size_hor": 0, "left_side": 0, "right_side": 0,
    "size_ver": 90, "top_side": 90, "bottom_side": 90,
    "size_fdiag": 45, "top_left_corner": 45, "bottom_right_corner": 45,
    "size_bdiag": -45, "top_right_corner": -45, "bottom_left_corner": -45,
}

XCURSOR_MAGIC = b"Xcur"
XCURSOR_IMAGE = 0xFFFD0002


def svg(angle):
    if angle in (45, -45):
        points = " ".join("%g,%g" % p for p in DIAGONAL)
        # The other diagonal is the mirror image.
        turn = 'transform="matrix(-1 0 0 1 %d 0)"' % CANVAS if angle < 0 else ""
    else:
        points = " ".join("%g,%g" % p for p in ARROW)
        turn = 'transform="rotate(%d %d %d)"' % (angle, CENTRE, CENTRE)
    # A soft shadow below and right, as Breeze's; then the dark edge, drawn
    # under the white so 1 px of it shows all round.
    return f"""<svg xmlns="http://www.w3.org/2000/svg" width="{CANVAS}" height="{CANVAS}" viewBox="0 0 {CANVAS} {CANVAS}">
  <filter id="shadow" x="-50%" y="-50%" width="200%" height="200%" color-interpolation-filters="sRGB">
    <feGaussianBlur stdDeviation="0.8"/>
  </filter>
  <g {turn}>
    <polygon points="{points}" transform="translate(0.6 0.9)" fill="#000" stroke="#000" stroke-width="2" stroke-linejoin="round" opacity="0.28" filter="url(#shadow)"/>
    <polygon points="{points}" fill="#fff" stroke="#000" stroke-width="2" stroke-linejoin="miter" stroke-miterlimit="3" paint-order="stroke"/>
  </g>
</svg>
"""


def render(svg_text, size):
    png = subprocess.run(["rsvg-convert", "-w", str(size), "-h", str(size)],
                         input=svg_text.encode(), capture_output=True, check=True).stdout
    return Image.open(io.BytesIO(png)).convert("RGBA")


def xcursor(images, hotspot):
    """An X cursor file holding one image per size, hotspot in canvas units."""
    header = struct.pack("<4sIII", XCURSOR_MAGIC, 16, 0x10000, len(images))
    toc = b""
    chunks = b""
    offset = 16 + 12 * len(images)
    for size, image in images:
        w, h = image.size
        hx = min(w - 1, round(hotspot[0] * w / CANVAS))
        hy = min(h - 1, round(hotspot[1] * h / CANVAS))
        pixels = bytearray()
        # ARGB, premultiplied, little endian.
        for r, g, b, a in image.getdata():
            pixels += struct.pack("<BBBB", b * a // 255, g * a // 255, r * a // 255, a)
        chunk = struct.pack("<IIIIIIIII", 36, XCURSOR_IMAGE, size, 1, w, h, hx, hy, 0) + bytes(pixels)
        toc += struct.pack("<III", XCURSOR_IMAGE, size, offset)
        chunks += chunk
        offset += len(chunk)
    return header + toc + chunks


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    theme = sys.argv[1]
    # Breeze puts the hotspot on the pixel centre beside the canvas centre.
    hotspot = (CENTRE + 0.5, CENTRE - 0.5)
    for name, angle in SHAPES.items():
        drawing = svg(angle)
        folder = os.path.join(theme, "cursors_scalable", name)
        os.makedirs(folder, exist_ok=True)
        with open(os.path.join(folder, name + ".svg"), "w") as f:
            f.write(drawing)
        with open(os.path.join(folder, "metadata.json"), "w") as f:
            json.dump([{"filename": name + ".svg", "hotspot_x": hotspot[0], "hotspot_y": hotspot[1],
                        "nominal_size": NOMINAL}], f, indent=4)
            f.write("\n")
        os.makedirs(os.path.join(theme, "cursors"), exist_ok=True)
        # Breeze's X cursor sizes are the pointer's nominal size; the image
        # is the canvas drawn at that scale.
        images = [(size, render(drawing, round(size * CANVAS / NOMINAL))) for size in SIZES]
        with open(os.path.join(theme, "cursors", name), "wb") as f:
            f.write(xcursor(images, hotspot))


if __name__ == "__main__":
    main()
