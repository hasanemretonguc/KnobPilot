# Contact sheet of every icon: big on a primary circle and at 20 px, in one theme.
import os, sys
from PIL import Image, ImageDraw, ImageFont
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from icons import ORDER, BASE_CP
ttf, out = sys.argv[1], sys.argv[2]
prim, acc = (0x33, 0x37, 0x3B), (0xE5, 0x38, 0x3B)
cols = 7; rows = (len(ORDER) + cols - 1) // cols
img = Image.new("RGB", (cols * 130 + 20, rows * 170 + 20), (0, 0, 0)); d = ImageDraw.Draw(img); txt = ImageFont.load_default(13)
def draw(cx, cy, S, cp):
    f = ImageFont.truetype(ttf, S); bx, by = cx - S / 2, cy + 0.4 * S
    d.text((bx, by), chr(cp), font=f, fill=(255, 255, 255), anchor="ls"); d.text((bx, by), chr(cp + 1), font=f, fill=acc, anchor="ls")
for i, name in enumerate(ORDER):
    cx, cy = 75 + (i % cols) * 130, 60 + (i // cols) * 170
    d.ellipse([cx - 44, cy - 44, cx + 44, cy + 44], fill=prim)
    draw(cx, cy, 56, BASE_CP + 2 * i); draw(cx, cy + 70, 20, BASE_CP + 2 * i)
    d.text((cx, cy + 95), name, font=txt, fill=(190, 190, 190), anchor="mm")
img.save(out)
