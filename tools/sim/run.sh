#!/bin/sh
# tools/sim/run.sh <script> : builds the renderer if needed, runs the script, converts every
# "snap x.ppm" into x.png with the round bezel masked (what the panel really shows).
set -e
D=$(cd "$(dirname "$0")" && pwd)
# KNOBSIM_DEMO=1: the build with the page framework's demo page (newpage.sh)
if [ "${KNOBSIM_DEMO:-}" = 1 ]; then BIN=knobsim-demo; make -s -C "$D" DEMO=1 knobsim-demo >/dev/null
else BIN=knobsim; make -s -C "$D" knobsim >/dev/null; fi
"$D/$BIN" "$1"
PY="$D/../../host/.venv/bin/python"
grep -E '^snap(now)? ' "$1" | sed -E 's/^snap(now)? //' | while read -r f; do
  "$PY" - "$f" <<'PYEOF'
import sys
from PIL import Image, ImageDraw
src = sys.argv[1]
im = Image.open(src).convert("RGB")
mask = Image.new("L", im.size, 0)
ImageDraw.Draw(mask).ellipse((0, 0, im.size[0] - 1, im.size[1] - 1), fill=255)
out = Image.new("RGB", im.size, (40, 40, 44))
out.paste(im, (0, 0), mask)
out.save(src.rsplit(".", 1)[0] + ".png")
PYEOF
  rm -f "$f"
done
