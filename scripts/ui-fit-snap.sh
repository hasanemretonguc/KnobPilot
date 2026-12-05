#!/bin/sh
# Worst-case screenshot of one knob page.
#   scripts/ui-fit-snap.sh <page> <out.png> [stress.json]
# Wakes the knob, goes to <page>, optionally injects a worst-case message
# (the daemon overwrites live stats every ~1 s, so the snap follows at once).
set -e
cd "$(dirname "$0")/.."
K=host/.venv/bin/knobpilot
$K send '{"t":"knob","d":1}'; sleep 1
$K send "{\"t\":\"goto\",\"page\":\"$1\"}"; sleep 1
[ -n "$3" ] && { $K send "$(cat "$3")"; sleep 0.15; }
$K snap "$2"
