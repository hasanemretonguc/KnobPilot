#!/bin/bash
# ./build.sh          builds build/KnobPilot Menu.app
# ./build.sh install  also copies it to ~/Applications, sets "menubar": false in ~/.knobpilot/config.json
#                     (the daemon's own PyObjC menu bar would be a second icon) and launches it.
set -euo pipefail
cd "$(dirname "$0")"
APP="build/KnobPilot Menu.app"
swift build -c release 2>&1 | tail -5
rm -rf "$APP"; mkdir -p "$APP/Contents/MacOS"
cp .build/release/KnobPilotMenu "$APP/Contents/MacOS/"
cp Info.plist "$APP/Contents/"
# Fixed designated requirement: a rebuilt binary keeps the same identity for Keychain / login item grants.
codesign --force --deep -s - -r='designated => identifier "com.knobpilot.menu"' "$APP"
echo "Built: $PWD/$APP"

if [ "${1:-}" = "install" ]; then
    DEST="$HOME/Applications/KnobPilot Menu.app"
    mkdir -p "$HOME/Applications" "$HOME/.knobpilot"
    osascript -e 'tell application id "com.knobpilot.menu" to quit' >/dev/null 2>&1 || true
    pkill -x KnobPilotMenu 2>/dev/null || true
    sleep 1
    rm -rf "$DEST"; cp -R "$APP" "$DEST"
    python3 - <<'PY'
import json, os
p = os.path.expanduser("~/.knobpilot/config.json")
try:
    d = json.load(open(p))
except (OSError, ValueError):
    d = {}
d["menubar"] = False
tmp = p + ".tmp"
json.dump(d, open(tmp, "w"), indent=2)
os.replace(tmp, p)
print('config.json: "menubar": false (restart the daemon: launchctl kickstart -k gui/%d/com.knobpilot.daemon)' % os.getuid())
PY
    open "$DEST"
    echo "Installed and launched: $DEST"
fi
