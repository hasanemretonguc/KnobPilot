"""Theme palettes: meaning colours, contrast, stock table shared with the firmware."""
from pathlib import Path

from knobpilot import theme
from knobpilot.builtin_themes import BUILTIN

FIX = Path(__file__).parent / "fixtures"


def test_matte_black_meaning_colours_fall_back():
    # Matte Black's "green" is yellow and its "blue" orange: FPS and mail keep KnobPilot's tones.
    _, pal = theme.builtin("matte-black")
    assert pal["green"] == "3fcf7f"
    assert pal["mail"] == "6aa8ff"
    assert pal["amber"] == "f2b35a"   # its "yellow" is red


def test_every_stock_theme_is_readable():
    for tid in BUILTIN:
        _, pal = theme.builtin(tid)
        assert theme.contrast(pal["dim"], pal["bg"]) >= 4.5, tid
        for k in ("green", "amber", "red", "mail", "game"):
            assert theme.contrast(pal[k], pal["bg"]) >= 3.0, (tid, k)
        assert {"mail", "game", "bar"} <= pal.keys()
        assert "magenta" not in pal


def test_semantic_is_idempotent():
    _, pal = theme.builtin("catppuccin-latte")
    assert theme.semantic(pal) == pal


def test_omarchy_dir_matches_stock_table():
    # Auto (host-sent) and Manual (firmware table) must show the same colours for the same theme.
    name, pal = theme.load_path(FIX / "tokyo-night")
    assert pal == theme.builtin("tokyo-night")[1]


def test_message_carries_source():
    m = theme.message("gruvbox", {"bg": "282828"}, "Omarchy")
    assert m == {"t": "theme", "name": "gruvbox", "c": {"bg": "282828"}, "src": "Omarchy"}


def test_firmware_table_is_current():
    import subprocess, sys
    root = Path(__file__).resolve().parents[2]
    hdr = root / "firmware/main/themes_builtin.h"
    before = hdr.read_text()
    subprocess.run([sys.executable, str(root / "tools/gen_themes.py")], check=True, capture_output=True)
    assert hdr.read_text() == before, "run tools/gen_themes.py"

