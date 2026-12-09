#!/usr/bin/env python3
"""Issue #9 — four truly different drawing styles for the KnobPilot face (360px round, 1:1).

Every colour on a face is a CSS variable (palette from issue #7, semantic colours fixed), so each style works in every palette.
Screens per variant: ana (Home, turning, sleep), is (System, Inbox, Claude ask), oyun (game 75 / 24, light palette),
secim (today's Halo for reference, Theme page in Style mode, applied).
"""
import colorsys, json, math, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.dirname(HERE)
RAW = json.load(open(os.path.join(HERE, "palettes.json")))
RAW["knobpilot"] = dict(bg="0b0b0e", surf="1a1a20", surf2="2c2c34", track="24242c", text="f2f1ee", dim="8c8a93",
                        accent="f2b35a", claude="d97757", amber="f2b35a", blue="6aa8ff", teal="5ed3b5", green="3fcf7f",
                        red="f0545c", magenta="b48cff", mode="dark")


def rgb(h): return tuple(int(h[i:i + 2], 16) / 255 for i in (0, 2, 4))
def hexs(t): return "".join(f"{round(max(0, min(1, c)) * 255):02x}" for c in t)
def mix(a, b, t): return hexs(tuple(x + (y - x) * t for x, y in zip(rgb(a), rgb(b))))
def lum(h): r, g, b = rgb(h); return .2126 * r + .7152 * g + .0722 * b
def hue(h): r, g, b = rgb(h); hh, l, s = colorsys.rgb_to_hls(r, g, b); return hh * 360, s


def hue_ok(h, lo, hi, smin=.25):
    hh, s = hue(h)
    inside = lo <= hh <= hi if lo < hi else (hh >= lo or hh <= hi)
    return inside and s >= smin


def theme(name):
    """issue #7 Kartela rule: status colours never taken from the theme when their hue lies."""
    p = dict(RAW[name])
    light = p.get("mode") == "light" or lum(p["bg"]) > .5
    good, mid, bad = (("2e9e5b", "b7791f", "d03a44") if light else ("3fcf7f", "f2b35a", "f0545c"))
    vol = p["amber"] if hue_ok(p["amber"], 25, 65) else mid
    m = p.get("magenta") or "b48cff"
    game = m if hue_ok(m, 255, 320) else ("8a5cf5" if light else "b48cff")
    mail = p["blue"] if hue_ok(p["blue"], 190, 250) else ("1e66f5" if light else "6aa8ff")
    claude = p["claude"] if hue_ok(p["claude"], 5, 35) else "d97757"
    v = dict(bg=p["bg"], surf=p["surf"], surf2=p["surf2"], track=p["track"], text=p["text"], dim=p["dim"],
             accent=p["accent"], good=good, mid=mid, bad=bad, vol=vol, game=game, mail=mail, claude=claude,
             gametop=mix(p["bg"], game, .10), line=mix(p["text"], p["bg"], .72),
             onvol="1a1a1a" if lum(vol) > .45 else "ffffff", onmail="0b1220" if lum(mail) > .45 else "ffffff",
             ongood="0c1a10" if lum(good) > .4 else "ffffff", onclaude="1a0f0a" if lum(claude) > .45 else "ffffff",
             gamehi=game if light else mix(game, "ffffff", .25))
    if light:
        v["dim"] = mix(p["text"], p["bg"], .30)
    v["card"] = mix(p["bg"], "ffffff", .8) if light else p["surf"]
    glass = mix(p["text"], "000000", .45) if light else mix(p["bg"], "000000", .45)
    gtext = p["bg"] if light else p["text"]
    v.update(glass=glass, gtext=gtext, gtrack=mix(glass, gtext, .13), gdim=mix(gtext, glass, .4))
    return v


TN, MB, LATTE, GRUV = theme("tokyo-night"), theme("matte-black"), theme("catppuccin-latte"), theme("gruvbox")


def cssvars(t): return ";".join(f"--{k}:#{v}" for k, v in t.items())


# ---------------------------------------------------------------- page shell
CSS = """
*{box-sizing:border-box;margin:0;padding:0}
body{width:1440px;height:900px;background:#E9E7E2;font-family:Montserrat,Helvetica,Arial,sans-serif;color:#1d1c22;overflow:hidden;position:relative}
.top{height:88px;padding:24px 48px 0;display:flex;align-items:baseline;gap:18px}
.top h1{font-size:26px;font-weight:700}
.top p{font-size:15px;color:#55535c}
.row{display:flex;justify-content:center;align-items:flex-start;padding:0 16px}
.cell{width:420px;display:flex;flex-direction:column;align-items:center}
.dev{width:392px;height:392px;border-radius:50%;background:#2a2a30;display:flex;align-items:center;justify-content:center;
     box-shadow:0 10px 30px rgba(0,0,0,.25), inset 0 0 0 2px #45454d}
.face{position:relative;width:360px;height:360px;border-radius:50%;overflow:hidden;background:var(--bg);color:var(--text)}
.face *{position:absolute}
.face .s,.face span,.face svg *{position:static}
.cap{margin-top:16px;width:400px;text-align:center}
.cap b{display:block;font-size:17px;margin-bottom:6px}
.cap span{font-size:14px;color:#4a4852;line-height:1.45;display:block}
.tag{display:inline-block!important;font-size:12px!important;font-weight:700;color:#1d1c22!important;background:#d6d3cb;border-radius:10px;padding:1px 9px;margin-bottom:6px}
.arrow{width:56px;align-self:flex-start;margin-top:150px;display:flex;flex-direction:column;align-items:center;gap:6px}
.arrow .g{font-size:34px;line-height:1;color:#1d1c22}
.arrow .t{font-size:13px;color:#4a4852;text-align:center;line-height:1.3}
.foot{position:absolute;left:48px;right:48px;bottom:20px;font-size:14px;color:#4a4852;line-height:1.5;border-top:1px solid #cfccc5;padding-top:10px}
.foot b{color:#1d1c22}
.lbl{white-space:nowrap;transform:translate(-50%,-50%)}
.ell{white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.doto{font-family:Doto,'Space Mono',monospace;font-weight:900;font-variation-settings:'ROND' 100}
.smono{font-family:'Space Mono',monospace}
.grot{font-family:'Space Grotesk',sans-serif}
.cond{font-family:'Barlow Condensed',sans-serif;font-weight:800;line-height:.86}
.barlow{font-family:Barlow,sans-serif}
.nun{font-family:Nunito,sans-serif}
.vt{font-family:VT323,'Space Mono',monospace;font-weight:400}
.half{-webkit-mask-image:radial-gradient(circle,#000 52%,transparent 58%);-webkit-mask-size:6px 6px;mask-image:radial-gradient(circle,#000 52%,transparent 58%);mask-size:6px 6px}
"""

TRACK = "Midnight City (Live at the Greek Theatre)"
ARTIST = "M83 · Live at the Greek"
ART = ("background:radial-gradient(circle at 68% 30%,#ffd1a8 0,#ff7aa8 9%,transparent 24%),"
       "radial-gradient(circle at 30% 75%,#3b1f6e 0,transparent 55%),linear-gradient(165deg,#2a1450 0%,#6b3fa0 45%,#e2709a 78%,#ffb27a 100%)")
PREV, PAUSE, NEXT = "&#9198;", "&#10073;&#10073;", "&#9197;"
ASK_TOOL = "mcp__very_long_tool_name_here"
ASK_DETAIL = ("Which of the three database migration strategies would you like me to use for the production customer table, "
              "given the downtime constraints and rollback requirements we discussed earlier today?")
ONART, ONART_DIM = "#F2F1EE", "#D4D2DA"
_uid = [0]


def uid(): _uid[0] += 1; return f"p{_uid[0]}"


def pt(a, r, c=180):
    a = math.radians(a)
    return c + r * math.cos(a), c + r * math.sin(a)


def arc_path(r, a0, a1, sweep=1):
    x0, y0 = pt(a0, r); x1, y1 = pt(a1, r)
    large = 1 if abs(a1 - a0) % 360 > 180 else 0
    return f"M{x0:.1f},{y0:.1f} A{r},{r} 0 {large} {sweep} {x1:.1f},{y1:.1f}"


def arc(r, a0, a1, w, col, cap="round", opa=1):
    return f'<path d="{arc_path(r, a0, a1)}" style="stroke:{col};stroke-opacity:{opa}" stroke-width="{w}" fill="none" stroke-linecap="{cap}"/>'


def svg(inner, z=""): return f'<svg style="left:0;top:0;{z}" width="360" height="360" viewBox="0 0 360 360">{inner}</svg>'


def lab(text, x, y, size=16, color="var(--text)", weight=600, extra="", cls=""):
    return (f'<div class="lbl {cls}" style="left:{180 + x}px;top:{180 + y}px;font-size:{size}px;color:{color};'
            f'font-weight:{weight};{extra}">{text}</div>')


def labw(text, x, y, w, size=16, color="var(--text)", weight=600, extra="", cls="", align="center"):
    return (f'<div class="ell {cls}" style="left:{180 + x - (w / 2 if align == "center" else 0)}px;top:{180 + y - size * 0.7}px;'
            f'width:{w}px;text-align:{align};font-size:{size}px;color:{color};font-weight:{weight};{extra}">{text}</div>')


def at(x, y, w, h, inner="", style=""):
    return f'<div style="left:{x}px;top:{y}px;width:{w}px;height:{h}px;{style}">{inner}</div>'


def flex(inner, extra=""):
    return f'<span class="s" style="display:flex;width:100%;height:100%;align-items:center;justify-content:center;{extra}">{inner}</span>'


def curved(text, r, a_mid, size, color, cls="", top=False, weight=700, spacing=1.5):
    """Text along a circle (lv_arclabel in LVGL 9.4). top=True reads on the upper arc, else on the lower arc."""
    i = uid()
    if top:
        d = arc_path(r, a_mid - 89, a_mid + 89, 1)
    else:
        d = arc_path(r, a_mid + 89, a_mid - 89, 0)
    return (f'<defs><path id="{i}" d="{d}"/></defs><text class="{cls}" style="fill:{color};font-size:{size}px;font-weight:{weight};'
            f'letter-spacing:{spacing}px"><textPath href="#{i}" startOffset="50%" text-anchor="middle">{text}</textPath></text>')


def art_bg(dark=.52, cls=""):
    return (f'<div class="{cls}" style="left:0;top:0;width:360px;height:360px;{ART}"></div>'
            f'<div style="left:0;top:0;width:360px;height:360px;background:rgba(8,8,12,{dark})"></div>')


def fpsc(f): return "var(--good)" if f >= 60 else ("var(--mid)" if f >= 30 else "var(--bad)")


# ---------------------------------------------------------------- page assembly
def face(inner, t): return f'<div class="dev"><div class="face" style="{cssvars(t)}">{inner}</div></div>'


def cell(inner, t, title, text, tag=None):
    tg = f'<span class="tag">{tag}</span>' if tag else ""
    return f'<div class="cell">{face(inner, t)}<div class="cap">{tg}<b>{title}</b><span>{text}</span></div></div>'


def arrow(g, t): return f'<div class="arrow"><div class="g">{g}</div><div class="t">{t}</div></div>'


def page(title, sub, parts, foot):
    return (f'<!doctype html><html lang="tr"><head><meta charset="utf-8"><title>{title}</title><link rel="stylesheet" href="../fonts/fonts.css"><style>{CSS}</style></head>'
            f'<body><div class="top"><h1>{title}</h1><p>{sub}</p></div><div class="row">{"".join(parts)}</div>'
            f'<div class="foot">{foot}</div></body></html>')


def write(vid, name, html):
    d = os.path.join(OUT, vid); os.makedirs(d, exist_ok=True)
    open(os.path.join(d, name + ".html"), "w").write(html)


# ---------------------------------------------------------------- today's Halo (reference only)
def halo_home():
    r = 168 - 7
    s = svg(arc(r, 135, 405, 14, "var(--track)") + arc(r, 135, 135 + 270 * .62, 14, "var(--vol)"))
    s += lab("21:47", 0, -132, 20, "var(--dim)") + lab("62", 0, -64, 48, "var(--text)", 700) + lab("volume", 0, -28, 14, "var(--dim)")
    s += labw(TRACK, 0, 10, 210, 16) + labw(ARTIST, 0, 32, 190, 14, "var(--dim)")
    for x, d, sym in ((-80, 62, PREV), (0, 76, PAUSE), (80, 62, NEXT)):
        y = 100 if x == 0 else 88
        s += at(180 + x - d / 2, 180 + y - d / 2, d, d, flex(sym, "font-size:20px"),
                f"border-radius:50%;background:var({'--surf2' if x == 0 else '--surf'})")
    return s


# ---------------------------------------------------------------- style picker (same mechanism in every variant)
STYLES = ["Halo", "Dot Matrix", "Tuner", "Headline", "Bento"]


def picker(style_idx, mini_html, font_cls, name_size=24, pill_r=22):
    """Theme page, Style tab: Colors | Style pills, style glyphs on the top arc, name, mini preview, Cancel / Apply."""
    s = ""
    # pills
    s += at(104, 28, 74, 30, flex("Colors", "font-size:14px;font-weight:700;color:var(--dim)"),
            f"border-radius:{min(pill_r, 15)}px;box-shadow:inset 0 0 0 1.5px var(--line)")
    s += at(182, 28, 74, 30, flex("Style", "font-size:14px;font-weight:700;color:var(--bg)"),
            f"border-radius:{min(pill_r, 15)}px;background:var(--text)")
    s += lab(f'<span class="{font_cls}">{STYLES[style_idx]}</span>', 0, -100, name_size, "var(--text)", 700)
    s += lab(f"{style_idx + 1}/{len(STYLES)} · now: Halo", 0, -74, 13, "var(--dim)", 600)
    # mini preview, flanked by the neighbouring styles' names
    d = 128; sc = d / 360; cy = 196
    s += (f'<div style="left:{180 - d / 2}px;top:{cy - d / 2}px;width:{d}px;height:{d}px;border-radius:50%;overflow:hidden;'
          f'box-shadow:0 0 0 2px var(--text)"><div style="left:0;top:0;width:360px;height:360px;transform:scale({sc});'
          f'transform-origin:0 0;background:var(--bg)">{mini_html}</div></div>')
    if style_idx > 0:
        s += labw("&#8249; " + STYLES[style_idx - 1], -112, cy - 180, 76, 12, "var(--dim)", 600)
    if style_idx < len(STYLES) - 1:
        s += labw(STYLES[style_idx + 1] + " &#8250;", 112, cy - 180, 76, 12, "var(--dim)", 600)
    s += at(70, 272, 104, 42, flex("Cancel", "font-size:16px;font-weight:700"),
            f"border-radius:{pill_r}px;box-shadow:inset 0 0 0 2px var(--line)")
    s += at(186, 272, 104, 42, flex("Apply", "font-size:16px;font-weight:700;color:var(--bg)"),
            f"border-radius:{pill_r}px;background:var(--text)")
    dots = "".join(f'<circle cx="{150 + k * 10}" cy="332" r="{3.4 if k == style_idx else 2.2}" style="fill:{"var(--text)" if k == style_idx else "var(--dim)"}"/>' for k in range(len(STYLES)))
    return svg(dots) + s


def toast(text, sub, font_cls="", r=14):
    return at(70, 130, 220, 62, f'<div style="left:0;top:9px;width:220px;text-align:center;font-size:16px;font-weight:700" class="{font_cls}">{text}</div>'
              f'<div style="left:0;top:34px;width:220px;text-align:center;font-size:13px;color:var(--dim)">{sub}</div>',
              f"border-radius:{r}px;background:var(--surf2);box-shadow:0 6px 24px rgba(0,0,0,.45)")


# ================================================================= v1 NOKTA MATRİS
def dotring(frac, col, r=164, a0=135, a1=405, step=6, size=3.2, track="var(--track)", big=None):
    n = int((a1 - a0) / step) + 1
    lit = round(n * frac)
    s = ""
    for i in range(n):
        x, y = pt(a0 + i * step, r)
        on = i < lit
        rr = (big or size) if (on and i == lit - 1) else size
        s += f'<circle cx="{x:.1f}" cy="{y:.1f}" r="{rr}" style="fill:{col if on else track}"/>'
    return s


def dotrow(n_on, n, x, y, col, gap=9, r=3, track="var(--track)"):
    return "".join(f'<circle cx="{x + i * gap:.1f}" cy="{y}" r="{r}" style="fill:{col if i < n_on else track}"/>' for i in range(n))


def dpage(active, n=7, y=342, col="var(--text)"):
    x0 = 180 - (n - 1) * 5
    return "".join(f'<circle cx="{x0 + i * 10}" cy="{y}" r="{3.4 if i == active else 2.2}" style="fill:{col if i == active else "var(--dim)"}"/>' for i in range(n))


def dbtn(x, y, d, sym, fill=False, col="var(--text)"):
    st = (f"border-radius:50%;background:var(--text);color:var(--bg)" if fill else
          f"border-radius:50%;border:2.5px dotted {col};color:{col}")
    return at(180 + x - d / 2, 180 + y - d / 2, d, d, flex(sym, "font-size:19px"), st)


def v1_home(vol=62, turning=False, art=True, mini=False):
    s = ""
    if art:
        s += f'<div class="half" style="left:0;top:0;width:360px;height:360px;{ART};opacity:.62"></div>'
    s += svg(dotring(vol / 100, "var(--vol)", big=5 if turning else None, track="rgba(255,255,255,.16)" if art else "var(--track)")
             + dpage(1))
    tc = ONART if art else "var(--text)"
    dc = ONART_DIM if art else "var(--dim)"
    s += lab("21:47", 0, -128, 20, dc, 900, cls="doto")
    s += lab(str(vol), 0, -60, 96 if turning else 84, "var(--vol)" if turning else tc, 900, cls="doto", extra="letter-spacing:2px")
    s += lab("VOLUME" if not turning else "VOLUME · TURNING", 0, -8, 12, dc, 700, cls="smono", extra="letter-spacing:3px")
    s += labw(TRACK, 0, 30, 220, 15, tc, 700, cls="smono")
    s += labw(ARTIST, 0, 52, 200, 13, dc, 400, cls="smono")
    s += dbtn(-74, 104, 54, PREV, col=tc) + dbtn(0, 104, 64, PAUSE, fill=True) + dbtn(74, 104, 54, NEXT, col=tc)
    return s


def v1_sleep():
    s = svg(dotring(.62, "var(--vol)", r=168, size=2.2, track="var(--track)"))
    s += lab("VOL 62", -44, -104, 15, "var(--vol)", 900, cls="doto")
    s += at(214, 62, 52, 26, flex('<span class="doto" style="font-size:15px">&#9993;2</span>', "color:var(--onmail)"),
            "border-radius:13px;background:var(--mail)")
    s += lab("21:47", 0, 6, 92, "var(--text)", 900, cls="doto", extra="letter-spacing:3px")
    s += labw("&#9834; " + TRACK, 0, 84, 236, 15, "var(--text)", 700, cls="smono")
    s += labw(ARTIST, 0, 108, 200, 13, "var(--dim)", 400, cls="smono")
    return s


def v1_system():
    vals = [("CPU", 34, "var(--text)"), ("GPU", 69, "var(--text)"), ("RAM", 58, "var(--text)"), ("DSK", 71, "var(--text)")]
    g = ""
    xs = [96, 146, 196, 246]
    for (l, v, c), x in zip(vals, xs):
        for k in range(10):
            on = k < round(v / 10)
            g += f'<circle cx="{x + 9}" cy="{232 - k * 13}" r="4.2" style="fill:{"var(--teal, var(--text))" if False else (c if on else "var(--track)")}"/>'
    s = svg(g + dpage(2))
    s += lab("SYSTEM", 0, -134, 15, "var(--dim)", 700, cls="smono", extra="letter-spacing:4px")
    for (l, v, c), x in zip(vals, xs):
        s += lab(str(v), x + 9 - 180, 72, 24, "var(--text)", 900, cls="doto")
        s += lab(l, x + 9 - 180, 96, 12, "var(--dim)", 700, cls="smono")
    s += lab("&#8595; 12.4 &#8593; 0.8 MB/s", 0, 126, 13, "var(--dim)", 700, cls="smono")
    return s


def v1_inbox():
    s = svg(dpage(4))
    s += lab("INBOX", -18, -128, 24, "var(--text)", 900, cls="doto")
    s += at(226, 40, 34, 24, flex('<span class="doto" style="font-size:15px">2</span>', "color:var(--onmail)"),
            "border-radius:12px;background:var(--mail)")

    def card(y, src, who, body, focus):
        bd = "border:2.5px solid var(--text)" if focus else "border:2px dotted var(--line)"
        return at(46, y, 268, 84,
                  f'<svg style="left:12px;top:13px" width="10" height="10"><circle cx="5" cy="5" r="4.5" style="fill:var(--mail)"/></svg>'
                  f'<div class="smono" style="left:28px;top:8px;font-size:13px;color:var(--dim)">{src}</div>'
                  f'<div class="smono ell" style="left:12px;top:30px;width:244px;font-size:15px;font-weight:700">{who}</div>'
                  f'<div class="smono ell" style="left:12px;top:54px;width:244px;font-size:13px;color:var(--dim)">{body}</div>',
                  f"border-radius:10px;{bd}")
    s += card(88, "Discord · #raid", "Deniz: 5 dk sonra başlıyoruz", "Act 3 boss, herkes hazır mı?", True)
    s += card(182, "Messages", "Annem", "Akşam yemeğe geliyor musun?", False)
    return s


def v1_ask(sel=1):
    s = svg(dotring(1, "var(--claude)", r=166, size=2.4, step=4, a0=0, a1=356))
    s += lab("CLAUDE ASKS", 0, -126, 20, "var(--claude)", 900, cls="doto")
    s += labw("knobpilot", 0, -98, 220, 13, "var(--dim)", 700, cls="smono")
    s += labw(ASK_TOOL, 0, -74, 250, 15, "var(--text)", 700, cls="smono")
    s += at(48, 124, 264, 76, f'<div class="smono" style="left:0;top:0;width:264px;font-size:13px;line-height:19px;color:var(--text);'
            f'display:-webkit-box;-webkit-line-clamp:4;-webkit-box-orient:vertical;overflow:hidden;opacity:.85">{ASK_DETAIL}</div>')
    opts = [("DENY", "var(--bad)"), ("ALLOW", "var(--good)"), ("TERM", "var(--dim)")]
    for k, (o, c) in enumerate(opts):
        x = 52 + k * 88
        on = k == sel
        st = (f"border-radius:22px;background:{c};color:var(--ongood)" if on else f"border-radius:22px;border:2.5px dotted {c};color:{c}")
        s += at(x, 216, 80, 46, flex(f'<span class="doto" style="font-size:17px">{o}</span>'), st)
    s += lab("turn = choose · tap = confirm", 0, 108, 12, "var(--dim)", 400, cls="smono")
    return s


def v1_game(fps=75, vol=62, turning=False):
    s = at(0, 0, 360, 182, "", "background:var(--gametop)") + at(0, 182, 360, 178, "", "background:var(--surf)")
    g = ""
    for k, (l, v) in enumerate((("CPU", 34), ("GPU", 69), ("RAM", 58))):
        g += dotrow(round(v / 10), 10, 150, 128 + k * 16, "var(--text)", gap=10, r=3.2)
    # volume: dots on the lower arc
    g += dotring(vol / 100, "var(--vol)", r=166, a0=160, a1=20 + 360 - 360, step=-7) if False else ""
    n = 21
    for i in range(n):
        a = 160 - i * 7
        x, y = pt(a, 166)
        on = i < round(n * vol / 100)
        g += f'<circle cx="{x:.1f}" cy="{y:.1f}" r="{4.4 if (turning and on) else 3.4}" style="fill:{"var(--vol)" if on else "var(--track)"}"/>'
    g += f'<line x1="0" y1="182" x2="360" y2="182" style="stroke:var(--game);stroke-width:2;stroke-dasharray:2 6"/>'
    s += svg(g)
    s += lab("bg3_dx11", -40, -142, 14, "var(--gamehi)", 700, cls="smono")
    s += at(212, 28, 46, 24, flex('<span class="doto" style="font-size:14px">&#9993;2</span>', "color:var(--onmail)"),
            "border-radius:12px;background:var(--mail)")
    s += lab(str(fps), -48, -94, 72, fpsc(fps), 900, cls="doto")
    s += lab("FPS", 50, -98, 15, "var(--dim)", 700, cls="smono") + lab(f"{1000 / fps:.1f} ms", 58, -78, 13, "var(--dim)", 400, cls="smono")
    for k, l in enumerate(("CPU 34", "GPU 69", "RAM 58")):
        s += lab(l, -76, -52 + k * 16, 12, "var(--dim)", 700, cls="smono")
    s += labw(TRACK, 0, 30, 220, 14, "var(--text)", 700, cls="smono")
    s += labw(ARTIST, 0, 50, 190, 12, "var(--dim)", 400, cls="smono")
    s += dbtn(-62, 98, 48, PREV) + dbtn(0, 98, 56, PAUSE, fill=True) + dbtn(62, 98, 48, NEXT)
    s += lab(f"VOL {vol}", 0, 140, 15 if turning else 13, "var(--vol)", 900, cls="doto")
    return s


# ================================================================= v2 DÖNER SKALA (tuner)
def scale_band(value, lo=0, hi=100, k=2.4, label_every=10, tick_every=2, col="var(--vol)", show=50, r_out=176,
               labels=None, unit=""):
    """Ring scale that rotates under a fixed pointer at 12 o'clock. Only values within +-show are drawn."""
    g = f'<circle cx="180" cy="180" r="{r_out - 20}" style="fill:none;stroke:var(--line);stroke-width:1"/>'
    for u in range(lo, hi + 1, tick_every):
        if abs(u - value) > show: continue
        a = -90 + (u - value) * k
        major = u % label_every == 0
        r0 = r_out - (14 if major else 7)
        x0, y0 = pt(a, r0); x1, y1 = pt(a, r_out - 2)
        past = u <= value
        g += (f'<line x1="{x0:.1f}" y1="{y0:.1f}" x2="{x1:.1f}" y2="{y1:.1f}" style="stroke:{col if past else "var(--dim)"};'
              f'stroke-width:{2.4 if major else 1.4}"/>')
        if major and abs(u - value) > 3:
            tx, ty = pt(a, r_out - 27)
            g += (f'<text x="{tx:.1f}" y="{ty:.1f}" transform="rotate({a + 90:.1f} {tx:.1f} {ty:.1f})" text-anchor="middle" '
                  f'dominant-baseline="middle" class="grot" style="fill:var(--dim);font-size:11px;font-weight:600">{u}</text>')
    return g


def pointer(text, col="var(--vol)", on="var(--onvol)", w=58):
    return at(180 - w / 2, 6, w, 30, flex(f'<span class="grot" style="font-size:18px;font-weight:700">{text}</span>', f"color:{on}"),
              f"border-radius:0 0 12px 12px;background:{col}") + \
        svg(f'<path d="M172,36 L188,36 L180,46 Z" style="fill:{col}"/>')


def pages_arc(active, col="var(--text)"):
    names = ["THEME", "HOME", "SYSTEM", "KEYS", "INBOX", "CLAUDE", "BATT"]
    g = ""
    for off in (-1, 0, 1):
        i = active + off
        if not 0 <= i < len(names): continue
        g += curved(names[i], 162, 90 - off * 34, 11 if off else 12, col if off == 0 else "var(--dim)", "grot", False, 700, 2)
    return g


def v2_home(vol=62, turning=False):
    s = svg(scale_band(vol, show=50) + pages_arc(1))
    s += pointer(str(vol) if not turning else str(vol), w=64 if turning else 56)
    if turning:
        s += f'<div style="left:124px;top:80px;width:112px;height:112px;border-radius:50%;{ART};opacity:.3"></div>'
        s += lab(str(vol), 0, -50, 68, "var(--vol)", 700, cls="grot")
        s += lab("VOLUME", 0, -8, 12, "var(--dim)", 700, cls="grot", extra="letter-spacing:3px")
    else:
        s += f'<div style="left:124px;top:80px;width:112px;height:112px;border-radius:50%;{ART};box-shadow:0 0 0 4px var(--surf)"></div>'
        s += f'<div style="left:173px;top:129px;width:14px;height:14px;border-radius:50%;background:var(--bg)"></div>'
        s += lab("21:47", 0, -122, 13, "var(--dim)", 600, cls="grot")
    s += labw(TRACK, 0, 38, 200, 15, "var(--text)", 700, cls="grot")
    s += labw(ARTIST, 0, 58, 180, 13, "var(--dim)", 500, cls="grot")
    for x, sym, main in ((-58, PREV, False), (0, PAUSE, True), (58, NEXT, False)):
        s += at(180 + x - 25, 274 - 21, 50, 42, flex(sym, f"font-size:17px;color:{'var(--bg)' if main else 'var(--text)'}"),
                f"border-radius:12px;background:{'var(--text)' if main else 'var(--surf2)'}")
    return s


def v2_sleep():
    # hour scale rotates; 21:47 under the pointer
    g = f'<circle cx="180" cy="180" r="156" style="fill:none;stroke:var(--line);stroke-width:1"/>'
    now = 21 + 47 / 60
    for q in range(0, 24 * 4 + 1):
        h = q / 4
        d = h - now
        if abs(d) > 3.2: continue
        a = -90 + d * 40
        major = q % 4 == 0
        x0, y0 = pt(a, 176 - (14 if major else 6)); x1, y1 = pt(a, 174)
        g += f'<line x1="{x0:.1f}" y1="{y0:.1f}" x2="{x1:.1f}" y2="{y1:.1f}" style="stroke:var(--dim);stroke-width:{2.2 if major else 1.2}"/>'
        if major:
            tx, ty = pt(a, 149)
            g += (f'<text x="{tx:.1f}" y="{ty:.1f}" transform="rotate({a + 90:.1f} {tx:.1f} {ty:.1f})" text-anchor="middle" '
                  f'dominant-baseline="middle" class="grot" style="fill:var(--dim);font-size:12px;font-weight:600">{int(h) % 24:02d}</text>')
    g += curved("VOL 62 · ✉ 2 NEW", 162, 90, 12, "var(--vol)", "grot", False, 700, 2)
    s = svg(g) + svg('<path d="M172,8 L188,8 L180,20 Z" style="fill:var(--text)"/>')
    s += lab("21:47", 0, -6, 76, "var(--text)", 600, cls="grot")
    s += labw("&#9834; " + TRACK, 0, 58, 230, 15, "var(--text)", 600, cls="grot")
    s += labw(ARTIST, 0, 80, 190, 13, "var(--dim)", 500, cls="grot")
    return s


def v2_system():
    s = svg(scale_band(80, show=50, col="var(--text)") + pages_arc(2))
    s += pointer("&#9788; 80", col="var(--text)", on="var(--bg)", w=70)
    rows = [("CPU", 34), ("GPU", 69), ("RAM", 58), ("DISK", 71)]
    for k, (l, v) in enumerate(rows):
        x = 84 if k % 2 == 0 else 196
        y = 92 + (k // 2) * 84
        s += at(x, y, 80, 70,
                f'<div class="grot" style="left:0;top:0;font-size:12px;font-weight:700;color:var(--dim);letter-spacing:2px">{l}</div>'
                f'<div class="grot" style="left:0;top:14px;font-size:36px;font-weight:700">{v}<span class="s" style="font-size:16px;color:var(--dim)">%</span></div>'
                f'<div style="left:0;top:60px;width:76px;height:4px;background:var(--track)"></div>'
                f'<div style="left:0;top:60px;width:{76 * v / 100:.0f}px;height:4px;background:var(--text)"></div>')
    s += lab("&#8595; 12.4  &#8593; 0.8 MB/s", 0, 92, 13, "var(--dim)", 600, cls="grot")
    return s


def v2_inbox():
    g = f'<circle cx="180" cy="180" r="156" style="fill:none;stroke:var(--line);stroke-width:1"/>'
    for k, lbl in enumerate(("1", "2")):
        a = -90 + k * 26
        x0, y0 = pt(a, 162); x1, y1 = pt(a, 174)
        g += f'<line x1="{x0:.1f}" y1="{y0:.1f}" x2="{x1:.1f}" y2="{y1:.1f}" style="stroke:{"var(--mail)" if k == 0 else "var(--dim)"};stroke-width:3"/>'
    g += pages_arc(4)
    s = svg(g) + pointer("1/2", col="var(--mail)", on="var(--onmail)", w=56)
    s += lab("Inbox", -22, -106, 22, "var(--text)", 700, cls="grot") + lab("2 new", 46, -105, 13, "var(--mail)", 700, cls="grot")

    def item(y, src, who, body, focus):
        return at(52, y, 256, 78,
                  (f'<div style="left:0;top:0;width:4px;height:78px;background:var(--mail);border-radius:2px"></div>' if focus else "")
                  + f'<div class="grot" style="left:14px;top:2px;font-size:12px;color:var(--dim);font-weight:600;letter-spacing:1px">{src}</div>'
                  f'<div class="grot ell" style="left:14px;top:22px;width:240px;font-size:16px;font-weight:700">{who}</div>'
                  f'<div class="grot ell" style="left:14px;top:46px;width:240px;font-size:14px;color:var(--dim)">{body}</div>',
                  "" if focus else "opacity:.7")
    s += item(98, "DISCORD · #RAID", "Deniz: 5 dk sonra başlıyoruz", "Act 3 boss, herkes hazır mı?", True)
    s += item(188, "MESSAGES", "Annem", "Akşam yemeğe geliyor musun?", False)
    return s


def v2_ask(sel=1):
    g = f'<circle cx="180" cy="180" r="150" style="fill:none;stroke:var(--line);stroke-width:1"/>'
    opts = [("DENY", "var(--bad)"), ("ALLOW", "var(--good)"), ("TERMINAL", "var(--dim)")]
    for k, (o, c) in enumerate(opts):
        a = -90 + (k - sel) * 44
        on = k == sel
        g += curved(o, 158, a, 16 if on else 13, c if not on else "var(--ongood)", "grot", True, 700, 2)
    s = at(124, 2, 112, 36, "", "border-radius:0 0 18px 18px;background:var(--good)")
    s += svg(g) + svg('<path d="M172,38 L188,38 L180,48 Z" style="fill:var(--good)"/>')
    s += lab("Claude asks · knobpilot", 0, -100, 14, "var(--claude)", 700, cls="grot")
    s += labw(ASK_TOOL, 0, -76, 250, 15, "var(--text)", 700, cls="grot")
    s += at(56, 118, 248, 80, f'<div class="grot" style="left:0;top:0;width:248px;font-size:14px;line-height:20px;'
            f'display:-webkit-box;-webkit-line-clamp:4;-webkit-box-orient:vertical;overflow:hidden;color:var(--text);opacity:.85">{ASK_DETAIL}</div>')
    s += at(110, 222, 140, 44, flex('<span class="grot" style="font-size:16px;font-weight:700">&#10003; Allow</span>', "color:var(--ongood)"),
            "border-radius:12px;background:var(--good)")
    s += lab("turn the dial · tap to confirm", 0, 112, 12, "var(--dim)", 600, cls="grot")
    return s


def v2_game(fps=75, vol=62, turning=False):
    s = at(0, 0, 360, 360, "", "background:var(--gametop)")
    s += svg(scale_band(vol, show=50) + curved("bg3_dx11 · ↓ PAGES", 162, 90, 12, "var(--gamehi)", "grot", False, 700, 2))
    s += pointer(str(vol), w=64 if turning else 56)
    s += lab(str(fps), 0, -66, 84, fpsc(fps), 700, cls="grot")
    s += lab(f"FPS · {1000 / fps:.1f} ms", 0, -14, 13, "var(--dim)", 700, cls="grot", extra="letter-spacing:1px")
    for k, (l, v) in enumerate((("CPU", 34), ("GPU", 69), ("RAM", 58))):
        x = 92 + k * 64
        s += at(x, 194, 56, 34, f'<div class="grot" style="left:0;top:0;width:56px;text-align:center;font-size:11px;color:var(--dim);font-weight:700">{l}</div>'
                f'<div class="grot" style="left:0;top:12px;width:56px;text-align:center;font-size:17px;font-weight:700">{v}</div>')
    s += labw("&#9834; " + TRACK, 0, 76, 220, 14, "var(--text)", 600, cls="grot")
    s += at(146, 268, 68, 34, flex('<span class="s" style="font-size:13px">&#9993; 2</span>', "color:var(--onmail);font-weight:700"),
            "border-radius:10px;background:var(--mail)")
    return s


# ================================================================= v3 MANŞET (headline)
def rule(y, x0=0, x1=360, w=1.5, col="var(--line)"): return at(x0, y, x1 - x0, w, "", f"background:{col}")


def v3_home(vol=62, turning=False, art=True):
    s = rule(66) + rule(236) + rule(290)
    s += at(74, 42, 120, 20, '<span class="s barlow" style="font-size:14px;font-weight:700;letter-spacing:2px">HOME</span>')
    s += at(240, 40, 70, 20, '<span class="s barlow" style="font-size:14px;font-weight:600;color:var(--dim)">21:47</span>')
    if art and not turning:
        s += at(214, 78, 98, 98, "", ART)
    nx = 46
    s += at(nx, 64, 180, 150, f'<span class="s cond" style="font-size:150px;letter-spacing:-4px;color:{"var(--vol)" if turning else "var(--text)"}">{vol}</span>')
    s += at(nx + 2, 196, 160, 18, '<span class="s barlow" style="font-size:13px;font-weight:700;color:var(--dim);letter-spacing:2px">VOLUME %</span>')
    if turning:
        s += at(214, 96, 100, 80, '<span class="s barlow" style="font-size:15px;font-weight:600;color:var(--dim);line-height:1.3">turn to<br>set volume</span>')
    # volume bar
    s += at(20, 220, 320, 8 if not turning else 14, "", "background:var(--track)")
    s += at(20, 220, 320 * vol / 100, 8 if not turning else 14, "", "background:var(--vol)")
    s += at(46, 244, 268, 22, f'<span class="s barlow ell" style="display:block;width:268px;font-size:19px;font-weight:700">{TRACK}</span>')
    s += at(46, 266, 240, 20, f'<span class="s barlow ell" style="display:block;width:240px;font-size:14px;font-weight:500;color:var(--dim)">{ARTIST}</span>')
    for k, (w, main) in enumerate((("PREV", False), ("PAUSE", True), ("NEXT", False))):
        x = 52 + k * 88
        s += at(x, 296, 80, 40, flex(f'<span class="barlow" style="font-size:15px;font-weight:700;letter-spacing:2px">{w}</span>',
                                     f"color:{'var(--bg)' if main else 'var(--text)'}"),
                f"background:{'var(--text)' if main else 'transparent'}")
        if k: s += at(x - 4, 300, 1.5, 32, "", "background:var(--line)")
    return s


def v3_sleep():
    s = rule(110) + rule(240)
    s += at(70, 82, 220, 22, '<span class="s barlow" style="font-size:14px;font-weight:700;color:var(--vol);letter-spacing:2px">VOL 62</span>'
            '<span class="s barlow" style="position:absolute;left:150px;font-size:14px;font-weight:700;color:var(--mail);letter-spacing:2px">2 NEW</span>')
    s += at(30, 116, 300, 120, '<span class="s cond" style="display:block;text-align:center;font-size:128px;letter-spacing:-3px">21:47</span>')
    s += at(54, 250, 252, 22, f'<span class="s barlow ell" style="display:block;width:252px;text-align:center;font-size:17px;font-weight:700">{TRACK}</span>')
    s += at(70, 274, 220, 20, f'<span class="s barlow ell" style="display:block;width:220px;text-align:center;font-size:14px;color:var(--dim)">{ARTIST}</span>')
    return s


def v3_system():
    s = at(74, 42, 200, 20, '<span class="s barlow" style="font-size:14px;font-weight:700;letter-spacing:2px">SYSTEM</span>') + rule(66)
    rows = [("CPU", 34), ("GPU", 69), ("RAM", 58), ("DISK", 71)]
    for k, (l, v) in enumerate(rows):
        y = 72 + k * 56
        s += at(40, y + 8, 120, 40, f'<span class="s barlow" style="font-size:16px;font-weight:700;letter-spacing:2px;color:var(--dim)">{l}</span>')
        s += at(196, y - 2, 124, 54, f'<span class="s cond" style="display:block;text-align:right;width:124px;font-size:54px">{v}</span>')
        s += at(40, y + 34, 150 * v / 100, 6, "", "background:var(--text)") + at(40 + 150 * v / 100, y + 34, 150 - 150 * v / 100, 6, "", "background:var(--track)")
        s += rule(y + 54)
    s += at(80, 306, 200, 20, '<span class="s barlow" style="display:block;text-align:center;width:200px;font-size:13px;font-weight:600;color:var(--dim)">&#8595; 12.4 &#8593; 0.8 MB/s</span>')
    return s


def v3_inbox():
    s = at(74, 42, 200, 20, '<span class="s barlow" style="font-size:14px;font-weight:700;letter-spacing:2px">INBOX</span>'
            '<span class="s barlow" style="position:absolute;left:70px;font-size:14px;font-weight:700;color:var(--mail);letter-spacing:2px">2 NEW</span>') + rule(66)

    def item(y, src, who, body, unread, focus):
        return (at(30, y, 8, 74, "", "background:var(--mail)" if unread else "")
                + at(48, y, 270, 76,
                     f'<div class="barlow" style="left:0;top:0;font-size:12px;font-weight:700;letter-spacing:2px;color:var(--dim)">{src}</div>'
                     f'<div class="cond ell" style="left:0;top:18px;width:268px;font-size:30px;font-weight:800;line-height:1">{who}</div>'
                     f'<div class="barlow ell" style="left:0;top:52px;width:260px;font-size:15px;font-weight:500">{body}</div>')
                + (at(30, y - 6, 300, 3, "", "background:var(--text)") if focus else "") + rule(y + 84))
    s += item(80, "DISCORD · #RAID", "Deniz: 5 dk sonra başlıyoruz", "Act 3 boss, herkes hazır mı?", True, True)
    s += item(172, "MESSAGES", "Annem", "Akşam yemeğe geliyor musun?", True, False)
    return s


def v3_ask(sel=1):
    s = at(0, 30, 360, 46, "", "background:var(--claude)")
    s += at(60, 40, 240, 28, f'<span class="s barlow" style="display:block;text-align:center;width:240px;font-size:16px;font-weight:700;letter-spacing:3px;color:var(--onclaude)">CLAUDE ASKS</span>')
    s += at(36, 84, 288, 18, '<span class="s barlow" style="font-size:13px;font-weight:700;color:var(--dim);letter-spacing:1px">KNOBPILOT</span>')
    s += at(36, 102, 288, 30, f'<span class="s cond ell" style="display:block;width:288px;font-size:26px">{ASK_TOOL}</span>')
    s += at(36, 134, 288, 60, f'<div class="barlow" style="left:0;top:0;width:288px;font-size:14px;line-height:19px;font-weight:500;'
            f'display:-webkit-box;-webkit-line-clamp:3;-webkit-box-orient:vertical;overflow:hidden">{ASK_DETAIL}</div>')
    opts = [("DENY", "var(--bad)"), ("ALLOW", "var(--good)"), ("TERMINAL", "var(--dim)")]
    for k, (o, c) in enumerate(opts):
        y = 202 + k * 40
        on = k == sel
        s += rule(y)
        s += at(0, y + 1.5, 360, 38, "", f"background:{c}" if on else "")
        s += at(70, y + 1.5, 220, 38, flex(f'<span class="barlow" style="font-size:17px;font-weight:700;letter-spacing:3px">{o}{"  ←" if on else ""}</span>',
                                          f"color:{'var(--ongood)' if on else c};justify-content:flex-start"))
    s += rule(322)
    return s


def v3_game(fps=75, vol=62, turning=False):
    s = at(0, 0, 360, 182, "", "background:var(--gametop)") + at(0, 182, 360, 178, "", "background:var(--surf)")
    s += at(0, 181, 360, 3, "", "background:var(--game)")
    s += at(70, 34, 220, 20, '<span class="s barlow" style="font-size:14px;font-weight:700;letter-spacing:2px;color:var(--gamehi)">BG3_DX11</span>'
            '<span class="s barlow" style="position:absolute;left:156px;font-size:14px;font-weight:700;color:var(--mail)">&#9993; 2</span>')
    s += at(40, 52, 160, 116, f'<span class="s cond" style="font-size:116px;letter-spacing:-3px;color:{fpsc(fps)}">{fps}</span>')
    s += at(178, 66, 80, 40, f'<span class="s barlow" style="font-size:15px;font-weight:700;color:var(--dim);line-height:1.2">FPS<br>{1000 / fps:.1f} ms</span>')
    for k, (l, v) in enumerate((("CPU", 34), ("GPU", 69), ("RAM", 58))):
        y = 112 + k * 20
        s += at(186, y, 120, 18, f'<span class="s barlow" style="font-size:13px;font-weight:700;color:var(--dim)">{l}</span>'
                f'<span class="s barlow" style="position:absolute;left:44px;font-size:13px;font-weight:700">{v}%</span>')
    s += at(46, 194, 268, 22, f'<span class="s barlow ell" style="display:block;width:268px;font-size:18px;font-weight:700">{TRACK}</span>')
    s += at(46, 218, 240, 18, f'<span class="s barlow ell" style="display:block;width:240px;font-size:14px;color:var(--dim)">{ARTIST}</span>')
    s += at(20, 246, 320, 14 if turning else 8, "", "background:var(--track)") + at(20, 246, 320 * vol / 100, 14 if turning else 8, "", "background:var(--vol)")
    s += at(46, 264, 200, 20, f'<span class="s barlow" style="font-size:14px;font-weight:700;color:var(--vol);letter-spacing:2px">VOL {vol}</span>')
    for k, (w, main) in enumerate((("PREV", False), ("PAUSE", True), ("NEXT", False))):
        x = 60 + k * 82
        s += at(x, 292, 76, 36, flex(f'<span class="barlow" style="font-size:14px;font-weight:700;letter-spacing:2px">{w}</span>',
                                     f"color:{'var(--bg)' if main else 'var(--text)'}"), f"background:{'var(--text)' if main else 'transparent'}")
    return s


# ================================================================= v4 BENTO
G = 6


def tile(x, y, w, h, inner="", bg="var(--surf)", r=18, extra=""):
    return at(x, y, w, h, inner, f"border-radius:{r}px;background:{bg};overflow:hidden;{extra}")


def tl(text, x, y, size, color="var(--text)", weight=800, extra=""):
    return f'<div class="nun" style="left:{x}px;top:{y}px;font-size:{size}px;font-weight:{weight};color:{color};line-height:1;{extra}">{text}</div>'


def v4_home(vol=62, turning=False):
    s = ""
    if turning:
        s += tile(28, 36, 304, 122, tl(str(vol), 112, 14, 88, "var(--onvol)", 900) + tl("VOLUME", 116, 100, 12, "var(--onvol)", 800, "letter-spacing:2px;opacity:.75")
                  + f'<div style="left:24px;top:104px;width:60px;height:6px;border-radius:3px;background:rgba(0,0,0,.2)"></div>', "var(--vol)")
    else:
        s += tile(28, 36, 149, 122, tl(str(vol), 30, 22, 64, "var(--onvol)", 900) + tl("VOLUME", 32, 92, 12, "var(--onvol)", 800, "letter-spacing:2px;opacity:.75"),
                  "var(--vol)")
        s += tile(183, 36, 149, 122, f'<div style="left:0;top:0;width:149px;height:122px;{ART}"></div>'
                  + tl("21:47", 24, 92, 14, ONART, 800, "text-shadow:0 1px 3px #000"))
    s += tile(18, 164, 324, 66, f'<div class="nun ell" style="left:30px;top:10px;width:264px;font-size:17px;font-weight:800">{TRACK}</div>'
              f'<div class="nun ell" style="left:30px;top:36px;width:240px;font-size:14px;font-weight:600;color:var(--dim)">{ARTIST}</div>')
    for k, (sym, main) in enumerate(((PREV, False), (PAUSE, True), (NEXT, False))):
        x = 40 + k * (88 + G)
        s += tile(x, 236, 88, 72, flex(sym, f"font-size:22px;color:{'var(--bg)' if main else 'var(--text)'}"),
                  "var(--text)" if main else "var(--surf2)")
    s += at(150, 318, 60, 10, f'<span class="s" style="display:flex;gap:5px;justify-content:center">' + "".join(
        f'<i class="s" style="display:block;width:{16 if i == 1 else 6}px;height:6px;border-radius:3px;background:{"var(--text)" if i == 1 else "var(--dim)"}"></i>' for i in range(7)) + "</span>")
    return s


def v4_sleep():
    s = tile(28, 60, 304, 140, tl("21:47", 48, 26, 84, "var(--text)", 900), "var(--surf)")
    s += tile(28, 206, 200, 66, f'<div class="nun ell" style="left:20px;top:12px;width:170px;font-size:15px;font-weight:800">&#9834; {TRACK}</div>'
              f'<div class="nun ell" style="left:20px;top:38px;width:170px;font-size:13px;font-weight:600;color:var(--dim)">{ARTIST}</div>')
    s += tile(234, 206, 98, 30, flex('<span class="nun" style="font-size:14px;font-weight:900">VOL 62</span>', "color:var(--onvol)"), "var(--vol)", 12)
    s += tile(234, 242, 98, 30, flex('<span class="nun" style="font-size:14px;font-weight:900">&#9993; 2</span>', "color:var(--onmail)"), "var(--mail)", 12)
    return s


def v4_system():
    s = ""
    vals = [("CPU", 34), ("GPU", 69), ("RAM", 58), ("DISK", 71)]
    for k, (l, v) in enumerate(vals):
        x = 40 if k % 2 == 0 else 183
        y = 40 + (k // 2) * 126
        w, h = 137, 120
        fill = f'<div style="left:0;top:{h - h * v / 100:.0f}px;width:{w}px;height:{h * v / 100:.0f}px;background:var(--surf2)"></div>'
        s += tile(x, y, w, h, fill + tl(l, 18 if k % 2 == 0 else 20, 18, 13, "var(--dim)", 800, "letter-spacing:2px")
                  + tl(f'{v}<span class="s" style="font-size:20px;color:var(--dim)">%</span>', 18 if k % 2 == 0 else 20, 50, 44, "var(--text)", 900))
    s += tile(70, 298, 220, 36, flex('<span class="nun" style="font-size:13px;font-weight:800">&#8595; 12.4 &#8593; 0.8 MB/s</span>', "color:var(--dim)"), r=12)
    return s


def v4_inbox():
    s = tile(98, 32, 164, 42, flex('<span class="nun" style="font-size:18px;font-weight:900">Inbox</span>'
                                    '<span class="nun" style="margin-left:8px;font-size:13px;font-weight:900;color:var(--onmail);background:var(--mail);border-radius:9px;padding:1px 8px">2</span>'), r=21)

    def item(y, src, who, body, focus):
        return tile(28, y, 304, 98,
                    f'<div style="left:0;top:0;width:8px;height:98px;background:var(--mail)"></div>'
                    f'<div class="nun" style="left:24px;top:12px;font-size:13px;font-weight:800;color:var(--dim)">{src}</div>'
                    f'<div class="nun ell" style="left:24px;top:34px;width:260px;font-size:18px;font-weight:900">{who}</div>'
                    f'<div class="nun ell" style="left:24px;top:64px;width:250px;font-size:14px;font-weight:600;color:var(--dim)">{body}</div>',
                    "var(--surf2)" if focus else "var(--surf)", extra="box-shadow:inset 0 0 0 2.5px var(--text)" if focus else "")
    s += item(80, "Discord · #raid", "Deniz: 5 dk sonra başlıyoruz", "Act 3 boss, herkes hazır mı?", True)
    s += item(184, "Messages", "Annem", "Akşam yemeğe geliyor musun?", False)
    return s


def v4_ask(sel=1):
    s = tile(64, 26, 232, 48, flex('<span class="nun" style="font-size:15px;font-weight:900">Claude asks · knobpilot</span>', "color:var(--onclaude)"),
             "var(--claude)", 24)
    s += tile(22, 80, 316, 132, f'<div class="nun ell" style="left:28px;top:14px;width:260px;font-size:15px;font-weight:900">{ASK_TOOL}</div>'
              f'<div class="nun" style="left:28px;top:38px;width:262px;font-size:13px;line-height:18px;font-weight:600;color:var(--text);opacity:.85;'
              f'display:-webkit-box;-webkit-line-clamp:4;-webkit-box-orient:vertical;overflow:hidden">{ASK_DETAIL}</div>')
    opts = [("Deny", "var(--bad)", "&#10005;"), ("Allow", "var(--good)", "&#10003;"), ("Terminal", "var(--dim)", "&gt;_")]
    xs = [(36, 90), (132, 96), (234, 90)]
    for k, ((o, c, ic), (x, w)) in enumerate(zip(opts, xs)):
        on = k == sel
        inner = (f'<div class="nun" style="left:0;top:12px;width:{w}px;text-align:center;font-size:20px;font-weight:900">{ic}</div>'
                 f'<div class="nun" style="left:0;top:40px;width:{w}px;text-align:center;font-size:14px;font-weight:900">{o}</div>')
        s += tile(x, 218, w, 70, inner, c if on else "var(--surf)", 18,
                  f"color:{'var(--ongood)' if on else c};" + ("" if on else f"box-shadow:inset 0 0 0 2px {c}"))
    s += lab("tap a tile · or turn + tap", 0, 130, 12, "var(--dim)", 700, cls="nun")
    return s


def v4_game(fps=75, vol=62, turning=False):
    s = at(0, 0, 360, 360, "", "background:var(--gametop)")
    on = "var(--ongood)" if fps >= 60 else "#fff"
    s += tile(46, 52, 160, 116, tl(str(fps), 20, 14, 70, on, 900) + tl(f"FPS · {1000 / fps:.1f} ms", 22, 88, 13, on, 800, "opacity:.85"), fpsc(fps))
    for k, (l, v) in enumerate((("CPU", 34), ("GPU", 69), ("RAM", 58))):
        s += tile(212, 52 + k * 40, 94, 36, tl(l, 12, 12, 11, "var(--dim)", 800) + tl(f"{v}%", 46, 10, 16, "var(--text)", 900), r=10)
    s += at(40, 174, 280, 18, flex('<span class="nun" style="font-size:12px;font-weight:900;letter-spacing:2px">BG3_DX11 · &#9993; 2</span>', "color:var(--gamehi)"))
    s += tile(26, 196, 308, 54, f'<div class="nun ell" style="left:24px;top:9px;width:262px;font-size:15px;font-weight:800">{TRACK}</div>'
              f'<div class="nun ell" style="left:24px;top:30px;width:220px;font-size:13px;font-weight:600;color:var(--dim)">{ARTIST}</div>')
    if turning:
        s += tile(56, 256, 248, 50, tl(f"VOL {vol}", 18, 16, 18, "var(--onvol)", 900)
                  + f'<div style="left:110px;top:21px;width:118px;height:8px;border-radius:4px;background:rgba(0,0,0,.2)"></div>'
                  f'<div style="left:110px;top:21px;width:{118 * vol / 100:.0f}px;height:8px;border-radius:4px;background:var(--onvol);opacity:.6"></div>', "var(--vol)")
    else:
        s += tile(56, 256, 104, 50, tl(f"VOL {vol}", 16, 16, 17, "var(--onvol)", 900), "var(--vol)")
        for k, (sym, main) in enumerate(((PREV, False), (PAUSE, True), (NEXT, False))):
            s += tile(166 + k * 46, 256, 40, 50, flex(sym, f"font-size:15px;color:{'var(--bg)' if main else 'var(--text)'}"),
                      "var(--text)" if main else "var(--surf2)", 12)
    return s


# ================================================================= ROUND 2 (overrides the round-1 drawings above)
STYLES = ["Halo", "Dot Matrix", "Tuner", "Headline", "Bento", "Hi-Fi", "Orbit"]
OPTS = [("ALLOW", "var(--good)", "var(--ongood)"), ("TERMINAL", "var(--dim)", "var(--bg)"), ("DENY", "var(--bad)", "#fff")]
STATE = "&#9654; playing"


def ask_body(x, y, w, tool_size=13, body_size=13, lh=18, lines=3, body_cls="", color="var(--text)"):
    """Tool name in mono on up to 2 lines (never cut mid-request), body clamped with a scroll bar + 'swipe up' hint."""
    return at(x, y, w, 40 + lines * lh + 20,
              f'<div class="smono" style="left:0;top:0;width:{w - 8}px;font-size:{tool_size}px;line-height:{tool_size + 4}px;font-weight:700;'
              f'word-break:break-all;color:{color}">{ASK_TOOL}</div>'
              f'<div class="{body_cls}" style="left:0;top:42px;width:{w - 12}px;font-size:{body_size}px;line-height:{lh}px;color:{color};opacity:.9;'
              f'display:-webkit-box;-webkit-line-clamp:{lines};-webkit-box-orient:vertical;overflow:hidden">{ASK_DETAIL}</div>'
              f'<div style="left:{w - 4}px;top:42px;width:3px;height:{lines * lh}px;border-radius:2px;background:var(--track)"></div>'
              f'<div style="left:{w - 4}px;top:42px;width:3px;height:{lines * lh // 3}px;border-radius:2px;background:{color}"></div>'
              f'<div class="{body_cls}" style="left:0;top:{44 + lines * lh}px;width:{w}px;text-align:center;font-size:13px;color:var(--dim)">swipe &#8593; for more · 1/3</div>')


def toast(text, sub="", font_cls="", r=14):
    return ('<div class="ovl">' + at(80, 34, 200, 34, flex(f'<span class="{"smono" if font_cls == "doto" else font_cls}" style="font-size:{13 if font_cls == "doto" else 14}px;font-weight:700;white-space:nowrap">&#10003; {text} applied</span>'),
              "border-radius:17px;background:var(--surf2);box-shadow:0 6px 20px rgba(0,0,0,.45)") + '</div>')


# ---------- v1 Dot Matrix r2: new layout (cover band on top, horizontal dot meter, no ring)
def dmeter(vol, y, col="var(--vol)", n=24, gap=10, r=3.4):
    x0 = 180 - (n - 1) * gap / 2
    lit = round(n * vol / 100)
    return "".join(f'<circle cx="{x0 + i * gap:.1f}" cy="{y + k * 10}" r="{r}" style="fill:{col if i < lit else "var(--track)"}"/>'
                   for k in range(2) for i in range(n))


def v1_home(vol=62, turning=False, art=True, mini=False):
    s = ""
    if art:
        s += f'<div class="half" style="left:0;top:0;width:360px;height:140px;{ART}"></div>'
        s += '<div style="left:0;top:60px;width:360px;height:82px;background:linear-gradient(transparent,var(--bg))"></div>'
    tc = "var(--text)"
    s += lab("21:47", -30, -136, 20, ONART if art else "var(--dim)", 900, cls="doto")
    s += at(212, 30, 46, 26, flex('<span class="doto" style="font-size:15px">&#9993;2</span>', "color:var(--onmail)"),
            "border-radius:13px;background:var(--mail)")
    s += lab(str(vol), -58, -22, 80, "var(--vol)" if turning else tc, 900, cls="doto")
    s += lab("VOL", 52, -40, 15, "var(--vol)" if turning else "var(--dim)", 900, cls="doto", extra="letter-spacing:2px")
    s += lab(STATE, 58, -16, 13, "var(--good)", 700, cls="smono")
    s += svg(dmeter(vol, 206, r=4 if turning else 3.4) + dpage(1, y=346))
    s += labw(TRACK, 0, 62, 236, 15, tc, 700, cls="smono")
    s += labw(ARTIST, 0, 84, 210, 13, "var(--dim)", 400, cls="smono")
    s += dbtn(-58, 122, 46, PREV) + dbtn(0, 122, 52, PAUSE, fill=True) + dbtn(58, 122, 46, NEXT)
    return s


def v1_sleep():
    s = svg(dmeter(62, 252, n=18, gap=10, r=2.6))
    s += lab("VOL 62", -44, -104, 16, "var(--vol)", 900, cls="doto")
    s += at(214, 62, 52, 26, flex('<span class="doto" style="font-size:15px">&#9993;2</span>', "color:var(--onmail)"),
            "border-radius:13px;background:var(--mail)")
    s += lab("21:47", 0, -14, 88, "var(--text)", 900, cls="doto", extra="letter-spacing:3px")
    s += lab(STATE, 0, 44, 13, "var(--good)", 700, cls="smono")
    s += labw(TRACK, 0, 112, 236, 15, "var(--text)", 700, cls="smono")
    s += labw(ARTIST, 0, 134, 180, 13, "var(--dim)", 400, cls="smono")
    return s


def v1_system():
    vals = [("CPU", 34), ("GPU", 69), ("RAM", 58), ("DSK", 71)]
    g = ""
    xs = [96, 146, 196, 246]
    for (l, v), x in zip(vals, xs):
        for k in range(10):
            g += f'<circle cx="{x + 9}" cy="{226 - k * 13}" r="4.2" style="fill:{"var(--text)" if k < round(v / 10) else "var(--track)"}"/>'
    s = svg(g + dpage(2))
    s += lab("SYSTEM", 0, -134, 15, "var(--dim)", 700, cls="smono", extra="letter-spacing:4px")
    for (l, v), x in zip(vals, xs):
        s += lab(str(v), x + 9 - 180, 68, 24, "var(--text)", 900, cls="doto")
        s += lab(l, x + 9 - 180, 92, 13, "var(--dim)", 700, cls="smono")
    s += lab("GPU 71&#176;C · &#8595;12.4 &#8593;0.8 MB/s", 0, 122, 13, "var(--dim)", 700, cls="smono")
    return s


def v1_ask(sel=0):
    s = svg(dotring(1, "var(--claude)", r=166, size=2.4, step=4, a0=0, a1=356))
    s += lab("CLAUDE ASKS", 0, -128, 20, "var(--claude)", 900, cls="doto")
    s += labw("project: knobpilot", 0, -104, 220, 13, "var(--text)", 700, cls="smono")
    s += ask_body(46, 86, 270, body_cls="smono")
    for k, (o, c, on_c) in enumerate(OPTS):
        x = 44 + k * 92
        on = k == sel
        st = (f"border-radius:22px;background:{c};color:{on_c}" if on else f"border-radius:22px;border:2.5px dotted {c};color:{c}")
        s += at(x, 240, 88, 44, flex(f'<span class="doto" style="font-size:{16 if o != "TERMINAL" else 13}px">{o}</span>'), st)
    s += lab("tap = confirm", 0, 120, 13, "var(--dim)", 400, cls="smono")
    return s


def v1_game(fps=75, vol=62, turning=False):
    s = at(0, 0, 360, 182, "", "background:var(--gametop)") + at(0, 182, 360, 178, "", "background:var(--surf)")
    g = ""
    for k, (l, v) in enumerate((("CPU", 34), ("GPU", 69), ("RAM", 58))):
        g += dotrow(round(v / 10), 10, 168, 128 + k * 17, "var(--text)", gap=10, r=3.2)
    g += f'<line x1="0" y1="182" x2="360" y2="182" style="stroke:var(--game);stroke-width:2;stroke-dasharray:2 6"/>'
    g += dmeter(vol, 290, n=20, gap=10, r=4 if turning else 3.2)
    s += svg(g)
    s += lab("bg3_dx11", -40, -142, 14, "var(--gamehi)", 700, cls="smono")
    s += at(212, 28, 46, 24, flex('<span class="doto" style="font-size:14px">&#9993;2</span>', "color:var(--onmail)"),
            "border-radius:12px;background:var(--mail)")
    s += lab(str(fps), -48, -96, 70, fpsc(fps), 900, cls="doto")
    s += lab("FPS", 50, -104, 15, "var(--dim)", 700, cls="smono") + lab(f"{1000 / fps:.1f} ms", 58, -84, 13, "var(--dim)", 400, cls="smono")
    for k, l in enumerate(("CPU 34", "GPU 69", "RAM 58")):
        s += lab(l, -66, -52 + k * 17, 13, "var(--dim)", 700, cls="smono")
    s += lab("71&#176;", 120, -35, 13, "var(--dim)", 700, cls="smono")
    s += labw(TRACK, 0, 24, 236, 14, "var(--text)", 700, cls="smono")
    s += labw(ARTIST, 0, 44, 190, 13, "var(--dim)", 400, cls="smono")
    s += dbtn(-50, 76, 40, PREV) + dbtn(0, 76, 44, PAUSE, fill=True) + dbtn(50, 76, 40, NEXT)
    s += lab(f"VOL {vol}", 0, 134, 16 if turning else 14, "var(--vol)", 900, cls="doto")
    return s


# ---------- v2 Tuner r2: labelled pointer, upright numbers only near the pointer
def scale_band(value, lo=0, hi=100, k=2.4, label_every=10, tick_every=2, col="var(--vol)", show=50, r_out=176, labels=None, unit=""):
    g = f'<circle cx="180" cy="180" r="{r_out - 20}" style="fill:none;stroke:var(--line);stroke-width:1"/>'
    for u in range(lo, hi + 1, tick_every):
        if abs(u - value) > show: continue
        a = -90 + (u - value) * k
        major = u % label_every == 0
        x0, y0 = pt(a, r_out - (14 if major else 7)); x1, y1 = pt(a, r_out - 2)
        g += (f'<line x1="{x0:.1f}" y1="{y0:.1f}" x2="{x1:.1f}" y2="{y1:.1f}" style="stroke:{col if u <= value else "var(--dim)"};'
              f'stroke-width:{2.4 if major else 1.4}"/>')
        if major and 12 < abs(u - value) <= 30:
            tx, ty = pt(a, r_out - 28)
            g += (f'<text x="{tx:.1f}" y="{ty:.1f}" text-anchor="middle" dominant-baseline="middle" class="grot" '
                  f'style="fill:var(--dim);font-size:13px;font-weight:600">{u}</text>')
    return g


def pointer(text, col="var(--vol)", on="var(--onvol)", w=92):
    return at(180 - w / 2, 14, w, 30, flex(f'<span class="grot" style="font-size:16px;font-weight:700">{text}</span>', f"color:{on}"),
              f"border-radius:15px;background:{col};box-shadow:0 0 0 3px var(--bg)") + svg(f'<path d="M173,44 L187,44 L180,52 Z" style="fill:{col}"/>')


def v2_home(vol=62, turning=False):
    s = svg(scale_band(vol, show=50) + pages_arc(1))
    s += pointer(f"VOL {vol}", w=96 if turning else 88)
    if turning:
        s += f'<div style="left:124px;top:80px;width:112px;height:112px;border-radius:50%;{ART};opacity:.3"></div>'
        s += lab(str(vol), 0, -50, 68, "var(--vol)", 700, cls="grot")
        s += lab("VOLUME", 0, -8, 13, "var(--dim)", 700, cls="grot", extra="letter-spacing:3px")
    else:
        s += f'<div style="left:124px;top:80px;width:112px;height:112px;border-radius:50%;{ART};box-shadow:0 0 0 4px var(--surf)"></div>'
        s += f'<div style="left:173px;top:129px;width:14px;height:14px;border-radius:50%;background:var(--bg)"></div>'
        s += at(228, 74, 46, 26, flex('<span class="grot" style="font-size:14px;font-weight:700">&#9993; 2</span>', "color:var(--onmail)"),
                "border-radius:13px;background:var(--mail)")
        s += lab("21:47", -66, -96, 13, "var(--dim)", 600, cls="grot")
    s += labw(TRACK, 0, 36, 210, 15, "var(--text)", 700, cls="grot")
    s += labw(STATE + " · " + ARTIST, 0, 56, 220, 13, "var(--dim)", 500, cls="grot")
    for x, sym, main in ((-58, PREV, False), (0, PAUSE, True), (58, NEXT, False)):
        s += at(180 + x - 25, 274 - 21, 50, 42, flex(sym, f"font-size:17px;color:{'var(--bg)' if main else 'var(--text)'}"),
                f"border-radius:12px;background:{'var(--text)' if main else 'var(--surf2)'}")
    return s


def v2_sleep():
    g = f'<circle cx="180" cy="180" r="156" style="fill:none;stroke:var(--line);stroke-width:1"/>'
    now = 21 + 47 / 60
    for q in range(0, 24 * 4 + 1):
        h = q / 4; d = h - now
        if abs(d) > 3.2: continue
        a = -90 + d * 40
        major = q % 4 == 0
        x0, y0 = pt(a, 176 - (14 if major else 6)); x1, y1 = pt(a, 174)
        g += f'<line x1="{x0:.1f}" y1="{y0:.1f}" x2="{x1:.1f}" y2="{y1:.1f}" style="stroke:var(--dim);stroke-width:{2.2 if major else 1.2}"/>'
        if major:
            tx, ty = pt(a, 147)
            g += (f'<text x="{tx:.1f}" y="{ty:.1f}" text-anchor="middle" dominant-baseline="middle" class="grot" '
                  f'style="fill:var(--dim);font-size:13px;font-weight:600">{int(h) % 24:02d}</text>')
    g += curved("VOL 62", 162, 112, 13, "var(--vol)", "grot", False, 700, 2) + curved("&#9993; 2 NEW", 162, 68, 13, "var(--mail)", "grot", False, 700, 2)
    s = svg(g) + svg('<path d="M172,8 L188,8 L180,20 Z" style="fill:var(--text)"/>')
    s += lab("21:47", 0, -10, 76, "var(--text)", 600, cls="grot")
    s += lab(STATE, 0, 36, 13, "var(--good)", 700, cls="grot")
    s += labw(TRACK, 0, 62, 230, 15, "var(--text)", 600, cls="grot")
    s += labw(ARTIST, 0, 84, 190, 13, "var(--dim)", 500, cls="grot")
    return s


def v2_system():
    s = svg(scale_band(80, show=50, col="var(--text)") + pages_arc(2))
    s += pointer("&#9788; LIGHT 80", col="var(--text)", on="var(--bg)", w=118)
    rows = [("CPU", 34, ""), ("GPU", 69, " · 71&#176;"), ("RAM", 58, ""), ("DISK", 71, "")]
    for k, (l, v, ex) in enumerate(rows):
        x = 84 if k % 2 == 0 else 196
        y = 92 + (k // 2) * 84
        s += at(x, y, 96, 70,
                f'<div class="grot" style="left:0;top:0;font-size:13px;font-weight:700;color:var(--dim);letter-spacing:1px;white-space:nowrap">{l}{ex}</div>'
                f'<div class="grot" style="left:0;top:14px;font-size:36px;font-weight:700">{v}<span class="s" style="font-size:16px;color:var(--dim)">%</span></div>'
                f'<div style="left:0;top:60px;width:76px;height:4px;background:var(--track)"></div>'
                f'<div style="left:0;top:60px;width:{76 * v / 100:.0f}px;height:4px;background:var(--text)"></div>')
    s += lab("&#8595; 12.4  &#8593; 0.8 MB/s", 0, 92, 13, "var(--dim)", 600, cls="grot")
    return s


def v2_inbox():
    g = f'<circle cx="180" cy="180" r="156" style="fill:none;stroke:var(--line);stroke-width:1"/>'
    for k in range(2):
        a = -90 + k * 26
        x0, y0 = pt(a, 162); x1, y1 = pt(a, 174)
        g += f'<line x1="{x0:.1f}" y1="{y0:.1f}" x2="{x1:.1f}" y2="{y1:.1f}" style="stroke:{"var(--mail)" if k == 0 else "var(--dim)"};stroke-width:3"/>'
    g += pages_arc(4)
    s = svg(g) + pointer("MSG 1/2", col="var(--mail)", on="var(--onmail)", w=90)
    s += lab("Inbox", -22, -106, 22, "var(--text)", 700, cls="grot") + lab("2 new", 46, -105, 13, "var(--mail)", 700, cls="grot")

    def item(y, src, who, body, focus):
        return at(52, y, 256, 78,
                  (f'<div style="left:0;top:0;width:4px;height:78px;background:var(--mail);border-radius:2px"></div>' if focus else "")
                  + f'<div class="grot" style="left:14px;top:2px;font-size:13px;color:var(--dim);font-weight:600;letter-spacing:1px">{src}</div>'
                  f'<div class="grot ell" style="left:14px;top:22px;width:240px;font-size:16px;font-weight:700">{who}</div>'
                  f'<div class="grot ell" style="left:14px;top:46px;width:240px;font-size:14px;color:var(--dim)">{body}</div>',
                  "" if focus else "opacity:.75")
    s += item(98, "DISCORD · #RAID", "Deniz: 5 dk sonra başlıyoruz", "Act 3 boss, herkes hazır mı?", True)
    s += item(188, "MESSAGES", "Annem", "Akşam yemeğe geliyor musun?", False)
    return s


def v2_ask(sel=0):
    g = f'<circle cx="180" cy="180" r="136" style="fill:none;stroke:var(--line);stroke-width:1"/>'
    s = at(124, 14, 112, 30, "", "border-radius:15px;background:var(--good)")
    for k, (o, c, on_c) in enumerate(OPTS):
        a = -90 + (k - sel) * 50
        on = k == sel
        g += curved(o, 146, a, 15 if on else 13, on_c if on else c, "grot", True, 700, 2)
    s += svg(g) + svg('<path d="M173,44 L187,44 L180,52 Z" style="fill:var(--good)"/>')
    s += lab("Claude asks · knobpilot", 0, -112, 14, "var(--claude)", 700, cls="grot")
    s += ask_body(82, 100, 196, body_cls="grot")
    s += at(110, 252, 140, 40, flex('<span class="grot" style="font-size:16px;font-weight:700">&#10003; tap to Allow</span>', "color:var(--ongood)"),
            "border-radius:12px;background:var(--good)")
    s += lab("turn to choose", 0, 128, 13, "var(--dim)", 600, cls="grot")
    return s


def v2_game(fps=75, vol=62, turning=False):
    s = at(0, 0, 360, 360, "", "background:var(--gametop)")
    s += svg(scale_band(vol, show=50) + curved("bg3_dx11 · &#8595; PAGES", 162, 90, 13, "var(--gamehi)", "grot", False, 700, 2))
    s += pointer(f"VOL {vol}", w=96 if turning else 88)
    s += lab(str(fps), 0, -66, 80, fpsc(fps), 700, cls="grot")
    s += lab(f"FPS · {1000 / fps:.1f} ms", 0, -20, 13, "var(--dim)", 700, cls="grot", extra="letter-spacing:1px")
    for k, (l, v) in enumerate((("CPU", "34"), ("GPU", "69 · 71&#176;"), ("RAM", "58"))):
        x = 74 + k * 74
        s += at(x, 186, 66, 36, f'<div class="grot" style="left:0;top:0;width:66px;text-align:center;font-size:13px;color:var(--dim);font-weight:700">{l}</div>'
                f'<div class="grot" style="left:0;top:14px;width:66px;text-align:center;font-size:16px;font-weight:700;white-space:nowrap">{v}</div>')
    s += labw("&#9654; " + TRACK, 0, 72, 220, 14, "var(--text)", 600, cls="grot")
    s += at(146, 268, 68, 32, flex('<span class="grot" style="font-size:14px;font-weight:700">&#9993; 2</span>', "color:var(--onmail)"),
            "border-radius:10px;background:var(--mail)")
    return s


# ---------- v3 Headline r2: play state word, outline keys, FPS word, consistent VOL
def v3_keys(y, h=34, x0=74, w=66, gap=72):
    s = ""
    for k, w_ in enumerate(("PREV", "PAUSE", "NEXT")):
        x = x0 + k * gap
        s += at(x, y, w, h, flex(f'<span class="barlow" style="font-size:15px;font-weight:700;letter-spacing:2px">{w_}</span>'),
                "box-shadow:inset 0 0 0 1.5px var(--line)")
    return s.replace("letter-spacing:2px\">", "letter-spacing:1px\">")


def v3_home(vol=62, turning=False, art=True):
    s = rule(66) + rule(228) + rule(278)
    s += at(74, 42, 120, 20, '<span class="s barlow" style="font-size:14px;font-weight:700;letter-spacing:2px">HOME</span>')
    s += at(150, 42, 60, 20, '<span class="s barlow" style="font-size:14px;font-weight:700;color:var(--mail)">&#9993; 2</span>')
    s += at(240, 42, 70, 20, '<span class="s barlow" style="font-size:14px;font-weight:600;color:var(--dim)">21:47</span>')
    if art and not turning:
        s += at(214, 78, 98, 98, "", ART)
    s += at(52, 70, 170, 136, f'<span class="s cond" style="font-size:138px;letter-spacing:-4px;color:{"var(--vol)" if turning else "var(--text)"}">{vol}</span>')
    s += at(54, 190, 160, 18, '<span class="s barlow" style="font-size:13px;font-weight:700;color:var(--dim);letter-spacing:2px">VOL %</span>')
    s += at(214, 186, 100, 18, '<span class="s barlow" style="font-size:13px;font-weight:700;color:var(--good);letter-spacing:1px">&#9654; PLAYING</span>')
    if turning:
        s += at(214, 96, 100, 80, '<span class="s barlow" style="font-size:15px;font-weight:600;color:var(--dim);line-height:1.3">turn to<br>set volume</span>')
    s += at(20, 212, 320, 8 if not turning else 12, "", "background:var(--track)")
    s += at(20, 212, 320 * vol / 100, 8 if not turning else 12, "", "background:var(--vol)")
    s += at(50, 234, 260, 22, f'<span class="s barlow ell" style="display:block;width:260px;font-size:18px;font-weight:700">{TRACK}</span>')
    s += at(56, 255, 230, 20, f'<span class="s barlow ell" style="display:block;width:230px;font-size:14px;font-weight:500;color:var(--dim)">{ARTIST}</span>')
    s += v3_keys(283)
    return s


def v3_sleep():
    s = rule(110) + rule(240)
    s += at(70, 82, 220, 22, '<span class="s barlow" style="font-size:14px;font-weight:700;color:var(--vol);letter-spacing:2px">VOL 62</span>'
            '<span class="s barlow" style="position:absolute;left:150px;font-size:14px;font-weight:700;color:var(--mail);letter-spacing:2px">&#9993; 2</span>')
    s += at(30, 116, 300, 120, '<span class="s cond" style="display:block;text-align:center;font-size:128px;letter-spacing:-3px">21:47</span>')
    s += at(54, 250, 252, 22, f'<span class="s barlow ell" style="display:block;width:252px;text-align:center;font-size:17px;font-weight:700">{TRACK}</span>')
    s += at(70, 274, 220, 20, f'<span class="s barlow" style="display:block;width:220px;text-align:center;font-size:14px;font-weight:700;color:var(--good)">&#9654; PLAYING · M83</span>')
    return s


def v3_system():
    s = at(74, 42, 200, 20, '<span class="s barlow" style="font-size:14px;font-weight:700;letter-spacing:2px">SYSTEM</span>') + rule(66)
    rows = [("CPU", 34), ("GPU · 71&#176;C", 69), ("RAM", 58), ("DISK", 71)]
    for k, (l, v) in enumerate(rows):
        y = 72 + k * 56
        s += at(40, y + 8, 160, 40, f'<span class="s barlow" style="font-size:16px;font-weight:700;letter-spacing:2px;color:var(--dim)">{l}</span>')
        s += at(186, y - 2, 124, 54, f'<span class="s cond" style="display:block;text-align:right;width:124px;font-size:{50 if k == 0 else 54}px">{v}</span>')
        s += at(40, y + 34, 150 * v / 100, 6, "", "background:var(--text)") + at(40 + 150 * v / 100, y + 34, 150 - 150 * v / 100, 6, "", "background:var(--track)")
        s += rule(y + 54)
    s += at(80, 304, 200, 20, '<span class="s barlow" style="display:block;text-align:center;width:200px;font-size:14px;font-weight:600;color:var(--dim)">&#8595; 12.4 &#8593; 0.8 MB/s</span>')
    return s


def v3_ask(sel=0):
    s = at(0, 30, 360, 44, "", "background:var(--claude)")
    s += at(60, 38, 240, 28, f'<span class="s barlow" style="display:block;text-align:center;width:240px;font-size:16px;font-weight:700;letter-spacing:3px;white-space:nowrap;color:var(--onclaude)">CLAUDE ASKS</span>')
    s += at(46, 80, 268, 16, '<span class="s barlow" style="font-size:13px;font-weight:700;letter-spacing:2px;color:var(--dim)">PROJECT · KNOBPILOT</span>')
    s += ask_body(40, 98, 282, body_cls="barlow", body_size=14, lh=17)
    for k, (o, c, on_c) in enumerate(OPTS):
        y = 220 + k * 32
        on = k == sel
        s += rule(y)
        s += at(0, y + 1.5, 360, 30, "", f"background:{c}" if on else "")
        s += at(80, y + 1.5, 220, 30, flex(f'<span class="barlow" style="font-size:16px;font-weight:700;letter-spacing:3px">{o}{"  · TAP" if on else ""}</span>',
                                          f"color:{on_c if on else c};justify-content:flex-start"))
    s += rule(316)
    return s


def v3_game(fps=75, vol=62, turning=False):
    s = at(0, 0, 360, 182, "", "background:var(--gametop)") + at(0, 182, 360, 178, "", "background:var(--surf)")
    s += at(0, 181, 360, 3, "", "background:var(--game)")
    s += at(92, 40, 200, 20, '<span class="s barlow" style="font-size:14px;font-weight:700;letter-spacing:2px;color:var(--gamehi)">BG3_DX11</span>'
            '<span class="s barlow" style="position:absolute;left:120px;font-size:14px;font-weight:700;color:var(--mail)">&#9993; 2</span>')
    s += at(60, 62, 140, 100, f'<span class="s cond" style="font-size:100px;letter-spacing:-3px;color:{fpsc(fps)}">{fps}</span>')
    word = "SMOOTH" if fps >= 60 else ("OK" if fps >= 30 else "LOW")
    s += at(176, 66, 120, 50, f'<span class="s barlow" style="font-size:15px;font-weight:700;color:{fpsc(fps)};letter-spacing:1px">FPS · {word}</span><br>'
            f'<span class="s barlow" style="font-size:14px;font-weight:600;color:var(--dim)">{1000 / fps:.1f} ms</span>')
    for k, (l, v) in enumerate((("CPU", "34%"), ("GPU", "69% · 71&#176;"), ("RAM", "58%"))):
        y = 110 + k * 20
        s += at(176, y, 130, 18, f'<span class="s barlow" style="font-size:14px;font-weight:700;color:var(--dim)">{l}</span>'
                f'<span class="s barlow" style="position:absolute;left:40px;font-size:14px;font-weight:700;white-space:nowrap">{v}</span>')
    s += at(46, 194, 268, 22, f'<span class="s barlow ell" style="display:block;width:268px;font-size:18px;font-weight:700">{TRACK}</span>')
    s += at(46, 218, 240, 18, f'<span class="s barlow" style="font-size:14px;font-weight:700;color:var(--good)">&#9654; PLAYING</span>')
    s += at(20, 244, 320, 14 if turning else 8, "", "background:var(--track)") + at(20, 244, 320 * vol / 100, 14 if turning else 8, "", "background:var(--vol)")
    s += at(46, 264, 200, 20, f'<span class="s barlow" style="font-size:14px;font-weight:700;color:var(--vol);letter-spacing:2px">VOL {vol}</span>')
    s += v3_keys(286, 32, 76, 64, 72)
    return s


# ---------- v4 Bento r2: inset top row, mail tile on Home, tap-twice approval
def v4_home(vol=62, turning=False):
    s = ""
    if turning:
        s += tile(46, 58, 268, 102, tl(str(vol), 92, 6, 78, "var(--onvol)", 900) + tl("VOLUME", 98, 84, 13, "var(--onvol)", 800, "letter-spacing:2px;opacity:.8"), "var(--vol)")
    else:
        s += tile(46, 58, 131, 102, tl(str(vol), 22, 14, 56, "var(--onvol)", 900) + tl("VOLUME", 24, 76, 13, "var(--onvol)", 800, "letter-spacing:2px;opacity:.8"),
                  "var(--vol)")
        s += tile(183, 58, 131, 102, f'<div style="left:0;top:0;width:131px;height:102px;{ART}"></div>'
                  + tl("21:47", 14, 76, 14, ONART, 800, "text-shadow:0 1px 3px #000")
                  + f'<div class="nun" style="left:74px;top:10px;width:44px;height:24px;border-radius:12px;background:var(--mail);color:var(--onmail);'
                    f'font-size:13px;font-weight:900;text-align:center;line-height:24px">&#9993; 2</div>')
    s += tile(18, 166, 324, 66, f'<div class="nun ell" style="left:30px;top:10px;width:264px;font-size:17px;font-weight:800">{TRACK}</div>'
              f'<div class="nun ell" style="left:30px;top:36px;width:264px;font-size:14px;font-weight:700;color:var(--dim)">'
              f'<span style="color:var(--good)">{STATE}</span> · {ARTIST}</div>')
    for k, (sym, main) in enumerate(((PREV, False), (PAUSE, True), (NEXT, False))):
        x = 46 + k * (84 + G)
        s += tile(x, 238, 84, 62, flex(sym, f"font-size:22px;color:{'var(--bg)' if main else 'var(--text)'}"), "var(--text)" if main else "var(--surf2)")
    s += at(150, 318, 60, 10, f'<span class="s" style="display:flex;gap:5px;justify-content:center">' + "".join(
        f'<i class="s" style="display:block;width:{16 if i == 1 else 6}px;height:6px;border-radius:3px;background:{"var(--text)" if i == 1 else "var(--dim)"}"></i>' for i in range(7)) + "</span>")
    return s


def v4_sleep():
    s = tile(46, 62, 268, 124, tl("21:47", 30, 20, 82, "var(--text)", 900))
    s += tile(22, 192, 316, 66, f'<div class="nun ell" style="left:26px;top:11px;width:264px;font-size:16px;font-weight:800">{TRACK}</div>'
              f'<div class="nun" style="left:26px;top:37px;font-size:14px;font-weight:800;color:var(--good)">{STATE}</div>')
    s += tile(70, 264, 106, 40, flex('<span class="nun" style="font-size:15px;font-weight:900">VOL 62</span>', "color:var(--onvol)"), "var(--vol)", 14)
    s += tile(184, 264, 106, 40, flex('<span class="nun" style="font-size:15px;font-weight:900">&#9993; 2</span>', "color:var(--onmail)"), "var(--mail)", 14)
    return s


def v4_system():
    s = ""
    vals = [("CPU", 34), ("GPU", 69), ("RAM", 58), ("DISK", 71)]
    for k, (l, v) in enumerate(vals):
        x = 50 if k % 2 == 0 else 183
        y = 58 + (k // 2) * 118
        w, h = 127, 112
        fill = f'<div style="left:0;top:{h - h * v / 100:.0f}px;width:{w}px;height:{h * v / 100:.0f}px;background:var(--surf2)"></div>'
        s += tile(x, y, w, h, fill + tl(l + (" · 71&#176;" if l == "GPU" else ""), 18, 16, 13, "var(--dim)", 800, "letter-spacing:1px;white-space:nowrap")
                  + tl(f'{v}<span class="s" style="font-size:20px;color:var(--dim)">%</span>', 18, 46, 42, "var(--text)", 900))
    s += tile(90, 296, 180, 30, flex('<span class="nun" style="font-size:13px;font-weight:800">&#8595; 12.4 &#8593; 0.8 MB/s</span>', "color:var(--dim)"), r=12)
    return s


def v4_ask(sel=0):
    s = tile(70, 30, 220, 44, flex('<span class="nun" style="font-size:15px;font-weight:900">Claude asks · knobpilot</span>', "color:var(--onclaude)"),
             "var(--claude)", 22)
    s += tile(22, 80, 316, 150, "", "var(--surf)") + ask_body(46, 92, 268, body_cls="nun")
    xs = [(50, 92), (148, 64), (218, 92)]
    ic = ["&#10003;", "&gt;_", "&#10005;"]
    for k, ((o, c, on_c), (x, w)) in enumerate(zip(OPTS, xs)):
        on = k == sel
        label = "tap again" if on else ("Term" if o == "TERMINAL" else o.title())
        inner = (f'<div class="nun" style="left:0;top:10px;width:{w}px;text-align:center;font-size:20px;font-weight:900">{ic[k]}</div>'
                 f'<div class="nun" style="left:0;top:38px;width:{w}px;text-align:center;font-size:14px;font-weight:900">{label}</div>')
        s += tile(x, 236, w, 58, inner, c if on else "var(--surf)", 18,
                  f"color:{on_c if on else c};" + ("" if on else f"box-shadow:inset 0 0 0 2px {c}"))
    s += lab("tap · tap again", 0, 128, 13, "var(--dim)", 700, cls="nun")
    return s


def v4_game(fps=75, vol=62, turning=False):
    s = at(0, 0, 360, 360, "", "background:var(--gametop)")
    on = "var(--ongood)" if fps >= 60 else "#fff"
    s += tile(46, 52, 160, 116, tl(str(fps), 20, 14, 70, on, 900) + tl(f"FPS · {1000 / fps:.1f} ms", 22, 88, 13, on, 800, "opacity:.85"), fpsc(fps))
    for k, (l, v) in enumerate((("CPU", "34%"), ("GPU", "69·71&#176;"), ("RAM", "58%"))):
        s += tile(210, 58 + k * 38, 96, 34, tl(l, 10, 11, 13, "var(--dim)", 800) + tl(v, 42, 9, 15, "var(--text)", 900, "white-space:nowrap"), r=10)
    s += at(40, 174, 280, 18, flex('<span class="nun" style="font-size:13px;font-weight:900;letter-spacing:2px">BG3_DX11 · &#9993; 2</span>', "color:var(--gamehi)"))
    s += tile(26, 196, 308, 54, f'<div class="nun ell" style="left:24px;top:9px;width:262px;font-size:15px;font-weight:800">{TRACK}</div>'
              f'<div class="nun" style="left:24px;top:30px;font-size:13px;font-weight:800;color:var(--good)">{STATE}</div>')
    if turning:
        s += tile(56, 256, 248, 50, tl(f"VOL {vol}", 18, 16, 18, "var(--onvol)", 900)
                  + f'<div style="left:110px;top:21px;width:118px;height:8px;border-radius:4px;background:rgba(0,0,0,.2)"></div>'
                  f'<div style="left:110px;top:21px;width:{118 * vol / 100:.0f}px;height:8px;border-radius:4px;background:var(--onvol);opacity:.6"></div>', "var(--vol)")
    else:
        s += tile(56, 256, 104, 50, tl(f"VOL {vol}", 16, 16, 17, "var(--onvol)", 900), "var(--vol)")
        for k, (sym, main) in enumerate(((PREV, False), (PAUSE, True), (NEXT, False))):
            s += tile(166 + k * 46, 256, 40, 50, flex(sym, f"font-size:15px;color:{'var(--bg)' if main else 'var(--text)'}"),
                      "var(--text)" if main else "var(--surf2)", 12)
    return s


# ================================================================= v5 HI-FI (new in round 2)
SEG = {"0": "abcdef", "1": "bc", "2": "abdeg", "3": "abcdg", "4": "bcfg", "5": "acdfg", "6": "acdefg", "7": "abc", "8": "abcdefg", "9": "abcdfg"}


def seg_digit(ch, x, y, w, h, col, ghost="var(--track)", t=None):
    t = t or max(3, w * .17)
    hh = h / 2
    segs = {"a": (x + t / 2, y, w - t, t), "d": (x + t / 2, y + h - t, w - t, t), "g": (x + t / 2, y + hh - t / 2, w - t, t),
            "f": (x, y + t / 2, t, hh - t / 2), "b": (x + w - t, y + t / 2, t, hh - t / 2),
            "e": (x, y + hh, t, hh - t / 2), "c": (x + w - t, y + hh, t, hh - t / 2)}
    on = SEG.get(ch, "")
    return "".join(f'<rect x="{sx:.1f}" y="{sy:.1f}" width="{sw:.1f}" height="{sh:.1f}" rx="{t / 2:.1f}" transform="skewX(-6)" '
                   f'style="transform-origin:{x + w / 2:.0f}px {y + h / 2:.0f}px;fill:{col if k in on else ghost}"/>' for k, (sx, sy, sw, sh) in segs.items())


def seg_text(txt, x, y, w, h, col, gap=None, ghost="var(--track)"):
    gap = gap if gap is not None else w * .28
    s = ""; cx = x
    for ch in txt:
        if ch == ":":
            s += f'<circle cx="{cx + 4}" cy="{y + h * .3}" r="{w * .09}" style="fill:{col}"/><circle cx="{cx + 4}" cy="{y + h * .7}" r="{w * .09}" style="fill:{col}"/>'
            cx += 8 + gap
            continue
        s += seg_digit(ch, cx, y, w, h, col, ghost)
        cx += w + gap
    return s


def ladder(val, x, y, n=16, w=8, h=10, gap=3, col="var(--good)", hot=None, track="var(--track)"):
    lit = round(n * val / 100)
    s = ""
    for i in range(n):
        c = col if i < lit else track
        if hot and i < lit and i >= n - hot:
            c = "var(--bad)" if i >= n - hot // 2 else "var(--mid)"
        s += f'<rect x="{x + i * (w + gap)}" y="{y}" width="{w}" height="{h}" rx="1.5" style="fill:{c}"/>'
    return s


def window(x, y, w, h):
    return at(x, y, w, h, "", "border-radius:14px;background:var(--glass);box-shadow:inset 0 0 0 2px var(--line),inset 0 3px 10px rgba(0,0,0,.5)")


def hkey(x, y, w, h, label, lit=False, led=None):
    led_html = (f'<div style="left:{w / 2 - 4}px;top:-12px;width:8px;height:8px;border-radius:4px;background:{led}"></div>' if led else "")
    return at(x, y, w, h, flex(f'<span class="vt" style="font-size:20px">{label}</span>', f"color:{'var(--bg)' if lit else 'var(--text)'}") + led_html,
              f"border-radius:6px;background:{'var(--text)' if lit else 'var(--surf2)'};box-shadow:inset 0 -4px 0 rgba(0,0,0,.35);overflow:visible")


def v5_home(vol=62, turning=False, art=True):
    s = lab("21:47", -60, -142, 20, "var(--dim)", 400, cls="vt") + lab("&#9993;2", 60, -142, 20, "var(--mail)", 400, cls="vt")
    s += window(36, 62, 288, 130)
    col = "var(--vol)" if turning else "var(--gtext)"
    g = seg_text(f"{vol:>3}".replace(" ", "!"), 168, 82, 36, 66, col, ghost="var(--gtrack)")
    g += ladder(72, 60, 160, n=14, w=10, h=9, gap=3, col="var(--good)", hot=3, track="var(--gtrack)") + ladder(58, 60, 172, n=14, w=10, h=9, gap=3, col="var(--good)", hot=3, track="var(--gtrack)")
    s += svg(g)
    s += at(56, 76, 120, 20, f'<span class="s vt" style="font-size:20px;color:{col}">VOLUME</span>')
    s += at(56, 98, 120, 20, '<span class="s vt" style="font-size:18px;color:var(--good)">&#9654; PLAY</span>')
    s += at(236, 172, 70, 16, '<span class="s vt" style="font-size:15px;color:var(--dim)">L/R LEVEL</span>') if False else ""
    s += labw(TRACK.upper(), 0, 30, 270, 21, "var(--text)", 400, cls="vt")
    s += labw(ARTIST.upper(), 0, 52, 230, 17, "var(--dim)", 400, cls="vt")
    s += hkey(70, 252, 66, 42, "|&lt;&lt;") + hkey(147, 252, 66, 42, "&gt;||", lit=True) + hkey(224, 252, 66, 42, "&gt;&gt;|")
    s += svg("".join(f'<rect x="{147 + i * 10}" y="326" width="{8 if i == 1 else 4}" height="4" style="fill:{"var(--text)" if i == 1 else "var(--dim)"}"/>' for i in range(7)))
    return s


def v5_sleep():
    s = window(30, 92, 300, 120)
    s += svg(seg_text("21:47", 56, 112, 42, 80, "var(--gtext)", gap=10, ghost="var(--gtrack)"))
    s += lab("VOL 62", -50, -112, 20, "var(--vol)", 400, cls="vt") + lab("&#9993; 2", 50, -112, 20, "var(--mail)", 400, cls="vt")
    s += lab("&#9654; PLAY", 0, 54, 18, "var(--good)", 400, cls="vt")
    s += labw(TRACK.upper(), 0, 80, 260, 20, "var(--text)", 400, cls="vt")
    s += labw(ARTIST.upper(), 0, 102, 210, 17, "var(--dim)", 400, cls="vt")
    return s


def v5_system():
    s = lab("SYSTEM", 0, -140, 20, "var(--dim)", 400, cls="vt", extra="letter-spacing:3px")
    s += window(30, 62, 300, 200)
    g = ""
    for k, (l, v) in enumerate((("CPU", 34), ("GPU", 69), ("RAM", 58), ("DSK", 71))):
        y = 84 + k * 44
        g += ladder(v, 96, y, n=14, w=9, h=14, gap=3, col="var(--gtext)", track="var(--gtrack)")
        s += at(48, y - 3, 50, 20, f'<span class="s vt" style="font-size:20px;color:var(--gdim)">{l}</span>')
        s += at(268, y - 4, 50, 20, f'<span class="s vt" style="font-size:22px;color:var(--gtext)">{v}</span>')
    s += svg(g)
    s += lab("GPU 71&#176;C", 0, 100, 18, "var(--dim)", 400, cls="vt") + lab("&#8595;12.4 &#8593;0.8 MB/S", 0, 120, 18, "var(--dim)", 400, cls="vt")
    return s


def v5_inbox():
    s = lab("INBOX", -30, -140, 22, "var(--text)", 400, cls="vt", extra="letter-spacing:3px") + lab("2 NEW", 40, -140, 20, "var(--mail)", 400, cls="vt")
    s += window(30, 62, 300, 128)
    s += at(50, 72, 260, 110, f'<div class="vt" style="left:0;top:0;font-size:18px;color:var(--mail)">&#9679; MSG 1/2 · DISCORD #RAID</div>'
            f'<div class="vt ell" style="left:0;top:26px;width:256px;font-size:22px;color:var(--gtext)">Deniz: 5 dk sonra başlıyoruz</div>'
            f'<div class="vt" style="left:0;top:54px;width:256px;font-size:19px;color:var(--gdim);line-height:20px">Act 3 boss, herkes hazır mı?</div>')
    s += at(56, 202, 250, 70, f'<div class="vt" style="left:0;top:0;font-size:17px;color:var(--dim)">&#9679; MSG 2/2 · MESSAGES</div>'
            f'<div class="vt ell" style="left:0;top:22px;width:248px;font-size:20px">Annem</div>'
            f'<div class="vt ell" style="left:0;top:44px;width:230px;font-size:18px;color:var(--dim)">Akşam yemeğe geliyor musun?</div>')
    return s


def v5_ask(sel=0):
    s = lab("CLAUDE &#9656; KNOBPILOT", 0, -142, 20, "var(--claude)", 400, cls="vt", extra="letter-spacing:2px")
    s += window(30, 58, 300, 172) + ask_body(56, 72, 252, body_cls="vt", body_size=17, lh=18, color="var(--gtext)")
    for k, (o, c, on_c) in enumerate(OPTS):
        s += hkey(46 + k * 92, 256, 84, 40, o if o != "TERMINAL" else "TERM", lit=False, led=c if k == sel else "var(--track)")
    s += lab("LED = CHOICE · TAP", 0, 128, 16, "var(--dim)", 400, cls="vt")
    return s


def v5_game(fps=75, vol=62, turning=False):
    s = at(0, 0, 360, 360, "", "background:var(--gametop)")
    s += lab("BG3_DX11", -40, -146, 19, "var(--gamehi)", 400, cls="vt") + lab("&#9993;2", 60, -146, 19, "var(--mail)", 400, cls="vt")
    s += window(36, 50, 288, 140)
    g = seg_text(f"{fps:>3}".replace(" ", "!"), 52, 70, 34, 62, fpsc(fps), ghost="var(--gtrack)")
    for k, (l, v) in enumerate((("CPU", 34), ("GPU", 69), ("RAM", 58))):
        g += ladder(v, 222, 74 + k * 20, n=7, w=8, h=12, gap=3, col="var(--gtext)", track="var(--gtrack)")
        s += at(186, 70 + k * 20, 40, 16, f'<span class="s vt" style="font-size:17px;color:var(--gdim)">{l}</span>')
    s += svg(g)
    s += at(56, 150, 260, 20, f'<span class="s vt" style="font-size:18px;color:var(--gdim)">FPS {1000 / fps:.1f}MS · GPU 71&#176;</span>')
    s += labw("&#9654; " + TRACK.upper(), 0, 30, 270, 19, "var(--text)", 400, cls="vt")
    s += svg(ladder(vol, 70, 236, n=20, w=8, h=12 if turning else 9, gap=3, col="var(--vol)"))
    s += lab(f"VOL {vol}", 0, 80, 20 if turning else 18, "var(--vol)", 400, cls="vt")
    s += hkey(92, 282, 54, 34, "|&lt;&lt;") + hkey(153, 282, 54, 34, "&gt;||", lit=True) + hkey(214, 282, 54, 34, "&gt;&gt;|")
    return s


# ================================================================= v6 ORBIT (new in round 2)
def orbit_ring(r, col="var(--line)", w=1.5, dash=""):
    return f'<circle cx="180" cy="180" r="{r}" style="fill:none;stroke:{col};stroke-width:{w};{dash}"/>'


def planet(a, r, d, inner, bg, fg="var(--text)", ring=None, cx=180, cy=180):
    x, y = pt(a, r, 0)
    x += cx; y += cy
    sh = f"box-shadow:0 0 0 3px {ring};" if ring else ""
    return at(x - d / 2, y - d / 2, d, d, flex(inner, f"color:{fg}"), f"border-radius:50%;background:{bg};{sh}")


def v6_home(vol=62, turning=False, art=True):
    a0, a1 = 135, 405
    av = a0 + (a1 - a0) * vol / 100
    g = arc(152, a0, a1, 2, "var(--line)") + arc(152, a0, av, 4, "var(--vol)")
    s = svg(g)
    s += f'<div style="left:110px;top:70px;width:140px;height:140px;border-radius:50%;{ART if art else "background:var(--surf2)"}"></div>'
    s += planet(-30, 70, 34, '<span class="s" style="font-size:12px;font-weight:800">&#9993;2</span>', "var(--mail)", "var(--onmail)", "var(--bg)", 180, 140)
    s += planet(av, 152, 52 if turning else 44, f'<span class="s" style="font-size:{19 if turning else 17}px;font-weight:800">{vol}</span>',
                "var(--vol)", "var(--onvol)", "var(--bg)")
    if turning:
        s += at(110, 70, 140, 140, flex(f'<span style="font-size:56px;font-weight:700;color:var(--vol)">{vol}</span>'),
                "border-radius:50%;background:rgba(10,10,16,.6)")
    s += labw(TRACK, 0, 50, 220, 15, "var(--text)", 700)
    s += labw(f'<span style="color:var(--good)">{STATE}</span> · {ARTIST}', 0, 70, 230, 13, "var(--dim)", 600)
    for x, sym, d, main in ((-56, PREV, 42, False), (0, PAUSE, 50, True), (56, NEXT, 42, False)):
        s += at(180 + x - d / 2, 284 - d / 2, d, d, flex(sym, f"font-size:15px;color:{'var(--bg)' if main else 'var(--text)'}"),
                f"border-radius:50%;background:{'var(--text)' if main else 'var(--surf2)'}")
    s += svg("".join(f'<circle cx="{150 + i * 10}" cy="330" r="{3.2 if i == 1 else 2}" style="fill:{"var(--text)" if i == 1 else "var(--dim)"}"/>' for i in range(7)))
    return s


def v6_sleep():
    am = -90 + 360 * 47 / 60
    ah = -90 + 360 * (21 % 12 + 47 / 60) / 12
    g = orbit_ring(150) + orbit_ring(118, dash="stroke-dasharray:2 6")
    s = svg(g)
    s += planet(am, 150, 26, "", "var(--text)") + planet(ah, 118, 18, "", "var(--dim)")
    s += lab("21:47", 0, -26, 64, "var(--text)", 700)
    s += lab(STATE, 0, 14, 13, "var(--good)", 700)
    s += labw(TRACK, 0, 40, 200, 14, "var(--text)", 700) + labw(ARTIST, 0, 60, 170, 13, "var(--dim)", 600)
    s += lab("VOL 62", -36, 96, 14, "var(--vol)", 800) + lab("&#9993; 2", 36, 96, 14, "var(--mail)", 800)
    return s


def v6_system():
    vals = [("CPU", 34, 150), ("GPU", 69, 124), ("RAM", 58, 98), ("DISK", 71, 72)]
    s = svg("".join(orbit_ring(r) for _, _, r in vals))
    for l, v, r in vals:
        a = -90 + 360 * v / 100
        s += svg(arc(r, -90, a, 3, "var(--text)", opa=.45))
        s += planet(a, r, 18, "", "var(--text)", ring="var(--bg)")
        s += at(146, 180 - r - 11, 68, 22, flex(f'<span style="font-size:13px;font-weight:800">{l} {v}</span>', "color:var(--bg)"),
                "border-radius:11px;background:var(--text);box-shadow:0 0 0 3px var(--bg)")
    s += lab("SYSTEM", 0, 4, 13, "var(--dim)", 700, extra="letter-spacing:2px") + lab("GPU 71&#176;C", 0, 22, 13, "var(--text)", 700)
    s += lab("&#8595; 12.4 &#8593; 0.8 MB/s", 0, 150, 13, "var(--dim)", 600)
    return s


def v6_inbox():
    s = svg(orbit_ring(150))
    s += planet(-90, 150, 40, '<span class="s" style="font-size:15px;font-weight:800">D</span>', "var(--mail)", "var(--onmail)", "var(--text)")
    s += planet(-60, 150, 30, '<span class="s" style="font-size:13px;font-weight:800">A</span>', "var(--surf2)", "var(--text)")
    s += lab("Inbox · 2 new", 0, -100, 17, "var(--text)", 700)
    s += at(62, 104, 236, 150, f'<div style="left:0;top:0;font-size:13px;color:var(--dim);font-weight:600">Discord · #raid</div>'
            f'<div class="ell" style="left:0;top:20px;width:236px;font-size:17px;font-weight:700">Deniz: 5 dk sonra başlıyoruz</div>'
            f'<div class="ell" style="left:0;top:46px;width:236px;font-size:14px;color:var(--dim)">Act 3 boss, herkes hazır mı?</div>'
            f'<div style="left:0;top:80px;width:236px;height:1px;background:var(--line)"></div>'
            f'<div style="left:0;top:92px;font-size:13px;color:var(--dim);font-weight:600">Messages</div>'
            f'<div class="ell" style="left:0;top:110px;width:236px;font-size:15px;font-weight:700;opacity:.8">Annem: Akşam yemeğe geliyor musun?</div>')
    s += lab("turn = next planet", 0, 120, 13, "var(--dim)", 600)
    return s


def v6_ask(sel=0):
    s = svg(orbit_ring(150))
    s += lab("Claude asks · knobpilot", 0, -132, 14, "var(--claude)", 700)
    s += ask_body(60, 64, 240)
    pos = [150, 90, 30]
    for k, ((o, c, on_c), a) in enumerate(zip(OPTS, pos)):
        on = k == sel
        d = 70 if on else 58
        s += planet(a, 126, d, f'<span class="s" style="font-size:{13 if on else 11}px;font-weight:800">{o.title() if o != "TERMINAL" else "Term"}</span>',
                    c if on else "var(--surf)", on_c if on else c, c if not on else "var(--text)")
    return s


def v6_game(fps=75, vol=62, turning=False):
    s = at(0, 0, 360, 360, "", "background:var(--gametop)")
    a0, a1 = 135, 405
    av = a0 + (a1 - a0) * vol / 100
    s += svg(arc(152, a0, a1, 2, "var(--line)") + arc(152, a0, av, 4, "var(--vol)") + orbit_ring(104, dash="stroke-dasharray:2 5"))
    s += at(120, 70, 120, 120, flex(f'<span style="font-size:52px;font-weight:700;color:{"var(--ongood)" if fps >= 60 else "#fff"}">{fps}</span>'),
            f"border-radius:50%;background:{fpsc(fps)}")
    s += lab(f"FPS · {1000 / fps:.1f} ms", 0, 26, 13, "var(--dim)", 700)
    for (l, v, a) in (("CPU", 34, 200), ("GPU", 69, 250), ("RAM", 58, 300)):
        s += planet(a, 104, 34, f'<span class="s" style="font-size:12px;font-weight:800">{v}</span>', "var(--surf2)", "var(--text)", "var(--gametop)")
    s += lab("bg3_dx11 · GPU 71&#176;", 0, 146, 13, "var(--gamehi)", 700)
    s += planet(40, 74, 34, '<span class="s" style="font-size:12px;font-weight:800">&#9993;2</span>', "var(--mail)", "var(--onmail)", "var(--gametop)", 180, 130)
    s += planet(av, 152, 50 if turning else 42, f'<span class="s" style="font-size:16px;font-weight:800">{vol}</span>', "var(--vol)", "var(--onvol)", "var(--gametop)")
    s += labw("&#9654; " + TRACK, 0, 64, 210, 14, "var(--text)", 700)
    for x, sym, d, main in ((-46, PREV, 36, False), (0, PAUSE, 42, True), (46, NEXT, 36, False)):
        s += at(180 + x - d / 2, 284 - d / 2, d, d, flex(sym, f"font-size:13px;color:{'var(--bg)' if main else 'var(--text)'}"),
                f"border-radius:50%;background:{'var(--text)' if main else 'var(--surf2)'}")
    s += lab("CPU · GPU · RAM", 0, 130, 13, "var(--dim)", 600) if False else ""
    return s


# ================================================================= screens per variant
COMMON = "Bütün yönlerde ortak (Tur 2): Claude onayı <b>Terminal'de açılır</b>, sıra Allow · Terminal · Deny (Allow ile Deny arasında iki adım); araç adı monospace ve iki satıra kırılır, açıklama kaydırılır. Çalma durumu yazıyla (▶ playing). Stil yalnız çizim dilidir: 12 palet ve anlam renkleri aynı kalır."
DEV = {"v1": "Dot Matrix", "v2": "Tuner", "v3": "Headline", "v4": "Bento", "v5": "Hi-Fi", "v6": "Orbit"}
V = {
    "v1": dict(name="Nokta Matris", font="doto", home=v1_home, sleep=v1_sleep, system=v1_system, inbox=v1_inbox, ask=v1_ask, game=v1_game,
               foot="<b>Nokta Matris</b> (cihazda: <b>Dot Matrix</b>): her şey noktadan. Kapak üstte yarım ton bant; ses iki sıra nokta göstergesi; System nokta sütunları; "
                    "<b>Doto</b> (yuvarlak nokta, yalnız büyük yazı) + <b>Space Mono</b>. ~110 KB. "),
    "v2": dict(name="Döner Skala", font="grot", home=v2_home, sleep=v2_sleep, system=v2_system, inbox=v2_inbox, ask=v2_ask, game=v2_game,
               foot="<b>Döner Skala</b> (cihazda: <b>Tuner</b>): düğmeyi çevirince çerçevedeki skala döner, ibre tepede sabit; ibre hapında ne ölçüldüğü yazar "
                    "(VOL / LIGHT / MSG). Alt kenarda kavisli sayfa adları. <b>Space Grotesk</b>, kavisli yazı <code>lv_arclabel</code>. ~70 KB. "),
    "v3": dict(name="Manşet", font="cond", home=v3_home, sleep=v3_sleep, system=v3_system, inbox=v3_inbox, ask=v3_ask, game=v3_game,
               foot="<b>Manşet</b> (cihazda: <b>Headline</b>): halka yok; dev dar rakamlar (<b>Barlow Condensed</b>), yatay çizgiler, yazı tuşlar, tam genişlik ses çubuğu "
                    "ve onay satırları; FPS yanında SMOOTH / OK / LOW. ~120 KB. "),
    "v4": dict(name="Bento", font="nun", home=v4_home, sleep=v4_sleep, system=v4_system, inbox=v4_inbox, ask=v4_ask, game=v4_game,
               foot="<b>Bento</b> (cihazda: <b>Bento</b>): daire düz renkli karolara bölünür, karo = dokunma hedefi. Onayda karoya dokunmak seçer, "
                    "ikinci dokunuş onaylar. <b>Nunito</b>. ~80 KB. "),
    "v5": dict(name="Hi-Fi", font="vt", home=v5_home, sleep=v5_sleep, system=v5_system, inbox=v5_inbox, ask=v5_ask, game=v5_game,
               foot="<b>Hi-Fi</b> (cihazda: <b>Hi-Fi</b>, Tur 2'de eklendi): 80'ler müzik seti. Koyu cam pencerede <b>7 segment</b> rakamlar (sönük segmentler görünür), "
                    "seviye merdivenleri, basılabilir tuşlar ve LED. Parlama yok (LVGL'de pahalı). Yazılar <b>VT323</b> (Latin Extended-A). ~60 KB. "),
    "v6": dict(name="Yörünge", font="", home=v6_home, sleep=v6_sleep, system=v6_system, inbox=v6_inbox, ask=v6_ask, game=v6_game,
               foot="<b>Yörünge</b> (cihazda: <b>Orbit</b>, Tur 2'de eklendi): her değer bir yörüngede dönen gezegen. Ses gezegeni dış yörüngede değeri kadar ilerler, "
                    "System dört iç içe yörünge, onayda seçenekler gezegen. Montserrat (bugünkü yazı tipi), yeni flash yok. "),
}


def build(vid):
    v = V[vid]
    n, f = v["name"], v["foot"] + COMMON
    write(vid, "ana", page(f"{n} · Home", "başlangıç ekranı, ses çevrilirken, uyku yüzü (Tokyo Night)", [
        cell(v["home"](), TN, "Home", "Çalıyor, ses 62, kapak var, 2 mesaj.", "başlangıç · T1"),
        arrow("&#8635;", "düğmeyi<br>çevir"),
        cell(v["home"](vol=40, turning=True), TN, "Ses çevrilirken", "Ses 40'a iniyor; sonra sonraki şarkı tuşu.", "T2"),
        cell(v["sleep"](), TN, "Uyku yüzü", "30 sn dokunulmazsa. Saat, çalma durumu, şarkı, ses, mesaj.", "T1")], f))
    write(vid, "is", page(f"{n} · yoğun sayfalar", "System, Inbox ve Claude onayı (en uzun araç adıyla)", [
        cell(v["system"](), TN, "System", "CPU 34, GPU 69 (71 °C), RAM 58, disk 71.", "T4"),
        cell(v["inbox"](), TN, "Inbox", "2 yeni; odak en üst mesajda.", "T4"),
        cell(v["ask"](), TN, "Claude onayı", "Terminal'de açıldı, bir çevirmeyle Allow'a gelindi; dokunmak onaylar." if vid != "v4" else
             "Allow karosuna bir kez dokunuldu (seçili); ikinci dokunuş onaylar.", "T3")], f))
    write(vid, "oyun", page(f"{n} · oyun ve açık palet", "oyun ekranı iki palette; aynı stil Catppuccin Latte'de", [
        cell(v["game"](), TN, "Oyun · 75 FPS", "Tokyo Night. Ses durgun.", "T5"),
        cell(v["game"](fps=24, vol=40, turning=True), MB, "Oyun · 24 FPS · Matte Black", "Ses 40'a çevriliyor.", "T5"),
        cell(v["home"](art=False) if vid in ("v1", "v3", "v5") else v["home"](), LATTE, "Home · Catppuccin Latte",
             "Açık palet (Colors'tan seçilmiş hali; T6 yalnız okunurluğu soruyor).", "T6")], f))
    idx = STYLES.index(DEV[vid])
    write(vid, "secim", page(f"{n} · stile geçmek", "Theme sayfası → Style: düğme stiller arasında döner, Apply", [
        cell(halo_home(), TN, "Bugün: Halo", "Karşılaştırma için bugünkü çizim dili. Parmak sağa = Theme sayfası.", "başlangıç"),
        arrow("&#8594;", "parmak sağa,<br>Style"),
        cell(picker(idx, v["home"](), v["font"]), TN, "Theme · Style",
             "Colors | Style; çevir = stil (7 stil), ortada canlı önizleme; düğme durunca tam ekran önizleme (Kartela'daki gibi); Apply / Cancel.", "T6"),
        arrow("&#10003;", "Apply"),
        cell(v["home"]() + toast(DEV[vid], "", v["font"]), TN, "Uygulandı", "0,4 sn karartma, üstte 2 sn şerit. Palet (Tokyo Night) aynı kalır.", None)], f))


if __name__ == "__main__":
    for vid in (sys.argv[2:] or V):
        build(vid)
    print("ok", OUT)
