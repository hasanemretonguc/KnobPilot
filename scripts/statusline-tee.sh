#!/bin/sh
# Claude Code statusLine shim (installed by `knobpilot install-statusline`).
# Keeps the latest status JSON of each session for KnobPilot (plan usage, context window), then
# runs the real status line command given as $1 with the same input. Never fails the status line.
in=$(cat)
dir="$HOME/.knobpilot/status"
sid=$(printf '%s' "$in" | sed -n 's/.*"session_id"[[:space:]]*:[[:space:]]*"\([^"]*\)".*/\1/p' | head -n 1)
if [ -n "$sid" ]; then
  mkdir -p "$dir" 2>/dev/null && printf '%s' "$in" > "$dir/.$sid.tmp" 2>/dev/null && mv -f "$dir/.$sid.tmp" "$dir/$sid.json" 2>/dev/null
fi
[ -n "${1:-}" ] && printf '%s' "$in" | sh -c "$1"
exit 0
