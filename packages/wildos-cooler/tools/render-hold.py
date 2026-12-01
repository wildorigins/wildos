#!/usr/bin/env python3
"""Draws the picture the cooler keeps in its own memory for when no face is
being sent: the boot screen's wait, the glass W with a point of light lapping
its outline. One GIF per screen size, written to service/data.

The W, its gradient, the light and its glow come from wildos-branding's
render-boot-assets.py, so the cooler and the boot screen stay the same.
Needs rsvg-convert and Pillow. The GIFs are kept in the repo; run this again
when the logo or the boot wait changes.
"""

import importlib.util
import io
import os
import subprocess
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
PKG = os.path.dirname(HERE)
REPO = os.path.dirname(os.path.dirname(PKG))
OUT = os.path.join(PKG, "service", "data")

spec = importlib.util.spec_from_file_location(
    "boot", os.path.join(REPO, "packages", "wildos-branding", "tools", "render-boot-assets.py"))
boot = importlib.util.module_from_spec(spec)
spec.loader.exec_module(boot)

SIZES = (240, 320, 640)
# One lap in 1.2 s, as on the boot screen; 25 frames a second keeps the GIF
# small enough for one of the cooler's picture slots.
FRAMES = 30
DELAY_MS = 40
# The mark (W and spark, x 23.66 to 162, y 17 to 112.28 in its own units)
# across this share of the round screen, centred.
SHARE = 0.56
CENTRE = ((23.66 + 162) / 2, (17 + 112.28) / 2)
WIDTH, NEAR, FAR = boot.LIGHT["u"]
BASE = boot.BASE_WIDTH["u"]


def frame_svg(size, k):
    scale = SHARE * size / (162 - 23.66)
    dx = size / 2 - CENTRE[0] * scale
    dy = size / 2 - CENTRE[1] * scale
    offset = boot.STROKE_DASH * (1 - k / FRAMES)
    w = boot.W_PATH
    body = (
        f'<rect width="{size}" height="{size}" fill="#000"/>'
        f'<g transform="translate({dx:.4f} {dy:.4f}) scale({scale:.6f})">'
        f'<path d="{w}" fill="url(#bia)" opacity="0.14"/>'
        f'<path d="{w}" fill="none" stroke="rgb(201,216,255)" stroke-opacity="0.22" '
        f'stroke-width="{BASE}" stroke-linejoin="round"/>'
        f'<path d="{boot.SPARK_PATH}" fill="url(#bia)"/>'
        + boot.light_path(WIDTH, f"{boot.DASH} {boot.STROKE_DASH - boot.DASH}", offset, "lg")
        + '</g>'
    )
    defs = boot.GRADIENT + boot.LIGHT_DEFS + boot.glow("lg", NEAR, FAR)
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{size}" height="{size}" '
            f'viewBox="0 0 {size} {size}"><defs>{defs}</defs>{body}</svg>')


def render(size):
    frames = []
    for k in range(FRAMES):
        png = subprocess.run(["rsvg-convert", "-"], input=frame_svg(size, k).encode(),
                             capture_output=True, check=True).stdout
        frames.append(Image.open(io.BytesIO(png)).convert("RGB"))
    # One palette for every frame, so the glass W does not shimmer.
    sheet = Image.new("RGB", (size, size * len(frames)))
    for i, f in enumerate(frames):
        sheet.paste(f, (0, size * i))
    palette = sheet.quantize(colors=255, method=Image.Quantize.MEDIANCUT)
    out = [f.quantize(palette=palette, dither=Image.Dither.NONE) for f in frames]
    path = os.path.join(OUT, f"hold-{size}.gif")
    out[0].save(path, save_all=True, append_images=out[1:], duration=DELAY_MS, loop=0, optimize=True)
    limit = size * size * 4
    got = os.path.getsize(path)
    print(f"{path}: {got} bytes, slot holds {limit}")
    if got > limit:
        sys.exit(f"hold-{size}.gif does not fit the cooler's slot")


if __name__ == "__main__":
    for s in SIZES:
        render(s)
