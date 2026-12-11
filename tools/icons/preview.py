import sys
from PIL import Image, ImageDraw, ImageFont
import os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from icons import ORDER, BASE_CP
ttf, out = sys.argv[1], sys.argv[2]
THEMES = [("Crimson", 0x33373B, 0xE5383B), ("Ocean", 0x1F2A38, 0x3DA5FF), ("Forest", 0x2A322D, 0x1DB954)]
hexc = lambda v: ((v >> 16) & 255, (v >> 8) & 255, v & 255)
txt = ImageFont.load_default(15)
rows = [(t, "solid") for t in THEMES]
img = Image.new("RGB", (40 + 4 * 150 + 160, 30 + len(rows) * 150), (0, 0, 0)); d = ImageDraw.Draw(img)
for r, ((tn, prim, acc), style) in enumerate(rows):
    y0 = 20 + r * 150
    d.text((20, y0 + 60), f"{tn}\n{style}", font=txt, fill=(160, 160, 160))
    for i, icon in enumerate(ORDER):
        cx, cy = 190 + i * 150, y0 + 60; R = 56 if i == 0 else 44   # first one drawn "focused"
        d.ellipse([cx - R, cy - R, cx + R, cy + R], fill=hexc(prim), outline=hexc(acc) if i == 0 else None, width=4)
        S = int(R * 1.25); f = ImageFont.truetype(ttf, S); bx, by = cx - S / 2, cy + 0.4 * S
        cp = BASE_CP + 2 * i
        d.text((bx, by), chr(cp), font=f, fill=(255, 255, 255), anchor="ls")
        d.text((bx, by), chr(cp + 1), font=f, fill=hexc(acc), anchor="ls")
        d.text((cx, cy + 72), icon, font=txt, fill=(200, 200, 200), anchor="mm")
img.save(out)
