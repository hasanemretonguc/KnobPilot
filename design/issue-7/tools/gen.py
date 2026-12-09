#!/usr/bin/env python3
"""Generate KnobPilot theme design screens (issue #7). Faces are 1:1 360px round panels.

Every colour on a face is a CSS variable set on that face, so one drawing works in every theme.
Palettes come from Omarchy's real colors.toml files run through host/knobpilot/theme.py (palettes.json).
"""
import colorsys, json, math, os, sys
R2 = True   # round 2: semantic colour rule widened, v3/v4 eliminated (not rewritten)
R3 = True   # round 3: only v1 (Kartela) is revised and written; v2 files stay as reviewed in round 2

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.dirname(HERE)
RAW = json.load(open(os.path.join(HERE, "palettes.json")))
RAW["knobpilot"] = dict(bg="0b0b0e", surf="1a1a20", surf2="2c2c34", track="24242c", text="f2f1ee", dim="8c8a93",
                        accent="f2b35a", claude="d97757", amber="f2b35a", blue="6aa8ff", teal="5ed3b5", green="3fcf7f",
                        red="f0545c", magenta="b48cff", mode="dark")

NICE = {"knobpilot": "KnobPilot", "tokyo-night": "Tokyo Night", "catppuccin": "Catppuccin", "catppuccin-latte": "Catppuccin Latte",
        "gruvbox": "Gruvbox", "nord": "Nord", "rose-pine": "Rose Pine", "everforest": "Everforest", "matte-black": "Matte Black",
        "kanagawa": "Kanagawa", "ristretto": "Ristretto", "flexoki-light": "Flexoki Light", "hackerman": "Hackerman"}
ORDER = ["knobpilot", "tokyo-night", "catppuccin", "catppuccin-latte", "gruvbox", "nord", "rose-pine", "everforest",
         "matte-black", "kanagawa", "ristretto", "flexoki-light"]


def rgb(h): return tuple(int(h[i:i + 2], 16) / 255 for i in (0, 2, 4))
def hexs(t): return "".join(f"{round(max(0, min(1, c)) * 255):02x}" for c in t)
def mix(a, b, t): return hexs(tuple(x + (y - x) * t for x, y in zip(rgb(a), rgb(b))))
def lum(h): r, g, b = rgb(h); return .2126 * r + .7152 * g + .0722 * b
def hue(h): r, g, b = rgb(h); hh, l, s = colorsys.rgb_to_hls(r, g, b); return hh * 360, s


def hue_ok(h, lo, hi, smin=.25):
    hh, s = hue(h)
    inside = lo <= hh <= hi if lo < hi else (hh >= lo or hh <= hi)
    return inside and s >= smin


def signals(light):
    return (dict(good="2e9e5b", mid="b7791f", bad="d03a44") if light else dict(good="3fcf7f", mid="f2b35a", bad="f0545c"))


def theme(name, rule="fixed"):
    """name -> dict of css vars. rule: fixed (v1: status colours never from the theme), fix (v2/v3: theme colours unless
    their hue lies), mirror (v4: exactly what the theme says)."""
    p = dict(RAW[name])
    light = p.get("mode") == "light" or lum(p["bg"]) > .5
    sig = signals(light)
    g, a, r, m = p["green"], p["amber"], p["red"], p.get("magenta") or "b48cff"
    if rule == "fixed":
        good, mid, bad = sig["good"], sig["mid"], sig["bad"]
        vol = p["amber"] if hue_ok(p["amber"], 25, 65) else sig["mid"]
        game = m if hue_ok(m, 255, 320) else ("8a5cf5" if light else "b48cff")
    elif rule == "fix":
        good = g if hue_ok(g, 75, 170) else sig["good"]
        mid = a if hue_ok(a, 25, 65) else sig["mid"]
        bad = r if hue_ok(r, 335, 20) else sig["bad"]
        vol = mid
        game = m if hue_ok(m, 255, 320) else ("8a5cf5" if light else "b48cff")
    else:   # mirror
        good, mid, bad, vol, game = g, a, r, a, m
    sigblue = "1e66f5" if light else "6aa8ff"
    mail = p["blue"] if (rule == "mirror" or hue_ok(p["blue"], 190, 250)) else sigblue
    v = dict(bg=p["bg"], surf=p["surf"], surf2=p["surf2"], track=p["track"], text=p["text"], dim=p["dim"],
             accent=p["accent"], blue=p["blue"], teal=p["teal"], claude=p["claude"], good=good, mid=mid, bad=bad,
             vol=vol, game=game, gametop=mix(p["bg"], game, .10), mail=mail, bar=mix(p["text"], p["bg"], .45),
             onmail="0b1220" if lum(mail) > .45 else "ffffff", onvol="1a1a1a" if lum(vol) > .45 else "ffffff",
             onblue="0b1220" if lum(p["blue"]) > .45 else "ffffff", ongame="1a1030" if lum(game) > .45 else "ffffff")
    if light and R2:
        v["dim"] = mix(p["text"], p["bg"], .30)      # r2: >= 4.5:1 secondary text on light themes
    # r3: card surface that separates from the page on light themes, a hairline, and a brighter game-name tone
    v["card"] = mix(p["bg"], "ffffff", .8) if light else p["surf"]
    v["line"] = mix(p["text"], p["bg"], .72)
    v["gamehi"] = game if light else mix(game, "ffffff", .25)
    v["_light"] = light
    v["_name"] = NICE[name]
    return v


def cssvars(t): return ";".join(f"--{k}:#{v}" for k, v in t.items() if not k.startswith("_"))


# ---------------------------------------------------------------- page shell
CSS = """
@import url('https://fonts.googleapis.com/css2?family=Montserrat:wght@500;600;700&family=JetBrains+Mono:wght@500;700&family=Cinzel:wght@600;700&family=Orbitron:wght@600;800&display=swap');
*{box-sizing:border-box;margin:0;padding:0}
body{width:1440px;height:900px;background:#E9E7E2;font-family:Montserrat,Helvetica,Arial,sans-serif;color:#1d1c22;overflow:hidden;position:relative}
.top{height:88px;padding:24px 48px 0;display:flex;align-items:baseline;gap:18px}
.top h1{font-size:26px;font-weight:700}
.top p{font-size:15px;color:#55535c}
.row{display:flex;justify-content:center;align-items:flex-start;padding:0 16px}
.cell{width:400px;display:flex;flex-direction:column;align-items:center}
.dev{width:392px;height:392px;border-radius:50%;background:#2a2a30;display:flex;align-items:center;justify-content:center;
     box-shadow:0 10px 30px rgba(0,0,0,.25), inset 0 0 0 2px #45454d}
.face{position:relative;width:360px;height:360px;border-radius:50%;overflow:hidden;background:var(--bg);color:var(--text)}
.face *{position:absolute}
.face .s{position:static}
.cap{margin-top:16px;width:380px;text-align:center}
.cap b{display:block;font-size:17px;margin-bottom:6px}
.cap span{font-size:14px;color:#4a4852;line-height:1.45;display:block}
.tag{display:inline-block!important;font-size:12px!important;font-weight:700;color:#1d1c22!important;background:#d6d3cb;border-radius:10px;padding:1px 9px;margin-bottom:6px}
.arrow{width:62px;align-self:flex-start;margin-top:150px;display:flex;flex-direction:column;align-items:center;gap:6px}
.arrow .g{font-size:36px;line-height:1;color:#1d1c22}
.arrow .t{font-size:13px;color:#4a4852;text-align:center;line-height:1.3}
.foot{position:absolute;left:48px;right:48px;bottom:20px;font-size:14px;color:#4a4852;line-height:1.5;border-top:1px solid #cfccc5;padding-top:10px}
.foot b{color:#1d1c22}
.lbl{white-space:nowrap;transform:translate(-50%,-50%)}
.mono{font-family:'JetBrains Mono',monospace}
.cinzel{font-family:Cinzel,'Iowan Old Style',Georgia,serif;font-variant:small-caps}
.orb{font-family:Orbitron,'Avenir Next Condensed','DIN Condensed',sans-serif;letter-spacing:.5px}
.pc{width:400px;align-self:flex-start;margin-top:20px;background:#1a1b26;border-radius:14px;padding:16px 18px;color:#c0caf5;
    font-family:'JetBrains Mono',monospace;font-size:14px;box-shadow:0 10px 30px rgba(0,0,0,.25)}
.pc .h{color:#7aa2f7;font-weight:700;margin-bottom:10px}
.pc .it{padding:6px 10px;border-radius:8px;display:flex;align-items:center;gap:10px}
.pc .it.on{background:#283457}
.pc .sw{display:inline-flex;gap:3px}
.pc .sw i{display:block;width:12px;height:12px;border-radius:3px}
.pc .note{margin-top:10px;color:#565f89;font-size:13px;line-height:1.4}
"""


def pt(angle_deg, r, c=180):
    a = math.radians(angle_deg)
    return c + r * math.cos(a), c + r * math.sin(a)


def arc_path(r, a0, a1):
    x0, y0 = pt(a0, r); x1, y1 = pt(a1, r)
    large = 1 if (a1 - a0) % 360 > 180 else 0
    return f"M{x0:.1f},{y0:.1f} A{r},{r} 0 {large} 1 {x1:.1f},{y1:.1f}"


def arc(r, a0, a1, w, col, cap="round", opa=1):
    return f'<path d="{arc_path(r, a0, a1)}" style="stroke:{col};stroke-opacity:{opa}" stroke-width="{w}" fill="none" stroke-linecap="{cap}"/>'


def ring(size, width, color, frac, a0=135, a1=405, track="var(--track)"):
    r = size / 2 - width / 2
    s = arc(r, a0, a1, width, track)
    if frac > 0: s += arc(r, a0, a0 + (a1 - a0) * frac, width, color)
    return s


def svg(inner): return f'<svg style="left:0;top:0" width="360" height="360" viewBox="0 0 360 360">{inner}</svg>'


def lab(text, x, y, size=16, color="var(--text)", weight=600, extra="", cls=""):
    return (f'<div class="lbl {cls}" style="left:{180 + x}px;top:{180 + y}px;font-size:{size}px;color:{color};'
            f'font-weight:{weight};{extra}">{text}</div>')


def labw(text, x, y, w, size=16, color="var(--text)", weight=600, extra="", cls=""):
    return (f'<div class="{cls}" style="left:{180 + x - w / 2}px;top:{180 + y - size * 0.7}px;width:{w}px;text-align:center;'
            f'font-size:{size}px;color:{color};font-weight:{weight};white-space:nowrap;overflow:hidden;'
            f'text-overflow:ellipsis;{extra}">{text}</div>')


def btn(x, y, d, sym, bg="var(--surf)", fs=20, color="var(--text)", extra=""):
    return (f'<div style="left:{180 + x - d / 2}px;top:{180 + y - d / 2}px;width:{d}px;height:{d}px;border-radius:50%;'
            f'background:{bg};display:flex;align-items:center;justify-content:center;font-size:{fs}px;color:{color};{extra}">'
            f'<span class="s">{sym}</span></div>')


def box(x, y, w, h, bg, r=0, extra=""):
    return f'<div style="left:{x}px;top:{y}px;width:{w}px;height:{h}px;background:{bg};border-radius:{r}px;{extra}"></div>'


def dots(active, n=6, ca="var(--text)", c="var(--dim)", y=331):
    s = f'<div style="left:120px;top:{y}px;width:120px;height:10px;display:flex;justify-content:center;align-items:center;gap:5px">'
    for i in range(n):
        w = 18 if i == active else 6
        s += f'<i class="s" style="display:block;width:{w}px;height:6px;border-radius:3px;background:{ca if i == active else c}"></i>'
    return s + "</div>"


def linkdot(): return '<div style="left:177px;top:19px;width:6px;height:6px;border-radius:3px;background:var(--good)"></div>'


def face(inner, t, extra_cls=""):
    return f'<div class="dev"><div class="face {extra_cls}" style="{cssvars(t)}">{inner}</div></div>'


def cell(inner, t, title, text, tag=None):
    tg = f'<span class="tag">{tag}</span>' if tag else ""
    return f'<div class="cell">{face(inner, t)}<div class="cap">{tg}<b>{title}</b><span>{text}</span></div></div>'


def arrow(g, t): return f'<div class="arrow"><div class="g">{g}</div><div class="t">{t}</div></div>'


def page(title, sub, parts, foot):
    return (f'<!doctype html><html lang="tr"><head><meta charset="utf-8"><title>{title}</title><style>{CSS}</style></head>'
            f'<body><div class="top"><h1>{title}</h1><p>{sub}</p></div><div class="row">{"".join(parts)}</div>'
            f'<div class="foot">{foot}</div></body></html>')


def write(vid, name, html):
    if R2 and vid in ("v3", "v4"):
        return
    if R3 and vid != "v1":
        return
    d = os.path.join(OUT, vid); os.makedirs(d, exist_ok=True)
    open(os.path.join(d, name + ".html"), "w").write(html)


def hand(x, y, g="&#9757;"):
    return f'<div style="left:{180 + x}px;top:{180 + y}px;font-size:30px;filter:drop-shadow(0 2px 3px #000)">{g}</div>'


def mini(inner, t, scale, cx, cy, ring_col="var(--text)"):
    """A whole face shrunk into a circle (picker preview)."""
    d = 360 * scale
    return (f'<div style="left:{cx - d / 2}px;top:{cy - d / 2}px;width:{d}px;height:{d}px;border-radius:50%;overflow:hidden;'
            f'box-shadow:0 0 0 3px {ring_col}">'
            f'<div style="left:0;top:0;width:360px;height:360px;transform:scale({scale});transform-origin:0 0;background:var(--bg);'
            f'color:var(--text);{cssvars(t)}">{inner}</div></div>')


# ---------------------------------------------------------------- shared fake state
TRACK = "Midnight City (Live at the Greek Theatre)"
ARTIST = "M83 · Live at the Greek"
GAME = "bg3_dx11"
PLAY = "&#9654;"; PAUSE = "&#10073;&#10073;"; PREV = "&#9198;"; NEXT = "&#9197;"
ART = ("background:radial-gradient(circle at 68% 30%,#ffd1a8 0,#ff7aa8 9%,transparent 24%),"
       "radial-gradient(circle at 30% 75%,#3b1f6e 0,transparent 55%),linear-gradient(165deg,#2a1450 0%,#6b3fa0 45%,#e2709a 78%,#ffb27a 100%)")
ONART = "#F2F1EE"; ONART_DIM = "#D4D2DA"


def media_row(y_side=88, y_mid=100, bg="var(--surf)", bg2="var(--surf2)"):
    return btn(-80, y_side, 62, PREV, bg=bg) + btn(0, y_mid, 76, PAUSE, bg=bg2, fs=24) + btn(80, y_side, 62, NEXT, bg=bg)


# ---------- Halo style (today's look) ----------
def home(vol=62, art=False, turning=False, dots_html=None):
    s = ""
    if art:
        s += f'<div style="left:0;top:0;width:360px;height:360px;{ART}"></div><div style="left:0;top:0;width:360px;height:360px;background:rgba(8,8,12,.52)"></div>'
    s += svg(ring(336, 14, "var(--vol)", vol / 100, track="rgba(255,255,255,.22)" if art else "var(--track)"))
    tc, dc = (ONART, ONART_DIM) if art else ("var(--text)", "var(--dim)")
    s += lab("21:47", 0, -132, 20, dc)
    s += lab(str(vol), 0, -64, 48, "var(--vol)" if turning else tc, 700) + lab("volume", 0, -28, 14, dc)
    s += labw(TRACK, 0, 10, 210, 16, tc) + labw(ARTIST, 0, 32, 190, 14, dc)
    if art:
        s += media_row(bg="rgba(255,255,255,.16)", bg2="rgba(255,255,255,.28)").replace("var(--text)", ONART)
    else:
        s += media_row()
    s += dots_html if dots_html is not None else dots(0, ca=tc, c=dc)
    return s + linkdot()


def system():
    s = svg(ring(340, 14, "var(--teal)", .34) + ring(300, 14, "var(--blue)", .69) + ring(260, 14, "var(--vol)", .58))
    s += lab("34%", 0, 112, 28, "var(--teal)", 700)
    s += lab("CPU", 0, -62, 48, "var(--text)", 700) + lab("load", 0, -26, 14, "var(--dim)")
    s += lab("GPU 69%  ·  RAM 58%", 0, 6, 16, "var(--blue)")
    return s + dots(1) + linkdot()


def badge(x, y, n=2):
    return (f'<div style="left:{180 + x - 28}px;top:{180 + y - 14}px;width:56px;height:28px;border-radius:14px;background:var(--mail);'
            f'color:var(--onmail);font-size:14px;font-weight:700;display:flex;align-items:center;justify-content:center">'
            f'<span class="s">&#9993; {n}</span></div>')


def card(y, h, app, title, body, color, focus=False, radius=12, cls="", unread=True):
    # r3: focus = thick outline + raised surface; unfocused cards get a hairline so they separate from a light page
    border = ("outline:3px solid var(--text);outline-offset:2px;" if focus else "box-shadow:inset 0 0 0 1px var(--line);")
    bg = "var(--surf2)" if (focus and not R3) else "var(--card)"
    stripe = f'<div style="left:0;top:0;width:5px;height:{h}px;background:var(--mail)"></div>' if unread else ""
    return (f'<div class="{cls}" style="left:52px;top:{y}px;width:256px;height:{h}px;border-radius:{radius}px;background:{bg};overflow:hidden;{border}">{stripe}'
            f'<div style="left:14px;top:9px;width:8px;height:8px;border-radius:4px;background:{color}"></div>'
            f'<div style="left:28px;top:4px;font-size:14px;color:var(--dim);white-space:nowrap">{app}</div>'
            f'<div style="left:14px;top:22px;width:228px;font-size:16px;font-weight:600;white-space:nowrap;overflow:hidden;text-overflow:ellipsis">{title}</div>'
            f'<div style="left:14px;top:44px;width:228px;font-size:14px;color:var(--dim);white-space:nowrap;overflow:hidden;text-overflow:ellipsis">{body}</div></div>')


def inbox(top=44, cls="", radius=12, dots_html=None):
    s = (f'<div style="left:120px;top:{top}px;width:10px;height:10px;border-radius:5px;background:var(--mail)"></div>'
         f'<div class="{cls}" style="left:136px;top:{top - 8}px;font-size:20px;font-weight:700">Inbox</div>'
         + lab("2 new", 0, -180 + top + 30, 14, "var(--mail)", 700))
    s += card(top + 58, 70, "Discord · #raid", "Deniz: 5 dk sonra başlıyoruz", "Act 3 boss, herkes hazır mı?", "var(--dim)", True, radius, cls)
    s += card(top + 138, 70, "Messages", "Annem", "Akşam yemeğe geliyor musun?", "var(--dim)", False, radius, cls)
    return s + (dots_html if dots_html is not None else dots(3)) + linkdot()


def sleep(art=False):
    s = ""
    if art:
        s += f'<div style="left:0;top:0;width:360px;height:360px;{ART}"></div><div style="left:0;top:0;width:360px;height:360px;background:rgba(8,8,12,.55)"></div>'
    tc, dc = (ONART, ONART_DIM) if art else ("var(--text)", "var(--dim)")
    s += lab("21:47", 0, 40, 56, tc, 600)
    s += labw("Midnight City (Live at the Greek Theatre)", 0, 92, 236, 20, tc)
    s += labw(ARTIST, 0, 118, 200, 16, tc, extra="opacity:.78")
    s += lab("&#9834;", 0, -50, 40, tc, 600)
    # r3: summary row 16 px; volume in the volume colour, mail as the same filled badge as on the game face
    s += lab("vol 62%", -40, -108, 16, "var(--vol)", 700) + badge(42, -108, 2)
    return s


def toast(text, sub, y=24, w=240, accent=None, action=None):
    """r3: second line in text colour (was dim); optional tappable action pill under it."""
    h = 104 if action else 60
    bar = f'<div style="left:0;top:0;width:6px;height:{h}px;background:{accent}"></div>' if accent else ""
    act = (f'<div style="left:{w / 2 - 62}px;top:58px;width:124px;height:36px;border-radius:18px;background:var(--text);color:var(--bg);'
           f'font-size:15px;font-weight:700;display:flex;align-items:center;justify-content:center"><span class="s">{action}</span></div>') if action else ""
    return (f'<div style="left:{180 - w / 2}px;top:{180 + y - 30}px;width:{w}px;height:{h}px;border-radius:16px;background:var(--surf2);'
            f'overflow:hidden;box-shadow:0 6px 24px rgba(0,0,0,.45)">{bar}'
            f'<div style="left:0;top:8px;width:{w}px;text-align:center;font-size:16px;font-weight:700;color:var(--text)">{text}</div>'
            f'<div style="left:0;top:32px;width:{w}px;text-align:center;font-size:14px;font-weight:600;color:var(--text);opacity:.82">{sub}</div>{act}</div>')


# ---------- game face (issue #6 Perde) ----------
def fpsc(f): return "var(--good)" if f >= 60 else ("var(--mid)" if f >= 30 else "var(--bad)")


def game(fps=75, vol=62, turning=False, word=False, font_cls="", radius=4, deco=""):
    s = (f'<div style="left:0;top:0;width:360px;height:182px;background:var(--gametop)"></div>'
         f'<div style="left:0;top:182px;width:360px;height:178px;background:var(--surf)"></div>')
    r = 165
    x0, y0 = pt(160, r); x1, y1 = pt(20, r); xf, yf = pt(160 - 140 * vol / 100, r)
    col, op = ("var(--vol)", 1) if turning else (("var(--vol)", .75 if R3 else .45) if R2 else ("var(--dim)", 1))
    s += svg(f'<path d="M{x0:.1f},{y0:.1f} A{r},{r} 0 0 0 {x1:.1f},{y1:.1f}" style="stroke:var(--track)" stroke-width="10" fill="none" stroke-linecap="round"/>'
             f'<path d="M{x0:.1f},{y0:.1f} A{r},{r} 0 0 0 {xf:.1f},{yf:.1f}" style="stroke:{col};stroke-opacity:{op}" stroke-width="10" fill="none" stroke-linecap="round"/>')
    if R3:   # thin accent seam between the halves: the theme's own colour on the game face
        s += f'<div style="left:0;top:181px;width:360px;height:2px;background:var(--accent);opacity:.8"></div>'
    s += deco
    s += lab("&#8964; pages", 0, -154, 14, "var(--dim)", cls=font_cls)
    s += (lab(GAME, -30, -130, 15, "var(--gamehi)", 700, cls=font_cls) if R3 else lab(GAME, -30, -130, 14, "var(--game)", 700, cls=font_cls)) + badge(56, -130, 2)
    ms = f"{1000 / fps:.1f} ms"
    unit = ("SMOOTH" if fps >= 60 else "OK" if fps >= 30 else "LOW") if word else "FPS"
    s += (f'<div class="{font_cls}" style="left:0;top:64px;width:360px;height:52px;display:flex;justify-content:center;align-items:center;gap:6px">'
          f'<span class="s" style="font-size:48px;font-weight:700;line-height:1;color:{fpsc(fps)}">{fps}</span>'
          f'<span class="s" style="display:flex;flex-direction:column;line-height:1.15">'
          f'<b class="s" style="font-size:{14 if word else 16}px;color:{fpsc(fps) if word else "var(--dim)"}">{unit}</b>'
          f'<span class="s" style="font-size:14px;font-weight:600;color:var(--dim)">{"FPS · " if word else ""}{ms}</span></span></div>')
    for i, (name, v, c, extra) in enumerate([("CPU", 34, "var(--bar)", ""), ("GPU", 69, "var(--bar)", " · 71°C"), ("RAM", 58, "var(--bar)", "")]):
        y = 120 + i * 18
        s += (f'<div class="{font_cls}" style="left:62px;top:{y}px;width:236px;height:14px">'
              f'<div style="left:0;top:-1px;width:34px;font-size:13px;font-weight:700;color:var(--dim)">{name}</div>'
              f'<div style="left:36px;top:3px;width:124px;height:8px;border-radius:{radius}px;background:var(--track)"></div>'
              f'<div style="left:36px;top:3px;width:{124 * v / 100:.0f}px;height:8px;border-radius:{radius}px;background:{c}"></div>'
              f'<div style="left:166px;top:-1px;width:70px;font-size:13px;font-weight:700;color:var(--text);white-space:nowrap">{v}%{extra}</div></div>')
    s += labw(TRACK, -14, 204 - 180, 180, 16, cls=font_cls) + (lab("&#8801;", 86, 24, 22, "var(--text)", 700) if R3 else lab("&#8801;", 92, 24, 20, "var(--dim)", 700))
    s += labw(ARTIST, 0, 48, 190, 14, "var(--dim)", cls=font_cls)
    s += btn(-72, 96, 62, PREV, bg="var(--surf2)") + btn(0, 96, 62, PAUSE, bg="var(--bg)") + btn(72, 96, 62, NEXT, bg="var(--surf2)")
    if R3:
        s += lab(f"vol {vol}%", 0, 148, 16 if turning else 15, "var(--vol)", 700, extra="" if turning else "opacity:.85", cls=font_cls)
    else:
        s += lab(f"vol {vol}%", 0, 148, 16 if turning else 14, "var(--vol)" if turning else "var(--dim)", 700, cls=font_cls)
    return s


# =================================================================== v1 Kartela (round 3)
T = {n: theme(n, "fixed") for n in ORDER}
ITEMS = ["auto"] + ORDER


def palette_icon(d=12):
    return (f'<i class="s" style="display:block;width:{d}px;height:{d}px;border-radius:50%;margin-right:4px;'
            f'background:conic-gradient(#7aa2f7 0 25%,#9ece6a 0 50%,#e0af68 0 75%,#f7768e 0);box-shadow:0 0 0 1.5px var(--bg)"></i>')


def dv1(active, ca="var(--text)", c="var(--dim)", y=331):
    """7 page dots; r3: the first one (Theme page) is a small four-colour palette disc instead of a ring."""
    s = f'<div style="left:110px;top:{y - 3}px;width:140px;height:16px;display:flex;justify-content:center;align-items:center;gap:5px">'
    for i in range(7):
        if i == 0:
            s += palette_icon(14 if active == 0 else 12)
            continue
        w = 18 if i == active else 6
        s += f'<i class="s" style="display:block;width:{w}px;height:6px;border-radius:3px;background:{ca if i == active else c}"></i>'
    return s + "</div>"


def swatch(it, d):
    if it == "auto":
        return (f'<div style="left:0;top:0;width:{d}px;height:{d}px;border-radius:50%;background:conic-gradient(#7aa2f7,#9ece6a,#e0af68,#f7768e,#7aa2f7)"></div>'
                f'<div style="left:{d / 2 - d * .2}px;top:{d / 2 - d * .2}px;width:{d * .4}px;height:{d * .4}px;border-radius:50%;background:var(--bg)"></div>')
    tt = RAW[it]
    return (f'<div style="left:0;top:0;width:{d}px;height:{d}px;border-radius:50%;background:#{tt["bg"]};box-shadow:inset 0 0 0 1px #{mix(tt["bg"], tt["text"], .35)}"></div>'
            f'<div style="left:{d * .26}px;top:{d * .26}px;width:{d * .48}px;height:{d * .48}px;border-radius:50%;'
            f'background:conic-gradient(#{tt["accent"]} 0 50%,#{tt["text"]} 50% 100%)"></div>')


def pill(x, w, label, primary, y=286, h=44):
    bg, fg, bd = ("var(--text)", "var(--bg)", "var(--text)") if primary else ("transparent", "var(--text)", "var(--line)")
    return (f'<div style="left:{x}px;top:{y}px;width:{w}px;height:{h}px;border-radius:{h / 2}px;background:{bg};border:2px solid {bd};'
            f'color:{fg};font-size:15px;font-weight:700;display:flex;align-items:center;justify-content:center"><span class="s">{label}</span></div>')


def actions(applied=False, y=286):
    """Cancel + Apply side by side (44 px tall). At y=286..330 the round panel is >= 210 px wide."""
    if applied:
        return pill(130, 100, "Active", False, y)
    return pill(78, 98, "Cancel", False, y) + pill(184, 98, "Apply", True, y)


def state_line(focus, active, sys_now):
    """One word for following the system: Auto. Manual themes are called 'manual'."""
    if focus == "auto":
        return f"Auto uses Omarchy: {NICE[sys_now]}"
    if focus == active:
        return "Active · manual · Auto off"
    now = f"Auto · {NICE[sys_now]}" if active == "auto" else f"{NICE[active]} · manual"
    return f"Now: {now}"


def picker1(focus="catppuccin", active="auto", sys_now="tokyo-night"):
    """Theme page while turning. The whole page is drawn in the focused palette (live), swatch arc on top with a
    position counter, name + state line, a mid-size Home preview, Cancel / Apply."""
    fi = ITEMS.index(focus)
    s = ""
    for k in range(-3, 4):
        i = fi + k
        if not 0 <= i < len(ITEMS):
            continue
        it = ITEMS[i]
        ang = -90 + k * 22
        x, y = pt(ang, 152)
        d = 36 if k == 0 else 24
        ring_ = "box-shadow:0 0 0 3px var(--text);" if k == 0 else ""
        s += f'<div style="left:{x - d / 2}px;top:{y - d / 2}px;width:{d}px;height:{d}px;border-radius:50%;{ring_}">{swatch(it, d)}</div>'
        if it == active:
            cx, cy = pt(ang, 152 - d / 2 - 9)
            s += (f'<div style="left:{cx - 8}px;top:{cy - 8}px;width:16px;height:16px;border-radius:8px;background:var(--good);color:#0b0b0e;'
                  f'font-size:11px;font-weight:700;display:flex;align-items:center;justify-content:center"><span class="s">&#10003;</span></div>')
    name = "Auto" if focus == "auto" else NICE[focus]
    s += labw(f'{name} <span class="s" style="font-size:13px;color:var(--dim);font-weight:600">&nbsp;{fi + 1}/{len(ITEMS)}</span>', 0, -100, 240, 19, "var(--text)", 700)
    s += labw(state_line(focus, active, sys_now), 0, -76, 250, 14, "var(--text)", 600, extra="opacity:.8")
    pv = T[sys_now] if focus == "auto" else T[focus]
    s += mini(home(), pv, .40, 180, 200, "var(--line)")
    s += actions(applied=(focus == active))
    return s


def preview1(focus="catppuccin", view="game", sys_now="tokyo-night"):
    """Full 1:1 preview, shown 0.6 s after the knob stops. Only two things sit on top of the real face: a small name chip
    where the 'pages' hint is, and Cancel / Apply (44 px) over the lower edge. Swipe up/down = Home / Game."""
    inner = home(dots_html=dv1(1)) if view == "home" else game()
    name = "Auto · " + NICE[sys_now] if focus == "auto" else NICE[focus]
    other = "Home" if view == "game" else "Game"
    chip = (f'<div style="left:111px;top:12px;width:138px;height:22px;border-radius:11px;background:var(--text);color:var(--bg);'
            f'font-size:12px;font-weight:700;display:flex;align-items:center;justify-content:center;box-shadow:0 3px 10px rgba(0,0,0,.4)">'
            f'<span class="s">{name} &nbsp;&#8597; {other}</span></div>')
    # one segmented control (no gap, so nothing of the face peeks between the two buttons)
    acts = (f'<div style="left:94px;top:296px;width:172px;height:42px;border-radius:21px;background:var(--surf2);'
            f'box-shadow:0 4px 14px rgba(0,0,0,.45)"></div>'
            + pill(94, 88, "Cancel", False, 296, 42).replace("border:2px solid var(--line)", "border:2px solid transparent")
            + pill(180, 86, "Apply", True, 296, 42))
    return inner + chip + acts


v = "v1"
FOOT1 = ("<b>Kartela:</b> tema = yalnız renk paleti. Home'un solunda yedinci bir <b>Theme</b> sayfası; sayfa noktalarında ilk nokta "
         "dört renkli küçük palet diski. Sistemi izlemenin tek adı <b>Auto</b>; elle seçilen tema “manual”. Çevirirken sayfanın tamamı odaktaki "
         "paletle çizilir; düğme durunca 0,6 sn sonra <b>tam ekran 1:1 önizleme</b> açılır. <b>Apply</b> uygular, <b>Cancel</b> ya da sayfadan "
         "kaydırarak çıkmak vazgeçer (1,5 sn “Not applied” kartı). Yeniden başlatma yok: 0,4 sn karartma. ")
write(v, "secim", page("Tema seçmek", "Home'un solunda Theme sayfası: çevirirken kartela, durunca tam ekran önizleme", [
    cell(home(dots_html=dv1(1)), T["tokyo-night"], "Home · Tokyo Night (Auto)",
         "Sayfa noktalarının başında palet diski: Home'un solunda Theme sayfası var. Parmak sağa.", "başlangıç"),
    arrow("&#8594;", "parmak<br>sağa"),
    cell(picker1("catppuccin", "auto"), T["catppuccin"], "Theme sayfası · çevirirken",
         "Çevir: Catppuccin odakta (4/13), sayfanın tamamı Catppuccin renginde. “Now: Auto · Tokyo Night” şu anki tema. Apply'a dokun = T1 biter."),
    arrow("&#8987;", "düğme<br>durunca"),
    cell(preview1("catppuccin", "game"), T["catppuccin"], "Tam ekran önizleme · Game",
         "Oyun ekranı 1:1, gerçek boyutta; üstte küçük ad çipi, altta Cancel / Apply (ses etiketini örter). Parmak yukarı/aşağı = Home ↔ Game. Cancel = eski tema kalır (T2). Apply = 0,4 sn karartma ve “Catppuccin · Auto off” kartı.", "T2"),
], FOOT1 + "T1: parmak sağa, çevir, Apply = 3. T2: parmak sağa, çevir, (bekle: Home önizlemesi), parmak yukarı = Game, Cancel = 4."))
write(v, "omarchy", page("Sistem teması değişince", "Auto'dayken düğme Omarchy'yi izler; manual'de izlemez ama söyler", [
    cell(home(dots_html=dv1(1)) + toast("Theme · Gruvbox", "Auto · from Omarchy", 24), T["gruvbox"], "Auto · Gruvbox",
         "omarchy-theme-set gruvbox: ≈2 sn sonra 0,4 sn karartma, yeni renkler, 3 sn kart.", "T3"),
    cell(home(dots_html=dv1(1)) + toast("Omarchy: Gruvbox", "Not applied · Catppuccin is manual", 24, 270, action="Use Auto"), T["catppuccin"], "Manual Catppuccin'deyken",
         "Düğme değişmez; 6 sn kart nedenini söyler. “Use Auto”ya dokun = hemen Auto'ya dön (T4 = 1). Kart gidince Theme sayfası “Now: Catppuccin · manual” ve Auto'nun hedefini (Gruvbox) gösterir."),
    cell(picker1("auto", "catppuccin", "gruvbox"), T["gruvbox"], "Theme sayfasından Auto'ya dönmek",
         "Sayfa etkin temada açılır (✓ Catppuccin). Çevir en başa: Auto, 1/13. Altında “Auto uses Omarchy: Gruvbox”; sayfa Gruvbox renginde. Apply. (T4 = 3)", "T4"),
], FOOT1 + "macOS'ta Auto = macOS açık/koyu görünümüne göre KnobPilot ya da Catppuccin Latte; satır “Auto uses macOS: Dark” olur."))
strip = (f'<div style="left:108px;top:11px;width:144px;height:24px;border-radius:12px;background:var(--surf2);box-shadow:0 4px 14px rgba(0,0,0,.4);'
         f'font-size:13px;font-weight:700;color:var(--text);display:flex;align-items:center;justify-content:center"><span class="s">Theme · Gruvbox</span></div>')
write(v, "oyun", page("Oyun ekranı her temada", "anlam renkleri sabit: FPS, ses, mesaj, oyun; yük çubukları nötr; ortadaki ince çizgi temanın rengi", [
    cell(game() + strip, T["gruvbox"], "Oyun sürerken Omarchy değişirse",
         "Kart yerine üstte 3 sn ince şerit (“pages” ipucunun yerinde); oyun adı, FPS ve çubuklar kapanmaz. Karartma yok, renkler hemen değişir."),
    cell(game(), T["matte-black"], "Matte Black · 75 FPS",
         "Temanın “green”i sarı, “blue”su turuncu: ikisi de kullanılmaz. İyi FPS yeşil, rozet mavi, çubuklar gri, oyun mor. Ses yayı dururken de sarı.", "T6"),
    cell(game(fps=24, turning=True, vol=40), T["matte-black"], "Matte Black · 24 FPS, ses çevriliyor",
         "Kötü FPS kırmızı, ses parlak sarı: ikisi tek bakışta ayrı."),
], FOOT1 + "Kural: <b>anlamı olan renkler</b> (FPS iyi/orta/kötü, sarı = ses, mavi = mesaj, mor = oyun) temanın rengi o tonda değilse "
   "KnobPilot'un sabit tonuna düşer; açık temada koyulaştırılır. Yük çubukları her temada nötr; temanın kendi rengi yarıları ayıran çizgide."))
write(v, "acik", page("Açık tema", "Catppuccin Latte: açık zemin; kapak üstü ve uyku yüzü karanlık kalır", [
    cell(home(art=True, dots_html=dv1(1, ONART, ONART_DIM)), T["catppuccin-latte"], "Home · kapak", "Kapak karartılır; yazılar ve tuşlar açık. Ses yayı temanın sarısı.", "T5"),
    cell(inbox(dots_html=dv1(4)), T["catppuccin-latte"], "Inbox",
         "Kartlar sayfadan açık ve ince çizgili. Mavi sol şerit = okunmamış; kalın koyu çerçeve = odak (yalnız Discord)."),
    cell(sleep(), T["catppuccin"], "Uyku yüzü",
         "Açık temada uyku yüzü temanın koyu eşine geçer (Latte → Catppuccin): gece ekran beyaz parlamaz. Üstte sarı ses ve mavi mesaj rozeti."),
], FOOT1 + "Açık bir temaya Apply'da kart “Catppuccin Latte · sleep face dark” der. Koyu eşi olmayan açık temada uyku yüzü bg/text yer değiştirir."))


# =================================================================== v2 Stil + renk
T2 = {n: theme(n, "fix") for n in ORDER}


def home_gauge(vol=62, turning=False):
    s = ""
    # 240° dial, ticks every 5 %, labels at 0/50/100
    a0, a1 = 150, 390
    ticks = ""
    for i in range(21):
        a = a0 + (a1 - a0) * i / 20
        r_out, r_in = 168, (150 if i % 5 == 0 else 158)
        x0, y0 = pt(a, r_out); x1, y1 = pt(a, r_in)
        on = i / 20 <= vol / 100
        ticks += f'<line x1="{x0:.1f}" y1="{y0:.1f}" x2="{x1:.1f}" y2="{y1:.1f}" style="stroke:{"var(--vol)" if on else "var(--track)"}" stroke-width="{4 if i % 5 == 0 else 3}" stroke-linecap="round"/>'
    na = a0 + (a1 - a0) * vol / 100
    nx, ny = pt(na, 140); bx, by = pt(na, 112)
    ticks += f'<line x1="{bx:.1f}" y1="{by:.1f}" x2="{nx:.1f}" y2="{ny:.1f}" style="stroke:var(--vol)" stroke-width="5" stroke-linecap="round"/>'
    s += svg(ticks)
    for val, ang in ((0, a0), (50, (a0 + a1) / 2), (100, a1)):
        x, y = pt(ang, 134)
        s += lab(str(val), x - 180, y - 180, 13, "var(--dim)", 700)
    s += box(130, 86, 100, 62, "var(--surf)", 10, "border:2px solid var(--track)")
    s += lab(str(vol), 0, -63, 40, "var(--vol)" if turning else "var(--text)", 700) + lab("VOL", 0, -20, 12, "var(--dim)", 700, "letter-spacing:2px")
    s += labw(TRACK, 0, 16, 210, 16) + labw(ARTIST, 0, 38, 190, 14, "var(--dim)")
    s += (f'<div style="left:88px;top:256px;width:184px;height:44px;border-radius:8px;background:var(--surf);display:flex;justify-content:space-around;align-items:center;font-size:18px">'
          f'<span class="s">{PREV}</span><span class="s" style="color:var(--vol)">{PAUSE}</span><span class="s">{NEXT}</span></div>')
    s += lab("21:47", 0, 140, 13, "var(--dim)", 700)
    return s + dots(0, y=331 + 4) + linkdot()


def term_bar(v, n=12):
    k = round(v / 100 * n)
    return "&#9632;" * k + f'<span class="s" style="color:var(--track)">{"&#9632;" * (n - k)}</span>'


def home_term(vol=62):
    s = box(44, 64, 272, 232, "transparent", 48, "border:2px solid var(--track)")
    s += f'<div class="mono" style="left:0;top:56px;width:360px;text-align:center;font-size:13px;font-weight:700"><span class="s" style="background:var(--bg);padding:0 8px;color:var(--accent)">~/home <span class="s" style="color:var(--dim)">21:47</span></span></div>'
    rows = [("vol", f'<span class="s" style="color:var(--vol)">{term_bar(vol)}</span> {vol}'),
            ("now", "Midnight City (Live…"), ("by", "M83 · Live at the Greek"), ("next", "Wait")]
    for i, (k, val) in enumerate(rows):
        y = 90 + i * 28
        s += (f'<div class="mono" style="left:66px;top:{y}px;width:236px;font-size:14px;white-space:nowrap;overflow:hidden">'
              f'<span class="s" style="color:var(--dim)">{k:<4}</span> <span class="s" style="color:var(--text)">{val}</span></div>').replace("<4}", "")
    s += (f'<div class="mono" style="left:76px;top:222px;width:208px;height:44px;display:flex;justify-content:space-between;font-size:15px;font-weight:700">'
          f'<span class="s" style="border:2px solid var(--track);border-radius:4px;padding:10px 12px">|&lt;</span>'
          f'<span class="s" style="border:2px solid var(--vol);color:var(--vol);border-radius:4px;padding:10px 16px">||</span>'
          f'<span class="s" style="border:2px solid var(--track);border-radius:4px;padding:10px 12px">&gt;|</span></div>')
    s += f'<div class="mono" style="left:130px;top:306px;width:100px;text-align:center;font-size:12px;color:var(--dim)">[1]2 3 4 5 6</div>'
    return s


def game_gauge(fps=75, vol=62):
    # FPS on a speedometer 0..144 with coloured zones, music strip below
    a0, a1 = 150, 390
    zone = lambda f: a0 + (a1 - a0) * f / 144
    s = svg(arc(160, a0, zone(30), 10, "var(--bad)", "butt", .9) + arc(160, zone(30), zone(60), 10, "var(--mid)", "butt", .9)
            + arc(160, zone(60), a1, 10, "var(--good)", "butt", .9))
    na = zone(min(fps, 144)); nx, ny = pt(na, 172); bx, by = pt(na, 144)
    s += svg(f'<line x1="{bx:.1f}" y1="{by:.1f}" x2="{nx:.1f}" y2="{ny:.1f}" style="stroke:var(--text)" stroke-width="5" stroke-linecap="round"/>')
    s += lab(GAME, 0, -124, 14, "var(--game)", 700)
    s += lab(str(fps), 0, -66, 52, fpsc(fps), 700) + lab(f"FPS · {1000 / fps:.1f} ms", 0, -28, 13, "var(--dim)", 700)
    s += lab("CPU 34 · GPU 69 · 71°C", 0, -4, 13, "var(--dim)", 700)
    s += box(60, 196, 240, 108, "var(--surf)", 12)
    s += labw(TRACK, 0, 36, 200, 15) + labw(ARTIST, 0, 56, 180, 13, "var(--dim)")
    s += (f'<div style="left:92px;top:252px;width:176px;height:40px;display:flex;justify-content:space-around;align-items:center;font-size:18px">'
          f'<span class="s">{PREV}</span><span class="s" style="color:var(--vol)">{PAUSE}</span><span class="s">{NEXT}</span></div>')
    s += badge(0, 136, 2) + lab(f"vol {vol}%", 0, 158, 12, "var(--dim)", 700)
    return s


def game_term(fps=24, vol=62):
    s = box(44, 64, 272, 232, "transparent", 48, "border:2px solid var(--game)")
    s += f'<div class="mono" style="left:0;top:56px;width:360px;text-align:center;font-size:13px;font-weight:700"><span class="s" style="background:var(--bg);padding:0 8px;color:var(--game)">~/game bg3_dx11</span></div>'
    s += f'<div class="mono" style="left:0;top:76px;width:360px;text-align:center;font-size:42px;font-weight:700;color:{fpsc(fps)}">{fps}<span class="s" style="font-size:15px;color:var(--dim)"> fps {1000 / fps:.1f}ms</span></div>'
    rows = [("cpu", 34, "var(--teal)"), ("gpu", 69, "var(--blue)"), ("ram", 58, "var(--dim)")]
    for i, (k, val, c) in enumerate(rows):
        s += (f'<div class="mono" style="left:72px;top:{134 + i * 20}px;width:230px;font-size:13px;white-space:nowrap">'
              f'<span class="s" style="color:var(--dim)">{k} </span><span class="s" style="color:{c}">{term_bar(val, 10)}</span> {val}%</div>')
    s += f'<div class="mono" style="left:66px;left:72px;top:198px;width:216px;font-size:14px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis">&#9834; Midnight City (Live at…</div>'
    s += (f'<div class="mono" style="left:76px;top:224px;width:208px;height:40px;display:flex;justify-content:space-between;font-size:14px;font-weight:700">'
          f'<span class="s" style="border:2px solid var(--track);border-radius:4px;padding:8px 12px">|&lt;</span>'
          f'<span class="s" style="border:2px solid var(--vol);color:var(--vol);border-radius:4px;padding:8px 16px">||</span>'
          f'<span class="s" style="border:2px solid var(--track);border-radius:4px;padding:8px 12px">&gt;|</span></div>')
    s += f'<div class="mono" style="left:0;top:306px;width:360px;text-align:center;font-size:12px;color:var(--dim)">^ pages · vol {vol}% · [&#9993;2]</div>'
    return s


def panel2(style="Halo", color="Catppuccin", focus="color", sub="Omarchy: tokyo-night"):
    """Quick panel pulled down from the top edge: covers the top 60 %, the page stays live underneath."""
    s = box(0, 0, 360, 214, "var(--surf2)", 0, "box-shadow:0 8px 24px rgba(0,0,0,.45)")
    s += lab("&#9728;", -66, -134, 16, "var(--dim)") + box(132, 40, 110, 8, "var(--track)", 4) + box(132, 40, 80, 8, "var(--text)", 4)
    for i, (k, val, f) in enumerate([("Style", style, focus == "style"), ("Colors", color, focus == "color")]):
        y = 66 + i * 58
        bd = "border:3px solid var(--vol);" if f else "border:3px solid transparent;"
        s += (f'<div style="left:40px;top:{y}px;width:280px;height:50px;border-radius:12px;background:var(--surf);{bd}">'
              f'<div style="left:14px;top:14px;font-size:14px;color:var(--dim);font-weight:600">{k}</div>'
              f'<div style="left:78px;top:12px;width:184px;text-align:right;font-size:17px;font-weight:700;white-space:nowrap;overflow:hidden;text-overflow:ellipsis">'
              f'&#8249; {val} &#8250;</div></div>')
    s += lab(sub, -40, 10, 13, "var(--dim)")
    s += (f'<div style="left:236px;top:176px;width:76px;height:30px;border-radius:15px;background:var(--vol);color:var(--onvol);font-size:15px;'
          f'font-weight:700;display:flex;align-items:center;justify-content:center"><span class="s">Done</span></div>')
    s += box(162, 206, 36, 4, "var(--dim)", 2)
    return s


v = "v2"
FOOT2 = ("<b>Stil + renk:</b> tema iki ayrı seçim. <b>Style</b> = çizim dili (Halo bugünkü halkalar, Gauge ibreli kadran, Term "
         "terminal kutuları; Term için JetBrains Mono ≈ +90 KB flash). <b>Colors</b> = palet (Auto ya da 12 gömülü tema). İkisi de "
         "her sayfanın <b>üst kenarından aşağı çekilen</b> hızlı panelde; panel üstü kaplar, altta sayfa canlı yeni görünüşle çizilir. ")
write(v, "secim", page("Tema seçmek", "her sayfada üst kenardan aşağı çek: hızlı panel", [
    cell(home() + hand(-12, -186, "&#9759;"), T2["tokyo-night"], "Home · Halo · Tokyo Night (Auto)", "Üst kenar şeridinden parmak aşağı.", "başlangıç"),
    arrow("&#8595;", "üst kenardan<br>aşağı çek"),
    cell(home_gauge() + panel2("Gauge", "Catppuccin", "color", "Omarchy: tokyo-night"), T2["catppuccin"], "Hızlı panel",
         "Satıra dokun = odak; düğmeyi çevir = değer. Altta Home canlı değişir (T2: beğenmezsen panelin dışına dokun, eski hâl döner)."),
    arrow("&#9757;", "Done"),
    cell(home_gauge(), T2["catppuccin"], "Gauge · Catppuccin", "Done = kalıcı. Kart yok: değişikliği zaten panelin altında gördün."),
], FOOT2 + "T1: aşağı çek, Colors'a dokun, çevir, Done = 4. Yeniden başlatma yok: stil değişince sayfalar arka planda yeniden kurulur (≈0,3 sn)."))
write(v, "omarchy", page("Sistem teması değişince", "Colors = Auto ise yalnız renkler izlenir; stil düğmenin kendi seçimi", [
    cell(home_term(), T2["tokyo-night"], "Term · Auto (Tokyo Night)", "omarchy-theme-set gruvbox.", "T3"),
    arrow("&#8635;", "≈2 sn"),
    cell(home_term(), T2["gruvbox"], "Term · Auto (Gruvbox)", "Renkler 0,4 sn içinde geçer; stil Term kalır. Kart çıkmaz, panelde “Omarchy: gruvbox” yazar."),
    cell(home_term() + panel2("Term", "Auto", "color", "Omarchy: gruvbox"), T2["gruvbox"], "Auto'ya dönmek",
         "Elle Catppuccin'deyken: aşağı çek, Colors, çevir en başa “Auto”, Done = 4.", "T4"),
], FOOT2 + "macOS'ta Auto = macOS açık/koyu görünümü + sistem vurgu rengi (accent) tek renk olarak."))
write(v, "oyun", page("Oyun ekranı her stilde", "renkler temadan; adıyla uyuşmayan renk düzeltilir", [
    cell(game(), T2["tokyo-night"], "Halo · Tokyo Night · 75", "Issue #6'daki Perde yüzü, temanın renkleriyle."),
    cell(game_gauge(75), T2["matte-black"], "Gauge · Matte Black · 75", "Kadranda kırmızı/sarı/yeşil bölgeler; ibre FPS'i gösterir. Temanın “green”i sarı olduğundan yeşil yerine sabit yeşil kullanıldı.", "T6"),
    cell(game_term(24), T2["matte-black"], "Term · Matte Black · 24", "Düşük FPS kırmızı. Çerçeve oyun rengi (mor); ses ‘||’ tuşu sarı."),
], FOOT2 + "Düzeltme kuralı: temanın green/yellow/red/magenta rengi adının tonunda değilse (ör. green = sarı) yerine KnobPilot'un sinyal rengi girer; uyuyorsa temanınki kullanılır."))
write(v, "acik", page("Açık tema", "Catppuccin Latte, üç stil", [
    cell(home(art=True), T2["catppuccin-latte"], "Halo · kapak", "Kapak karartılır, yazılar açık kalır.", "T5"),
    cell(inbox(cls="mono", radius=4), T2["catppuccin-latte"], "Term · Inbox", "Term'de kartlar köşeli ve tek aralıklı yazı."),
    cell(sleep(), T2["catppuccin-latte"], "Gauge · uyku yüzü (kapak yokken)", "Açık zeminde koyu saat; uyku yüzü her stilde aynı düzen, yalnız yazı tipi stile uyar."),
], FOOT2 + "Uyku yüzü stile uyar (Term'de büyük saat tek aralıklı yazıyla)."))


# ------------------------------------------------------------------- v2 round 2 (overrides the round-1 drawings above)
T2 = {n: theme(n, "fix") for n in ORDER}


def grab():
    """Top-edge handle: the quick panel is pulled from this 24 px band only."""
    return '<div style="left:160px;top:7px;width:40px;height:5px;border-radius:3px;background:var(--dim);opacity:.8"></div>'


def ctrl_row(y, h=44, w=184, mono=False):
    cls = "mono" if mono else ""
    return (f'<div class="{cls}" style="left:{180 - w / 2}px;top:{y}px;width:{w}px;height:{h}px;border-radius:{4 if mono else 10}px;background:var(--surf);'
            f'display:flex;justify-content:space-around;align-items:center;font-size:18px">'
            f'<span class="s">{PREV}</span><span class="s">{PAUSE}</span><span class="s">{NEXT}</span></div>')


def home_gauge(vol=62, turning=False):
    s = ""
    a0, a1 = 150, 390
    ticks = ""
    for i in range(21):
        a = a0 + (a1 - a0) * i / 20
        r_out, r_in = 166, (148 if i % 5 == 0 else 156)
        x0, y0 = pt(a, r_out); x1, y1 = pt(a, r_in)
        on = i / 20 <= vol / 100
        ticks += f'<line x1="{x0:.1f}" y1="{y0:.1f}" x2="{x1:.1f}" y2="{y1:.1f}" style="stroke:{"var(--vol)" if on else "var(--track)"}" stroke-width="{4 if i % 5 == 0 else 3}" stroke-linecap="round"/>'
    na = a0 + (a1 - a0) * vol / 100
    nx, ny = pt(na, 140); bx, by = pt(na, 112)
    ticks += f'<line x1="{bx:.1f}" y1="{by:.1f}" x2="{nx:.1f}" y2="{ny:.1f}" style="stroke:var(--vol)" stroke-width="5" stroke-linecap="round"/>'
    s += svg(ticks)
    for val, ang in ((0, a0), (100, a1)):
        x, y = pt(ang, 132)
        s += lab(str(val), x - 180, y - 180, 13, "var(--dim)", 700)
    s += box(130, 84, 100, 62, "var(--surf)", 10, "border:2px solid var(--track)")
    s += lab(str(vol), 0, -65, 40, "var(--vol)" if turning else "var(--text)", 700) + lab("VOL", 0, -20, 12, "var(--dim)", 700, "letter-spacing:2px")
    s += labw(TRACK, 0, 16, 210, 16) + labw(ARTIST, 0, 38, 190, 14, "var(--dim)")
    s += ctrl_row(256)
    s += lab("21:47", 0, 140, 13, "var(--dim)", 700)
    return s + dots(0, y=335) + grab()


def home_term(vol=62):
    s = box(44, 64, 272, 232, "transparent", 48, "border:2px solid var(--track)")
    s += f'<div class="mono" style="left:0;top:56px;width:360px;text-align:center;font-size:13px;font-weight:700"><span class="s" style="background:var(--bg);padding:0 8px;color:var(--accent)">~/home <span class="s" style="color:var(--dim)">21:47</span></span></div>'
    s += (f'<div class="mono" style="left:66px;top:84px;width:230px;white-space:nowrap;display:flex;align-items:baseline;gap:10px">'
          f'<span class="s" style="font-size:34px;font-weight:700;color:var(--vol)">{vol}</span>'
          f'<span class="s" style="font-size:13px;color:var(--vol)">{term_bar(vol, 10)}</span></div>')
    rows = [("now", "Midnight City (Live…"), ("by", "M83 · Live at the Greek")]
    for i, (k, val) in enumerate(rows):
        s += (f'<div class="mono" style="left:66px;top:{136 + i * 26}px;width:230px;font-size:14px;white-space:nowrap;overflow:hidden">'
              f'<span class="s" style="color:var(--dim)">{k} </span><span class="s">{val}</span></div>')
    s += ctrl_row(212, 44, 200, True)
    s += f'<div class="mono" style="left:110px;top:272px;width:140px;text-align:center;font-size:12px;color:var(--dim)">[1]2 3 4 5 6</div>'
    return s + grab()


def game_gauge(fps=75, vol=62):
    a0, a1 = 150, 390
    zone = lambda f: a0 + (a1 - a0) * f / 144
    s = svg(arc(160, a0, zone(30), 10, "var(--bad)", "butt", .9) + arc(160, zone(30), zone(60), 10, "var(--mid)", "butt", .9)
            + arc(160, zone(60), a1, 10, "var(--good)", "butt", .9))
    na = zone(min(fps, 144)); nx, ny = pt(na, 150); bx, by = pt(na, 128)
    s += svg(f'<line x1="{bx:.1f}" y1="{by:.1f}" x2="{nx:.1f}" y2="{ny:.1f}" style="stroke:var(--text)" stroke-width="5" stroke-linecap="round"/>')
    s += lab("&#8964; pages", -58, -138, 13, "var(--dim)")
    s += lab(GAME, -30, -120, 14, "var(--game)", 700) + badge(54, -120, 2)
    s += lab(str(fps), 0, -70, 50, fpsc(fps), 700) + lab(f"FPS · {1000 / fps:.1f} ms", 0, -34, 13, "var(--dim)", 700)
    s += lab("CPU 34% · GPU 69% 71°C", 0, -12, 13, "var(--dim)", 700) + lab("RAM 58%", 0, 6, 13, "var(--dim)", 700)
    s += box(64, 202, 232, 96, "var(--surf)", 12)
    s += labw(TRACK, 0, 40, 200, 15) + labw(ARTIST, 0, 60, 180, 13, "var(--dim)")
    s += (f'<div style="left:92px;top:252px;width:176px;height:40px;display:flex;justify-content:space-around;align-items:center;font-size:18px">'
          f'<span class="s">{PREV}</span><span class="s">{PAUSE}</span><span class="s">{NEXT}</span></div>')
    s += box(140, 310, 80, 6, "var(--track)", 3) + box(140, 310, 80 * vol / 100, 6, "var(--vol)", 3)
    s += lab(f"vol {vol}%", 0, 150, 12, "var(--vol)", 700)
    return s + grab()


def game_term(fps=24, vol=62):
    s = box(44, 64, 272, 232, "transparent", 48, "border:2px solid var(--game)")
    s += (f'<div class="mono" style="left:0;top:56px;width:360px;text-align:center;font-size:13px;font-weight:700">'
          f'<span class="s" style="background:var(--bg);padding:0 8px;color:var(--game)">~/game bg3_dx11 '
          f'<span class="s" style="background:var(--mail);color:var(--onmail);padding:0 5px;border-radius:3px">&#9993;2</span></span></div>')
    s += f'<div class="mono" style="left:0;top:80px;width:360px;text-align:center;font-size:40px;font-weight:700;color:{fpsc(fps)}">{fps}<span class="s" style="font-size:14px;color:var(--dim)"> fps {1000 / fps:.1f}ms</span></div>'
    rows = [("cpu", 34, ""), ("gpu", 69, " 71°C"), ("ram", 58, "")]
    for i, (k, val, ex) in enumerate(rows):
        s += (f'<div class="mono" style="left:72px;top:{134 + i * 19}px;width:230px;font-size:13px;white-space:nowrap">'
              f'<span class="s" style="color:var(--dim)">{k} </span><span class="s" style="color:var(--bar)">{term_bar(val, 8)}</span> {val}%{ex}</div>')
    s += f'<div class="mono" style="left:72px;top:194px;width:216px;font-size:14px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis">&#9834; Midnight City (Live at…</div>'
    s += ctrl_row(220, 38, 200, True)
    s += (f'<div class="mono" style="left:0;top:266px;width:360px;text-align:center;font-size:13px;color:var(--vol)">vol {term_bar(vol, 10)} {vol}%</div>')
    s += f'<div class="mono" style="left:0;top:304px;width:360px;text-align:center;font-size:12px;color:var(--dim)">&#8964; pages</div>'
    return s + grab()


def panel2(tab="colors", value="Catppuccin", pos="3/13", auto_on=False, sub="Omarchy: Tokyo Night"):
    """Compact quick panel: top ~45 %. Tabs, one value row (turn the knob), Cancel / Auto / Done.
    While it is open the page below is live but does not take touches."""
    s = box(0, 0, 360, 166, "var(--surf2)", 0, "box-shadow:0 8px 24px rgba(0,0,0,.45)")
    s += (f'<div style="left:110px;top:20px;width:140px;height:30px;border-radius:15px;background:var(--surf);display:flex;padding:3px">'
          + "".join(f'<span class="s" style="flex:1;border-radius:12px;display:flex;align-items:center;justify-content:center;font-size:13px;font-weight:700;'
                    f'{"background:var(--text);color:var(--bg)" if t == tab else "color:var(--dim)"}">{t.title()}</span>' for t in ("style", "colors"))
          + '</div>')
    s += (f'<div style="left:56px;top:58px;width:248px;height:44px;border-radius:12px;background:var(--surf);border:3px solid var(--text)">'
          f'<div style="left:10px;top:9px;font-size:18px;color:var(--dim)">&#8249;</div>'
          f'<div style="left:28px;top:9px;width:160px;text-align:center;font-size:17px;font-weight:700;white-space:nowrap;overflow:hidden;text-overflow:ellipsis">{value}</div>'
          f'<div style="left:192px;top:12px;font-size:12px;color:var(--dim);font-weight:700">{pos}</div>'
          f'<div style="left:226px;top:9px;font-size:18px;color:var(--dim)">&#8250;</div></div>')
    for x, w, t, on in ((62, 72, "Cancel", False), (144, 72, "Auto", auto_on), (226, 72, "Done", True)):
        if t == "Auto":
            bg, fg = ("var(--good)", "#0b0b0e") if auto_on else ("transparent", "var(--text)")
            bd = "border:2px solid var(--good);" if not auto_on else ""
        elif t == "Done":
            bg, fg, bd = "var(--text)", "var(--bg)", ""
        else:
            bg, fg, bd = "transparent", "var(--text)", "border:2px solid var(--dim);"
        s += (f'<div style="left:{x}px;top:112px;width:{w}px;height:32px;border-radius:16px;background:{bg};color:{fg};{bd}font-size:14px;'
              f'font-weight:700;display:flex;align-items:center;justify-content:center"><span class="s">{t}</span></div>')
    s += lab(sub, 0, -26, 12, "var(--dim)", 600)
    return s


def halo_home(**kw):
    return home(**kw) + grab()


v = "v2"
FOOT2 = ("<b>Stil + renk:</b> tema iki ayrı seçim. <b>Style</b> = çizim dili (Halo bugünkü halkalar, Gauge ibreli kadran, Term terminal "
         "kutuları; Term için JetBrains Mono ≈ +90 KB flash). <b>Colors</b> = palet (Auto + 12 gömülü tema). İkisi de her sayfada en üstteki "
         "<b>tutamaktan</b> (24 px şerit) aşağı çekilen hızlı panelde. Panel ekranın üst %45'ini kaplar; altta sayfa canlı yeni görünüşle "
         "çizilir ama dokunuş almaz. <b>Cancel</b> = geri al, <b>Auto</b> = sistem temasını izle, <b>Done</b> = kalıcı. ")
write(v, "secim", page("Tema seçmek", "her sayfada üstteki tutamaktan aşağı çek: hızlı panel", [
    cell(halo_home() + hand(-12, -184, "&#9759;"), T2["tokyo-night"], "Home · Halo · Tokyo Night (Auto)", "En üstteki tutamaktan parmak aşağı.", "başlangıç"),
    arrow("&#8595;", "tutamaktan<br>aşağı çek"),
    cell(halo_home() + panel2("colors", "Catppuccin", "3/13"), T2["catppuccin"], "Hızlı panel · Colors",
         "Panel son kullanılan sekmede açılır (Colors). Düğmeyi çevir: değer ve alttaki Home canlı değişir. Beğenmezsen Cancel (T2)."),
    arrow("&#9757;", "Done"),
    cell(halo_home(), T2["catppuccin"], "Halo · Catppuccin", "Stil aynı kaldı, yalnız renk değişti. Auto kapandı."),
], FOOT2 + "T1: aşağı çek, çevir, Done = 3. Oyun ekranı önizlemesi için panel oyun ekranında açılır: altta oyun yüzü canlı görünür."))
write(v, "omarchy", page("Sistem teması ve stil", "Auto yalnız renkleri izler; stil düğmenin kendi seçimi", [
    cell(home_term() + toast("Theme · Gruvbox", "from Omarchy", 30, 230), T2["gruvbox"], "Term · Auto · Gruvbox",
         "omarchy-theme-set gruvbox: ≈2 sn sonra renkler 0,4 sn'de geçer, stil Term kalır; 2 sn kart.", "T3"),
    cell(home_gauge() + panel2("style", "Gauge", "2/3", True, "colors: Auto · Gruvbox"), T2["gruvbox"], "Stil değiştirmek",
         "Style sekmesi: Halo / Gauge / Term. Altta Home Gauge çizilir. Done."),
    cell(halo_home() + panel2("colors", "Catppuccin", "3/13", False, "Omarchy: Gruvbox"), T2["catppuccin"], "Auto'ya dönmek",
         "Elle Catppuccin'deyken: aşağı çek, Auto'ya dokun = 2. Auto yeşil yanar, renkler hemen Gruvbox olur; Done gerekmez.", "T4"),
], FOOT2 + "macOS'ta Auto = macOS açık/koyu görünümü + sistem vurgu rengi."))
write(v, "oyun", page("Oyun ekranı her stilde", "aynı bilgiler ve aynı hareketler her stilde; anlam renkleri düzeltilir", [
    cell(game() + grab(), T2["tokyo-night"], "Halo · Tokyo Night · 75", "Perde yüzü. Sayfalara: tutamağın altından parmak aşağı (⌄ pages); tutamaktan çekiş = hızlı panel."),
    cell(game_gauge(75), T2["matte-black"], "Gauge · Matte Black · 75", "FPS ibresi bölgeli kadranda. Temanın “green”i sarı: yerine sinyal yeşili. Ses altta sarı çubuk, rozet mavi.", "T6"),
    cell(game_term(24), T2["matte-black"], "Term · Matte Black · 24", "Kötü FPS kırmızı, ses sarı çubuk, rozet başlıkta mavi, çubuklar nötr. Sayfalara: ekranın ortasından parmak aşağı (tutamaktan değil)."),
], FOOT2 + "Her stilde: oyun adı mor, FPS + ms, CPU/GPU/RAM, şarkı, 3 medya tuşu, sarı ses göstergesi, mavi ✉ rozeti. "
   "Düzeltme: temanın green/yellow/red/blue/magenta rengi adının tonunda değilse KnobPilot'un sinyal rengi girer."))
write(v, "acik", page("Açık tema", "Catppuccin Latte; uyku yüzü koyu kalır", [
    cell(halo_home(art=True), T2["catppuccin-latte"], "Halo · kapak", "Kapak karartılır, yazılar açık kalır.", "T5"),
    cell(inbox(cls="mono", radius=4) + grab(), T2["catppuccin-latte"], "Term · Inbox", "Okunmamış kartlarda mavi sol şerit; odak ayrı çerçeve. İkincil yazı koyulaştırıldı."),
    cell(sleep(), T2["catppuccin"], "Uyku yüzü", "Açık temada uyku yüzü koyu eşine geçer (Latte → Catppuccin). ♪ = çalıyor; üstte ses ve mesaj özeti."),
], FOOT2 + "Stil uyku yüzünde yalnız yazı tipini değiştirir; düzen her stilde aynı."))


# =================================================================== v3 Dünyalar
WORLDS = {
    "neon": dict(bg="07060d", surf="15121f", surf2="221c33", track="2a2440", text="f4f1ff", dim="8f86ad", accent="fcee0a",
                 blue="00e5ff", teal="00e5ff", claude="ff2a6d", good="39ff88", mid="fcee0a", bad="ff2a6d", vol="fcee0a",
                 game="c86bff", gametop="120a22", onvol="07060d", onblue="07060d", ongame="07060d", _light=False, _name="Neon"),
    "medallion": dict(bg="0a0c0f", surf="15181d", surf2="1f232a", track="262a31", text="e8dfc8", dim="8a8270", accent="c9b27c",
                      blue="7fa7c9", teal="8fb3a0", claude="c9774e", good="8fc07a", mid="d8b45a", bad="c85a4a", vol="c9b27c",
                      game="a88bd0", gametop="12121a", onvol="0a0c0f", onblue="0a0c0f", ongame="0a0c0f", _light=False, _name="Medallion"),
    "tabletop": dict(bg="120d16", surf="1d1524", surf2="2a2033", track="2c2236", text="f2e9f7", dim="8f7f9c", accent="f2d36b",
                     blue="7fb2ff", teal="6fd6c2", claude="e07a5f", good="6fd68a", mid="f2d36b", bad="ef5a6f", vol="f2d36b",
                     game="b58cff", gametop="1c1226", onvol="120d16", onblue="120d16", ongame="120d16", _light=False, _name="Tabletop"),
}


def neon_deco():
    return (svg('<polygon points="0,96 70,96 86,80 360,80" style="fill:none;stroke:var(--blue)" stroke-width="1.5" stroke-opacity=".6"/>'
                '<polygon points="0,282 274,282 290,266 360,266" style="fill:none;stroke:var(--claude)" stroke-width="1.5" stroke-opacity=".6"/>')
            + '<div style="left:0;top:0;width:360px;height:360px;background:repeating-linear-gradient(0deg,rgba(255,255,255,.035) 0 1px,transparent 1px 3px)"></div>')


def home_neon(vol=62):
    s = neon_deco()
    s += svg(ring(336, 10, "var(--vol)", vol / 100, a0=150, a1=390).replace('stroke-linecap="round"', 'stroke-linecap="butt"'))
    s += lab("21:47 // LINK OK", 0, -126, 13, "var(--blue)", 800, cls="orb")
    s += lab(str(vol), 2, -58, 58, "var(--claude)", 800, "opacity:.7", cls="orb") + lab(str(vol), 0, -60, 58, "var(--vol)", 800, cls="orb")
    s += lab("VOLUME", 0, -18, 12, "var(--dim)", 800, "letter-spacing:3px", cls="orb")
    s += labw(TRACK.upper(), 0, 18, 220, 14, cls="orb", weight=600) + labw("M83 · LIVE AT THE GREEK", 0, 40, 200, 12, "var(--dim)", cls="orb")
    clip = "clip-path:polygon(10px 0,100% 0,100% calc(100% - 10px),calc(100% - 10px) 100%,0 100%,0 10px)"
    for x, sym, c in ((-82, PREV, "var(--surf2)"), (0, PAUSE, "var(--vol)"), (82, NEXT, "var(--surf2)")):
        fg = "var(--onvol)" if x == 0 else "var(--text)"
        s += (f'<div style="left:{180 + x - 34}px;top:{180 + 96 - 24}px;width:68px;height:48px;background:{c};{clip};display:flex;'
              f'align-items:center;justify-content:center;font-size:18px;color:{fg}"><span class="s">{sym}</span></div>')
    return s + dots(0, ca="var(--vol)", c="var(--dim)") + linkdot()


def medallion_deco():
    t = ""
    for i in range(36):
        a = i * 10
        x0, y0 = pt(a, 176); x1, y1 = pt(a, 168 if i % 3 == 0 else 172)
        t += f'<line x1="{x0:.1f}" y1="{y0:.1f}" x2="{x1:.1f}" y2="{y1:.1f}" style="stroke:var(--accent)" stroke-width="1.5" stroke-opacity=".55"/>'
    t += '<circle cx="180" cy="180" r="162" style="fill:none;stroke:var(--accent)" stroke-width="1" stroke-opacity=".35"/>'
    return svg(t)


def home_medallion(vol=62):
    s = medallion_deco()
    s += svg(ring(306, 6, "var(--vol)", vol / 100))
    s += lab("XXI · XLVII", 0, -118, 14, "var(--dim)", 700, "letter-spacing:2px", cls="cinzel")
    s += lab(str(vol), 0, -62, 48, "var(--text)", 700, cls="cinzel") + lab("Volume", 0, -26, 14, "var(--accent)", 700, cls="cinzel")
    s += labw(TRACK, 0, 10, 200, 16, cls="cinzel") + labw(ARTIST, 0, 34, 180, 14, "var(--dim)", cls="cinzel")
    for x, sym, d in ((-76, PREV, 56), (0, PAUSE, 68), (76, NEXT, 56)):
        s += btn(x, 94, d, sym, bg="var(--surf)", extra="box-shadow:inset 0 0 0 2px var(--accent)")
    s += lab("&#10022;", 0, 142, 14, "var(--accent)")
    return s + linkdot()


def home_tabletop(vol=62):
    hexp = " ".join(f"{x:.1f},{y:.1f}" for x, y in (pt(-90 + 60 * i, 120) for i in range(6)))
    s = svg(f'<polygon points="{hexp}" style="fill:var(--surf);stroke:var(--accent)" stroke-width="2" stroke-opacity=".5"/>'
            + ring(340, 12, "var(--vol)", vol / 100))
    s += lab("21:47 · Session 14", 0, -138, 13, "var(--dim)", 700)
    s += lab(str(vol), 0, -50, 52, "var(--vol)", 700) + lab("volume", 0, -14, 13, "var(--dim)", 700)
    s += labw(TRACK, 0, 22, 170, 15) + labw("M83", 0, 44, 150, 13, "var(--dim)")
    s += btn(-80, 104, 52, PREV, bg="var(--surf2)") + btn(0, 116, 60, PAUSE, bg="var(--surf2)", color="var(--vol)") + btn(80, 104, 52, NEXT, bg="var(--surf2)")
    return s + linkdot()


def game_neon(fps=75):
    s = neon_deco()
    s += lab("// " + GAME.upper(), -24, -128, 13, "var(--game)", 800, cls="orb") + badge(78, -128, 2)
    s += lab(str(fps), 0, -64, 58, fpsc(fps), 800, cls="orb") + lab(f"FPS · {1000 / fps:.1f} MS", 0, -22, 12, "var(--dim)", 800, "letter-spacing:2px", cls="orb")
    for i, (k, val, c) in enumerate([("CPU", 34, "var(--teal)"), ("GPU", 69, "var(--claude)"), ("RAM", 58, "var(--dim)")]):
        y = 186 + i * 16
        s += (f'<div class="orb" style="left:70px;top:{y}px;width:230px;height:12px;font-size:11px;font-weight:800;color:var(--dim)">{k}'
              f'<div style="left:36px;top:3px;width:150px;height:6px;background:var(--track);transform:skewX(-20deg)"></div>'
              f'<div style="left:36px;top:3px;width:{150 * val / 100:.0f}px;height:6px;background:{c};transform:skewX(-20deg)"></div>'
              f'<div style="left:194px;top:0;color:var(--text)">{val}</div></div>')
    s += labw(TRACK.upper(), 0, 64, 210, 12, cls="orb")
    clip = "clip-path:polygon(10px 0,100% 0,100% calc(100% - 10px),calc(100% - 10px) 100%,0 100%,0 10px)"
    for x, sym, c in ((-72, PREV, "var(--surf2)"), (0, PAUSE, "var(--vol)"), (72, NEXT, "var(--surf2)")):
        fg = "var(--onvol)" if x == 0 else "var(--text)"
        s += (f'<div style="left:{180 + x - 30}px;top:{180 + 100 - 21}px;width:60px;height:42px;background:{c};{clip};display:flex;'
              f'align-items:center;justify-content:center;font-size:16px;color:{fg}"><span class="s">{sym}</span></div>')
    s += lab("VOL 62", 0, 146, 12, "var(--dim)", 800, cls="orb")
    return s


def game_medallion(fps=75):
    s = medallion_deco()
    s += svg(ring(306, 6, fpsc(fps), min(fps / 144, 1)))
    s += lab(GAME, -30, -118, 14, "var(--game)", 700, cls="cinzel") + badge(58, -118, 2)
    s += lab(str(fps), 0, -66, 52, fpsc(fps), 700, cls="cinzel") + lab(f"FPS · {1000 / fps:.1f} ms", 0, -28, 14, "var(--accent)", 700, cls="cinzel")
    s += lab("CPU 34 · GPU 69 · 71°", 0, -2, 14, "var(--dim)", 700, cls="cinzel")
    s += labw(TRACK, 0, 32, 190, 15, cls="cinzel")
    for x, sym, d in ((-70, PREV, 50), (0, PAUSE, 60), (70, NEXT, 50)):
        s += btn(x, 86, d, sym, bg="var(--surf)", extra="box-shadow:inset 0 0 0 2px var(--accent)")
    s += lab("vol 62%", 0, 136, 13, "var(--dim)", 700, cls="cinzel")
    return s


def gallery3(world_html, wt, idx, name, sub, strip=None):
    s = mini(world_html, wt, .5, 180, 188, "var(--text)")
    s += lab(name, 0, 120, 18, "var(--text)", 800, "letter-spacing:2px")
    s += lab(sub, 0, 144, 13, "var(--dim)")
    s += dots(idx, 4, y=24)
    s += lab("&#8249;", -160, -10, 28, "var(--dim)") + lab("&#8250;", 160, -10, 28, "var(--dim)")
    if strip:
        s += strip
    return s


def strip3(sel):
    s = '<div style="left:58px;top:50px;width:244px;height:28px;display:flex;justify-content:center;gap:6px">'
    for n in ["auto", "tokyo-night", "catppuccin", "gruvbox", "nord", "catppuccin-latte"]:
        bd = "box-shadow:0 0 0 3px var(--text);" if n == sel else ""
        bg = "conic-gradient(#7aa2f7,#9ece6a,#e0af68,#f7768e,#7aa2f7)" if n == "auto" else f'#{RAW[n]["bg"]}'
        dot = "" if n == "auto" else f'<i class="s" style="display:block;width:10px;height:10px;border-radius:50%;margin:9px;background:#{RAW[n]["accent"]}"></i>'
        s += f'<i class="s" style="display:block;width:28px;height:28px;border-radius:50%;background:{bg};{bd}">{dot}</i>'
    return s + "</div>"


T3 = {n: theme(n, "fix") for n in ORDER}
v = "v3"
FOOT3 = ("<b>Dünyalar:</b> tema = bütün bir görünüş: renk, şekil, yazı tipi, süs, uyku yüzü ve açılış animasyonu birlikte. "
         "Dört dünya: <b>Neon</b> (cyberpunk açılışı), <b>Medallion</b> (madalyon açılışı), <b>Tabletop</b> (d20 açılışı) ve <b>Halo</b> "
         "(bugünkü görünüş; rengi Omarchy'den ya da gömülü temalardan). Herhangi bir sayfada <b>1 sn basılı tut</b> = dünya galerisi. ")
write(v, "secim", page("Dünya seçmek", "her sayfada 1 sn basılı tut: galeri; düğme dünyalar arasında döner", [
    cell(home() + hand(-14, -20), T3["tokyo-night"], "Home · Halo · Tokyo Night (Auto)", "Ekranın boş bir yerine 1 sn basılı tut.", "başlangıç"),
    arrow("&#9201;", "1 sn<br>basılı tut"),
    cell(gallery3(home_neon(), WORLDS["neon"], 1, "NEON", "tap to wear · swipe down = cancel"), WORLDS["neon"], "Galeri",
         "Düğme çevrilince sıradaki dünyanın Home'u tam renkli önizlenir; galeri de o dünyaya bürünür."),
    arrow("&#9757;", "dokun"),
    cell(home_neon(), WORLDS["neon"], "Neon giyildi", "Bütün sayfalar, uyku yüzü ve açılış Neon olur. Orbitron yazı tipi ≈ +70 KB."),
], FOOT3 + "T1 (Catppuccin): basılı tut, çevirip Halo'ya gel, üstteki renk şeridinde Catppuccin'e dokun = 4. Elle renk seçimi yalnız Halo'da var."))
write(v, "omarchy", page("Sistem teması değişince", "yalnız Halo dünyası Omarchy'yi izler; öteki dünyaların renkleri sabit", [
    cell(gallery3(home(), T3["tokyo-night"], 0, "HALO", "colors: tap a swatch", strip3("catppuccin")), T3["catppuccin"], "Halo · renk şeridi",
         "Halo galerideyken üstte renk şeridi: Auto + gömülü temalar. Şeride dokun = o renk; en soldaki Auto."),
    cell(home() + toast("Halo · Gruvbox", "from Omarchy", 24), T3["gruvbox"], "Halo · Auto · Gruvbox",
         "omarchy-theme-set gruvbox: ≈2 sn sonra 0,4 sn geçiş ve 3 sn kart.", "T3"),
    cell(home_medallion(), WORLDS["medallion"], "Medallion giyiliyken", "Omarchy değişse de hiçbir şey olmaz: dünya renkleri bilerek sabit."),
], FOOT3 + "T4 (Auto'ya dönüş): basılı tut, Halo'ya çevir, renk şeridinde Auto'ya dokun = 3. macOS'ta Auto = macOS açık/koyu."))
write(v, "oyun", page("Oyun ekranı her dünyada", "her dünyanın kendi oyun yüzü; FPS renkleri dünya paletinden", [
    cell(game_neon(75), WORLDS["neon"], "Neon · 75", "Eğik çubuklar, büyük Orbitron rakam. İyi FPS neon yeşili."),
    cell(game_medallion(24), WORLDS["medallion"], "Medallion · 24", "FPS halka olarak; kötü FPS toprak kırmızısı. Oyun adı mor."),
    cell(game(), T3["matte-black"], "Halo · Matte Black · 75", "Halo'da renk Omarchy'den; adıyla uyuşmayan “green” (sarı) yerine sinyal yeşili.", "T6"),
], FOOT3 + "Dünya paletleri elle seçildi: iyi/orta/kötü, ses ve oyun rengi her dünyada ayrı tonda."))
write(v, "acik", page("Açık tema ve dünyaların öteki yüzleri", "açık renk yalnız Halo'da (Latte/Rose Pine/Flexoki); dünyalar karanlık", [
    cell(home(art=True), T3["catppuccin-latte"], "Halo · Latte · kapak", "Kapak karartılır, yazılar açık.", "T5"),
    cell(inbox(), T3["catppuccin-latte"], "Halo · Latte · Inbox", "Açık zemin, koyu yazı, mavi rozet."),
    cell(home_tabletop(), WORLDS["tabletop"], "Tabletop · Home", "Altıgen kart masası, altın ses halkası."),
], FOOT3 + "Uyku yüzü dünyaya uyar: Neon'da tarama çizgili saat, Medallion'da madalyon içinde Roma rakamlı saat."))


# =================================================================== v4 Sistem aynası
T4 = {n: theme(n, "mirror") for n in ORDER}
WALL = {"tokyo-night": "linear-gradient(160deg,#1a1b26 0%,#24283b 40%,#7aa2f7 75%,#bb9af7 100%)",
        "gruvbox": "linear-gradient(160deg,#282828 0%,#3c3836 40%,#d8a657 78%,#e1875c 100%)",
        "catppuccin-latte": "linear-gradient(160deg,#eff1f5 0%,#ccd0da 45%,#ea76cb 80%,#1e66f5 100%)",
        "matte-black": "linear-gradient(160deg,#121212 0%,#1e1e1e 60%,#e68e0d 100%)"}


def sleep_wall(name):
    s = f'<div style="left:0;top:0;width:360px;height:360px;background:{WALL[name]}"></div>'
    s += '<div style="left:0;top:0;width:360px;height:360px;background:radial-gradient(circle,rgba(0,0,0,.35) 0,rgba(0,0,0,.15) 70%)"></div>'
    s += lab("21:47", 0, 30, 56, "#ffffff", 600, "text-shadow:0 2px 8px rgba(0,0,0,.5)")
    s += labw("Midnight City (Live at the Greek Theatre)", 0, 84, 250, 18, "#ffffff", extra="text-shadow:0 2px 6px rgba(0,0,0,.6)")
    s += lab("Wed 9 Dec", 0, -40, 16, "#ffffff", 600, "text-shadow:0 2px 6px rgba(0,0,0,.6)")
    return s


def wave(name_from, name_to):
    a, b = RAW[name_from], RAW[name_to]
    return (f'<div style="left:0;top:0;width:360px;height:360px;background:radial-gradient(circle at 50% 110%,#{b["bg"]} 0,#{b["bg"]} 46%,'
            f'#{b["accent"]} 50%,#{a["bg"]} 56%,#{a["bg"]} 100%)"></div>')


def sys_theme_row(auto=True):
    s = system()
    s += (f'<div style="left:96px;top:220px;width:168px;height:34px;border-radius:17px;background:var(--surf2);display:flex;align-items:center;'
          f'justify-content:center;gap:6px;font-size:13px;font-weight:700"><i class="s" style="display:block;width:10px;height:10px;border-radius:5px;'
          f'background:{"var(--good)" if auto else "var(--vol)"}"></i><span class="s">{"Theme · Auto" if auto else "Theme · Pinned"}</span></div>')
    return s


def pc_menu(items, on, note):
    s = '<div class="pc"><div class="h">Omarchy menu › KnobPilot › Theme</div>'
    for n in items:
        if n == "follow":
            s += f'<div class="it{" on" if on == n else ""}"><span>&#8635;</span> Follow system theme</div>'
            continue
        p = RAW[n]
        sw = "".join(f'<i style="background:#{p[k]}"></i>' for k in ("bg", "accent", "green", "amber", "red"))
        s += f'<div class="it{" on" if on == n else ""}"><span class="sw">{sw}</span> {NICE[n]}</div>'
    return s + f'<div class="note">{note}</div></div>'


v = "v4"
FOOT4 = ("<b>Sistem aynası:</b> düğmenin kendi tema seçicisi yok; düğme bilgisayarın görünüşünü olduğu gibi yansıtır: Omarchy renkleri, "
         "duvar kâğıdı (uyku yüzü), açık/koyu. Düğmeye özel tema, Omarchy menüsüne eklenen <b>KnobPilot › Theme</b> listesinden ya da "
         "<code>knobpilot theme &lt;ad&gt;</code> komutuyla seçilir. ")
write(v, "secim", page("Tema seçmek", "seçim bilgisayarda; düğme yalnız sonucu gösterir", [
    pc_menu(["follow", "tokyo-night", "catppuccin", "gruvbox", "catppuccin-latte", "matte-black"], "catppuccin",
            "Super+Alt+Space › KnobPilot › Theme. Satırda o temanın 5 rengi. Seçince düğme hemen değişir; menü açık kalır, başka satıra geçmek de anında dener."),
    arrow("&#8594;", "Enter"),
    cell(home() + toast("Theme · Catppuccin", "Follow system", 24, 240, "var(--good)"), T4["catppuccin"], "Düğmede",
         "3 sn kart. Karttaki “Follow system”e dokun = hemen geri al (T4 = 1)."),
    cell(sys_theme_row(auto=False), T4["catppuccin"], "System sayfası", "Altta Theme hapı: “Pinned”. Hapa dokun = Auto'ya dön (T4: Home'dan parmak sola, dokun = 2).", "T4"),
], FOOT4 + "T1: düğmede 0 tık, bilgisayarda 3 (menü, KnobPilot, Catppuccin). T2: menüde satırlar arasında gezmek düğmede canlı dener; Esc = eski tema."))
write(v, "omarchy", page("Sistem teması değişince", "renk dalgası geçişi; uyku yüzü duvar kâğıdını taşır", [
    cell(home(), T4["tokyo-night"], "Auto · Tokyo Night", "omarchy-theme-set gruvbox.", "T3"),
    cell(wave("tokyo-night", "gruvbox"), T4["gruvbox"], "Geçiş (0,6 sn)", "Yeni renk alttan dalga gibi yükselir; arkasında sayfa yeni paletle yeniden kurulur. Kart yok."),
    cell(sleep_wall("gruvbox"), T4["gruvbox"], "Uyku yüzü · Gruvbox", "Temanın duvar kâğıdı daire kırpılıp küçültülür (host gönderir, kapak gibi). Saat üstte beyaz."),
], FOOT4 + "macOS'ta: açık/koyu görünüm + macOS vurgu rengi + masaüstü resmi aynı yolla yansıtılır."))
write(v, "oyun", page("Oyun ekranı", "renkler tam yansıtılır; anlam sözcükle de yazılır", [
    cell(game(word=True), T4["tokyo-night"], "Tokyo Night · 75", "Birim yerinde SMOOTH / OK / LOW sözcüğü: renk temaya göre kaysa da anlam kaybolmaz."),
    cell(game(word=True), T4["matte-black"], "Matte Black · 75", "Temanın “green”i sarı: iyi FPS sarı ama SMOOTH yazıyor. Oyun adı da kırmızı (magenta = kırmızı).", "T6"),
    cell(game(fps=24, word=True, turning=True, vol=40), T4["matte-black"], "Matte Black · 24, ses çevriliyor",
         "Kötü FPS kırmızı + LOW. Ses yayı temanın “yellow”u = koyu kırmızı."),
], FOOT4 + "Bilerek seçilen ödün: düğme masaüstüyle birebir aynı görünür; renk anlamı sözcükle korunur."))
write(v, "acik", page("Açık tema", "Catppuccin Latte; duvar kâğıdı uyku yüzünde", [
    cell(home(art=True), T4["catppuccin-latte"], "Home · kapak", "Kapak karartılır, yazılar açık.", "T5"),
    cell(inbox(), T4["catppuccin-latte"], "Inbox", "Açık zemin, koyu yazı."),
    cell(sleep_wall("catppuccin-latte"), T4["catppuccin-latte"], "Uyku yüzü", "Açık duvar kâğıdı üstünde beyaz saat: gölge ve merkez karartma ile."),
], FOOT4 + "Duvar kâğıdı gönderimi kapak hattını kullanır (aynı JPEG yolu)."))
print("ok")
