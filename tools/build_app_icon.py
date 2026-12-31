#!/usr/bin/env python3
"""Build the app icon from the painted cat cut-out (Pillow and numpy).

  build_app_icon.py SOURCE.png [--android RES_DIR] [--store ICON.png] [--ico APP.ico]

One canvas is one Android adaptive-icon layer: 108 dp drawn at 10 px per dp. Launchers show
the middle 72 dp and may slide the layers under their mask, so the body runs on past the edge.
"""
import argparse
from pathlib import Path

import numpy as np
from PIL import Image, ImageFilter

LAYER, VISIBLE = 1080, 720
SCALE = 0.67                # source pixels to canvas pixels
HEAD, SEAT = (545, 480), (552, 542)  # head centre in the source, and where it sits on the canvas
BLEED = 400                 # source pixels to continue the cut body to the right and below
TOP, BOTTOM = (143, 190, 255), (104, 132, 246)


def foreground(source):
    art = np.pad(np.array(Image.open(source).convert('RGBA')), ((0, BLEED), (0, BLEED), (0, 0)), mode='edge')
    cat = Image.fromarray(art).convert('RGBa')
    cat = cat.resize((round(cat.width * SCALE), round(cat.height * SCALE)), Image.LANCZOS).convert('RGBA')
    at = tuple(round(s - h * SCALE) for s, h in zip(SEAT, HEAD))
    placed = Image.new('RGBA', (LAYER, LAYER))
    placed.alpha_composite(cat.crop((0, 0, LAYER - at[0], LAYER - at[1])), at)
    shade = Image.new('RGBA', (LAYER, LAYER), (70, 40, 60, 0))
    shade.putalpha(placed.getchannel('A').filter(ImageFilter.GaussianBlur(16)).point(lambda v: int(v * .22)))
    layer = Image.new('RGBA', (LAYER, LAYER))
    layer.alpha_composite(shade, (0, 14))
    layer.alpha_composite(placed)
    return layer


def background():
    y, x = np.mgrid[0:LAYER, 0:LAYER]
    t = np.clip((x * .35 + y * .65 - 250) / 580, 0, 1)[..., None]
    colour = np.array(TOP) * (1 - t) + np.array(BOTTOM) * t
    halo = np.clip(1 - np.hypot(x - 540, y - 470) / 430, 0, 1)[..., None]
    return Image.fromarray((colour + (255 - colour) * .28 * halo).round().astype('uint8')).convert('RGBA')


def tile(full, size, zoom=1.0):
    """The icon on a rounded square; small Windows sizes zoom in on the face."""
    big, side = size * 8, VISIBLE / zoom
    cx, cy = 540, 540 - (zoom - 1) * 60
    art = full.resize((big, big), Image.LANCZOS, box=(cx - side / 2, cy - side / 2, cx + side / 2, cy + side / 2))
    y, x = np.mgrid[0:big, 0:big]
    u, v = abs(x + .5 - big / 2) / (big / 2), abs(y + .5 - big / 2) / (big / 2)
    art.putalpha(Image.fromarray(((u ** 5 + v ** 5 <= 1) * 255).astype('uint8')))
    return art.convert('RGBa').resize((size, size), Image.LANCZOS).convert('RGBA')


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('source', type=Path)
    parser.add_argument('--android', type=Path)
    parser.add_argument('--store', type=Path)
    parser.add_argument('--ico', type=Path)
    args = parser.parse_args()
    front, back = foreground(args.source), background()
    full = Image.alpha_composite(back, front)
    if args.android:
        folder = args.android / 'mipmap-xxxhdpi'
        folder.mkdir(exist_ok=True)
        front.convert('RGBa').resize((432, 432), Image.LANCZOS).convert('RGBA').save(
            folder / 'ic_launcher_foreground.webp', quality=92, method=6)
        back.convert('RGB').resize((432, 432), Image.LANCZOS).save(
            folder / 'ic_launcher_background.webp', quality=95, method=6)
    if args.store:  # Google Play: 512 px, square and opaque; Play rounds the corners itself
        edge = (LAYER - VISIBLE) // 2
        full.convert('RGB').resize((512, 512), Image.LANCZOS, box=(edge, edge, LAYER - edge, LAYER - edge)).save(args.store)
    if args.ico:
        sizes = [256, 64, 48, 40, 32, 24, 20, 16]
        art = [tile(full, n, 1.12 if n <= 24 else 1.0) for n in sizes]
        art[0].save(args.ico, sizes=[(n, n) for n in sizes], append_images=art[1:],
                    bitmap_format='bmp')


if __name__ == '__main__':
    main()
