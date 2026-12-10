# Desktop renderer

Compiles the real `firmware/main/ui.c` (and every style in `firmware/main/styles/`) with LVGL on the
desktop. ESP-IDF calls are stubbed (`sim_main.c`, `stubs/`), so screenshots match the device pixel for pixel
without flashing.

Needs: a C compiler, ESP-IDF's LVGL in `firmware/managed_components` (one firmware build fetches it),
`firmware/build/config/sdkconfig.h` (same), and `host/.venv` (Pillow) for the PNG step.

- `./run.sh script.txt`: runs a script (lines: host JSON message, `knob <d>`, `wait <ms>`, `snap <f>.ppm`,
  `snapnow <f>.ppm`, `tap x y`, `drag x1 y1 x2 y2`, `hold x y ms`, and a first-line `style <id>`), every snap becomes a round-masked PNG.
- `./pages.sh <style id> <name> [worst|light]`: one style's Home, volume turning, System, Inbox, approval
  screens, game face and sleep face into `out/<name>-*.png`. `worst` = longest texts and largest numbers,
  `light` = Catppuccin Latte. `montage.py <name> <out.png>` puts them on one sheet.
- `./pages2.sh <style id> <name> [worst]`: the other screens (Claude, Battery, Queue, Output sheet, toast, Style tab,
  Claude and Battery sleep faces) into `out/<name>-*.png`; `worst` uses the `tools/ui-fit/` fixtures.
- `./newpage.sh <page> <data.jsonl> [worst.jsonl] [sheet.png]`: one page in all 7 styles (page, light theme,
  worst case, knob highlight, main menu, sleep face) on one sheet, `out/newpage-<page>.png`; the check for a
  new page (docs/ADDING-A-PAGE.md). `newpage.sh demo fixtures/demo.jsonl fixtures/demo-worst.jsonl` renders the
  framework's demo page, built only into `knobsim-demo` (`make DEMO=1`, `KNOBSIM_DEMO=1 ./run.sh`).
- `./thumbs.sh`: renders every style's Home and rewrites `firmware/main/assets/style_thumbs.c` (the Style
  tab previews). Run it after changing a style's Home, then rebuild the firmware.
- `art.py [image]`: album art lines for a script (a synthetic cover by default).
