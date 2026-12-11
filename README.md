# KnobPilot

KnobPilot turns the Waveshare ESP32-S3-Knob-Touch-LCD-1.8 (a round 360×360 touch screen with a rotary knob and a small vibration motor) into a desk companion for your computer. It controls volume and music, shows system load and notifications, and lets you approve or deny Claude Code tool requests by turning the knob instead of switching to the terminal.

<p align="center">
  <img src="docs/img/home.png" width="240" alt="Home">
  <img src="docs/img/claude.png" width="240" alt="Claude sessions">
  <img src="docs/img/ask.png" width="240" alt="Approval prompt">
</p>

It has two halves. The firmware (`firmware/`, ESP-IDF 5.5 and LVGL 9) draws the screens and reads the knob and touch. A small Python daemon (`host/`) runs on the computer, talks to the knob over USB, gathers the data and carries out what you do on the knob. They speak one JSON object per line, described in [docs/PROTOCOL.md](docs/PROTOCOL.md). The split keeps the device dumb and the logic on the computer, where it is easy to change without reflashing. It works on macOS and on Linux (built for Omarchy / Hyprland).

## The screens

You swipe left and right between pages, and the knob always does the most useful thing for the page you are on. Tapping the small pill at the bottom (or a long press on an empty spot) opens a honeycomb menu that jumps straight to any page and shows small badges, like the unread count or a low battery.

<p align="center">
  <img src="docs/img/menu.png" width="200" alt="Menu">
  <img src="docs/img/system.png" width="200" alt="System">
  <img src="docs/img/inbox.png" width="200" alt="Inbox">
  <img src="docs/img/battery.png" width="200" alt="Battery">
</p>

**Home** is the page you look at most. The knob is the system volume, a tap mutes, and it shows the current song with its album cover and play, pause and skip buttons. Volume is on the knob because that is what a physical knob is best at. Swipe up for the play queue and tap any song to play it.

**System** shows CPU, RAM and disk as rings and the network speed underneath. Here the knob changes the screen brightness. The little running cat speeds up with CPU load, mostly because it is fun.

**Inbox** mirrors chat notifications (Discord, WhatsApp, Slack, Telegram, Signal and others) with the message text, so you can glance at the knob instead of breaking focus. On macOS it reads the Notification Center database; on Linux it listens to desktop notifications on D-Bus. When you clear a notification on the computer it also disappears from the knob.

**Claude** lists every running Claude Code session with its state (working, waiting, idle), and the rings show how much of your 5-hour and 7-day plan limits and of the context window are used. Tapping a session brings its terminal window to the front.

**Battery** shows the charge of your wireless devices (mouse, keyboard, headphones) with a bolt when one is charging, so a dying mouse never surprises you.

**Theme** is where you pick colours and the drawing style, covered below.

## Approving Claude Code from the knob

When Claude Code wants to run a tool that needs permission, the request pops up on the knob. Turn to choose Allow, Terminal or Deny and tap to answer. The point is that you can keep reading or thinking while an agent works and answer with one hand without hunting for the right terminal tab.

It is deliberately safe. The prompt always opens on Terminal, Allow and Deny are each one click away, and turns in the first moment are ignored, so a bump or an accidental tap decides nothing. The knob never approves anything by itself. If the daemon is not running, the knob is unplugged, the request times out or you pick Terminal, Claude Code simply shows its normal prompt in the terminal as if KnobPilot was not there.

## Game mode, audio output and sleep

<p align="center">
  <img src="docs/img/game.png" width="200" alt="Game mode">
  <img src="docs/img/audio.png" width="200" alt="Audio output">
  <img src="docs/img/queue.png" width="200" alt="Queue">
  <img src="docs/img/idle.png" width="200" alt="Idle face">
</p>

While a game runs (detected through MangoHud on Linux) a game screen covers the pages with FPS, CPU, GPU and RAM load, the song and volume on the knob, because that is all you want to see mid-game. Swipe down to reach the normal pages and pull the purple strip back up to return.

Swiping down on Home, or pulling from the top or bottom edge of any page, opens the audio output sheet. Tap your speakers, headset, monitor or Bluetooth device to make it the default output, which saves a trip through system settings.

After a while without touch the knob shows a calm clock face with the song, and later turns its backlight off. The face drifts slightly every minute so the screen does not burn in.

## Styles and themes

<p align="center"><img src="docs/img/styles.png" width="100%" alt="The seven styles"></p>

The Theme page has two tabs. Colours either follow your computer automatically (the active Omarchy theme on Linux, light or dark appearance on macOS) or you pin one of twelve built-in themes on the knob itself. Style changes the whole drawing language rather than just colours: Halo (rings), Headline (big condensed numbers), Bento (colour tiles), Dot Matrix, Hi-Fi (seven-segment digits), Tuner (a radio scale) and Orbit (values as planets). Every page follows the chosen style. They exist because a desk object should match your desk, and because it was a good test that the page code is not tied to one look.

<p align="center"><img src="docs/img/theme.png" width="240" alt="Theme page"></p>

## Getting started

You need the board, a USB-C cable and ESP-IDF v5.5 to build the firmware.

```bash
cd firmware
idf.py build
idf.py -p /dev/cu.usbmodem* flash     # Linux: /dev/ttyACM0
```

The USB-C port has a switch inside: one plug orientation reaches the ESP32-S3 and the other reaches a second chip on the board. If your computer only shows a `usbserial` device, flip the plug. The S3 has no BOOT button, so the firmware keeps the native USB as USB-Serial-JTAG; never switch it to TinyUSB or you lose the easy way back into the bootloader.

Then install and start the daemon on the computer.

```bash
cd host
python3 -m venv .venv && .venv/bin/pip install -e .
.venv/bin/knobpilot run                 # or install-service to start it at login
.venv/bin/knobpilot install-hooks --apply
```

On Linux `scripts/install-linux.sh` does all of this at once (packages, udev rule, venv and a systemd user service). On macOS the terminal that runs the daemon needs Accessibility permission for the media keys and Full Disk Access for the Inbox; switching audio outputs needs `brew install switchaudio-osx`.

## The daemon commands

`knobpilot run` starts the daemon and `knobpilot status` tells you whether it is connected. `install-service` makes it start at login (launchd on macOS, systemd on Linux). `install-hooks --apply` adds the Claude Code hooks to `~/.claude/settings.json` so approvals and session states reach the knob, after making a backup. `install-statusline` passes Claude Code's status line data through so the knob can show exact plan usage, and keeps your own status line unchanged. Each of these has an `uninstall-` twin.

For testing, `knobpilot test ask` sends a fake approval, `knobpilot send '{"t":"goto","page":"claude"}'` sends any raw message and `knobpilot snap out.png` saves a screenshot of the knob display. Settings such as which apps reach the Inbox and the timeouts live in `~/.knobpilot/config.json`.

## For developers

`tools/sim` compiles the real firmware UI on the desktop, so you can render every page in every style as PNG without flashing; all images on this page come from it. Adding a new page is one table entry in `firmware/main/pages.inc` built from shared blocks, and it automatically gets all seven styles, every theme, a menu bubble and a sleep face line; [docs/ADDING-A-PAGE.md](docs/ADDING-A-PAGE.md) walks through it. The round 360-pixel screen clips text easily, so `tools/ui-fit` renders the longest possible values to catch overflow before it reaches the device. Pins are in `firmware/main/board.h`; note the knob is a two-direction switch (one pin per direction), not a quadrature encoder.
