# KnobPilot

Desk control knob for the Mac on a **Waveshare ESP32-S3-Knob-Touch-LCD-1.8** (round 360×360 touch LCD, knob, haptics).

- **Home**: knob = system volume, tap = mute, now playing (Spotify / Music), media buttons
- **System**: CPU / RAM / disk rings, network rate; knob = backlight
- **Inbox**: Discord / WhatsApp / Slack… notifications with message text, mirrored from macOS Notification Center
- **Claude**: Claude Code session status and notifications; **approve / deny tool permission prompts on the knob**

```
firmware/   ESP-IDF 5.5 + LVGL 9 firmware
host/       Python daemon for macOS (serial link, actions, stats, Claude Code hooks)
docs/       PROTOCOL.md, OMARCHY-TEST.md, LEGACYMULTIMEDIA-ENTEGRASYON.md
```

## Hardware notes

- Pins: `firmware/main/board.h`. Display ST77916 (QSPI), touch CST816 (I2C 0x15), haptics DRV2605 + LRA (0x5A).
- The knob is a **bidirectional switch**, not a quadrature encoder: a pulse on GPIO8 = clockwise, on GPIO7 = counter-clockwise.
- USB-C has an analog switch: one plug orientation reaches the ESP32-S3 (`303A:1001`, `/dev/cu.usbmodem*`), the other the companion ESP32 (`1A86:7523`). If only `usbserial` shows up, **flip the plug**.
- There is no BOOT button on the S3 side, so the firmware keeps native USB as USB-Serial-JTAG (flashing + data). Do not switch it to TinyUSB.

## Firmware

```bash
# one-time: ESP-IDF v5.5.6 in ~/esp/esp-idf (Homebrew python3.12; ~/esp/idfenv.sh wraps export.sh)
cd firmware
~/esp/idfenv.sh idf.py build
~/esp/idfenv.sh idf.py -p /dev/cu.usbmodem* flash
```

Fonts in `firmware/main/fonts/` are Montserrat + LVGL symbols regenerated with Latin Extended-A (Turkish characters).
Factory firmware backup: `backup/factory_16MB.bin` (git-ignored). Restore: `esptool.py write_flash 0 backup/factory_16MB.bin`.

## Host daemon (macOS)

```bash
cd host
/opt/homebrew/bin/python3.12 -m venv .venv && .venv/bin/pip install -e .
.venv/bin/knobpilot run          # leave running
.venv/bin/knobpilot status
.venv/bin/knobpilot test ask     # fake approval on the knob
```

Config: `~/.knobpilot/config.json` (notification apps, timeouts).

Permissions the daemon needs (granted to the terminal app that runs it):
- **Accessibility**: media keys.
- **Full Disk Access**: Inbox (reads the Notification Center database). Discord: turn on User Settings → Notifications → show message content.

## Host daemon (Linux / Omarchy)

Not yet verified on hardware: follow [docs/OMARCHY-TEST.md](docs/OMARCHY-TEST.md).

```bash
scripts/install-linux.sh     # packages, udev rule, venv, systemd --user service (re-runnable)
journalctl --user -u knobpilot -f
```

Backends: `wpctl` volume/mic, `playerctl` now playing + cover (`mpris:artUrl`) + media keys,
D-Bus `Notify` monitor for the Inbox (`jeepney`; apps matched by name: discord, vesktop, slack,
telegram, whatsapp, signal), `hyprctl` to focus the terminal of a Claude session.

**Theme:** swipe right from Home for the Theme page. **Auto** takes the active Omarchy theme's colours
(`~/.local/state/omarchy/current/theme/colors.toml`, older `~/.config/omarchy/current/theme`) and follows
`omarchy-theme-set` within a few seconds; on macOS it follows the system appearance (Dark: KnobPilot,
Light: Catppuccin Latte). Or pin one of 12 stock Omarchy themes on the knob (**Manual**; works without the
host). Turn to browse (the page recolours live), tap the small preview for a full-size Home / Game preview,
Apply or Cancel. Colours change in place, no restart. `config.json` `"theme"` (what Auto follows): `auto` |
`default` | a stock theme id (`gruvbox`) | path to a theme dir/colors.toml.

**Styles:** the Theme page's **Style** tab switches the whole drawing language, not just colours: Halo
(rings), Headline (huge condensed numbers and rules), Bento (colour tiles), Dot Matrix (dots and a halftone
cover), Hi-Fi (seven-segment digits and push keys), Tuner (a scale turning under a fixed pointer) and Orbit
(values as planets). Turn to browse, Apply; the knob restarts into the new style in about two seconds.
Every page follows the style, Claude, Battery, Queue and the Theme page included. Screens of every
style: `tools/sim/pages.sh <id> <name>` and `pages2.sh <id> <name>` render them on the desktop (see `tools/sim`).

**Game screen:** while MangoHud reports a game, a curtain covers the pages: FPS, CPU/GPU/RAM load, music
and volume (knob). Swipe down for the pages; pull up the purple strip at the bottom to bring it back.

**Audio output:** swipe down on Home (or pull from the top or bottom edge on any page) for the **Output** sheet: the computer's
outputs (speakers, headset, monitor, Bluetooth). Tap one to make it the default; swipe up or down to close.
Linux: `pactl` (PipeWire). macOS: needs `brew install switchaudio-osx`.

### Claude usage on the knob

`knobpilot install-statusline` routes Claude Code's `statusLine` through `scripts/statusline-tee.sh`
(your current status line keeps running, output unchanged; settings.json is backed up). The JSON it
sees carries the plan limits (`rate_limits`) and exact context use; without it the knob still shows
context, estimated from the session transcript. Undo: `knobpilot uninstall-statusline`.

### Claude Code hooks

```bash
.venv/bin/knobpilot install-hooks          # prints the hooks block
.venv/bin/knobpilot install-hooks --apply  # merges into ~/.claude/settings.json (backup made)
.venv/bin/knobpilot uninstall-hooks
```

Approvals fail open: if the daemon/knob is unavailable, times out, or you pick **Terminal**, Claude Code shows its normal prompt.
