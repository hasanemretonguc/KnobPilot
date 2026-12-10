# KnobPilot

Desk knob for the Mac/Linux desktop on a Waveshare ESP32-S3-Knob-Touch-LCD-1.8. See README.md.

- Firmware: `firmware/` (ESP-IDF v5.5.6 + LVGL 9). Build/flash: `~/esp/idfenv.sh idf.py -p <port> build flash`. The daemon holds the serial port: stop it first (`launchctl bootout gui/$(id -u)/com.knobpilot.daemon`), bootstrap it again after flashing.
- Host daemon: `host/` (Python). `host/.venv/bin/knobpilot snap out.png` screenshots the knob display; `knobpilot send '{"t":"goto","page":"claude"}'` / `'{"t":"knob","d":1}'` drive it for visual checks.
- Never enable TinyUSB on the S3: the board has no BOOT button, native USB-Serial-JTAG is the only way back into the bootloader.
- Wire protocol: docs/PROTOCOL.md. Pin map: firmware/main/board.h.

## graphify

This project has a knowledge graph at graphify-out/ with god nodes, community structure, and cross-file relationships.

Rules:
- For codebase questions, first run `graphify query "<question>"` when graphify-out/graph.json exists. Use `graphify path "<A>" "<B>"` for relationships and `graphify explain "<concept>"` for focused concepts. These return a scoped subgraph, usually much smaller than GRAPH_REPORT.md or raw grep output.
- If graphify-out/wiki/index.md exists, use it for broad navigation instead of raw source browsing.
- Read graphify-out/GRAPH_REPORT.md only for broad architecture review or when query/path/explain do not surface enough context.
- After modifying code, run `graphify update .` to keep the graph current (AST-only, no API cost).

## Adding a screen (page framework, #13)

New pages go through the page table, never per-style code: an id in the page enum (`firmware/main/ui.c`) + an entry and its functions in `firmware/main/pages.inc`, built from the `kp_*` blocks (style header, rows, bars, focus). That alone gives it all 7 styles, every theme, swipe/goto/knob, a menu bubble, sleep face line and its host message. Walkthrough: docs/ADDING-A-PAGE.md. Check it in every style with `tools/sim/newpage.sh <page> <data.jsonl> <worst.jsonl>` before the ui-fit review.

## UI fit review (mandatory, all agents)

The display is a 360x360 round panel: text easily overflows or hits the bezel. Whenever you add or change ANY on-screen content (label, number, string sent by the host, page, widget, font) you MUST, before finishing:
1. Run the `ui-fit-reviewer` agent (`.claude/agents/ui-fit-reviewer.md`); it renders worst-case values (`scripts/ui-fit-snap.sh`, fixtures in `tools/ui-fit/`) and reports overflow/clipping/overlap.
2. Fix every reported issue and re-run until clean (labels get fixed width + `LV_LABEL_LONG_DOT`/scroll; host strings stay short).
3. Record it with `scripts/ui-fit-gate.sh mark`. A Stop/SubagentStop hook blocks finishing while UI code changed without a recorded review.
Subagents must follow this too: include this rule when delegating UI work.
