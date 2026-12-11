# KnobOS icon set: shapes in a 100x100 box (y down) -> two-layer TTF glyphs (base + accent).
import math, os, sys
from fontTools.fontBuilder import FontBuilder
from fontTools.pens.ttGlyphPen import TTGlyphPen

N = 48  # segments per full circle

def arc_pts(cx, cy, r, a0, a1, n=None):
    n = n or max(4, int(N * abs(a1 - a0) / (2 * math.pi)))
    return [(cx + r * math.cos(a0 + (a1 - a0) * i / n), cy + r * math.sin(a0 + (a1 - a0) * i / n)) for i in range(n + 1)]

def circle(cx, cy, r): return [arc_pts(cx, cy, r, 0, 2 * math.pi)[:-1]]
def hole(contours): return [list(reversed(c)) for c in contours]
def ring(cx, cy, ro, ri): return circle(cx, cy, ro) + hole(circle(cx, cy, ri))
def poly(*pts): return [list(pts)]

def rrect(x, y, w, h, r):
    r = min(r, w / 2, h / 2); p = []
    for cx, cy, a in ((x + w - r, y + r, -math.pi / 2), (x + w - r, y + h - r, 0), (x + r, y + h - r, math.pi / 2), (x + r, y + r, math.pi)):
        p += arc_pts(cx, cy, r, a, a + math.pi / 2, 8)
    return [p]

def capsule(x1, y1, x2, y2, w):
    a = math.atan2(y2 - y1, x2 - x1); r = w / 2
    return [arc_pts(x2, y2, r, a - math.pi / 2, a + math.pi / 2, 12) + arc_pts(x1, y1, r, a + math.pi / 2, a + 3 * math.pi / 2, 12)]

def tooth(cx, cy, r1, r2, w, ang):
    ux, uy = math.cos(ang), math.sin(ang); px, py = -uy * w / 2, ux * w / 2
    a = (cx + ux * r1, cy + uy * r1); b = (cx + ux * r2, cy + uy * r2)
    return [[(a[0] + px, a[1] + py), (b[0] + px, b[1] + py), (b[0] - px, b[1] - py), (a[0] - px, a[1] - py)]]


def ellipse(cx, cy, rx, ry, rot=0):
    ca, sa = math.cos(rot), math.sin(rot)
    return [[(cx + rx * math.cos(t) * ca - ry * math.sin(t) * sa, cy + rx * math.cos(t) * sa + ry * math.sin(t) * ca)
             for t in (2 * math.pi * i / N for i in range(N))]]

def soft(*pts, r=8, n=8):
    """Polygon with every corner rounded (quadratic fillet of radius ~r)."""
    out = []
    for i, P in enumerate(pts):
        A, B = pts[i - 1], pts[(i + 1) % len(pts)]
        la, lb = math.dist(A, P), math.dist(B, P)
        ka, kb = min(r / la, 0.5), min(r / lb, 0.5)
        a = (P[0] + (A[0] - P[0]) * ka, P[1] + (A[1] - P[1]) * ka)
        b = (P[0] + (B[0] - P[0]) * kb, P[1] + (B[1] - P[1]) * kb)
        for j in range(n + 1):
            t = j / n
            out.append(((1 - t) ** 2 * a[0] + 2 * (1 - t) * t * P[0] + t * t * b[0],
                        (1 - t) ** 2 * a[1] + 2 * (1 - t) * t * P[1] + t * t * b[1]))
    return [out]

def flower_gear(rbody, petals, rp, rpos, rin):
    s = circle(50, 50, rbody)
    for i in range(petals):
        a = 2 * math.pi * i / petals - math.pi / 2
        s += circle(50 + rpos * math.cos(a), 50 + rpos * math.sin(a), rp)
    return s + hole(circle(50, 50, rin))

def gear(rbody, rin, teeth=8, tw=14, rtip=43):
    s = circle(50, 50, rbody)
    for i in range(teeth):
        s += tooth(50, 50, rbody - 4, rtip, tw, 2 * math.pi * i / teeth + math.pi / 8)
    return s + hole(circle(50, 50, rin))


def rad(d): return d * math.pi / 180

def arc_band(cx, cy, r, w, a0, a1):
    """Thick arc with round caps; angles in degrees, screen coords (-90 = up)."""
    a0, a1 = rad(a0), rad(a1)
    band = [arc_pts(cx, cy, r + w / 2, a0, a1) + arc_pts(cx, cy, r - w / 2, a1, a0)]
    return band + circle(cx + r * math.cos(a0), cy + r * math.sin(a0), w / 2) + circle(cx + r * math.cos(a1), cy + r * math.sin(a1), w / 2)

def crescent(cx, cy, r, ox, oy, r2, n=180):
    """Disc (cx,cy,r) minus disc (ox,oy,r2), as one contour."""
    outer = [(cx + r * math.cos(2 * math.pi * i / n), cy + r * math.sin(2 * math.pi * i / n)) for i in range(n)]
    keep = [math.dist(q, (ox, oy)) > r2 for q in outer]
    s = next(i for i in range(n) if keep[i] and not keep[i - 1])
    arc = [outer[(s + i) % n] for i in range(n) if keep[(s + i) % n]]
    inner = [(ox + r2 * math.cos(2 * math.pi * i / n), oy + r2 * math.sin(2 * math.pi * i / n)) for i in range(n)]
    ins = [math.dist(q, (cx, cy)) < r for q in inner]
    t = next(i for i in range(n) if ins[i] and not ins[i - 1])
    back = [inner[(t + i) % n] for i in range(n) if ins[(t + i) % n]]
    a_end = arc[-1]
    if math.dist(a_end, back[0]) > math.dist(a_end, back[-1]):
        back = back[::-1]
    return [arc + back]

def star4(cx, cy, s, r=3):
    pts = [(0, -1), (0.28, -0.28), (1, 0), (0.28, 0.28), (0, 1), (-0.28, 0.28), (-1, 0), (-0.28, -0.28)]
    return soft(*[(cx + x * s, cy + y * s) for x, y in pts], r=r)

def wifi(level):
    """level 1..4: dot + arcs; active parts go to the accent layer."""
    parts = [circle(50, 80, 8), arc_band(50, 82, 25, 10, -135, -45), arc_band(50, 82, 43, 10, -135, -45), arc_band(50, 82, 61, 10, -138, -42)]
    on = [q for i, part in enumerate(parts) if i < level for q in part]
    off = [q for i, part in enumerate(parts) if i >= level for q in part]
    return (off, on)


def batt(level):
    """Battery outline (base) + fill bars (accent). level 0..4 bars; 5 = lightning bolt inside."""
    body = soft((8, 26), (84, 26), (84, 74), (8, 74), r=7)
    inner = [[(16, 34), (76, 34), (76, 66), (16, 66)]]
    outline = body + hole(inner) + [[(86, 40), (94, 40), (94, 60), (86, 60)]]
    if level == 5:
        return (outline, poly((52, 36), (34, 52), (46, 52), (42, 64), (64, 48), (52, 48), (58, 36)))
    bars = [[[(19 + 14.5 * i, 37), (19 + 14.5 * i + 12, 37), (19 + 14.5 * i + 12, 63), (19 + 14.5 * i, 63)]] for i in range(level)]
    return (outline, [q for b in bars for q in b])

def _px(c, r, w, h, k=6.5, ox=4.5, oy=24):
    """Pixel-art rectangle on a 14x8 grid (cell k) centred in the 100x100 box."""
    return [[(ox + c * k, oy + r * k), (ox + (c + w) * k, oy + r * k), (ox + (c + w) * k, oy + (r + h) * k), (ox + c * k, oy + (r + h) * k)]]

ICONS = {
  "media": {
    "solid": (ellipse(30, 71, 14, 11.5, -0.35) + ellipse(68, 63, 14, 11.5, -0.35) + capsule(39, 70, 39, 32, 10) + capsule(77, 62, 77, 24, 10),
              soft((34, 22), (82, 12), (82, 31), (34, 41), r=8)),
  },
  "home": {
    "solid": (soft((50, 10), (91, 46), (80, 46), (80, 88), (20, 88), (20, 46), (9, 46), r=9),
              soft((41, 60), (59, 60), (59, 88), (41, 88), r=9)),
  },
  "printer": {
    "solid": (soft((11, 10), (89, 10), (89, 90), (11, 90), r=18) + hole(soft((22, 21), (78, 21), (78, 79), (22, 79), r=10)) + rrect(28, 70, 44, 7, 3.5),
              soft((39, 22), (61, 22), (61, 34), (54, 44), (46, 44), (39, 34), r=5) + rrect(33, 58, 34, 9, 4.5) + rrect(38.5, 49, 23, 8, 4)),
  },
  "settings": {
    "solid": (flower_gear(31, 8, 9, 34, 13),
              circle(50, 50, 8)),
  },
  "light":     {"solid": (rrect(37, 69, 26, 8, 4) + rrect(40, 79, 20, 7, 3.5),
                          circle(50, 38, 27) + soft((34, 52), (66, 52), (62, 66), (38, 66), r=5))},
  "switch":    {"solid": (arc_band(50, 54, 30, 11, -50, 230), capsule(50, 14, 50, 48, 11))},
  "climate":   {"solid": (capsule(50, 18, 50, 62, 24) + circle(50, 70, 18) + hole(capsule(50, 18, 50, 62, 10)) + hole(circle(50, 70, 10)),
                          capsule(50, 38, 50, 66, 6) + circle(50, 70, 7))},
  "scene":     {"solid": (star4(42, 56, 34, r=4), star4(77, 22, 14, r=2) + circle(80, 78, 6))},
  "script":    {"solid": (soft((12, 14), (88, 14), (88, 86), (12, 86), r=20) + hole(soft((22, 24), (78, 24), (78, 76), (22, 76), r=12)),
                          soft((40, 33), (68, 50), (40, 67), r=6))},
  "brightness":{"solid": ([q for i in range(8) for q in capsule(50 + 30 * math.cos(i * math.pi / 4), 50 + 30 * math.sin(i * math.pi / 4),
                                                                   50 + 40 * math.cos(i * math.pi / 4), 50 + 40 * math.sin(i * math.pi / 4), 9)],
                          circle(50, 50, 19))},
  "theme":     {"solid": (circle(50, 50, 40) + hole(circle(66, 66, 9)),
                          circle(32, 40, 8) + circle(52, 27, 8) + circle(71, 38, 8) + circle(30, 62, 7))},
  "sleep":     {"solid": (crescent(46, 54, 36, 66, 36, 28), star4(78, 20, 10, r=2) + circle(88, 46, 4))},
  "haptics":   {"solid": (soft((32, 12), (68, 12), (68, 88), (32, 88), r=11) + hole(soft((39, 22), (61, 22), (61, 72), (39, 72), r=5)),
                          capsule(20, 36, 20, 64, 7) + capsule(80, 36, 80, 64, 7) + capsule(8, 42, 8, 58, 6) + capsule(92, 42, 92, 58, 6))},
  "batt_0":    {"solid": batt(0)},
  "batt_1":    {"solid": batt(1)},
  "batt_2":    {"solid": batt(2)},
  "batt_3":    {"solid": batt(3)},
  "batt_4":    {"solid": batt(4)},
  "batt_chg":  {"solid": batt(5)},
  "plug":      {"solid": (capsule(36, 12, 36, 34, 10) + capsule(64, 12, 64, 34, 10) + soft((24, 32), (76, 32), (76, 52), (50, 72), (24, 52), r=6),
                          capsule(50, 70, 50, 90, 10))},
  "wifi_1":    {"solid": wifi(1)},
  "wifi_2":    {"solid": wifi(2)},
  "wifi_3":    {"solid": wifi(3)},
  "wifi_4":    {"solid": wifi(4)},
  "bluetooth": {"solid": (capsule(30, 32, 66, 64, 9) + capsule(66, 64, 50, 80, 9) + capsule(50, 80, 50, 18, 9) + capsule(50, 18, 66, 34, 9) + capsule(66, 34, 30, 66, 9),
                          [])},
  "info":      {"solid": (circle(50, 50, 40), capsule(50, 46, 50, 70, 11) + circle(50, 30, 7))},
  "trash":     {"solid": (soft((26, 30), (74, 30), (69, 88), (31, 88), r=9) + capsule(18, 22, 82, 22, 9) + rrect(39, 10, 22, 10, 5),
                          capsule(42, 44, 42, 74, 6) + capsule(58, 44, 58, 74, 6))},
  "restart":   {"solid": (arc_band(50, 52, 32, 11, -40, 250), soft((60, 4), (84, 20), (60, 34), r=4))},
  "play":      {"solid": (soft((24, 12), (88, 50), (24, 88), r=12), [])},
  "pause":     {"solid": (rrect(20, 14, 21, 72, 8) + rrect(59, 14, 21, 72, 8), [])},
  "next":      {"solid": (soft((12, 16), (68, 50), (12, 84), r=11), rrect(72, 16, 17, 68, 8))},
  "prev":      {"solid": (soft((88, 16), (32, 50), (88, 84), r=11), rrect(11, 16, 17, 68, 8))},
  "volume":    {"solid": (soft((8, 36), (28, 36), (50, 16), (50, 84), (28, 64), (8, 64), r=7),
                          arc_band(52, 50, 19, 9, -48, 48) + arc_band(52, 50, 36, 9, -48, 48))},
  "mute":      {"solid": (soft((8, 36), (28, 36), (50, 16), (50, 84), (28, 64), (8, 64), r=7),
                          capsule(64, 38, 88, 62, 10) + capsule(88, 38, 64, 62, 10))},
  "stop":      {"solid": (soft((18, 18), (82, 18), (82, 82), (18, 82), r=16), [])},
  "tally":     {"solid": (capsule(20, 18, 20, 82, 11) + capsule(40, 18, 40, 82, 11) + capsule(60, 18, 60, 82, 11) + capsule(80, 18, 80, 82, 11),
                          capsule(8, 70, 92, 30, 9))},
  "water":     {"solid": (circle(50, 64, 27) + soft((50, 6), (74, 52), (26, 52), r=6),
                          capsule(38, 58, 38, 72, 7))},
  "coffee":    {"solid": (soft((14, 40), (70, 40), (66, 84), (18, 84), r=9) + ring(74, 58, 18, 8),
                          capsule(30, 8, 30, 28, 7) + capsule(46, 8, 46, 28, 7))},
  "overview":  {"solid": (arc_band(50, 56, 36, 13, 150, 390) + capsule(26, 86, 74, 86, 9),
                          capsule(50, 56, 68, 32, 9) + circle(50, 56, 11))},
  "claude":    {"solid": (_px(2, 0, 10, 6) + _px(0, 3, 2, 2) + _px(12, 3, 2, 2)
                            + _px(3, 6, 1, 2) + _px(5, 6, 1, 2) + _px(8, 6, 1, 2) + _px(10, 6, 1, 2)
                            + hole(_px(4, 2, 1, 2)) + hole(_px(9, 2, 1, 2)),
                          _px(4, 2, 1, 2) + _px(9, 2, 1, 2))},
  "codex":     {"solid": (soft((10, 10), (90, 10), (90, 90), (10, 90), r=24) + hole(soft((20, 20), (80, 20), (80, 80), (20, 80), r=14)),
                          capsule(31, 36, 48, 50, 9) + capsule(48, 50, 31, 64, 9) + capsule(54, 67, 71, 67, 9))},
  "jog":       {"solid": (ring(50, 50, 42, 30),
                          capsule(50, 50, 50, 22, 10) + circle(50, 50, 12))},
  "scrollv":   {"solid": (soft((50, 6), (74, 34), (26, 34), r=6) + soft((50, 94), (74, 66), (26, 66), r=6),
                          capsule(50, 42, 50, 58, 15))},
  "scrollh":   {"solid": (soft((6, 50), (34, 26), (34, 74), r=6) + soft((94, 50), (66, 26), (66, 74), r=6),
                          capsule(42, 50, 58, 50, 15))},
  "zoom":      {"solid": (ring(42, 42, 34, 22) + capsule(66, 66, 88, 88, 13),
                          capsule(31, 42, 53, 42, 8) + capsule(42, 31, 42, 53, 8))},
  "frames":    {"solid": (soft((8, 24), (92, 24), (92, 76), (8, 76), r=12) + hole(soft((19, 35), (81, 35), (81, 65), (19, 65), r=5)),
                          capsule(50, 10, 50, 90, 9))},
  "inbox":     {"solid": (soft((8, 20), (92, 20), (92, 80), (8, 80), r=18),
                          capsule(24, 36, 50, 56, 10) + capsule(50, 56, 76, 36, 10))},
  "queue":     {"solid": (capsule(38, 26, 88, 26, 12) + capsule(38, 50, 88, 50, 12) + capsule(38, 74, 70, 74, 12),
                          circle(15, 26, 7) + circle(15, 50, 7) + circle(15, 74, 7))},
  "system":    {"solid": ([q for x in (8, 39, 70) for y in (8, 39, 70) if (x, y) != (39, 39) for q in rrect(x, y, 22, 22, 7)],
                          rrect(39, 39, 22, 22, 7))},
  "style":     {"solid": (soft((50, 6), (94, 50), (50, 94), (6, 50), r=12) + hole(soft((50, 26), (74, 50), (50, 74), (26, 50), r=6)),
                          soft((50, 34), (66, 50), (50, 66), (34, 50), r=4))},
  "demo":      {"solid": (ring(50, 50, 42, 31),
                          capsule(31, 52, 44, 65, 11) + capsule(44, 65, 70, 36, 11))},
}

ORDER = ["media", "home", "printer", "settings", "light", "switch", "climate", "scene", "script", "brightness", "theme",
         "sleep", "haptics", "wifi_1", "wifi_2", "wifi_3", "wifi_4", "bluetooth", "info", "trash", "restart",
         "play", "pause", "next", "prev", "volume", "mute", "stop", "tally", "water", "coffee", "overview", "claude", "codex",
         "jog", "scrollv", "scrollh", "zoom", "frames",
         "batt_0", "batt_1", "batt_2", "batt_3", "batt_4", "batt_chg", "plug",
         "inbox", "queue", "system", "style", "demo"]
BASE_CP = 0xE000   # icon i: base U+E000 + 2*i, accent +1
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "firmware", "main")

def build(path):
    names, cmap, glyphs, metrics = [".notdef"], {}, {}, {}
    glyphs[".notdef"] = TTGlyphPen(None).glyph(); metrics[".notdef"] = (1000, 0)
    for i, icon in enumerate(ORDER):
        for layer in (0, 1):
            name = f"{icon}_{'base' if layer == 0 else 'accent'}"
            pen = TTGlyphPen(None); xmin = 10**6
            for c in ICONS[icon]["solid"][layer]:
                pts = [(round(x * 10), round((90 - y) * 10)) for x, y in c]
                xmin = min(xmin, min(p[0] for p in pts))
                pen.moveTo(pts[0]); [pen.lineTo(p) for p in pts[1:]]; pen.closePath()
            glyphs[name] = pen.glyph(); metrics[name] = (1000, xmin if xmin < 10**6 else 0)   # lsb must equal xMin
            names.append(name); cmap[BASE_CP + 2 * i + layer] = name
    fb = FontBuilder(1000, isTTF=True)
    fb.setupGlyphOrder(names); fb.setupCharacterMap(cmap); fb.setupGlyf(glyphs)
    fb.setupHorizontalMetrics(metrics); fb.setupHorizontalHeader(ascent=900, descent=-100)
    fb.setupNameTable({"familyName": "KnobIcons", "styleName": "Regular"})
    fb.setupOS2(sTypoAscender=900, sTypoDescender=-100, usWinAscent=900, usWinDescent=100); fb.setupPost()
    fb.save(path)

# ---- KnobPilot firmware export: LVGL bitmap fonts of the icons the firmware uses --------------------------------
FW_ICONS = ["home", "inbox", "claude", "batt_4", "queue", "system", "volume", "theme", "style", "sleep", "jog", "light", "printer", "demo"]
FW_SIZES = [14, 18, 22, 26, 30, 34, 38, 42]   # px of the 100-unit box; the helper picks the nearest <= target
FW_FONTS = os.path.join(ROOT, "fonts")

def fw_export(ttf):
    import re, subprocess
    cps = ",".join(f"0x{BASE_CP + 2 * ORDER.index(n) + l:X}" for n in FW_ICONS for l in (0, 1))
    for px in FW_SIZES:
        out = os.path.join(FW_FONTS, f"kp_icons_{px}.c")
        subprocess.run(["npx", "--yes", "lv_font_conv", "--no-compress", "--no-prefilter", "--bpp", "4", "--size", str(px),
                        "--format", "lvgl", "--lv-font-name", f"kp_icons_{px}", "--font", ttf, "-r", cps, "-o", out],
                       check=True, stdout=subprocess.DEVNULL)
        src = open(out).read()
        src = re.sub(r"#ifdef LV_LVGL_H_INCLUDE_SIMPLE\n#include \"lvgl.h\"\n#else\n#include \"lvgl/lvgl.h\"\n#endif", '#include "lvgl.h"', src)
        src = re.sub(r" \* Opts: .*", " * Source: tools/icons/icons.py (KnobIcons), built with --export-fw", src)
        open(out, "w").write(src)
    h = ["// Generated by tools/icons/icons.py --export-fw - do not edit.", "#pragma once", "",
         "// Icon ids (index into the generator's ORDER); base glyph U+E000 + 2*id, accent glyph +1.", "typedef enum {"]
    h += [f"    KP_ICON_{n.upper()} = {ORDER.index(n)}," for n in FW_ICONS]
    h += ["} kp_icon_t;", "", f"#define KP_ICON_SIZES {{{', '.join(map(str, FW_SIZES))}}}", ""]
    h += [f"extern const lv_font_t kp_icons_{px};" for px in FW_SIZES]
    open(os.path.join(ROOT, "kp_icon_ids.h"), "w").write("\n".join(h) + "\n")

def write_header(path):
    lines = ["// Generated by tools/icons/icons.py - do not edit.", "#pragma once", "",
             "typedef enum {"]
    lines += [f"    OS_ICON_{n.upper()},  // U+{BASE_CP + 2 * i:04X} base, +1 accent" for i, n in enumerate(ORDER)]
    lines += ["    OS_ICON_COUNT,", "} os_icon_t;", ""]
    open(path, "w").write("\n".join(lines))

if __name__ == "__main__":
    # python3 icons.py                 -> tools/icons/KnobIcons.ttf (full set, for preview.py / sheet.py)
    # python3 icons.py --export-fw     -> also firmware/main/fonts/kp_icons_<px>.c + firmware/main/kp_icon_ids.h
    here = os.path.dirname(os.path.abspath(__file__))
    ttf = os.path.join(here, "KnobIcons.ttf")
    build(ttf)
    if "--export-fw" in sys.argv:
        fw_export(ttf)
