#!/usr/bin/env python3
"""tools/sim/art.py [image] : prints the art_begin / art / art_end lines of a 360 px cover for a sim script.
Without an image: a synthetic dusk gradient with a sun (like the design mockups)."""
import base64, struct, sys
from PIL import Image, ImageDraw, ImageFilter
S = 360
if len(sys.argv) > 1:
    im = Image.open(sys.argv[1]).convert("RGB").resize((S, S))
else:
    im = Image.new("RGB", (S, S))
    top, bot = (42, 20, 80), (255, 178, 122)
    for y in range(S):
        t = y / S
        c = tuple(int(top[i] + (bot[i] - top[i]) * t) for i in range(3))
        ImageDraw.Draw(im).line((0, y, S, y), fill=c)
    d = ImageDraw.Draw(im)
    d.ellipse((210, 60, 290, 140), fill=(255, 140, 170))
    d.polygon([(0, 300), (90, 200), (180, 290), (260, 190), (360, 280), (360, 360), (0, 360)], fill=(40, 20, 70))
    im = im.filter(ImageFilter.GaussianBlur(1.5))
raw = bytearray()
for r, g, b in im.getdata():
    raw += struct.pack("<H", ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3))
print('{"t":"art_begin","id":"sim","w":360,"h":360}')
for o in range(0, len(raw), 3000):
    print('{"t":"art","id":"sim","o":%d,"d":"%s"}' % (o, base64.b64encode(raw[o:o + 3000]).decode()))
print('{"t":"art_end","id":"sim"}')
