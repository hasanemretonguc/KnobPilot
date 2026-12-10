#!/bin/sh
# tools/sim/newpage.sh <page> <data.jsonl> [worst.jsonl] [sheet.png]
# Fit check of one page in every style (#13): renders <page> filled with the host messages of data.jsonl
# (one per line) in all 7 styles, dark + Catppuccin Latte, plus the worst-case data, the knob highlight,
# the main menu opened on it (its bubble, badge and name tag) and its sleep face. One contact sheet:
# rows = styles, columns = page, light, worst, worst + knob, menu, sleep face.
#   tools/sim/newpage.sh demo tools/sim/fixtures/demo.jsonl tools/sim/fixtures/demo-worst.jsonl
# The demo page exists only in the KNOBSIM_DEMO=1 build (set by default when <page> is demo).
set -e
D=$(cd "$(dirname "$0")" && pwd)
PAGE=$1; DATA=$2; WORST=${3:-$2}; SHEET=${4:-$D/out/newpage-$PAGE.png}
[ "$PAGE" = demo ] && export KNOBSIM_DEMO=1
O="$D/out"; mkdir -p "$O" "$D/build"
LATTE='{"t":"theme","name":"catppuccin-latte","c":{"bg":"#eff1f5","surf":"#e6e9ef","surf2":"#ccd0da","track":"#bcc0cc","text":"#4c4f69","dim":"#6c6f85","accent":"#1e66f5","claude":"#fe640b","amber":"#df8e1d","blue":"#1e66f5","teal":"#179299","green":"#40a02b","red":"#d20f39","mail":"#1e66f5","game":"#8839ef","bar":"#1e66f5"}}'
for N in 0 1 2 3 4 5 6; do
  B="$O/np-$PAGE-$N"
  S="$D/build/newpage-$PAGE-$N.txt"
  {
    echo "style $N"
    echo '{"t":"state","vol":62,"time":"23:58","date":"Wednesday 30 September","title":"","artist":"","playing":false}'
    cat "$DATA"
    echo 'wait 9000'
    echo "{\"t\":\"goto\",\"page\":\"$PAGE\"}"
    echo 'wait 400'
    echo "snap $B-page.ppm"
    echo "{\"t\":\"goto\",\"page\":\"menu\"}"
    echo 'wait 500'
    echo "snap $B-menu.ppm"
    echo "{\"t\":\"goto\",\"page\":\"$PAGE\"}"
    echo 'wait 31000'
    echo "snap $B-idle.ppm"
    echo 'knob 1'
    echo 'wait 1500'
    cat "$WORST"
    echo "{\"t\":\"goto\",\"page\":\"$PAGE\"}"
    echo 'wait 400'
    echo "snap $B-worst.ppm"
    echo 'knob 1'
    echo 'wait 300'
    echo 'knob 1'
    echo 'wait 400'
    echo "snap $B-knob.ppm"
    echo "$LATTE"
    echo 'wait 800'
    cat "$DATA"
    echo 'wait 400'
    echo "snap $B-light.ppm"
  } > "$S"
  "$D/run.sh" "$S" >/dev/null
done
"$D/../../host/.venv/bin/python" - "$O" "$PAGE" "$SHEET" <<'PY'
import sys, os
from PIL import Image, ImageDraw
O, page, out = sys.argv[1:4]
cols = ["page", "light", "worst", "knob", "menu", "idle"]
W = Image.new("RGB", (360 * len(cols), 360 * 7), (90, 90, 90))
for n in range(7):
    for c, name in enumerate(cols):
        W.paste(Image.open(os.path.join(O, f"np-{page}-{n}-{name}.png")), (c * 360, n * 360))
W.save(out)
print(out)
PY
