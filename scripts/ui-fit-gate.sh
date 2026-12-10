#!/bin/sh
# Stop/SubagentStop hook: block finishing while knob-display UI code changed
# since the last ui-fit review.  `ui-fit-gate.sh mark` records a review.
cd "$(dirname "$0")/.." || exit 0
FILES="firmware/main/ui.c firmware/main/ui.h firmware/main/menu.inc firmware/main/styles host/knobpilot/stats.py host/knobpilot/gaming.py"
STATE=.claude/.ui-fit-reviewed
cur=$(git diff HEAD -- $FILES 2>/dev/null | sha1sum | cut -d' ' -f1)
empty=$(printf '' | sha1sum | cut -d' ' -f1)
if [ "$1" = mark ]; then echo "$cur" > $STATE; echo "ui-fit review recorded"; exit 0; fi
[ "$cur" = "$empty" ] && exit 0                      # no uncommitted UI change
[ "$cur" = "$(cat $STATE 2>/dev/null)" ] && exit 0   # already reviewed
# stop_hook_active => we already blocked once this turn; do not loop forever
grep -q '"stop_hook_active": *true' && exit 0
echo "Knob UI/text code changed but no ui-fit review recorded. Run the ui-fit-reviewer agent (see CLAUDE.md 'UI fit review'), fix every overflow it reports, then it runs scripts/ui-fit-gate.sh mark." >&2
exit 2
