#!/usr/bin/env python3
"""Builds the LVGL fonts of the display styles (issue #9) into firmware/main/fonts/st_*.c.

Sources are the Google Fonts woff2 files of the design mock-ups (design/issue-9/fonts, all SIL OFL 1.1).
Each family comes as two subsets (latin, latin-ext); both are fed to lv_font_conv so Turkish letters
render. Variable fonts are pinned to one weight first.

    python -m venv v && v/bin/pip install fonttools brotli
    v/bin/python tools/gen_style_fonts.py          # needs npx (lv_font_conv)
"""
import io
import os
import re
import subprocess
import sys
import tempfile

from fontTools.ttLib import TTFont
from fontTools.varLib import instancer

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "design", "issue-9", "fonts")
OUT = os.path.join(ROOT, "firmware", "main", "fonts")
FA = os.path.join(ROOT, "firmware", "managed_components", "lvgl__lvgl", "scripts", "built_in_font",
                  "FontAwesome5-Solid+Brands+Regular.woff")

# family -> (latin woff2, latin-ext woff2) per weight (variable fonts share one file)
FILES = {
    ("Barlow", 600): ("7abf44829439", "1020c1bc28e3"),
    ("Barlow", 700): ("4a2043af1de9", "cb0840154f90"),
    ("Barlow Condensed", 600): ("07c3c732a90e", "ced6a51bc8c2"),
    ("Barlow Condensed", 800): ("054cc2e125aa", "60204daa91e5"),
    ("Nunito", None): ("b8db197d8207", "fd8c59c3aa4a"),
    ("Space Grotesk", None): ("a57c9413b9ba", "e911c2d94a1e"),
    ("Space Mono", 400): ("39187352406f", "d4ba380110f7"),
    ("Space Mono", 700): ("df899b7552f8", "8a2467fce142"),
    ("Doto", None): ("b090fb9bc686", "200e97d14a52"),
    ("VT323", 400): ("f7b5c4e56919", "226e444e8914"),
    ("Montserrat", None): ("2f5adf1176f9", "de38a2180d94"),
}

TEXT_LATIN = "0x20-0x7E,0xA0-0xFF,0x131,0x2013-0x2014,0x2018-0x201E,0x2022,0x2026"
TEXT_EXT = "0x100-0x130,0x132-0x17F"
DIGITS = "0x20,0x25,0x2B,0x2D,0x2E,0x30-0x3A"
# LV_SYMBOL_* used by the styles: play pause prev next envelope up down left right ok close mute list bell eye
SYMBOLS = "0xF019,0xF093,0xF028,0xF04B,0xF04C,0xF048,0xF051,0xF0E0,0xF077,0xF078,0xF053,0xF054,0xF00C,0xF00D,0xF026,0xF00B,0xF0F3,0xF06E"

# name, family, weight, size, kind ("text" | "digits")
FONTS = [
    # Headline: Barlow Condensed numerals, condensed titles, Barlow labels
    ("st_hl_num_128", "Barlow Condensed", 800, 128, "digits"),
    ("st_hl_num_96", "Barlow Condensed", 800, 96, "digits"),
    ("st_hl_num_60", "Barlow Condensed", 800, 60, "digits"),
    ("st_hl_title_26", "Barlow Condensed", 800, 26, "text"),
    ("st_hl_lbl_14", "Barlow", 700, 14, "text"),
    ("st_hl_txt_18", "Barlow", 700, 18, "text"),
    ("st_hl_sub_15", "Barlow", 600, 15, "text"),
    # Bento: Nunito
    ("st_bt_num_88", "Nunito", 900, 88, "digits"),
    ("st_bt_num_68", "Nunito", 900, 68, "digits"),
    ("st_bt_num_48", "Nunito", 900, 48, "digits"),
    ("st_bt_title_18", "Nunito", 800, 18, "text"),
    ("st_bt_lbl_14", "Nunito", 700, 14, "text"),
    # Dot Matrix: Doto numerals, Space Mono text
    ("st_dm_num_84", "Doto", 900, 84, "digits"),
    ("st_dm_txt_16", "Space Mono", 700, 16, "text"),
    ("st_dm_txt_14", "Space Mono", 400, 14, "text"),
    # Hi-Fi: VT323 (numerals are drawn as 7-segment shapes)
    ("st_hf_txt_24", "VT323", 400, 24, "text"),
    ("st_hf_txt_18", "VT323", 400, 18, "text"),
    # Tuner: Space Grotesk
    ("st_tn_num_88", "Space Grotesk", 700, 88, "digits"),
    ("st_tn_num_44", "Space Grotesk", 700, 44, "digits"),
    ("st_tn_txt_16", "Space Grotesk", 600, 16, "text"),
    ("st_tn_lbl_14", "Space Grotesk", 700, 14, "text"),
    # Orbit: bold Montserrat numerals (text stays on the kp_font_* Montserrat)
    ("st_ob_num_76", "Montserrat", 800, 76, "digits"),
    # monospace tool names on the approval screen, every style
    ("st_mono_14", "Space Mono", 700, 14, "text"),
]


def ttf(family, weight, which, tmp):
    key = (family, weight) if (family, weight) in FILES else (family, None)
    h = FILES[key][which]
    f = TTFont(os.path.join(SRC, h + ".woff2"))
    if "fvar" in f:
        axes = {a.axisTag for a in f["fvar"].axes}
        loc = {"wght": weight}
        if "ROND" in axes:
            loc["ROND"] = 100   # Doto: round dots, as in the design
        f = instancer.instantiateVariableFont(f, {k: v for k, v in loc.items() if k in axes})
    f.flavor = None
    path = os.path.join(tmp, "%s-%s-%d.ttf" % (family.replace(" ", ""), weight, which))
    f.save(path)
    return path


def main():
    only = set(sys.argv[1:])
    with tempfile.TemporaryDirectory() as tmp:
        for name, family, weight, size, kind in FONTS:
            if only and name not in only:
                continue
            lat, ext = ttf(family, weight, 0, tmp), ttf(family, weight, 1, tmp)
            cmd = ["npx", "--yes", "lv_font_conv", "--no-compress", "--no-prefilter", "--bpp", "4",
                   "--size", str(size), "--format", "lvgl", "--lv-font-name", name, "--force-fast-kern-format",
                   "-o", os.path.join(OUT, name + ".c")]
            if kind == "digits":
                cmd += ["--font", lat, "-r", DIGITS]
            else:
                cmd += ["--font", lat, "-r", TEXT_LATIN, "--font", ext, "-r", TEXT_EXT, "--font", FA, "-r", SYMBOLS]
            print(name, flush=True)
            subprocess.run(cmd, check=True, stdout=subprocess.DEVNULL)
            tidy(os.path.join(OUT, name + ".c"), family, weight)


def tidy(path, family, weight):
    """Plain `#include "lvgl.h"` (the ESP-IDF component path) and no machine paths in the header."""
    src = open(path).read()
    src = re.sub(r"#ifdef LV_LVGL_H_INCLUDE_SIMPLE\n#include \"lvgl.h\"\n#else\n#include \"lvgl/lvgl.h\"\n#endif",
                 '#include "lvgl.h"', src)
    src = re.sub(r" \* Opts: .*", f" * Source: {family} {weight}, built by tools/gen_style_fonts.py", src)
    open(path, "w").write(src)


if __name__ == "__main__":
    if sys.argv[1:2] == ["--tidy"]:   # existing files only
        for name, family, weight, size, kind in FONTS:
            tidy(os.path.join(OUT, name + ".c"), family, weight)
        sys.exit()
    main()
