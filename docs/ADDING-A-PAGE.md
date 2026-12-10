# Adding a page

A page added this way works in all 7 display styles and every theme without any per-style code. It also
gets its tile, swipe directions, page events, "goto", knob handling, a main menu bubble, a sleep face line
and its host message without edits anywhere else. The design lives in the style kits (`st_kit_t` in each
`firmware/main/styles/st_*.inc`). A page built from the `kp_*` blocks takes the header, row chrome,
fonts, bars and focus ring from the style in use, and its colours from the palette in use.

## Steps

1. **Id.** Add `PG_<NAME>` to the page enum in `firmware/main/ui.c`, just above `PAGE_COUNT`. Its position
   is its tile column: pages are swiped left to right in enum order, and the last one only swipes left.
   Keep the existing ids where they are (Theme left of Home).
2. **Code + entry** in `firmware/main/pages.inc`:

   ```c
   static void pg_tasks_build(lv_obj_t *page) { kp_list_page(page, PG_TASKS, "Nothing to do"); }

   static void pg_tasks_msg(const cJSON *m)   // {"t":"tasks","items":[{"n","s","v","p","id"}]}
   {
       kp_list_clear(PG_TASKS);
       const cJSON *it;
       cJSON_ArrayForEach(it, cJSON_GetObjectItem(m, "items")) {
           kp_row_t r = {.title = json_str(it, "n", "?"), .sub = json_str(it, "s", NULL),
                         .value = json_str(it, "v", NULL), .bar = json_int(it, "p", -1),
                         .tap = json_str(it, "id", NULL)};
           kp_list_add(PG_TASKS, &r);
       }
       kp_list_end(PG_TASKS);
       menu_refresh();
       idle_refresh();
   }

   [PG_TASKS] = {.name = "tasks", .title = "Tasks", .accent = c_teal, .build = pg_tasks_build,
                 .menu_sym = LV_SYMBOL_OK, .menu_live = ..., .menu_badge = ..., .idle_line = ...,
                 .msg = "tasks", .on_msg = pg_tasks_msg},
   ```

   The demo page under `#ifdef KP_DEMO_PAGE` in `pages.inc` is a complete working example.
3. **Protocol.** Add the page name and its message to `docs/PROTOCOL.md`. On the host, send the message
   (keep strings short: the firmware cuts with "…", but short text reads better).
4. **Check it** (mandatory, see "UI fit review" in `CLAUDE.md`). Write a normal and a worst-case fixture
   (one host message per line) and render the page in every style:

   ```sh
   tools/sim/newpage.sh tasks my.jsonl my-worst.jsonl
   ```

   The output is `tools/sim/out/newpage-tasks.png`: one row per style, with columns for the page, the
   light theme, the worst case, the knob highlight, the menu and the sleep face. Then run the
   `ui-fit-reviewer` agent and `scripts/ui-fit-gate.sh mark`.

## The table entry (`page_def_t`)

| field | | default (NULL) |
|---|---|---|
| `name` | wire name: `page` events, `btn` page, `goto` | required |
| `title` | page-name flash, list header, menu bubble | required |
| `accent` | header mark, menu bubble, rows: a palette role (`c_teal`, `c_green`, `c_mail`, `c_claude`, `c_amber`, `c_blue`, `c_red`, `c_accent`, `c_dim`) | required |
| `build` | builds the page once at boot | required |
| `knob` | knob turned on the page; return true for a haptic tick | moves the highlight of the kp list |
| `enter` / `leave` | became / stopped being the visible page | nothing |
| `menu_sym` | an `LV_SYMBOL_*`: the page gets a menu bubble (5 extra at most) | no bubble (reachable by swipe) |
| `menu_live` | second line of the menu's name tag | none |
| `menu_badge` | badge text on the bubble ("" = none, 3 characters at most: "9", "99+", "15%"); may change the colour | none |
| `idle_line` | sleep face line while the page was on screen | the date |
| `msg` / `on_msg` | a host message type the page owns, and its handler (UI lock held) | none |

## The page kit (`kp_*`)

- `kp_list_page(page, pg, empty_text)`: the style's header (title + accent mark) and a scrolling list
  inside the bezel. In Orbit and Tuner the list stays inside the ring.
- `kp_list_clear(pg)`, then a `kp_list_add(pg, &row)` for each row, then `kp_list_end(pg)`. `kp_list_end`
  shows the empty text when there are no rows and keeps the knob highlight on the same row.
- `kp_row_t`:
  - `title`: one line, with "…" when it is too long.
  - `sub`: a second line, upper-case in the styles that use upper-case.
  - `value`: right-aligned; it gets at most 2/5 of the row, or more when the title is short enough to leave room.
  - `bar`: 0–100, or -1 for no bar.
  - `color`: a palette role; NULL uses the page accent.
  - `tap`: when the row is tapped, `{"t":"btn","page":<name>,"id":<tap>}` is sent.

### Rules

Follow these so a page keeps working on every style and theme:
- **Colours:** use palette roles only (`C_*` / `c_*`). A theme change recolours the screen in place by
  matching exact palette colours, so a mixed or hard-coded colour stays stale after a switch. For a colour
  computed from the palette, register it with `dc()` / `dc_text_on()` (`styles/st_common.inc`).
- **Layout:** build with the kp blocks or the kit (`KIT->f1`, `row_f1()`, `kit_row`, `kit_bar`). No
  `if (s_style == ...)` in page code. If a page needs a look the kit cannot give, the kit grows a field
  that every style fills.
- **Text:** give every label a fixed width and `LV_LABEL_LONG_DOT` (the kp rows already do). Never rely on
  typical values; the worst-case fixture is part of the page.
