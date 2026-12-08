#!/bin/sh
# Worst-case screenshot of one knob page.
#   scripts/ui-fit-snap.sh <page> <out.png> [stress.json]
# Wakes the knob, goes to <page>, optionally injects a worst-case message
# (the daemon overwrites live stats every ~1 s, so the snap follows at once).
# Game fixtures leave the knob in game mode: send '{"t":"game","on":0}' afterwards.
set -e
cd "$(dirname "$0")/.."
K=host/.venv/bin/knobpilot
$K send '{"t":"knob","d":0}'; sleep 1   # d=0: wake only, leaves the computer's volume alone
# a stress file may hold several messages, one per line
inject() { [ -z "$1" ] || while IFS= read -r line; do $K send "$line"; done < "$1"; }
case "$3" in *game-closed*) ;; *game*) inject "$3"; sleep 0.5 ;; esac   # game mode must be on before "goto"
$K send "{\"t\":\"goto\",\"page\":\"$1\"}"; sleep 1
[ -n "$3" ] && { inject "$3"; sleep 0.4; }
$K snap "$2"
