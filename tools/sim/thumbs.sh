#!/bin/sh
# tools/sim/thumbs.sh : renders every style's Home in the simulator and writes the Style tab previews
# into firmware/main/assets/style_thumbs.c (rebuild the firmware afterwards).
set -e
D=$(cd "$(dirname "$0")" && pwd)
cd "$D"   # relative paths below: the repo path may contain spaces
PY="$D/../../host/.venv/bin/python"
ART="$D/build/art.txt"
mkdir -p "$D/build" "$D/out"
[ -f "$ART" ] || "$PY" "$D/art.py" > "$ART"
PNGS=""
for n in 0 1 2 3 4 5 6; do
  S="build/thumb-$n.txt"
  {
    echo "style $n"
    echo '{"t":"state","vol":62,"time":"21:47","title":"Midnight City","artist":"M83","playing":true}'
    cat "$ART"
    echo "wait 9000"
    echo "snap out/thumb-$n.ppm"
  } > "$S"
  ./run.sh "$S" >/dev/null
  PNGS="$PNGS out/thumb-$n.png"
done
"$PY" thumbs.py $PNGS
