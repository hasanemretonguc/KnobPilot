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
    border = f"border:3px solid {P['accent']};" if focus else ""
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


def queue(ind=""):
    s = header("Queue", P["accent"], "tap to play")
    rows = [("Wait", "M83", False), (TRACK, "M83", True), ("Outro", "M83", False)]
    for i, (t, a, cur) in enumerate(rows):
        y = 102 + i * 62
        bg = P["surf2"] if cur else P["surf"]
        s += (f'<div style="left:52px;top:{y}px;width:256px;height:52px;border-radius:12px;background:{bg}">'
              f'<div style="left:12px;top:6px;width:232px;font-size:16px;font-weight:600;color:{P["accent"] if cur else P["text"]};white-space:nowrap;overflow:hidden;text-overflow:ellipsis">{t}</div>'
              f'<div style="left:12px;top:27px;font-size:14px;color:{P["dim"]}">{a}</div></div>')
    return s + linkdot() + ind


def toast(text, sub, y=-6):
    return (f'<div style="left:40px;top:{180 + y - 42}px;width:280px;height:84px;border-radius:18px;background:{P["surf2"]};'
            f'box-shadow:0 6px 24px rgba(0,0,0,.6)">'
            f'<div style="left:0;top:14px;width:280px;text-align:center;font-size:16px;font-weight:700">{text}</div>'
            f'<div style="left:0;top:44px;width:280px;text-align:center;font-size:14px;color:{P["dim"]}">{sub}</div></div>')


# ---------------- indicators ----------------
def pill_top(txt="&#9650; 75 FPS"):
    # replaces the link dot while a game runs (top chord at y 12..34 is ~190 px wide)
    return (f'<div style="left:136px;top:10px;width:88px;height:24px;border-radius:12px;background:{P["accent"]};'
            f'color:#16140f;font-size:14px;font-weight:700;display:flex;align-items:center;justify-content:center">'
            f'<span style="position:static">{txt}</span></div>')


def bezel_bottom():
    return svg(f'<path d="{arc_path(177, 62, 118)}" stroke="{P["accent"]}" stroke-width="6" fill="none" stroke-linecap="round"/>')


def bezel_full():
    return svg(f'<circle cx="180" cy="180" r="178" stroke="{P["accent"]}" stroke-width="4" fill="none"/>')


def bubble():
    return (f'<div style="left:144px;top:7px;width:72px;height:24px;border-radius:12px;background:{P["accent"]};'
            f'color:#16140f;font-size:14px;font-weight:700;display:flex;align-items:center;justify-content:center;'
            f'box-shadow:0 0 0 3px {P["bg"]}"><span style="position:static">75 FPS</span></div>')


def home_game_v4():
    # v4: while a game runs the clock on Home gives its place to the FPS bubble
    return home(no_link() + bubble()).replace(">21:47<", "><")


def no_link():
    return f'<div style="left:176px;top:18px;width:8px;height:8px;border-radius:4px;background:{P["bg"]}"></div>'


# ---------------- game faces ----------------
def game_v1(vol=62, big=None, music=True, fps=75):
    s = svg(ring(336, 14, P["accent"], vol / 100))
    s += lab(GAME, 0, -128, 14, P["dim"])
    if big:
        s += lab(big, 0, -64, 48, P["accent"], 700) + lab("volume", 0, -28, 14, P["accent"])
    else:
        c = P["text"] if fps >= 50 else (P["accent"] if fps >= 30 else P["red"])
        s += lab(str(fps), 0, -64, 48, c, 700) + lab(f"FPS · {1000 / fps:.1f} ms", 0, -28, 14, P["dim"])
    if music:
        s += labw(TRACK, 0, 10, 210, 16) + labw(ARTIST, 0, 32, 190, 14, P["dim"])
        s += media_row()
    else:
        s += lab("Nothing playing", 0, 10, 16, P["dim"])
        s += media_row(playing=False)
    s += lab("&#9660; pages", 0, 152, 14, P["dim"])
    return s + linkdot()


def game_v2(vol=62, music=True, fps=75, turning=False):
    # split face: telemetry top half, music bottom half; volume = lower arc
    s = f'<div style="left:0;top:182px;width:360px;height:178px;background:{P["surf"]}"></div>'
    r = 165
    x0, y0 = pt(160, r); x1, y1 = pt(20, r); xf, yf = pt(160 - 140 * vol / 100, r)
    s += svg(f'<path d="M{x0:.1f},{y0:.1f} A{r},{r} 0 0 0 {x1:.1f},{y1:.1f}" stroke="{P["track"]}" stroke-width="10" fill="none" stroke-linecap="round"/>'
             f'<path d="M{x0:.1f},{y0:.1f} A{r},{r} 0 0 0 {xf:.1f},{yf:.1f}" stroke="{P["accent"]}" stroke-width="10" fill="none" stroke-linecap="round"/>')
    s += lab(GAME, 0, -138, 14, P["dim"])
    c = P["text"] if fps >= 50 else (P["accent"] if fps >= 30 else P["red"])
    s += lab(str(fps), -34, -76, 48, c, 700) + lab("FPS", 42, -64, 16, P["dim"])
    s += lab("13.3 ms · GPU 69% · 71°C", 0, -28, 14, P["dim"])
    if music:
        s += labw(TRACK, 0, 22, 220, 16) + labw(ARTIST, 0, 44, 190, 14, P["dim"])
        s += btn(-72, 92, 62, PREV, bg=P["surf2"]) + btn(0, 92, 62, PAUSE, bg=P["bg"], fs=20) + btn(72, 92, 62, NEXT, bg=P["surf2"])
    else:
        s += lab("Nothing playing", 0, 30, 16, P["dim"])
        s += btn(0, 92, 62, PLAY, bg=P["bg"])
    vc = P["accent"] if turning else P["dim"]
    s += lab(f"&#9835; {vol}%", 0, 146, 16 if turning else 14, vc, 700 if turning else 600)
    return s + linkdot()


def game_v3(vol=62, music=True, fps=75, turning=False):
    # telemetry ring: outer = fps vs 144 Hz target, inner thin = volume
    c = P["green"] if fps >= 60 else (P["accent"] if fps >= 30 else P["red"])
    s = svg(ring(344, 12, c, min(fps / 144, 1)) + ring(312, 6, P["accent"], vol / 100))
    s += lab(GAME, 0, -122, 14, P["dim"])
    s += lab(str(fps), 0, -70, 48, c, 700) + lab("FPS / 144", 0, -34, 14, P["dim"])
    s += lab("GPU 69%  ·  71°C  ·  13.3 ms", 0, -8, 14, P["text"])
    if music:
        s += labw(TRACK, 0, 26, 200, 16)
        s += media_row(90, 102)
    else:
        s += lab("Nothing playing", 0, 26, 16, P["dim"]) + media_row(90, 102, playing=False)
    if turning:
        s += (f'<div style="left:130px;top:146px;width:100px;height:34px;border-radius:17px;background:{P["accent"]};color:#16140f;'
              f'font-size:16px;font-weight:700;display:flex;align-items:center;justify-content:center"><span style="position:static">&#9835; {vol}%</span></div>')
    return s + linkdot()


def game_v4(mode="vol", vol=62, fps=75, music=True, flash=None):
    # minimal: knob has two modes; tap the chip to switch. ring = volume (vol mode) or track list position (track mode)
    if mode == "vol":
        s = svg(ring(336, 14, P["accent"], vol / 100))
    else:
        s = svg(ring(336, 14, P["blue"], 4 / 12))
    s += lab(GAME, 0, -126, 14, P["dim"])
    c = P["text"] if fps >= 50 else (P["accent"] if fps >= 30 else P["red"])
    s += lab(str(fps), 0, -60, 48 + 24, c, 700, "letter-spacing:-2px") + lab("FPS", 0, -14, 14, P["dim"])
    col = P["accent"] if mode == "vol" else P["blue"]
    txt = f"KNOB: VOLUME {vol}%" if mode == "vol" else "KNOB: TRACK 4/12"
    s += (f'<div style="left:92px;top:196px;width:176px;height:40px;border-radius:20px;background:{P["surf2"]};border:2px solid {col};'
          f'color:{col};font-size:14px;font-weight:700;display:flex;align-items:center;justify-content:center"><span style="position:static">{txt}</span></div>')
    if music:
        s += labw(flash or TRACK, 0, 78, 200, 16 if not flash else 16, P["text"] if not flash else P["blue"])
        s += btn(0, 126, 56, PAUSE, bg=P["surf"], fs=18)
    else:
        s += lab("Nothing playing", 0, 78, 16, P["dim"]) + btn(0, 126, 56, PLAY, bg=P["surf"], fs=18)
    return s + linkdot()


def picker():
    s = ""
    pages = [("Home", "&#9835;", P["accent"]), ("System", "&#9673;", P["teal"]), ("Keys", "&#8984;", P["text"]),
             ("Inbox", "&#9993;", P["blue"]), ("Claude", "&#10038;", P["claude"]), ("Battery", "&#9646;", P["green"])]
    for i, (n, sym, col) in enumerate(pages):
        a = -90 + i * 60
        x, y = pt(a, 112, 0)
        s += btn(x, y - 6, 58, sym, bg=P["surf"], fs=22, color=col)
        s += lab(n, x, y + 32, 14, P["dim"])
    s += btn(0, 0, 88, "", bg=P["accent"])
    s += lab("75", 0, -8, 28, "#16140f", 700) + lab("GAME", 0, 18, 14, "#16140f", 700)
    s += lab("1 new", 52, 84, 14, P["blue"], 700)
    return s + bezel_full()


# ---------------- variant screens ----------------
FOOT_DEV = ("<b>Cihaz:</b> 360×360 yuvarlak ekran, 1:1 çizildi. Girdi: düğme çevirme (basma yok), kaydırma, dokunma. "
            "Kaydırma yönü = parmağın hareket yönü. Ekrandaki yazılar cihazın dili olan İngilizce. ")


def write(vid, name, html):
    d = os.path.join(OUT, vid); os.makedirs(d, exist_ok=True)
    open(os.path.join(d, name + ".html"), "w").write(html)


# ---- v1: Üst kat (game sits above the page row; finger up = go to pages, finger down = back) ----
v1 = "v1"
write(v1, "oyun", page("Oyun ekranı", "oyun açıkken sayfa sırasının üstünde duran ekran", [
    cell(game_v1(), "Oyun ekranı", "Düğme = ses (halka). FPS ortada; şarkı ve ⏮ ⏯ ⏭ altta. Alttaki “▼ pages” ipucu."),
    cell(game_v1(vol=40, big="40"), "Düğme çevrilirken", "Ses sayısı 1,5 sn FPS'in yerine geçer, halka anında güncellenir."),
    cell(game_v1(music=False, fps=24), "Müzik yok · FPS düşük", "FPS 30'un altında kırmızı. Müzik yoksa ▶ ile son çalan başlar."),
], FOOT_DEV + "Oyun yokken bu ekran hiç görünmez."))
write(v1, "gezinti", page("Sayfalara gidip dönmek", "oyun ekranı üstte, normal sayfalar altında", [
    cell(game_v1(), "Oyun ekranı", "Parmağı yukarı kaydır: oyun ekranı yukarı çekilir, altındaki sayfa gelir."),
    arrow("&#8593;", "parmak<br>yukarı"),
    cell(inbox(no_link() + pill_top()), "Son bakılan sayfa (Inbox)", "Üstte sarı “▲ 75 FPS” hapı: oyun sürüyor. Sağa/sola kaydırma eskisi gibi."),
    arrow("&#8595;", "parmak aşağı<br>(her sayfada)"),
    cell(game_v1(), "Oyun ekranına dönüş", "6 sayfanın hepsinde parmak aşağı = oyun ekranı. Hapa dokunmak da döndürür."),
], FOOT_DEV + "<b>İniş:</b> son bakılan normal sayfa. <b>Uyku:</b> oyun sürerken hiçbir sayfa uykuya geçmez; "
   "10 dk dokunulmazsa parlaklık %40'a iner ve yazılar 2 px kayar (panel aşınması)."))
write(v1, "kuyruk", page("Oyun sürerken kuyruk", "Home altındaki kuyruk yerinde kalır", [
    cell(home(no_link() + pill_top()), "Home (oyun sürüyor)", "Üstte “▲ 75 FPS” hapı. Parmak yukarı = kuyruk (eskisi gibi)."),
    arrow("&#8593;", "parmak<br>yukarı"),
    cell(queue(no_link() + pill_top()), "Kuyruk", "Parmak aşağı Home'a, Home'da bir kez daha aşağı oyun ekranına."),
    arrow("&#8595;&#8595;", "2 kez<br>aşağı"),
    cell(game_v1(), "Oyun ekranı", "Kuyruktan oyuna: 2 kaydırma ya da hapa 1 dokunma."),
], FOOT_DEV + "Bu düzende oyun ekranı yukarıda, kuyruk aşağıda: iki hareket çakışmaz."))
write(v1, "kapali", page("Oyun bitince ve oyun yokken", "gösterge ve hareket yalnız oyun açıkken", [
    cell(game_v1() + f'<div style="left:0;top:0;width:360px;height:360px;background:rgba(11,11,14,.35)"></div>',
         "10 dk dokunulmadı", "Uyku yüzü yok. Ekran açık, %40 parlaklık, 2 px kayma."),
    cell(home(toast("Game closed", "bg3_dx11 · 2h 14m")), "Oyun kapandı", "Oyun ekranı kapanır, Home açılır; 3 sn bilgi kartı."),
    cell(home(), "Oyun yokken Home", "Hap yok, yeşil bağlantı noktası geri geldi. Aşağı kaydırma bir şey yapmaz."),
], FOOT_DEV + "Oyun başlayınca: oyun ekranı kendiliğinden açılır (onay kutusu açıksa onu bekler)."))

# ---- v2: Perde (game is a curtain over Home; finger down = pull it away, finger up anywhere = back) ----
v2 = "v2"
ind2 = bezel_bottom()
dots2 = lambda a: dots(a, P["accent"], "#6b5632")
write(v2, "oyun", page("Oyun ekranı", "ikiye bölünmüş yüz: üstte oyun, altta müzik", [
    cell(game_v2(), "Oyun ekranı", "Üst yarı FPS ve oyun verisi, alt yarı müzik. Düğme = ses (alttaki yay)."),
    cell(game_v2(vol=40, turning=True), "Düğme çevrilirken", "Alt yay ve “♫ 40%” sarı olur, 1,5 sn sonra söner."),
    cell(game_v2(music=False, fps=24), "Müzik yok · FPS düşük", "FPS 30'un altında kırmızı. Müzik yoksa tek ▶."),
], FOOT_DEV + "Oyun yokken bu ekran hiç görünmez."))
write(v2, "gezinti", page("Sayfalara gidip dönmek", "oyun ekranı bir perde; aşağı çekince Home görünür", [
    cell(game_v2(), "Oyun ekranı", "Parmağı aşağı kaydır: perde iner, Home açılır."),
    arrow("&#8595;", "parmak<br>aşağı"),
    cell(home(ind2, dots_html=dots2(0)), "Home (oyun sürüyor)", "Alt kenarda sarı yay, sayfa noktaları sarı: oyun sürüyor. Sağa/sola eskisi gibi."),
    arrow("&#8592;", "parmak sola<br>3 kez"),
    cell(inbox(ind2, dots_html=dots2(3)), "Inbox", "Her sayfada parmak yukarı = perde geri gelir (oyun ekranı)."),
], FOOT_DEV + "<b>İniş:</b> her zaman Home. <b>Uyku:</b> oyun ekranı hiç uyumaz; normal sayfada 30 sn dokunulmazsa "
   "uyku yerine oyun ekranına geri dönülür."))
write(v2, "kuyruk", page("Oyun sürerken kuyruk", "Home'da yukarı kaydırma perdeyi geri getirir", [
    cell(home(ind2, dots_html=dots2(0)), "Home (oyun sürüyor)", "Parmak yukarı artık oyun ekranı. Kuyruk için şarkı adına dokun."),
    arrow("&#9757;", "şarkı adına<br>dokun"),
    cell(queue(ind2), "Kuyruk", "Parmak aşağı Home'a döner; yukarı = oyun ekranı."),
    arrow("&#8593;", "parmak<br>yukarı"),
    cell(game_v2(), "Oyun ekranı", "Kuyruktan oyuna 1 kaydırma."),
], FOOT_DEV + "Oyun yokken Home'da parmak yukarı yine kuyruğu açar; şarkı adına dokunma her zaman çalışır."))
write(v2, "kapali", page("Oyun bitince ve oyun yokken", "gösterge ve hareket yalnız oyun açıkken", [
    cell(game_v2(), "10 dk dokunulmadı", "Oyun ekranı açık kalır; 10 dk sonra yalnız %40 parlaklık ve 2 px kayma."),
    cell(home(toast("Game closed", "bg3_dx11 · 2h 14m")), "Oyun kapandı", "Perde kalkar, Home açılır; 3 sn bilgi kartı."),
    cell(home(), "Oyun yokken Home", "Sarı yay yok, noktalar normal. Parmak yukarı = kuyruk."),
], FOOT_DEV + "Oyun başlayınca: perde kendiliğinden iner (onay kutusu açıksa onu bekler)."))

# ---- v3: Sayfa çarkı (finger down opens a radial page picker; finger up anywhere = back) ----
v3 = "v3"
ind3 = bezel_full()
write(v3, "oyun", page("Oyun ekranı", "performans halkası: dış halka FPS, iç ince halka ses", [
    cell(game_v3(), "Oyun ekranı", "Dış halka FPS (144 Hz hedefe göre, renkli). İç ince halka ses. Düğme = ses."),
    cell(game_v3(vol=40, turning=True), "Düğme çevrilirken", "Altta “♫ 40%” etiketi belirir, iç halka güncellenir."),
    cell(game_v3(music=False, fps=24), "Müzik yok · FPS düşük", "FPS 30'un altında halka ve sayı kırmızı."),
], FOOT_DEV + "Oyun yokken bu ekran hiç görünmez."))
write(v3, "gezinti", page("Sayfalara gidip dönmek", "aşağı kaydırma sayfa çarkını açar", [
    cell(game_v3(), "Oyun ekranı", "Parmak aşağı: sayfa çarkı açılır."),
    arrow("&#8595;", "parmak<br>aşağı"),
    cell(picker(), "Sayfa çarkı", "6 sayfa tek dokunuşla. Ortadaki sarı daire oyuna döner. Okunmamış sayısı Inbox yanında."),
    arrow("&#9757;", "Inbox'a<br>dokun"),
    cell(inbox(ind3), "Inbox", "Kenarda ince sarı çerçeve: oyun sürüyor. Parmak yukarı = oyun ekranı."),
], FOOT_DEV + "<b>İniş:</b> çarkta seçilen sayfa. <b>Uyku:</b> oyun sürerken hiçbir sayfa uyumaz; 10 dk sonra %40 parlaklık, 2 px kayma."))
write(v3, "kuyruk", page("Oyun sürerken kuyruk", "Home'da yukarı kaydırma oyuna döner", [
    cell(home(ind3), "Home (oyun sürüyor)", "Sarı çerçeve. Parmak yukarı = oyun ekranı. Kuyruk için şarkı adına dokun."),
    arrow("&#9757;", "şarkı adına<br>dokun"),
    cell(queue(ind3), "Kuyruk", "Parmak aşağı Home; Home'da yukarı oyun ekranı."),
    arrow("&#8595;&#8593;", "aşağı,<br>sonra yukarı"),
    cell(game_v3(), "Oyun ekranı", "Kuyruktan oyuna 2 kaydırma."),
], FOOT_DEV + "Oyun yokken Home'da parmak yukarı yine kuyruğu açar."))
write(v3, "kapali", page("Oyun bitince ve oyun yokken", "gösterge ve hareket yalnız oyun açıkken", [
    cell(game_v3() + f'<div style="left:0;top:0;width:360px;height:360px;background:rgba(11,11,14,.35)"></div>',
         "10 dk dokunulmadı", "Uyku yüzü yok. %40 parlaklık, 2 px kayma."),
    cell(home(toast("Game closed", "bg3_dx11 · 2h 14m")), "Oyun kapandı", "Oyun ekranı ve çerçeve kapanır, Home açılır; 3 sn bilgi kartı."),
    cell(home(), "Oyun yokken Home", "Çerçeve yok. Aşağı kaydırma çark açmaz."),
], FOOT_DEV + "Oyun başlayınca: oyun ekranı kendiliğinden açılır (onay kutusu açıksa onu bekler)."))

# ---- v4: Düğme modu (game above like v1; minimal face, knob switches volume/track; lands on Home) ----
v4 = "v4"
bub = no_link() + bubble()
write(v4, "oyun", page("Oyun ekranı", "sade yüz: dev FPS, düğmenin işi bir çipte", [
    cell(game_v4(), "Oyun ekranı (düğme: ses)", "Dev FPS. Çip düğmenin işini söyler; çipe dokun = ses / parça arası geçiş."),
    cell(game_v4("track", flash="&#9197; Outro · M83"), "Düğme: parça modu", "Her tık bir parça ileri/geri. Halka maviye döner, yeni parça adı yanar."),
    cell(game_v4(music=False, fps=24), "Müzik yok · FPS düşük", "FPS 30'un altında kırmızı. Ortadaki ▶ çal/durdur."),
], FOOT_DEV + "Çip 8 sn dokunulmazsa ses moduna geri döner. Oyun yokken bu ekran hiç görünmez."))
write(v4, "gezinti", page("Sayfalara gidip dönmek", "oyun ekranı üstte; sayfalarda FPS balonu", [
    cell(game_v4(), "Oyun ekranı", "Parmağı yukarı kaydır: Home gelir."),
    arrow("&#8593;", "parmak<br>yukarı"),
    cell(home_game_v4(), "Home (oyun sürüyor)", "Saat yerine canlı sarı FPS balonu. Sağa/sola eskisi gibi."),
    arrow("&#8592;", "parmak sola<br>3 kez"),
    cell(inbox(bub), "Inbox", "Balona dokun ya da parmak aşağı = oyun ekranı."),
], FOOT_DEV + "<b>İniş:</b> her zaman Home. <b>Uyku:</b> oyun ekranı hiç uyumaz; normal sayfada 30 sn dokunulmazsa oyun ekranına dönülür."))
write(v4, "kuyruk", page("Oyun sürerken kuyruk", "Home altındaki kuyruk yerinde kalır", [
    cell(home_game_v4(), "Home (oyun sürüyor)", "Parmak yukarı = kuyruk (eskisi gibi). Parmak aşağı ya da balon = oyun."),
    arrow("&#8593;", "parmak<br>yukarı"),
    cell(queue(bub), "Kuyruk", "Balona dokun = doğrudan oyun ekranı."),
    arrow("&#9757;", "balona<br>dokun"),
    cell(game_v4(), "Oyun ekranı", "Kuyruktan oyuna 1 dokunma."),
], FOOT_DEV + "Oyun ekranı yukarıda, kuyruk aşağıda: hareketler çakışmaz."))
write(v4, "kapali", page("Oyun bitince ve oyun yokken", "gösterge ve hareket yalnız oyun açıkken", [
    cell(game_v4() + f'<div style="left:0;top:0;width:360px;height:360px;background:rgba(11,11,14,.35)"></div>',
         "10 dk dokunulmadı", "Uyku yüzü yok. %40 parlaklık, 2 px kayma."),
    cell(home(toast("Game closed", "bg3_dx11 · 2h 14m")), "Oyun kapandı", "Balon kaybolur, Home açılır; 3 sn bilgi kartı."),
    cell(home(), "Oyun yokken Home", "Balon yok, yeşil bağlantı noktası geri geldi. Aşağı kaydırma bir şey yapmaz."),
], FOOT_DEV + "Oyun başlayınca: oyun ekranı kendiliğinden açılır (onay kutusu açıksa onu bekler)."))
print("ok")
