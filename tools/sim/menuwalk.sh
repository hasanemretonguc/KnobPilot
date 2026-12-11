#!/bin/sh
# tools/sim/menuwalk.sh <style id> <name> [light] : opens the main menu and steps the knob through the whole
# spiral (every item focused once, 17 notches incl. the wrap) -> out/<name>-walk-NN.png. Check: focus centred,
# nothing clipped by the bezel or the name tag.
set -e
D=$(cd "$(dirname "$0")" && pwd)
N=$1; NAME=$2; MODE=${3:-}; O="$D/out"; mkdir -p "$O" "$D/build"
LATTE='{"t":"theme","name":"catppuccin-latte","c":{"bg":"#eff1f5","surf":"#e6e9ef","surf2":"#ccd0da","track":"#bcc0cc","text":"#4c4f69","dim":"#6c6f85","accent":"#1e66f5","claude":"#fe640b","amber":"#df8e1d","blue":"#1e66f5","teal":"#179299","green":"#40a02b","red":"#d20f39","mail":"#1e66f5","game":"#8839ef","bar":"#1e66f5"}}'
S="$D/build/menuwalk-$NAME.txt"
{
  echo "style $N"
  echo '{"t":"state","vol":62,"time":"21:47","title":"Midnight City","artist":"M83","playing":true}'
  echo '{"t":"stats","gauges":[{"l":"CPU","v":34},{"l":"RAM","v":58},{"l":"DISK","v":71}],"net":" 1 MB/s"}'
  echo '{"t":"sessions","items":[{"id":"s:2","name":"hangar","app":"Claude Code","state":"waiting","age":"14m"}]}'
  echo '{"t":"bt","items":[{"n":"AirPods Pro","s":"AirPods","p":9,"k":"headset"}]}'
  i=1; while [ $i -le 3 ]; do echo '{"t":"msg","id":'$i',"app":"Discord","title":"#raid","body":"x","silent":1}'; i=$((i+1)); done
  [ "$MODE" = light ] && echo "$LATTE"
  echo 'wait 9000'
  echo 'tap 180 340'
  echo 'wait 400'
  k=0; while [ $k -le 16 ]; do
    echo "snap $O/$NAME-walk-$(printf %02d $k).ppm"
    echo 'knob 1'
    echo 'wait 300'
    k=$((k+1))
  done
} > "$S"
"$D/run.sh" "$S"
