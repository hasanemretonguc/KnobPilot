# Omarchy test checklist

The Linux backend was written and unit-tested on the Mac but has never run on a real Omarchy
machine. Work through this list on the home PC; paste failing output into a Claude session.

## 1. Install

```bash
git clone git@github.com:hasanemretonguc/KnobPilot.git && cd KnobPilot
scripts/install-linux.sh          # pacman deps, udev rule, venv, systemd --user service
journalctl --user -u knobpilot -f # keep open while testing
```

- [ ] Script finishes without errors (asks for sudo once: pacman + udev rule).
- [ ] Knob plugged in (screen dark? flip the USB-C plug): log shows `connected on /dev/ttyACM*`
      and `knob fw 0.1.0`. `ls -l /dev/knobpilot` exists.
- [ ] No `permission denied` on the port (udev `uaccess` rule). If there is: log out/in once.
- [ ] `systemctl --user status knobpilot` is active; it survives a reboot / re-login.

## 2. Theme

- [ ] Log shows `theme: <name>` and the knob restarts once into the Omarchy colours.
- [ ] `omarchy-theme-set <other theme>` (or the theme menu): knob follows within ~5 s.
- [ ] A light theme (catppuccin-latte, flexoki-light, white) is readable; album-art text stays light.

## 3. Home page (playerctl / wpctl)

- [ ] Knob turn changes system volume; tap on the number mutes (check the Waybar volume).
- [ ] Spotify (or any MPRIS player) shows title/artist and the album cover.
- [ ] Firefox/Chromium video does not override a playing music app.
- [ ] Prev / play-pause / next buttons control the shown player.

## 4. System page

- [ ] CPU / RAM / DISK (`/`) and network rates look right; cat speeds up under load.

## 5. Keys page (Omarchy commands)

- [ ] Screenshot (`omarchy-capture-screenshot`), Lock (`omarchy-system-lock`), Omarchy menu,
      Terminal, Silence notifications, Mic mute all work.
- [ ] If a key fails, check `journalctl` for `not installed` / command errors; adjust
      `~/.knobpilot/config.json` → `keys`.

## 6. Inbox (D-Bus notifications)

- [ ] Log shows `watching desktop notifications on D-Bus`.
- [ ] `notify-send -a discord "alice" "hi from discord"` appears on the knob (Inbox row + toast).
- [ ] Real Discord / Vesktop / Slack / Telegram message shows sender + text.
- [ ] Other apps (not in `notifications.apps`) are ignored.
- [ ] Dismissing the notification (mako: click it / `makoctl dismiss`) removes the row from the knob
      (`NotificationClosed`; log: `notifications cleared on the computer`).

## 7. Claude page

- [ ] Open Claude Code sessions are listed with their titles; tapping one focuses its
      terminal window (`hyprctl dispatch focuswindow pid:…`).
- [ ] Inner ring = context of the selected session; outer ring = 5h usage after
      `host/.venv/bin/knobpilot install-statusline`.
- [ ] `host/.venv/bin/knobpilot install-hooks --apply`, then a permission prompt in Claude Code
      shows on the knob; Allow / Deny / Terminal work; no answer falls back to the terminal.

## 8. Recovery

- [ ] Unplug / replug: daemon reconnects by itself.
- [ ] If the knob ever boots into download mode (dark screen, log `knob is in download mode`),
      the daemon resets it automatically.

## Mac setup state (for reference, 2026-12-04)

Done on the work Mac: launchd service via `/Applications/KnobPilot.app` (Full Disk Access granted
for the Inbox), `install-statusline` (usage ring), `install-hooks --apply` (knob approvals),
Firefox `media.hardwaremediakeys.enabled=false` in the default-release profile `user.js` so media
keys reach the music app.
