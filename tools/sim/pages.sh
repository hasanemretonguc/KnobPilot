#!/bin/sh
# tools/sim/pages.sh <style id> <name> [worst|light] : renders one style's pages into
# tools/sim/out/<name>-*.png (Home, volume being turned, System, Inbox, approval, game, sleep face).
# worst: longest texts and largest numbers (fit review); light: Catppuccin Latte palette.
set -e
D=$(cd "$(dirname "$0")" && pwd)
N=$1; NAME=$2; MODE=${3:-}; O="$D/out"
TITLE="Midnight City (Live at the Greek Theatre)"; ARTIST="M83 · Live at the Greek"; VOL=62
GAUGES='[{"l":"CPU","v":34},{"l":"RAM","v":58},{"l":"DISK","v":71}]'; NET=" 12.4 MB/s    0.8 MB/s"
GNAME=bg3_dx11; FPS=75; MS="13.3 ms"; LOAD='"cpu":34,"gpu":69,"ram":58,"temp":71'
PROJ=knobpilot; FOCUS=0; MSGS=2; PRE=""
if [ "$MODE" = worst ]; then
  TITLE="ŞĞİ Çok Uzun Şarkı Adı Burada Bitiyor WWWW 12345"; ARTIST="MMMMMMMMMMMMMMMMMMMMMMMMMMMMMM · Live"; VOL=100
  GAUGES='[{"l":"CPU","v":100},{"l":"RAM","v":100},{"l":"DISK","v":100}]'; NET=" 999.9 MB/s    999.9 MB/s"
  GNAME="WWWWWWWWWWWWWWWWW…"; FPS=999; MS="999.9 ms"; LOAD='"cpu":100,"gpu":100,"ram":100,"temp":105'
  PROJ="my-extremely-long-project-name-for-monorepo-frontend"; MSGS=120
fi
if [ "$MODE" = light ]; then
  PRE='{"t":"theme","name":"catppuccin-latte","c":{"bg":"#eff1f5","surf":"#e6e9ef","surf2":"#ccd0da","track":"#bcc0cc","text":"#4c4f69","dim":"#6c6f85","accent":"#1e66f5","claude":"#fe640b","amber":"#df8e1d","blue":"#1e66f5","teal":"#179299","green":"#40a02b","red":"#d20f39","mail":"#1e66f5","game":"#8839ef","bar":"#1e66f5"}}'
fi
mkdir -p "$O"
S="$D/build/pages-$NAME.txt"
ART="$D/build/art.txt"
[ -f "$ART" ] || "$D/../../host/.venv/bin/python" "$D/art.py" > "$ART"
cat > "$S" <<SCRIPT
style $N
$PRE
{"t":"state","vol":$VOL,"time":"23:58","date":"Wednesday 30 September","title":"$TITLE","artist":"$ARTIST","playing":true}
{"t":"stats","gauges":$GAUGES,"net":"$NET"}
$(cat "$ART")
{"t":"msg","id":1,"app":"Messages","title":"Annem","body":"Akşam yemeğe geliyor musun?"}
{"t":"msg","id":2,"app":"Discord","title":"#raid","body":"Deniz: 5 dk sonra başlıyoruz, Act 3 boss, herkes hazır mı?"}
$(i=3; while [ $i -le $MSGS ]; do echo '{"t":"msg","id":'$i',"app":"Slack","title":"#general","body":"WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW","silent":1}'; i=$((i+1)); done)
wait 9000
snap $O/$NAME-home.ppm
knob -6
snapnow $O/$NAME-turn.ppm
wait 1000
{"t":"goto","page":"system"}
snap $O/$NAME-system.ppm
{"t":"goto","page":"inbox"}
snap $O/$NAME-inbox.ppm
{"t":"goto","page":"home"}
{"t":"ask","id":"a0","tool":"Question","project":"$PROJ","focus":1,"timeout":60,"detail":"Pick one?"}
{"t":"ask","id":"a1","tool":"mcp__very_long_tool_name_here","project":"$PROJ","timeout":60,"detail":"Which of the three database migration strategies would you like me to use for the production customer table, given the downtime constraints and rollback requirements we discussed earlier today?"}
snap $O/$NAME-askfocus.ppm
{"t":"dismiss","id":"a0"}
snap $O/$NAME-ask.ppm
wait 400
knob -1
snap $O/$NAME-ask-allow.ppm
{"t":"dismiss","id":"a1"}
{"t":"game","on":1,"name":"$GNAME","fps":$FPS,"ms":"$MS",$LOAD}
snap $O/$NAME-game.ppm
{"t":"game","on":1,"name":"bg3_dx11","fps":24,"ms":"41.7 ms","cpu":94,"gpu":99,"ram":88,"temp":83}
knob -2
snapnow $O/$NAME-game-low.ppm
{"t":"game","on":0}
wait 4000
{"t":"goto","page":"home"}
wait 31000
snap $O/$NAME-idle.ppm
SCRIPT
"$D/run.sh" "$S"
