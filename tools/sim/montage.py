#!/usr/bin/env python3
"""tools/sim/montage.py <name> <out.png> : puts out/<name>-*.png from pages.sh on one sheet."""
import sys, os
from PIL import Image
D = os.path.join(os.path.dirname(os.path.abspath(__file__)), "out")
names = ["home", "turn", "system", "inbox", "ask", "ask-allow", "game", "game-low", "idle"]
ims = [Image.open(os.path.join(D, f"{sys.argv[1]}-{n}.png")) for n in names]
W = Image.new("RGB", (360 * 5, 360 * 2), (90, 90, 90))
for i, im in enumerate(ims):
    W.paste(im, ((i % 5) * 360, (i // 5) * 360))
W.save(sys.argv[2])
