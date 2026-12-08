#!/usr/bin/env python3
"""Generate KnobPilot game-mode design screens (issue #6). Faces are 1:1 360px round panels."""
import math, os, sys

OUT = sys.argv[1]
P = dict(bg="#0B0B0E", surf="#1A1A20", surf2="#2C2C34", track="#24242C", text="#F2F1EE", dim="#8C8A93",
         accent="#F2B35A", claude="#D97757", blue="#6AA8FF", teal="#5ED3B5", green="#3FCF7F", red="#F0545C")

CSS = """
@import url('https://fonts.googleapis.com/css2?family=Montserrat:wght@500;600;700&display=swap');
*{box-sizing:border-box;margin:0;padding:0}
body{width:1440px;height:900px;background:#E9E7E2;font-family:Montserrat,Helvetica,Arial,sans-serif;color:#1d1c22;overflow:hidden}
.top{height:92px;padding:26px 48px 0;display:flex;align-items:baseline;gap:18px}
.top h1{font-size:26px;font-weight:700}
.top p{font-size:15px;color:#55535c}
.row{display:flex;justify-content:center;align-items:flex-start;gap:0;padding:0 24px}
.cell{width:410px;display:flex;flex-direction:column;align-items:center}
.dev{width:392px;height:392px;border-radius:50%;background:#2a2a30;display:flex;align-items:center;justify-content:center;
     box-shadow:0 10px 30px rgba(0,0,0,.25), inset 0 0 0 2px #45454d}
.face{position:relative;width:360px;height:360px;border-radius:50%;overflow:hidden;background:#0B0B0E;color:#F2F1EE}
.face *{position:absolute}
.cap{margin-top:18px;width:380px;text-align:center}
.cap b{display:block;font-size:17px;margin-bottom:6px}
.cap span{font-size:14px;color:#4a4852;line-height:1.45;display:block}
.arrow{width:70px;align-self:flex-start;margin-top:150px;display:flex;flex-direction:column;align-items:center;gap:6px}
.arrow .g{font-size:40px;line-height:1;color:#1d1c22}
.arrow .t{font-size:13px;color:#4a4852;text-align:center;line-height:1.3}
.foot{position:absolute;left:48px;right:48px;bottom:22px;font-size:14px;color:#4a4852;line-height:1.5;border-top:1px solid #cfccc5;padding-top:12px}
.foot b{color:#1d1c22}
.lbl{white-space:nowrap;transform:translate(-50%,-50%)}
"""


def pt(angle_deg, r, c=180):
    a = math.radians(angle_deg)
    return c + r * math.cos(a), c + r * math.sin(a)


def arc_path(r, a0, a1):
    x0, y0 = pt(a0, r); x1, y1 = pt(a1, r)
    large = 1 if (a1 - a0) % 360 > 180 else 0
    return f"M{x0:.1f},{y0:.1f} A{r},{r} 0 {large} 1 {x1:.1f},{y1:.1f}"


def ring(size, width, color, frac, a0=135, a1=405, track=P["track"]):
    r = size / 2 - width / 2
    s = f'<path d="{arc_path(r, a0, a1)}" stroke="{track}" stroke-width="{width}" fill="none" stroke-linecap="round"/>'
    if frac > 0:
        s += f'<path d="{arc_path(r, a0, a0 + (a1 - a0) * frac)}" stroke="{color}" stroke-width="{width}" fill="none" stroke-linecap="round"/>'
    return s


def svg(inner):
    return f'<svg style="left:0;top:0" width="360" height="360" viewBox="0 0 360 360">{inner}</svg>'


def lab(text, x, y, size=16, color=P["text"], weight=600, extra=""):
    """x,y = center offsets from panel center (LVGL ALIGN_CENTER)."""
    return (f'<div class="lbl" style="left:{180 + x}px;top:{180 + y}px;font-size:{size}px;color:{color};'
            f'font-weight:{weight};{extra}">{text}</div>')


def labw(text, x, y, w, size=16, color=P["text"], weight=600, extra=""):
    return (f'<div style="left:{180 + x - w / 2}px;top:{180 + y - size * 0.7}px;width:{w}px;text-align:center;'
            f'font-size:{size}px;color:{color};font-weight:{weight};white-space:nowrap;overflow:hidden;'
            f'text-overflow:ellipsis;{extra}">{text}</div>')


def btn(x, y, d, sym, bg=P["surf"], fs=20, color=P["text"], extra=""):
    return (f'<div style="left:{180 + x - d / 2}px;top:{180 + y - d / 2}px;width:{d}px;height:{d}px;border-radius:50%;'
            f'background:{bg};display:flex;align-items:center;justify-content:center;font-size:{fs}px;color:{color};{extra}">'
            f'<span style="position:static">{sym}</span></div>')


def dots(active, color_active=P["text"], color=P["dim"]):
    s = '<div style="left:140px;top:331px;width:80px;height:10px;display:flex;justify-content:center;align-items:center;gap:5px">'
    for i in range(6):
        w = 18 if i == active else 6
        s += f'<i style="position:static;display:block;width:{w}px;height:6px;border-radius:3px;background:{color_active if i == active else color}"></i>'
    return s + "</div>"


def linkdot(color=P["green"]):
    return f'<div style="left:177px;top:19px;width:6px;height:6px;border-radius:3px;background:{color}"></div>'


def face(inner):
    return f'<div class="dev"><div class="face">{inner}</div></div>'


def cell(inner, title, text):
    return f'<div class="cell">{face(inner)}<div class="cap"><b>{title}</b><span>{text}</span></div></div>'


def arrow(g, t):
    return f'<div class="arrow"><div class="g">{g}</div><div class="t">{t}</div></div>'


def page(title, sub, parts, foot):
    return (f'<!doctype html><html lang="tr"><head><meta charset="utf-8"><title>{title}</title><style>{CSS}</style></head>'
            f'<body><div class="top"><h1>{title}</h1><p>{sub}</p></div><div class="row">{"".join(parts)}</div>'
            f'<div class="foot">{foot}</div></body></html>')


# ---------------- shared fake state ----------------
TRACK = "Midnight City (Live at the Greek Theatre)"
ARTIST = "M83 · Live at the Greek"
GAME = "bg3_dx11"

PLAY = "&#9654;"; PAUSE = "&#10073;&#10073;"; PREV = "&#9198;"; NEXT = "&#9197;"


def media_row(y_side=88, y_mid=100, playing=True):
    return (btn(-80, y_side, 62, PREV) + btn(0, y_mid, 76, PAUSE if playing else PLAY, bg=P["surf2"], fs=24)
            + btn(80, y_side, 62, NEXT))


# ---------- normal pages (with optional indicator html) ----------
def home(ind="", vol=62, dots_html=None):
    s = svg(ring(336, 14, P["accent"], vol / 100))
    s += lab("21:47", 0, -132, 20, P["dim"])
    s += lab(str(vol), 0, -64, 48, P["text"], 700) + lab("volume", 0, -28, 14, P["dim"])
    s += labw(TRACK, 0, 10, 210, 16) + labw(ARTIST, 0, 32, 190, 14, P["dim"])
    s += media_row()
    s += dots_html if dots_html is not None else dots(0)
    return s + linkdot() + ind


def system(ind="", dots_html=None):
    s = svg(ring(340, 14, P["teal"], .34) + ring(300, 14, P["blue"], .69) + ring(260, 14, P["accent"], .58))
    s += lab("34%", -0, 112, 28, P["teal"], 700)
    s += lab("75", 0, -62, 48, P["text"], 700) + lab("FPS", 0, -26, 14, P["dim"])
    s += lab("GPU 69%  ·  RAM 58%", 0, 6, 16, P["blue"])
    s += lab("13.3 ms · 71°C · 9.8 GB", 0, 34, 14, P["dim"])
    s += dots_html if dots_html is not None else dots(1)
    return s + linkdot() + ind


def header(title, dotc, status, top=44):
    return (f'<div style="left:{180 - 60}px;top:{top}px;width:10px;height:10px;border-radius:5px;background:{dotc}"></div>'
            + f'<div style="left:{136}px;top:{top - 8}px;font-size:20px;font-weight:700">{title}</div>'
            + lab(status, 0, -180 + top + 30, 14, P["dim"]))


def card(y, h, app, title, body, color, focus=False):
    border = f"border:3px solid {P['text']};" if focus else ""
    return (f'<div style="left:52px;top:{y}px;width:256px;height:{h}px;border-radius:12px;background:{P["surf"]};{border}">'
            f'<div style="left:10px;top:7px;width:8px;height:8px;border-radius:4px;background:{color}"></div>'
            f'<div style="left:24px;top:2px;font-size:14px;color:{P["dim"]};white-space:nowrap">{app}</div>'
            f'<div style="left:10px;top:22px;width:232px;font-size:16px;font-weight:600;white-space:nowrap;overflow:hidden;text-overflow:ellipsis">{title}</div>'
            f'<div style="left:10px;top:44px;width:232px;font-size:14px;color:{P["dim"]};white-space:nowrap;overflow:hidden;text-overflow:ellipsis">{body}</div></div>')


def inbox(ind="", dots_html=None, top=44):
    s = header("Inbox", P["blue"], "2 new", top)
    s += card(top + 58, 70, "Discord · #raid", "Deniz: 5 dk sonra başlıyoruz", "Act 3 boss, herkes hazır mı?", "#5865F2", True)
    s += card(top + 138, 70, "Messages", "Annem", "Akşam yemeğe geliyor musun?", P["green"])
    s += dots_html if dots_html is not None else dots(3)
    return s + linkdot() + ind


def queue(ind="", sel=None):
    s = header("Queue", P["accent"], "now playing · up next")
    rows = [("&#9654; " + TRACK, "M83 · now", True), ("Wait", "M83 · next", False), ("Outro", "M83", False)]
    for i, (t, a, cur) in enumerate(rows):
        y = 102 + i * 62
        bg = P["surf2"] if cur else P["surf"]
        bd = f"border:2px solid {P['text']};" if sel == i else ""
        s += (f'<div style="left:52px;top:{y}px;width:256px;height:52px;border-radius:12px;background:{bg};{bd}">'
              f'<div style="left:12px;top:6px;width:232px;font-size:16px;font-weight:600;color:{P["text"]};white-space:nowrap;overflow:hidden;text-overflow:ellipsis">{t}</div>'
              f'<div style="left:12px;top:27px;font-size:14px;color:{P["dim"]}">{a}</div></div>')
    return s + linkdot() + ind


def toast(text, sub, y=24):
    # compact card over the track lines only: volume number stays readable
    return (f'<div style="left:60px;top:{180 + y - 30}px;width:240px;height:60px;border-radius:16px;background:{P["surf2"]};'
            f'box-shadow:0 6px 24px rgba(0,0,0,.6)">'
            f'<div style="left:0;top:8px;width:240px;text-align:center;font-size:16px;font-weight:700">{text}</div>'
            f'<div style="left:0;top:32px;width:240px;text-align:center;font-size:14px;color:#C9C7CF">{sub}</div></div>')


def no_link():
    return f'<div style="left:176px;top:18px;width:8px;height:8px;border-radius:4px;background:{P["bg"]}"></div>'


def write(vid, name, html):
    d = os.path.join(OUT, vid); os.makedirs(d, exist_ok=True)
    open(os.path.join(d, name + ".html"), "w").write(html)


# ================= round 2 =================
GC = "#B48CFF"   # game-mode colour: used only for "a game is running" (amber stays = volume)


def fps_color(f):
    return P["green"] if f >= 60 else (P["accent"] if f >= 30 else P["red"])


def ms(f):
    return f"{1000 / f:.1f} ms"


def badge(x, y, n=2, hl=False):
    ring_ = f"box-shadow:0 0 0 3px {P['text']};" if hl else ""
    return (f'<div style="left:{180 + x - 28}px;top:{180 + y - 14}px;width:56px;height:28px;border-radius:14px;background:{P["blue"]};'
            f'color:#0b1220;font-size:14px;font-weight:700;display:flex;align-items:center;justify-content:center;{ring_}">'
            f'<span style="position:static">&#9993; {n}</span></div>')


def title_q(y, w=186, track=TRACK, hl=False):
    # track title + queue icon: tapping the line opens the queue
    bg = f"background:{P['surf2']};" if hl else ""
    return (f'<div style="left:{180 - (w + 30) / 2 - 6}px;top:{180 + y - 15}px;width:{w + 42}px;height:30px;border-radius:15px;{bg}"></div>'
            + labw(track, -14, y, w, 16) + lab("&#8801;", w / 2 + 2, y, 20, P["dim"], 700))


def pill_game(fps=75):
    return (f'<div style="left:128px;top:8px;width:104px;height:28px;border-radius:14px;background:{GC};'
            f'color:#1a1030;font-size:14px;font-weight:700;display:flex;align-items:center;justify-content:center;'
            f'box-shadow:0 0 0 4px {P["bg"]}"><span style="position:static">GAME · {fps}</span></div>')


def bezel_game_bottom():
    return svg(f'<path d="{arc_path(176, 58, 122)}" stroke="{GC}" stroke-width="8" fill="none" stroke-linecap="round"/>')


def bezel_game_full():
    return svg(f'<circle cx="180" cy="180" r="178" stroke="{GC}" stroke-width="4" fill="none"/>')


def hand(x, y):
    return f'<div style="left:{180 + x}px;top:{180 + y}px;font-size:30px;filter:drop-shadow(0 2px 3px #000)">&#9757;</div>'


DIM = '<div style="left:0;top:0;width:360px;height:360px;background:rgba(11,11,14,.28)"></div>'


# ---------- v1 face ----------
def g1(vol=62, big=None, music=True, fps=75, track=TRACK, hl_badge=False, hl_title=False, n=2):
    s = svg(ring(336, 14, P["accent"], vol / 100))
    s += lab(GAME, -32 if n else 0, -116, 14, GC, 700)
    if n: s += badge(46, -116, n, hl_badge)
    if big:
        s += lab(big, 0, -62, 48, P["accent"], 700) + lab("volume", 0, -28, 14, P["accent"])
    else:
        s += lab(str(fps), 0, -62, 48, fps_color(fps), 700) + lab(f"FPS · {ms(fps)} · 144 Hz", 0, -28, 14, P["dim"])
    if music:
        s += title_q(4, track=track, hl=hl_title) + labw(ARTIST if track == TRACK else "M83", 0, 30, 190, 14, P["dim"])
        s += media_row(90, 100)
    else:
        s += lab("Nothing playing", 0, 8, 16, P["dim"]) + media_row(90, 100, playing=False)
    s += lab(f"vol {vol}%", -46, 152, 14, P["accent"], 700) + lab("&#8963; pages", 46, 152, 14, P["dim"])
    return s + linkdot()


# ---------- v2 face ----------
def g2(vol=62, music=True, fps=75, turning=False, hl_badge=False, hl_title=False, track=TRACK):
    # no media session: music half disappears, the game half fills the face (paused music keeps its controls)
    s = (f'<div style="left:0;top:0;width:360px;height:182px;background:#120f1a"></div>'
         f'<div style="left:0;top:182px;width:360px;height:178px;background:{P["surf"]}"></div>') if music else \
        '<div style="left:0;top:0;width:360px;height:360px;background:#120f1a"></div>'
    dy = 0 if music else 66           # game block moves down when it owns the whole face
    bw = 124 if music else 150        # bars get wider too
    r = 165
    x0, y0 = pt(160, r); x1, y1 = pt(20, r); xf, yf = pt(160 - 140 * vol / 100, r)
    col = P["accent"] if turning else "#6f6a5e"
    s += svg(f'<path d="M{x0:.1f},{y0:.1f} A{r},{r} 0 0 0 {x1:.1f},{y1:.1f}" stroke="{P["track"]}" stroke-width="10" fill="none" stroke-linecap="round"/>'
             f'<path d="M{x0:.1f},{y0:.1f} A{r},{r} 0 0 0 {xf:.1f},{yf:.1f}" stroke="{col}" stroke-width="10" fill="none" stroke-linecap="round"/>')
    s += lab("&#8964; pages", 0, -154, 14, P["dim"])
    s += lab(GAME, -30, -130 + dy * 0.6, 14, GC, 700) + badge(56, -130 + dy * 0.6, 2, hl_badge)
    # FPS number and its unit sit together: one centred row, 6 px gap, unit + frame time stacked on the right
    s += (f'<div style="left:0;top:{180 - 116 + dy}px;width:360px;height:52px;display:flex;justify-content:center;align-items:center;gap:6px">'
          f'<span style="position:static;font-size:48px;font-weight:700;line-height:1;color:{fps_color(fps)}">{fps}</span>'
          f'<span style="position:static;display:flex;flex-direction:column;line-height:1.15">'
          f'<b style="position:static;font-size:16px;color:{P["dim"]}">FPS</b>'
          f'<span style="position:static;font-size:14px;font-weight:600;color:{P["dim"]}">{ms(fps)}</span></span></div>')
    # load bars: CPU / GPU / RAM, same colours as the System page rings (RAM neutral: amber is volume)
    for i, (name, v, col, extra) in enumerate([("CPU", 34, P["teal"], ""), ("GPU", 69, P["blue"], " · 71°C"), ("RAM", 58, "#C9C7CF", "")]):
        y = 180 - 60 + dy + i * (18 if music else 22)
        s += (f'<div style="left:{62 - (bw - 124) // 2}px;top:{y}px;width:{bw + 112}px;height:14px">'
              f'<div style="left:0;top:-1px;width:34px;font-size:13px;font-weight:700;color:{P["dim"]}">{name}</div>'
              f'<div style="left:36px;top:3px;width:{bw}px;height:8px;border-radius:4px;background:{P["track"]}"></div>'
              f'<div style="left:36px;top:3px;width:{bw * v / 100:.0f}px;height:8px;border-radius:4px;background:{col}"></div>'
              f'<div style="left:{bw + 42}px;top:-1px;width:70px;font-size:13px;font-weight:700;color:{P["text"]};white-space:nowrap">{v}%{extra}</div></div>')
    if music:
        s += title_q(24, w=180, track=track, hl=hl_title) + labw(ARTIST if track == TRACK else "M83", 0, 48, 190, 14, P["dim"])
        s += btn(-72, 96, 62, PREV, bg=P["surf2"]) + btn(0, 96, 62, PAUSE, bg=P["bg"]) + btn(72, 96, 62, NEXT, bg=P["surf2"])
    else:
        s += lab("&#8964; pages", 0, -154, 14, "#0000")   # keep layout identical; hint already drawn
    s += lab(f"vol {vol}%", 0, 148, 16 if turning else 14, P["accent"] if turning else P["dim"], 700)
    # no link dot here: the "pages" hint takes the top; a lost host greys the FPS number instead
    return s


# ---------- v3 face ----------
def g3(vol=62, music=True, fps=75, turning=False, hl_badge=False, hl_title=False, track=TRACK):
    c = fps_color(fps)
    s = svg(ring(344, 12, c, min(fps / 144, 1)) + ring(312, 6, P["accent"] if turning else "#6f6a5e", vol / 100))
    s += lab(GAME, -32, -114, 14, GC, 700) + badge(46, -114, 2, hl_badge)
    s += lab(str(fps), 0, -68, 48, c, 700) + lab("FPS · 144 Hz", 0, -34, 14, P["dim"])
    s += lab(f"GPU 69%  ·  71°C  ·  {ms(fps)}", 0, -12, 14, P["text"])
    if music:
        s += title_q(22, w=170, track=track, hl=hl_title) + media_row(88, 98)
    else:
        s += lab("Nothing playing", 0, 22, 16, P["dim"]) + media_row(88, 98, playing=False)
    if turning:
        s += (f'<div style="left:128px;top:322px;width:104px;height:26px;border-radius:13px;background:{P["accent"]};color:#16140f;'
              f'font-size:14px;font-weight:700;display:flex;align-items:center;justify-content:center"><span style="position:static">vol {vol}%</span></div>')
    else:
        s += lab(f"vol {vol}% · &#8964; pages", 0, 156, 14, P["dim"])
    return s + linkdot()


def picker2():
    s = ""
    pages = [("Home", "&#9835;", P["accent"]), ("System", "&#9673;", P["teal"]), ("Keys", "&#8984;", P["text"]),
             ("Inbox", "&#9993;", P["blue"]), ("Claude", "&#10038;", P["claude"]), ("Battery", "&#9646;", P["green"])]
    for i, (n, sym, col) in enumerate(pages):
        a = -90 + i * 60
        x, y = pt(a, 112, 0)
        s += btn(x, y - 6, 58, sym, bg=P["surf"], fs=22, color=col)
        s += lab(n, x, y + 32, 14, P["dim"])
        if n == "Inbox":
            s += (f'<div style="left:{180 + x + 14}px;top:{180 + y - 42}px;width:24px;height:24px;border-radius:12px;background:{P["blue"]};'
                  f'color:#0b1220;font-size:14px;font-weight:700;display:flex;align-items:center;justify-content:center"><span style="position:static">2</span></div>')
    s += btn(0, 0, 88, "", bg=GC)
    s += lab("75", 0, -8, 28, "#1a1030", 700) + lab("GAME", 0, 18, 14, "#1a1030", 700)
    return s + bezel_game_full()


FOOT = ("<b>Cihaz:</b> 360×360 yuvarlak ekran, 1:1. Girdi: düğme çevirme (basma yok), kaydırma, dokunma. Kaydırma yönü = parmağın "
        "hareket yönü. Ekran yazıları İngilizce. <b>Renk:</b> mor = yalnız “oyun sürüyor”, sarı = ses, mavi = mesaj. "
        "FPS: ≥60 yeşil, 30–59 sarı, &lt;30 kırmızı. ")
OUTRO = "Outro"

# ===== v1 =====
v = "v1"
write(v, "oyun", page("Oyun ekranı", "oyun açıkken sayfa sırasının üstünde duran ekran", [
    cell(g1(), "Oyun ekranı", "Düğme = ses (sarı halka, altta “vol 62%”). FPS rengi kaliteyi söyler. ✉ 2 = okunmamış mesaj."),
    cell(g1(vol=40, big="40"), "Düğme çevrilirken", "Ses sayısı 1,5 sn FPS'in yerine geçer, halka anında güncellenir."),
    cell(g1(music=False, fps=24), "Müzik yok · FPS düşük", "24 FPS kırmızı. Müzik yoksa ▶ son çalanı başlatır."),
], FOOT + "Oyun yokken bu ekran hiç görünmez. Bağlantı koparsa FPS griye döner ve yanına “—” yazar."))
write(v, "gezinti", page("Sayfalara gidip dönmek", "oyun ekranı üstte, normal sayfalar altında", [
    cell(g1(hl_badge=True) + hand(58, -100), "Oyun ekranı", "✉ 2'ye dokun = doğrudan Inbox. Parmak yukarı = son bakılan sayfa."),
    arrow("&#9757;", "rozete<br>dokun"),
    cell(inbox(no_link() + pill_game()), "Inbox (oyun sürüyor)", "Üstte mor “GAME · 75” hapı, her sayfada. Hapa dokun = oyun ekranı."),
    arrow("&#8595;", "ya da parmak<br>aşağı"),
    cell(system(no_link() + pill_game()), "Diğer sayfalar", "Sağa/sola eskisi gibi. Parmak aşağı = oyun (listede yalnız liste en üstteyken)."),
], FOOT + "<b>İniş:</b> parmak yukarı son bakılan sayfaya. <b>Uyku:</b> oyun sürerken hiçbir sayfa uyumaz; "
   "10 dk dokunulmazsa parlaklık %40'a iner, yazılar 2 px kayar."))
write(v, "kuyruk", page("Oyun sürerken kuyruk", "şarkı adı satırı kuyruğu açar", [
    cell(g1(hl_title=True) + hand(84, 14), "Oyun ekranı", "Şarkı adına (≡) dokun = kuyruk. Home'da parmak yukarı da eskisi gibi kuyruğu açar."),
    arrow("&#9757;", "≡'ye<br>dokun"),
    cell(queue(no_link() + pill_game(), sel=2), "Kuyruk", "Çalan en üstte, sonra sıradakiler. “Outro”ya dokun: çalar."),
    arrow("&#8595;", "parmak aşağı<br>ya da hap"),
    cell(g1(track=OUTRO), "Oyun ekranı", "Oyundan açılan kuyruk tek hareketle oyuna döner. Yeni parça hemen yazar."),
], FOOT + "Oyun ekranı yukarıda, kuyruk aşağıda: hareketler çakışmaz."))
write(v, "kapali", page("Oyun bitince ve oyun yokken", "gösterge ve hareket yalnız oyun açıkken", [
    cell(g1() + DIM, "10 dk dokunulmadı", "Uyku yüzü yok. Ekran açık, %40 parlaklık, 2 px kayma. Dokunma/çevirme tam parlaklık."),
    cell(home(toast("Game closed", "bg3_dx11 · 2h 14m")), "Oyun kapandı", "Oyun ekranı kapanır, Home açılır; 3 sn kart yalnız şarkı satırını örter."),
    cell(home(), "Oyun yokken Home", "Mor hap yok, yeşil bağlantı noktası geri geldi. Parmak aşağı bir şey yapmaz."),
], FOOT + "Oyun başlayınca oyun ekranı kendiliğinden açılır (onay kutusu açıksa onu bekler)."))

# ===== v2 =====
v = "v2"
d2 = lambda a: dots(a, GC, "#4d3f6b")
write(v, "oyun", page("Oyun ekranı", "ikiye bölünmüş yüz: üstte oyun, altta müzik", [
    cell(g2(), "Oyun ekranı", "Üst yarı oyun: FPS + frame time yan yana, altında CPU/GPU/RAM yük çubukları. Alt yarı müzik. Düğme = ses."),
    cell(g2(vol=40, turning=True), "Düğme çevrilirken", "Ses yayı ve “vol 40%” sarı yanar, 1,5 sn sonra söner."),
    cell(g2(music=False, fps=24), "Müzik yok · FPS düşük", "Çalan bir şey yoksa müzik yarısı hiç çizilmez; oyun yüzü büyür. Düğme yine ses. Duraklatılmış müzikte ▶ kalır."),
], FOOT + "Oyun yokken bu ekran hiç görünmez."))
write(v, "gezinti", page("Sayfalara gidip dönmek", "oyun ekranı bir perde; aşağı çekince Home görünür", [
    cell(g2(), "Oyun ekranı", "Parmak aşağı = perde iner, Home açılır. ✉ 2'ye dokun = doğrudan Inbox."),
    arrow("&#8595;", "parmak<br>aşağı"),
    cell(home(bezel_game_bottom(), dots_html=d2(0)), "Home (oyun sürüyor)", "Alt kenarda mor şerit ve mor noktalar. Sağa/sola eskisi gibi."),
    arrow("&#8593;", "alt kenardan<br>yukarı çek"),
    cell(g2(), "Oyun ekranı", "Mor şeritten başlayan yukarı çekiş = perde geri gelir. Ortadan yukarı kaydırma liste/kuyruk içindir."),
], FOOT + "<b>İniş:</b> her zaman Home. <b>Uyku:</b> oyun ekranı uyumaz; normal sayfada 30 sn dokunulmazsa uyku yerine "
   "oyun ekranına dönülür."))
write(v, "kuyruk", page("Oyun sürerken kuyruk", "şarkı adı satırı kuyruğu açar", [
    cell(g2(hl_title=True) + hand(82, 36), "Oyun ekranı", "Şarkı adına (≡) dokun = kuyruk. Home'da ortadan yukarı kaydırma da kuyruğu açar."),
    arrow("&#9757;", "≡'ye<br>dokun"),
    cell(queue(bezel_game_bottom(), sel=2), "Kuyruk", "“Outro”ya dokun: çalar. Liste ortadan serbestçe kayar."),
    arrow("&#8593;", "alt kenardan<br>yukarı çek"),
    cell(g2(track=OUTRO), "Oyun ekranı", "Kuyruktan oyuna 1 hareket. Yeni parça hemen yazar."),
], FOOT + "Alt kenar şeridi yalnız oyun sürerken vardır; oyun yokken alttan çekiş bir şey yapmaz."))
write(v, "kapali", page("Oyun bitince ve boşta", "gösterge ve hareket yalnız oyun açıkken", [
    cell(inbox(bezel_game_bottom(), dots_html=d2(3)), "Inbox'ta 30 sn dokunulmadı", "Uyku yüzü yerine perde kendiliğinden iner: oyun ekranı gelir."),
    cell(home(toast("Game closed", "bg3_dx11 · 2h 14m")), "Oyun kapandı", "Perde kalkar, Home açılır; 3 sn kart yalnız şarkı satırını örter."),
    cell(home(), "Oyun yokken Home", "Mor şerit yok, noktalar beyaz. Parmak yukarı = kuyruk."),
], FOOT + "Oyun ekranı 10 dk dokunulmazsa %40 parlaklık ve 2 px kayma; ekran kapanmaz."))

# ===== v3 =====
v = "v3"
write(v, "oyun", page("Oyun ekranı", "performans halkası: dış halka FPS, iç ince halka ses", [
    cell(g3(), "Oyun ekranı", "Dış halka FPS (144 Hz'e göre dolu, renkli). İç ince halka ses; boşta gri. Düğme = ses."),
    cell(g3(vol=40, turning=True), "Düğme çevrilirken", "İç halka sarı yanar, altta “vol 40%” hapı belirir."),
    cell(g3(music=False, fps=24), "Müzik yok · FPS düşük", "24 FPS: halka ve sayı kırmızı, 41.7 ms."),
], FOOT + "Oyun yokken bu ekran hiç görünmez."))
write(v, "gezinti", page("Sayfalara gidip dönmek", "parmak aşağı sayfa çarkını açar", [
    cell(g3(), "Oyun ekranı", "Parmak aşağı = sayfa çarkı. ✉ 2'ye dokun = doğrudan Inbox."),
    arrow("&#8595;", "parmak<br>aşağı"),
    cell(picker2(), "Sayfa çarkı", "6 sayfa tek dokunuşla; Inbox'ta okunmamış rozeti. Ortadaki mor daire = oyuna dön. Düğme çevirmek seçimi gezdirir."),
    arrow("&#9757;", "sayfaya<br>dokun"),
    cell(inbox(bezel_game_full()), "Inbox (oyun sürüyor)", "Kenarda mor çerçeve. Üst kenardan aşağı çek = çark; ortadaki mor daire = oyun. Liste ortadan serbest kayar."),
], FOOT + "<b>İniş:</b> çarkta seçilen sayfa. <b>Uyku:</b> oyun sürerken hiçbir sayfa uyumaz; 10 dk sonra %40 parlaklık, 2 px kayma."))
write(v, "kuyruk", page("Oyun sürerken kuyruk", "şarkı adı satırı kuyruğu açar", [
    cell(g3(hl_title=True) + hand(76, 32), "Oyun ekranı", "Şarkı adına (≡) dokun = kuyruk. Home'da parmak yukarı eskisi gibi kuyruk açar."),
    arrow("&#9757;", "≡'ye<br>dokun"),
    cell(queue(bezel_game_full(), sel=2), "Kuyruk", "“Outro”ya dokun: çalar ve oyun ekranına dönülür."),
    arrow("&#10140;", "kendiliğinden"),
    cell(g3(track=OUTRO), "Oyun ekranı", "Oyundan açılan kuyrukta seçim yapınca oyuna dönülür."),
], FOOT + "Oyun yokken Home'da parmak yukarı yine kuyruğu açar."))
write(v, "kapali", page("Oyun bitince ve oyun yokken", "gösterge ve hareket yalnız oyun açıkken", [
    cell(g3() + DIM, "10 dk dokunulmadı", "Uyku yüzü yok. %40 parlaklık, 2 px kayma."),
    cell(home(toast("Game closed", "bg3_dx11 · 2h 14m")), "Oyun kapandı", "Çerçeve kalkar, Home açılır; 3 sn kart yalnız şarkı satırını örter."),
    cell(home(), "Oyun yokken Home", "Çerçeve yok. Parmak aşağı çark açmaz."),
], FOOT + "Oyun başlayınca oyun ekranı kendiliğinden açılır (onay kutusu açıksa onu bekler)."))
print("ok")
