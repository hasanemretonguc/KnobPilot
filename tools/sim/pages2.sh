#!/bin/sh
# tools/sim/pages2.sh <style id> <name> [worst] : renders the remaining pages (Claude, Battery, Queue, Output sheet,
# toast, Style tab, Claude and Battery sleep faces) into tools/sim/out/<name>-*.png.
set -e
D=$(cd "$(dirname "$0")" && pwd)
N=$1; NAME=$2; MODE=${3:-}; O="$D/out"
SESS='[{"id":"s:1","name":"knobpilot","app":"Claude Code","state":"working","age":"2m","ctx":42},{"id":"s:2","name":"hangar","app":"Claude Code","state":"waiting","age":"14m","ctx":81},{"id":"s:3","name":"dukkanpro","app":"Antigravity","state":"idle","age":"1h","u5":20,"u7":55,"ul":"Gemini"}]'
USAGE='{"t":"usage","h5":38,"d7":61,"r5":"2h14","r7":"3d4h"}'
BT='[{"n":"MX Master 3S","s":"MX","p":72,"k":"mouse"},{"n":"Keychron K2","s":"K2","p":24,"chg":true,"k":"keyboard"},{"n":"AirPods Pro","s":"AirPods","p":9,"k":"headset"}]'
Q='[{"u":"1","t":"Wait","a":"M83"},{"u":"2","t":"Midnight City","a":"M83","c":1},{"u":"3","t":"Outro","a":"M83"},{"u":"4","t":"Reunion","a":"M83"}]'
AUD='[{"id":"63","n":"CORSAIR VIRTUOSO XT","k":"USB","on":1},{"id":"181065","n":"LG ULTRAGEAR+","k":"HDMI"},{"id":"200","n":"WH-1000XM5","k":"Bluetooth"}]'
if [ "$MODE" = worst ]; then
  SESS='[{"id":"s:1","name":"my-extremely-long-project-name-for-monorepo","app":"Claude Code WWWW","state":"working","age":"23h59m","ctx":100},{"id":"s:2","name":"WWWWWWWWWWWWWWWWWWWWWWWW","app":"Claude Code","state":"waiting","age":"14m","ctx":100},{"id":"s:3","name":"ŞĞİÇÖÜ şğıçöü","app":"Antigravity","state":"idle","age":"1h","u5":100,"u7":100,"ul":"Gemini WWWWWWW"},{"id":"s:4","name":"x","app":"y","state":"idle","age":"1d"},{"id":"s:5","name":"z","app":"y","state":"idle","age":"1d"}]'
  USAGE="$(cat "$D/../ui-fit/usage-worst.json")"
  BT=$(sed 's/.*"items"://; s/}$//' "$D/../ui-fit/bt-charging-worst.json")
  Q=$(sed 's/.*"items": //; s/}$//' "$D/../ui-fit/queue-worst.json")
  AUD=$(sed 's/.*"items": //; s/}$//' "$D/../ui-fit/audio-worst.json")
fi
mkdir -p "$O"
S="$D/build/pages2-$NAME.txt"
cat > "$S" <<SCRIPT
style $N
{"t":"state","vol":62,"time":"23:58","date":"Wednesday 30 September","title":"Midnight City","artist":"M83","playing":true}
$USAGE
{"t":"sessions","items":$SESS}
{"t":"bt","items":$BT}
{"t":"queue","items":$Q}
{"t":"audio","items":$AUD}
wait 9000
{"t":"goto","page":"claude"}
snap $O/$NAME-claude.ppm
knob 1
snap $O/$NAME-claude2.ppm
{"t":"goto","page":"bt"}
snap $O/$NAME-bt.ppm
{"t":"goto","page":"queue"}
snap $O/$NAME-queue.ppm
{"t":"goto","page":"audio"}
snap $O/$NAME-audio.ppm
knob 1
snap $O/$NAME-audio2.ppm
{"t":"goto","page":"home"}
{"t":"msg","id":9,"app":"Discord","title":"#raid","body":"Deniz: 5 dk sonra başlıyoruz, Act 3 boss, herkes hazır mı?"}
wait 400
snap $O/$NAME-toast.ppm
wait 5000
{"t":"style","tab":1}
snap $O/$NAME-styletab.ppm
{"t":"goto","page":"claude"}
{"t":"state","vol":62,"time":"23:58","date":"Wednesday 30 September","title":"","artist":"","playing":false}
wait 31000
snap $O/$NAME-idle-claude.ppm
knob 1
wait 1500
{"t":"goto","page":"bt"}
wait 31000
snap $O/$NAME-idle-bt.ppm
SCRIPT
"$D/run.sh" "$S"
