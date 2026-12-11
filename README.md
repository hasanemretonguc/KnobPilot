# KnobPilot

A desk knob for your computer, built on the Waveshare ESP32-S3-Knob-Touch-LCD-1.8 (round 360×360 touch screen + rotary knob). Volume and music, system load, notifications, wireless battery levels, and Claude Code approvals by turning the knob.

<p align="center">
  <img src="docs/img/home.png" width="200" alt="Home">
  <img src="docs/img/claude.png" width="200" alt="Claude sessions">
  <img src="docs/img/ask.png" width="200" alt="Approval prompt">
  <img src="docs/img/system.png" width="200" alt="System">
</p>

- **Home**: knob is volume, tap mutes, current song with cover and controls.
- **System**: CPU, RAM, disk, network; knob sets brightness.
- **Inbox**: chat notifications (Discord, WhatsApp, Slack, ...).
- **Claude**: running Claude Code sessions, plan limits, context usage.
- **Approvals**: a Claude Code permission request pops up; turn to Allow / Terminal / Deny. It opens on Terminal and never approves anything by itself.
- **Jog**: the knob as a scroll / zoom / frame-step / volume wheel for the Mac (tap = next mode, hold = list). Needs Accessibility for `/Applications/KnobPilot.app`; works only while the daemon runs.
- **Smart home** and **Printer** (Home Assistant): toggle lights/switches, set a climate target (long press a climate row, then turn), print progress and pause / resume / stop (two taps). Set `ha` in `~/.knobpilot/config.json` and run `knobpilot ha set-token`; the daemon polls only while the page is open.
- **Battery**, **game mode**, **audio output switcher**, sleep clock, 12 themes and 7 drawing styles.

Firmware in `firmware/` (ESP-IDF 5.5, LVGL 9), a Python daemon on the computer in `host/`, JSON lines over USB or Wi-Fi ([docs/PROTOCOL.md](docs/PROTOCOL.md)). macOS and Linux.

## Wireless

With a battery fitted the knob works without the cable. Once, with the cable plugged in: `knobpilot wifi set` (asks for the network and password). From then on, unplug it and the daemon finds it over Wi-Fi; plug it back in and it switches to the cable by itself. The knob shows its own battery on the Battery page, warns at 20 % and 10 %, turns the screen off sooner on battery and sleeps when empty (turn the knob to wake). `knobpilot wifi` shows the state, `knobpilot wifi off` forgets the network.

## macOS menu bar app (SwiftUI)

`macos/KnobPilotMenu/` is a native menu bar + Settings app (General, Wi-Fi, Home Assistant, AI limits). The daemon stays headless and the app talks to it over `~/.knobpilot/knobpilot.sock`.

```
cd macos/KnobPilotMenu && ./build.sh install     # builds, copies to ~/Applications/KnobPilot Menu.app, launches it
launchctl kickstart -k gui/$(id -u)/com.knobpilot.daemon   # restart the daemon once so only one menu bar icon exists
```

`install` sets `"menubar": false` in `~/.knobpilot/config.json`, so the daemon's built-in PyObjC menu bar does not start. Without the Swift app, `"menubar": true` (default) keeps the PyObjC menu bar; Linux is unaffected. Accessibility and Full Disk Access belong to `/Applications/KnobPilot.app` (the daemon launcher), not to the menu app. Tokens are stored by the daemon in the login Keychain (service `knobpilot`).

## Styles

Seven drawing styles, every page follows the one you pick (Theme page). Each row: Home, System, Inbox, Claude, Battery, Audio output, Approval, Game, Sleep.

**Halo** · rings around the edge

<img src="docs/img/style-halo.png" width="100%" alt="Halo style">

**Headline** · big condensed numbers

<img src="docs/img/style-headline.png" width="100%" alt="Headline style">

**Bento** · colour tiles

<img src="docs/img/style-bento.png" width="100%" alt="Bento style">

**Dot Matrix** · LED dot display

<img src="docs/img/style-dotmatrix.png" width="100%" alt="Dot Matrix style">

**Hi-Fi** · seven-segment digits

<img src="docs/img/style-hifi.png" width="100%" alt="Hi-Fi style">

**Tuner** · radio dial scale

<img src="docs/img/style-tuner.png" width="100%" alt="Tuner style">

**Orbit** · values as planets

<img src="docs/img/style-orbit.png" width="100%" alt="Orbit style">

## Setup: let your AI do it

The setup here is tuned to my machines (Omarchy/Hyprland, my audio and notification tools). Yours will differ, so don't follow it by hand: open this repo in Claude Code (or any coding agent) and paste:

```text
Set up KnobPilot on this computer. Read README.md, CLAUDE.md, host/ and scripts/install-linux.sh first.
1. Check my OS, which ESP-IDF I have (need v5.5) and which serial port the knob shows up on.
   If only a "usbserial" device appears, tell me to flip the USB-C plug.
2. Build and flash firmware/. Never enable TinyUSB (the board has no BOOT button).
3. Create the host venv, install the daemon, run it and confirm `knobpilot status` is connected.
4. Install it as a login service and add the Claude Code hooks (install-hooks --apply).
5. Replace the parts tied to the author's setup with what I actually use: media player,
   audio output switching, notification source, theme source, battery reporting, permissions
   (macOS: Accessibility + Full Disk Access). Ask me before installing packages.
6. Verify with `knobpilot test ask` and `knobpilot snap out.png`, then show me the screenshot.
```

## Development

`tools/sim` renders the real UI as PNG without flashing (all images here come from it). New pages: [docs/ADDING-A-PAGE.md](docs/ADDING-A-PAGE.md). Pins: `firmware/main/board.h`.
