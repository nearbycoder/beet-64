"""Turn offscreen Artwork and Portraits captures into the 24 Rootspire oils.

Run with stock Python, Pillow, NumPy and SciPy, then run ImportCanvases.py
in Unreal. UVs on the 16:9 frames restore the power-of-two texture aspect.
"""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageEnhance, ImageFilter
from scipy.ndimage import gaussian_filter, map_coordinates

base = Path(__file__).resolve().parents[1] / "Saved"
destination = base / "Canvases"
w, h = 1920, 1080
y, x = np.indices((h, w), dtype=np.float32)
linen = 1.7*np.sin(1.54*x) + 1.55*np.sin(2.06*y)
vignette = 1.073 - .135*((2*x/w-1)**2+(2*y/h-1)**2)


def gilt(image, royal):
    draw = ImageDraw.Draw(image, "RGBA")
    gold = (255, 233, 140, 222)
    light = (255, 250, 205, 230)
    for margin, thickness, color in [(9, 10, (70, 26, 65, 180)), (12, 5, gold), (30, 2, light)]:
        draw.rounded_rectangle((margin, margin, w-1-margin, h-1-margin), 15,
                               outline=color, width=thickness)
    # An inlaid sunburst and sprays of leaves at each corner.
    for i in [1, -1]:
        for j in [1, -1]:
            def p(a, b):
                return (w-1-a if i < 0 else a, h-1-b if j < 0 else b)
            draw.polygon([p(28, 28), p(153, 28), p(96, 46), p(53, 53), p(46, 96), p(28, 153)], gold)
            for u, v, r in [(60, 60, 16), (101, 46, 6), (46, 101, 6)]:
                draw.polygon([p(u, v-r), p(u+r*.6, v-r*.6), p(u+r, v), p(u+r*.6, v+r*.6),
                              p(u, v+r), p(u-r*.6, v+r*.6), p(u-r, v), p(u-r*.6, v-r*.6)], light)
            for flip in [False, True]:
                def leaf(u, v):
                    return p(v, u) if flip else p(u, v)
                draw.line([leaf(73, 73), leaf(99, 65), leaf(146, 68), leaf(184, 39)], gold, width=4)
                draw.polygon([leaf(102, 66), leaf(133, 78), leaf(150, 98), leaf(121, 88)], gold)
                draw.polygon([leaf(145, 68), leaf(176, 47), leaf(206, 50), leaf(178, 63)], light)
            if royal:
                draw.polygon([p(91, 91), p(113, 100), p(124, 124), p(100, 113)], light)


def paint(i):
    boss = i % 4 == 3
    scene = f"Portrait{i//2}" if boss else f"Canvas{i}"
    rng = np.random.default_rng(644+i)
    plate = Image.open(base / "Photos" / (scene+".png")).convert("RGB")
    if plate.width*9 != plate.height*16 or plate.width < 1600:
        raise ValueError(f"{scene} should be a 16:9 capture, at least 1600px wide.")
    plate = plate.resize((w, h), Image.Resampling.LANCZOS)
    plate = ImageEnhance.Color(plate).enhance(1.21)
    plate = ImageEnhance.Contrast(plate).enhance(1.097)
    plate = plate.filter(ImageFilter.UnsharpMask(5, 73, 4))
    arr = np.asarray(plate.filter(ImageFilter.GaussianBlur(1.44)), np.float32)

    def noise(vertical, horizontal):
        n = gaussian_filter(rng.standard_normal((h, w), dtype=np.float32), (vertical, horizontal))
        return n / n.std()

    # Broad strokes follow a field of tilted bristle marks. Displace every
    # color together so the strokes hold up when walking up to the painting.
    brush = noise(3.1, 13.3)
    bristles = noise(.61, 7.)
    s = noise(.61, .54)
    warp = (y+1.62*brush+.68*bristles, x+1.6*noise(5.8, 6.3)+.35*s)
    layer = np.stack([map_coordinates(arr[:, :, c], warp, order=1, mode="nearest")
                      for c in range(3)], 2)
    layer += (linen+1.32*s+brush*2.84+bristles*2.8)[:, :, None]
    layer *= vignette[:, :, None]
    layer += np.array([3.2, 1.1, 2.7], np.float32)
    oil = Image.fromarray(np.uint8(np.clip(layer, 0, 255)))
    gilt(oil, boss)
    oil.resize((2048, 1024), Image.Resampling.LANCZOS).save(destination / f"Canvas{i}.png")
    return f"{i+1:02}   {scene}"


if __name__ == "__main__":
    destination.mkdir(exist_ok=True)
    with ThreadPoolExecutor(max_workers=4) as pool:
        for label in pool.map(paint, range(24)):
            print(label, flush=True)
