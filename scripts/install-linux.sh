#!/usr/bin/env bash
# One-shot KnobPilot setup for Omarchy (Arch + Hyprland). Safe to run again.
#   1. packages: playerctl (MPRIS), wtype (key combos); wpctl/hyprctl ship with Omarchy
#   2. udev rule: the knob's serial port is usable by the logged-in user, ModemManager keeps off it
#   3. Python venv + daemon, systemd user service bound to the Hyprland session
set -euo pipefail
cd "$(dirname "$0")/.."
root=$PWD

echo "==> packages"
need=()
for p in python playerctl wtype; do pacman -Qq "$p" >/dev/null 2>&1 || need+=("$p"); done
if ((${#need[@]})); then sudo pacman -S --needed --noconfirm "${need[@]}"; fi

echo "==> udev rule for the knob (303a:1001)"
rule='SUBSYSTEM=="tty", ATTRS{idVendor}=="303a", ATTRS{idProduct}=="1001", TAG+="uaccess", ENV{ID_MM_DEVICE_IGNORE}="1", SYMLINK+="knobpilot"'
dst=/etc/udev/rules.d/70-knobpilot.rules
if [[ "$(cat "$dst" 2>/dev/null)" != "$rule" ]]; then
  echo "$rule" | sudo tee "$dst" >/dev/null
  sudo udevadm control --reload-rules
  sudo udevadm trigger --subsystem-match=tty --action=change
fi

echo "==> python venv"
[[ -x host/.venv/bin/python ]] || python -m venv host/.venv
host/.venv/bin/pip install -q --upgrade pip
host/.venv/bin/pip install -q -e host

echo "==> systemd user service"
host/.venv/bin/knobpilot install-service

echo
echo "Done. Plug the knob in (if the screen stays dark, flip the USB-C plug)."
echo "Logs:   journalctl --user -u knobpilot -f"
echo "Status: $root/host/.venv/bin/knobpilot status"
