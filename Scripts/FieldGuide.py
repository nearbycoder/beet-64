"""Draw the printable control reference from the same artwork the HUD uses."""
from math import cos, sin, pi
from pathlib import Path
from functools import lru_cache
from PIL import Image, ImageDraw, ImageFont

root = Path(__file__).resolve().parents[1]
art = root / "Content/Garden"
buttons = Image.open(art / "Controls.png").convert("RGBA")
icons = Image.open(art / "Icons.png").convert("RGBA")
ink, cream = "#23153f", "#fffbec"
gold, aqua = "#ffca3d", "#80f4dc"
W, H = 2400, 1780
image = Image.new("RGB", (W, H), "#2d1a4c")
draw = ImageDraw.Draw(image)


@lru_cache(None)
def face(size, heavy):
    f = ImageFont.truetype(str(root / "Art/Fonts" / ("titanone.ttf" if heavy else "fredoka.ttf")), size)
    if not heavy:
        f.set_variation_by_axes([575, 100])
    return f


def write(point, label, size=47, color=cream, strong=False, bound=640, left=False, border=0):
    x, y = point
    font = face(size, strong)
    a, b, c, d = draw.textbbox((0, 0), label, font=font)
    if c - a > bound:
        return write(point, label, size-1, color, strong, bound, left, border)
    draw.text((x - (a if left else (a+c)/2), y-(b+d)/2), label, color, font, stroke_width=border, stroke_fill=ink)


def paste(im, x, y, size):
    im = im.resize((size, round(size * im.height / im.width)), Image.Resampling.LANCZOS)
    image.paste(im, (int(x - im.width/2), int(y - im.height/2)), im)


def token(k, x, y, size=89, atlas=buttons):
    col = (k % (atlas.width // 256)) * 256
    row = (k // (atlas.width // 256)) * 256
    paste(atlas.crop((col, row, col+256, row+256)), x, y, size)


for j in range(32):
    angle = (j+.3) * pi/16
    draw.polygon([(1210, 623)] + [(1210+2800*cos(a), 623+2800*sin(a)) for a in (angle, angle+.094)], "#342054")
draw.rounded_rectangle((52, 300, W-52, 1567), 62, fill=ink, outline="#9662aa", width=6)
draw.rounded_rectangle((70, 317, W-70, 1548), 46, fill="#493270")
for j in range(15):
    x, y = 558 + (j*719)%1740, 32+(j*79)%216
    if 702 < x < 1930 and y > 46:
        continue
    token(8, x, y, 16+j%4*7, icons)
paste(Image.open(art/"Title.png"), 303, 149, 480)
write((1283, 110), "How to play", 136, gold, True, 1390, border=9)
write((1283, 231), "Switch controls anytime, even in midair.", 52, cream, False, 1400)
token(12, 2135, 143, 222, icons)
for x, title in ((312, "Action"), (866, "Keyboard & mouse"), (1470, "Xbox"), (2033, "Touch")):
    write((x, 382), title, 53, gold, True, 606, border=4)

rows = [
    ("Move", "W A S D", 6, "Left stick", 20, "Left thumb"),
    ("Look around", "Mouse or arrows", 7, "Right stick", None, "Swipe on the right"),
    ("Zoom", "Mouse wheel", 9, "Up / down", None, "Pinch on open space"),
    ("Jump", "Space", (0, 5), "", 12, "Jump"),
    ("Dash", "Shift or left click", (2, 24), "", 13, "Dash"),
    ("Slam in midair", "C, Ctrl or right click", 1, "", 14, "Slam"),
    ("Face objective", "Hold F", (3, 23), "Hold", 15, "Hold Focus"),
    ("Center camera", "R", 8, "Press stick", 16, "Center"),
    ("Map or journal", "M", 4, "", 17, "Map"),
    ("Pause & save", "Esc or P", 11, "Menu", 18, "Pause"),
    ("Select / back", "Enter / Esc", (0, 1), "/", None, "Tap an option / Back"),
]
for j, (action, key, pad, name, touch, note) in enumerate(rows):
    y = 494+95*j
    draw.rounded_rectangle((92, y-45, W-92, y+45), 24, fill=ink if j%2 else "#322250")
    write((136, y), action, 45, aqua, True, 422, True)
    write((866, y), key, 49, bound=591)
    if isinstance(pad, tuple):
        dx = 51 if name == "Hold" else 0
        if dx:
            write((1310, y), name)
        token(pad[0], 1365+dx, y, 94)
        write((1470+dx, y), "/" if name == "/" else "or", 39, "#dfc8ff")
        token(pad[1], 1575+dx, y, 94)
    elif name:
        token(pad, 1318, y, 94)
        write((1387, y), name, 48, left=True)
    else:
        token(pad, 1470, y, 94)
    if touch is None:
        write((2033, y), note, 47, bound=518)
    else:
        token(touch, 1900, y, 96)
        write((1972, y), note, 48, left=True, bound=314)
token(3, 137, 1672, 113, icons)
write((247, 1631), "Hold Jump for height. Press again in midair to double jump, or at a wall to kick away.",
      48, gold, False, 2050, True)
write((247, 1708), "On touchscreens, drag on Jump to steer the camera while you hold it.",
      46, cream, False, 2050, True)
image.save(root / "assets/Controls.png", optimize=True)
