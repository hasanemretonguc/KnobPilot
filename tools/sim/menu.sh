#!/bin/sh
# tools/sim/menu.sh <style id> <name> [worst] : renders the main menu (#15) into tools/sim/out/<name>-*.png:
# the menu button on Home (with waiting-dots), the honeycomb opened on Home, focus moved to Battery,
# to Style (far corner), and the Battery page opened from the menu. worst: longest live lines and badges.
set -e
D=$(cd "$(dirname "$0")" && pwd)
N=$1; NAME=$2; MODE=${3:-}; O="$D/out"
TITLE="Midnight City (Live at the Greek Theatre)"; MSGS=2
SESS='[{"id":"s:1","name":"knobpilot","app":"Claude Code","state":"working","age":"2m"},{"id":"s:2","name":"hangar","app":"Claude Code","state":"waiting","age":"14m"}]'
BT='[{"n":"MX Master 3S","s":"MX","p":72,"k":"mouse"},{"n":"Keychron K2","s":"K2","p":24,"chg":true,"k":"keyboard"},{"n":"AirPods Pro","s":"AirPods","p":9,"k":"headset"}]'
AUD='[{"id":"63","n":"Speakers","k":"USB","on":1}]'
if [ "$MODE" = worst ]; then
  TITLE="ŞĞİ Çok Uzun Şarkı Adı Burada Bitiyor WWWW 12345"; MSGS=120
  SESS='[{"id":"s:2","name":"WWWWWWWWWWWWWWWWWWWWWWW","app":"Claude Code","state":"waiting","age":"14m"}]'
  BT='[{"n":"WWWWWWWWWWWWWWWWWWWWWWWWWWWWWW","s":"WWWWWWWWWWW","p":0,"k":"headset"}]'
  AUD='[{"id":"63","n":"WWWWWWWWWWWWWWWWWWWWWWWWWWWW","k":"USB","on":1}]'
fi
mkdir -p "$O"
S="$D/build/menu-$NAME.txt"
cat > "$S" <<SCRIPT
style $N
{"t":"state","vol":62,"time":"21:47","title":"$TITLE","artist":"M83","playing":true}
{"t":"stats","gauges":[{"l":"CPU","v":34},{"l":"RAM","v":58},{"l":"DISK","v":71}],"net":" 1 MB/s"}
{"t":"sessions","items":$SESS}
{"t":"bt","items":$BT}
{"t":"queue","items":[{"u":"1","t":"Midnight City","a":"M83","c":1},{"u":"2","t":"Wait","a":"M83"},{"u":"3","t":"Outro","a":"M83"},{"u":"4","t":"Reunion","a":"M83"}]}
{"t":"audio","items":$AUD}
$(i=1; while [ $i -le $MSGS ]; do echo '{"t":"msg","id":'$i',"app":"Discord","title":"#raid","body":"Deniz: 5 dk sonra","silent":1}'; i=$((i+1)); done)
wait 9000
snap $O/$NAME-mbtn.ppm
tap 180 340
wait 400
snap $O/$NAME-menu.ppm
knob 3
wait 400
snap $O/$NAME-menu-bt.ppm
knob 5
wait 400
snap $O/$NAME-menu-style.ppm
knob -5
wait 300
knob 1
wait 400
snap $O/$NAME-menu-w1.ppm
knob 3
wait 400
snap $O/$NAME-menu-w2.ppm
knob 3
wait 400
snap $O/$NAME-menu-w3.ppm
knob 1
wait 400
snap $O/$NAME-menu-w4.ppm
knob 20
wait 400
snap $O/$NAME-menu-wrap.ppm
drag 180 250 180 130
wait 400
snap $O/$NAME-menu-drag.ppm
knob -30
wait 400
tap 180 150
wait 600
snap $O/$NAME-bt-page.ppm
SCRIPT
"$D/run.sh" "$S"
