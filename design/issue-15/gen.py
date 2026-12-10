#!/usr/bin/env python3
"""Generate design/issue-15 variant screens (static HTML, 1440x900, faces 360x360 1:1)."""
import math, os, sys

OUT = sys.argv[1]
P = dict(bg="#0B0B0E", surf="#1A1A20", surf2="#2C2C34", track="#24242C", text="#F2F1EE", dim="#8C8A93",
         amber="#F2B35A", claude="#D97757", blue="#6AA8FF", teal="#5ED3B5", green="#3FCF7F", red="#F0545C", game="#B48CFF")

CSS = """
@import url('https://fonts.googleapis.com/css2?family=Montserrat:wght@500;600;700&family=Barlow+Condensed:wght@600;700;800&display=swap');
*{box-sizing:border-box;margin:0;padding:0}
body{width:1440px;height:900px;background:#E9E7E2;font-family:Montserrat,Helvetica,Arial,sans-serif;color:#1d1c22;overflow:hidden;position:relative}
.top{height:92px;padding:26px 48px 0;display:flex;align-items:baseline;gap:18px}
.top h1{font-size:26px;font-weight:700;white-space:nowrap}
.top p{font-size:15px;color:#55535c}
.row{display:flex;justify-content:center;align-items:flex-start;padding:0 16px}
.cell{width:404px;display:flex;flex-direction:column;align-items:center}
.dev{width:392px;height:392px;border-radius:50%;background:#2a2a30;display:flex;align-items:center;justify-content:center;
     box-shadow:0 10px 30px rgba(0,0,0,.25), inset 0 0 0 2px #45454d;position:relative}
.face{position:relative;width:360px;height:360px;border-radius:50%;overflow:hidden;background:#0B0B0E;color:#F2F1EE}
.face *{position:absolute}
.face .s{position:static}
.cap{margin-top:16px;width:384px;text-align:center}
.cap b{display:block;font-size:17px;margin-bottom:6px}
.cap span{font-size:14px;color:#4a4852;line-height:1.45;display:block}
.tag{display:inline-block!important;font-size:12px!important;font-weight:700;color:#1d1c22!important;background:#d6d3cb;border-radius:10px;padding:1px 9px;margin-bottom:6px}
.arrow{width:58px;align-self:flex-start;margin-top:150px;display:flex;flex-direction:column;align-items:center;gap:6px}
.arrow .g{font-size:34px;line-height:1;color:#1d1c22}
.arrow .t{font-size:13px;color:#4a4852;text-align:center;line-height:1.3}
.foot{position:absolute;left:48px;right:48px;bottom:18px;font-size:14px;color:#4a4852;line-height:1.5;border-top:1px solid #cfccc5;padding-top:10px}
.foot b{color:#1d1c22}
.c{transform:translate(-50%,-50%);white-space:nowrap}
.hl{font-family:\'Avenir Next Condensed\',\'DIN Condensed\',\'Barlow Condensed\',sans-serif;font-weight:700,'Avenir Next Condensed',sans-serif}
.finger{width:46px;height:46px;border-radius:50%;background:rgba(255,255,255,.28);border:2px solid rgba(255,255,255,.7);transform:translate(-50%,-50%)}
.trail{background:linear-gradient(rgba(255,255,255,0),rgba(255,255,255,.35));width:14px;border-radius:7px;transform:translateX(-50%)}
"""

def page(title, sub, cells, foot):
    body = []
    for i, c in enumerate(cells):
        if i:
            body.append(f'<div class="arrow"><div class="g">{c.get("arrow_g","→")}</div><div class="t">{c.get("arrow","")}</div></div>')
        body.append(f'<div class="cell"><div class="dev"><div class="face" style="background:{c.get("bg",P["bg"])}">{c["face"]}</div></div>'
                    f'<div class="cap"><span class="tag">{c["tag"]}</span><b>{c["title"]}</b><span>{c["text"]}</span></div></div>')
    return (f'<!doctype html><html lang="tr"><head><meta charset="utf-8"><title>{title}</title><style>{CSS}</style></head><body>'
            f'<div class="top"><h1>{title}</h1><p>{sub}</p></div><div class="row">{"".join(body)}</div>'
            f'<div class="foot">{foot}</div></body></html>')

def L(x, y, text, size=14, color=P["text"], weight=600, extra=""):
    return f'<div class="c" style="left:{x}px;top:{y}px;font-size:{size}px;color:{color};font-weight:{weight};{extra}">{text}</div>'

def arc(r, w, color, a0, a1, track=None):
    """SVG arc on the 360 face, angles in degrees clockwise from 3 o'clock (LVGL convention)."""
    def pt(a):
        t = math.radians(a)
        return 180 + r * math.cos(t), 180 + r * math.sin(t)
    def path(b0, b1, col):
        x0, y0 = pt(b0); x1, y1 = pt(b1)
        large = 1 if (b1 - b0) % 360 > 180 else 0
        return f'<path d="M{x0:.1f} {y0:.1f} A{r} {r} 0 {large} 1 {x1:.1f} {y1:.1f}" stroke="{col}" stroke-width="{w}" fill="none" stroke-linecap="round"/>'
    s = '<svg width="360" height="360" style="left:0;top:0">'
    if track: s += path(135, 405, track)
    s += path(a0, a1, color) + '</svg>'
    return s

def dots(active, n=6, y=338):
    out = []
    x0 = 180 - (n - 1) * 6 - 6
    x = x0
    for i in range(n):
        w = 16 if i == active else 6
        col = P["text"] if i == active else "#5a5962"
        out.append(f'<div style="left:{x}px;top:{y}px;width:{w}px;height:6px;border-radius:3px;background:{col}"></div>')
        x += w + 6
    return "".join(out)

def rbtn(x, y, d, sym, bg=P["surf"], size=20):
    return (f'<div style="left:{x-d/2}px;top:{y-d/2}px;width:{d}px;height:{d}px;border-radius:50%;background:{bg}"></div>'
            + L(x, y, sym, size, P["text"], 700))

def home_face(show_dots=True, extra=""):
    f = arc(168, 14, P["amber"], 135, 135 + 270 * 0.62, P["track"])
    f += L(180, 62, "21:47", 18, P["dim"], 500)
    f += L(180, 118, "62", 46, P["text"], 500)
    f += L(180, 153, "volume", 14, P["dim"], 500)
    f += L(180, 190, "Midnight City (Live at the Gree…", 16, P["text"], 500, "max-width:250px;overflow:hidden")
    f += L(180, 213, "M83 · Live at the Greek", 14, P["dim"], 500)
    f += rbtn(100, 268, 62, "⏮", size=18) + rbtn(180, 278, 76, "❚❚", P["surf2"], 18) + rbtn(260, 268, 62, "⏭", size=18)
    if show_dots: f += dots(1)
    return f + extra

def battery_face(show_dots=True, extra=""):
    f = f'<div style="left:76px;top:44px;width:10px;height:10px;border-radius:50%;background:{P["green"]}"></div>'
    f += L(126, 49, "Battery", 20, P["text"], 600)
    f += L(258, 49, "3 devices", 13, P["dim"], 500)
    rows = [("MX Master 3S", "72%", 0.72, P["green"]), ("Keychron K2", "⚡ 24%", 0.24, P["amber"]), ("AirPods Pro", "9%", 0.09, P["red"])]
    for i, (n, v, frac, col) in enumerate(rows):
        y = 104 + i * 64
        f += f'<div style="left:40px;top:{y-24}px;width:280px;height:56px;border-radius:14px;background:{P["surf"]}"></div>'
        f += f'<div style="left:56px;top:{y-12}px;font-size:16px;font-weight:600;color:{P["text"]};white-space:nowrap">{n}</div>'
        f += f'<div style="right:56px;top:{y-12}px;font-size:16px;font-weight:700;color:{col};white-space:nowrap">{v}</div>'
        f += f'<div style="left:56px;top:{y+16}px;width:248px;height:5px;border-radius:3px;background:{P["track"]}"></div>'
        f += f'<div style="left:56px;top:{y+16}px;width:{248*frac:.0f}px;height:5px;border-radius:3px;background:{col}"></div>'
    if show_dots: f += dots(5)
    return f + extra

def inbox_face(show_dots=True, extra=""):
    f = f'<div style="left:80px;top:44px;width:10px;height:10px;border-radius:50%;background:{P["blue"]}"></div>'
    f += L(122, 49, "Inbox", 20, P["text"], 600) + L(250, 49, "2 new", 13, P["blue"], 600)
    items = [("Discord · #raid", "Deniz: 5 dk sonra başlıyoruz"), ("Messages · Annem", "Akşam yemeğe geliyor musun?")]
    for i, (h, t) in enumerate(items):
        y = 84 + i * 92
        f += f'<div style="left:40px;top:{y}px;width:280px;height:80px;border-radius:14px;background:{P["surf"]}"></div>'
        f += f'<div style="left:56px;top:{y+12}px;font-size:12px;font-weight:600;color:{P["blue"]};white-space:nowrap">{h}</div>'
        f += f'<div style="left:56px;top:{y+32}px;width:250px;font-size:15px;font-weight:600;color:{P["text"]};line-height:1.25">{t}</div>'
    if show_dots: f += dots(3)
    return f + extra

ICONS = {  # name: (glyph, colour)
    "Theme": ("◐", P["dim"]), "Home": ("♪", P["amber"]), "Queue": ("≡", P["amber"]), "System": ("▦", P["teal"]),
    "Inbox": ("✉", P["blue"]), "Claude": ("✳", P["claude"]), "Battery": ("▮", P["green"]),
}

def badge(x, y, text, col, d=22):
    return (f'<div style="left:{x-d/2}px;top:{y-d/2}px;min-width:{d}px;height:{d}px;border-radius:{d/2}px;background:{col};'
            f'border:2px solid {P["bg"]};display:flex;align-items:center;justify-content:center;font-size:12px;font-weight:700;color:#0B0B0E">{text}</div>')

def bubble(x, y, d, name, focus=False, live=None):
    g, col = ICONS[name]
    s = ""
    if focus:
        s += f'<div style="left:{x-d/2-6}px;top:{y-d/2-6}px;width:{d+12}px;height:{d+12}px;border-radius:50%;border:3px solid {P["text"]}"></div>'
    s += f'<div style="left:{x-d/2}px;top:{y-d/2}px;width:{d}px;height:{d}px;border-radius:50%;background:{P["surf2"] if focus else P["surf"]};border:2px solid {col}"></div>'
    s += L(x, y - (8 if live else 0), g, int(d * 0.36), col, 700)
    if live: s += L(x, y + d * 0.22, live, 12, P["text"], 600)
    return s

def finger_hold(x, y):
    return (f'<div style="left:{x-34}px;top:{y-34}px;width:68px;height:68px;border-radius:50%;border:2px dashed rgba(255,255,255,.6)"></div>'
            f'<div class="finger" style="left:{x}px;top:{y}px"></div>')

def finger_swipe(x, y0, y1):
    top, h = min(y0, y1), abs(y1 - y0)
    tr = f'<div class="trail" style="left:{x}px;top:{top}px;height:{h}px;{"transform:translateX(-50%) rotate(180deg)" if y1 < y0 else ""}"></div>'
    return tr + f'<div class="finger" style="left:{x}px;top:{y1}px"></div>'

def toast(y, text, col=P["surf2"], w=230):
    return (f'<div style="left:{180-w/2}px;top:{y-18}px;width:{w}px;height:36px;border-radius:18px;background:{col};'
            f'display:flex;align-items:center;justify-content:center;font-size:13px;font-weight:600;color:{P["text"]};white-space:nowrap">{text}</div>')

def ask_overlay():
    f = f'<div style="left:0;top:0;width:360px;height:360px;background:rgba(11,11,14,.94)"></div>'
    f += arc(170, 6, P["claude"], 135, 405)
    f += L(180, 72, "✳ hangar", 15, P["claude"], 700)
    f += L(180, 104, "Bash", 26, P["text"], 600)
    f += L(180, 138, "npm run build", 14, P["dim"], 500)
    for i, (t, col) in enumerate([("Deny", P["red"]), ("Allow", P["green"]), ("Terminal", P["blue"])]):
        x = [92, 180, 268][i]
        on = i == 1
        f += (f'<div style="left:{x-42}px;top:204px;width:84px;height:46px;border-radius:23px;background:{col if on else P["surf"]};'
              f'border:2px solid {col}"></div>' + L(x, 227, t, 14, "#0B0B0E" if on else P["text"], 700))
    f += L(180, 290, "turn to choose · tap to confirm", 12, P["dim"], 500)
    return f

def game_face(extra=""):
    f = f'<div style="left:0;top:0;width:360px;height:360px;background:{P["bg"]}"></div>'
    f += L(180, 62, "bg3_dx11", 14, P["game"], 600)
    f += L(180, 112, "75", 56, P["green"], 600) + L(180, 152, "FPS", 13, P["dim"], 600)
    for i, (n, v) in enumerate([("CPU", .41), ("GPU", .69), ("RAM", .58)]):
        y = 186 + i * 22
        f += L(98, y, n, 12, P["dim"], 600)
        f += f'<div style="left:122px;top:{y-3}px;width:140px;height:6px;border-radius:3px;background:{P["track"]}"></div>'
        f += f'<div style="left:122px;top:{y-3}px;width:{140*v:.0f}px;height:6px;border-radius:3px;background:{P["text"]}"></div>'
        f += L(286, y, f"{int(v*100)}%", 12, P["text"], 600)
    f += L(180, 268, "♪ Midnight City · 62%", 13, P["amber"], 600)
    f += f'<div style="left:150px;top:330px;width:60px;height:6px;border-radius:3px;background:{P["game"]}"></div>'
    return f + extra

# ---------------------------------------------------------------- v1 Petek
def v1_menu_face(focus="Battery", badges=True, headline=False):
    f = ""
    r = 108
    order = ["Theme", "System", "Inbox", "Claude", "Battery", "Queue"]
    pos = {}
    for i, n in enumerate(order):
        a = math.radians(-90 + i * 60)
        pos[n] = (180 + r * math.cos(a), 180 + r * math.sin(a))
    if headline:
        f += f'<div style="left:0;top:0;width:360px;height:360px;background:{P["bg"]}"></div>'
    f += bubble(180, 180, 100, "Home", focus == "Home", live="62%")
    for n in order:
        x, y = pos[n]
        f += bubble(x, y, 70, n, focus == n)
    if badges:
        x, y = pos["Inbox"]; f += badge(x + 26, y - 26, "2", P["blue"])
        x, y = pos["Claude"]; f += badge(x + 26, y - 26, "!", P["amber"])
        x, y = pos["Battery"]; f += badge(x + 26, y - 26, "9", P["red"])
    return f, pos

def v1():
    mf, pos = v1_menu_face("Battery")
    mf += L(180, 338, "Battery", 13, P["text"], 700)
    h = home_face(extra=toast(30, "Hold anywhere for menu", P["surf2"], 200) + finger_hold(300, 150))
    menu = page("v1 Petek · ana menü",
                "Bütün sayfalar tek bir petekte; basılı tutunca açılır, düğme odak halkasını gezdirir, dokunma açar.",
                [dict(face=h, tag="1 · Home", title="Basılı tut = menü",
                      text="Sayfada boş bir yere 0,5 sn basılı tut (kısa titreşim). İlk açılışta üstte bir kez “Hold anywhere for menu” ipucu çıkar. Düğme Home'da hâlâ sesi değiştirir."),
                     dict(face=mf, arrow="basılı tut", tag="2 · Menü", title="Petek: ortada Home, çevrede 6 sayfa",
                          text="Açılınca odak bulunduğun sayfada. Düğme odağı saat yönünde gezdirir (Theme → System → … → Queue); odaktaki adı altta. Bir balona doğrudan dokunmak da açar. Rozetler: 2 mesaj, Claude sıra bekliyor, düşük pil (9 = %9)."),
                     dict(face=battery_face(), arrow="dokun", tag="3 · Battery", title="Balon büyüyerek sayfaya döner",
                          text="Balon ekranı doldurur (0,25 sn). Sayfalar arasında sola/sağa kaydırma aynen kalır; menü ek bir kısayol. Home'a dönüş: basılı tut, ortadaki Home balonuna dokun.")],
                "<b>Kapatma:</b> menüde parmak aşağı ya da 5 sn dokunmama = açıldığı sayfaya döner, hiçbir şey değişmez; menü açıkken düğme sesi/parlaklığı <b>değiştirmez</b>. "
                "<b>Queue</b> artık menüden de açılır (Home'da parmak yukarı da kalır). Basılı tutma listelerde satırın üstünde de çalışır; düğmelerin (play, Allow) üstünde çalışmaz.")
    d1, _ = v1_menu_face("Home")
    d1 = d1 + ask_overlay()
    g = game_face(extra=toast(300, "Menu is off while a game runs", P["surf2"], 236) + finger_hold(240, 120))
    hl, _ = v1_menu_face("Inbox", headline=True)
    hl = hl.replace("Montserrat", "")  # no-op, fonts inherit
    hl += L(180, 24, "MENU", 13, P["dim"], 700, "letter-spacing:3px;font-family:\'Avenir Next Condensed\',\'DIN Condensed\',\'Barlow Condensed\',sans-serif;font-weight:700")
    hl += f'<div style="left:110px;top:322px;width:140px;height:2px;background:{P["text"]}"></div>' + L(180, 340, "INBOX · 2 NEW", 14, P["text"], 700, "font-family:\'Avenir Next Condensed\',\'DIN Condensed\',\'Barlow Condensed\',sans-serif;font-weight:700;letter-spacing:1px")
    dur = page("v1 Petek · çakışmalar ve stil",
               "Onay katmanı, oyun perdesi ve çizim stili menüyle nasıl yaşar.",
               [dict(face=d1, tag="Onay katmanı", title="Onay her zaman üstte",
                     text="Menü açıkken Claude izin isterse menü kapanır, onay katmanı açılır; düğme Deny / Allow / Terminal seçer. Karar verilince menüye değil, önceki sayfaya dönülür."),
                dict(face=g, arrow_g="·", tag="Oyun perdesi", title="Oyunda basılı tutma kapalı",
                     text="Perde açıkken basılı tutma menüyü açmaz, kısa bir not çıkar. Perdede parmak aşağı = sayfalar (bugünkü gibi); orada basılı tutma menüyü açar. Uyku yüzünden uyanınca menü değil, sayfa gelir."),
                dict(face=hl, arrow_g="·", tag="Stil: Headline", title="Petek her stilin diliyle çizilir",
                     text="Balon şekli aynı; başlık, odaktaki adın yazısı ve çizgiler stilin kitinden (Headline: dar büyük harf + çizgi). Bento'da balonlar köşeli karo, Dot Matrix'te noktalı halka.")],
               "<b>Görev özeti:</b> uzak sayfa 2 tık (basılı tut + dokun), Home'a dönüş 2 tık, ne yeni 1 tık. <b>Zayıf yan:</b> basılı tutma görünmez bir hareket; ipucu yalnız ilk açılışta.")
    return dict(menu=menu, durum=dur)

# ---------------------------------------------------------------- v2 Liste
V2_ROWS = [("Theme", "KnobPilot · Halo", None), ("Home", "62% · Midnight City", None), ("Queue", "3 songs", None),
           ("System", "CPU 34% · RAM 58%", None), ("Inbox", "Deniz: 5 dk sonra…", ("2", P["blue"])),
           ("Claude", "hangar waiting", ("!", P["amber"])), ("Battery", "AirPods 9%", ("9", P["red"]))]

def v2_list_face(focus="Home", headline=False):
    f = ""
    n = len(V2_ROWS)
    ys = [42, 86, 132, 180, 228, 274, 318]
    for i, (name, live, bd) in enumerate(V2_ROWS):
        y = ys[i]
        dist = abs(y - 180) / 180
        sc = 1 - 0.28 * dist ** 1.3
        half = math.sqrt(max(0, 172 ** 2 - (abs(y - 180) + 20) ** 2))
        w = min(300, 2 * half - 8)
        x0 = 180 - w / 2
        g, col = ICONS[name]
        on = name == focus
        hgt = 42 * sc
        if headline:
            f += f'<div style="left:{x0}px;top:{y+hgt/2}px;width:{w}px;height:1px;background:#3a3a44"></div>'
            if on: f += f'<div style="left:{x0}px;top:{y-hgt/2}px;width:{w}px;height:{hgt}px;background:{P["surf2"]}"></div>'
        else:
            f += f'<div style="left:{x0}px;top:{y-hgt/2}px;width:{w}px;height:{hgt}px;border-radius:{hgt/2}px;background:{P["surf2"] if on else P["surf"]};{"border:2px solid "+P["text"] if on else ""}"></div>'
        ic = 30 * sc
        f += f'<div style="left:{x0+8}px;top:{y-ic/2}px;width:{ic}px;height:{ic}px;border-radius:50%;background:{col}"></div>'
        f += L(x0 + 8 + ic / 2, y, g, int(15 * sc), "#0B0B0E", 700)
        nm = name.upper() if headline else name
        ff = "font-family:\'Avenir Next Condensed\',\'DIN Condensed\',\'Barlow Condensed\',sans-serif;font-weight:700;letter-spacing:.5px;" if headline else ""
        f += f'<div style="left:{x0+ic+16}px;top:{y-9*sc-1}px;font-size:{15*sc:.0f}px;font-weight:700;color:{P["text"]};white-space:nowrap;{ff}">{nm}</div>'
        rw = w - ic - 16 - 8 - 64 * sc - (24 if bd else 6)
        if i not in (0, n - 1): f += f'<div style="left:{x0+ic+16+66*sc}px;top:{y-8*sc}px;width:{rw:.0f}px;font-size:{12.5*sc:.1f}px;font-weight:500;color:{P["dim"]};white-space:nowrap;overflow:hidden;text-overflow:ellipsis;text-align:right">{live}</div>'
        if bd: f += badge(x0 + w - 16, y, bd[0], bd[1], 20 * sc)
    return f

def grabber(y=10):
    return f'<div style="left:156px;top:{y}px;width:48px;height:5px;border-radius:3px;background:#6a6972"></div>'

def v2():
    h = home_face(extra=grabber() + finger_swipe(180, 14, 52))
    menu = page("v2 Liste · ana menü",
                "Bütün sayfalar kavisli bir listede, her satırda canlı özet; üst kenardan çekince iner, düğme listede gezer.",
                [dict(face=h, tag="1 · Home", title="Üst kenardan aşağı çek = menü",
                      text="Her sayfanın üst kenarında ince bir tutamak durur; oradan parmağı aşağı çek. Ekranın ortasından aşağı kaydırma listeleri kaydırır, menüyü açmaz. Düğme Home'da hâlâ ses."),
                 dict(face=v2_list_face("Battery"), arrow="çek", tag="2 · Menü", title="Kavisli liste: 7 satır, hepsi görünür",
                      text="Ortadaki satırlar büyük, kenara yakın olanlar küçülür (saat listesi gibi); en üst/alt satırda yalnız ad + rozet. Vurgu açıldığında bulunduğun sayfada; düğme vurguyu aşağı/yukarı gezdirir, burada Battery'ye çevrildi. Satıra dokunmak doğrudan açar."),
                 dict(face=battery_face(extra=grabber()), arrow="dokun", tag="3 · Battery", title="Satır sayfaya açılır",
                      text="Tutamak her sayfada kalır. Sola/sağa kaydırma da sürer. Home'a dönüş: üstten çek, Home satırına dokun.")],
                "<b>Canlı özet:</b> Home ses + şarkı, System CPU/RAM, Inbox son mesaj + sayı, Claude sıra bekleyen oturum, Battery en düşük cihaz; uzun metin “…” ile kesilir. "
                "<b>Kapatma:</b> parmak yukarı ya da 5 sn dokunmama; menü açıkken düğme sesi değiştirmez. Queue Home'un altında ayrı satır.")
    d1 = v2_list_face("Home") + ask_overlay()
    g = game_face(extra=grabber(4) + toast(300, "Menu is off while a game runs", P["surf2"], 236))
    hl = v2_list_face("Inbox", headline=True)
    dur = page("v2 Liste · çakışmalar ve stil",
               "Onay katmanı, oyun perdesi ve çizim stili menüyle nasıl yaşar.",
               [dict(face=d1, tag="Onay katmanı", title="Onay her zaman üstte",
                     text="Menü açıkken Claude izin isterse liste kapanır, onay katmanı açılır; karar verilince önceki sayfaya dönülür. Claude satırındaki “!” rozeti kalkar."),
                dict(face=g, arrow_g="·", tag="Oyun perdesi", title="Perdede tutamak yok",
                     text="Perdenin üst kenarından çekmek menüyü açmaz, kısa not çıkar; perdede parmak aşağı = sayfalar (bugünkü gibi), orada tutamak çalışır. Uyku yüzünden uyanınca sayfa gelir."),
                dict(face=hl, arrow_g="·", tag="Stil: Headline", title="Liste stilin satır kitiyle çizilir",
                     text="Battery / Queue listeleriyle aynı satır dili: Headline'da dar büyük harf ve ince çizgiler, Bento'da renkli karolar, Hi-Fi'da tuş satırları.")],
               "<b>Görev özeti:</b> uzak sayfa 2 tık (çek + dokun), Home'a dönüş 2 tık, ne yeni 1 tık ve özetle neyin yeni olduğu da okunur. <b>Zayıf yan:</b> en üst ve en alt satırlar kenarda küçük; özetler kısa tutulmalı.")
    return dict(menu=menu, durum=dur)

# ---------------------------------------------------------------- v3 Kadran
V3_ORDER = ["Home", "Queue", "System", "Inbox", "Claude", "Battery", "Theme"]

def v3_ring_face(focus="Battery", headline=False):
    f = f'<div style="left:14px;top:14px;width:332px;height:332px;border-radius:50%;border:1px solid #2c2c34"></div>'
    r = 140
    n = len(V3_ORDER)
    fi = V3_ORDER.index(focus)
    for i, name in enumerate(V3_ORDER):
        a = math.radians(-90 + i * 360 / n)
        x, y = 180 + r * math.cos(a), 180 + r * math.sin(a)
        g, col = ICONS[name]
        on = i == fi
        d = 50 if on else 40
        f += f'<div style="left:{x-d/2}px;top:{y-d/2}px;width:{d}px;height:{d}px;border-radius:50%;background:{col if on else P["surf"]};border:2px solid {col}"></div>'
        f += L(x, y, g, 20 if on else 16, "#0B0B0E" if on else col, 700)
        bd = {"Inbox": ("2", P["blue"]), "Claude": ("!", P["amber"]), "Battery": ("9", P["red"])}.get(name)
        if bd and not on: f += badge(x + 16, y - 16, bd[0], bd[1], 18)
    a0 = -90 + fi * 360 / n
    f += arc(108, 4, ICONS[focus][1], a0 - 18, a0 + 18)
    g, col = ICONS[focus]
    fam = "font-family:\'Avenir Next Condensed\',\'DIN Condensed\',\'Barlow Condensed\',sans-serif;font-weight:700;letter-spacing:1px;" if headline else ""
    prev = {"Battery": ("Battery", "AirPods Pro 9%", "Keychron K2 ⚡24%"),
            "Inbox": ("Inbox", "2 new · Deniz:", "5 dk sonra…"),
            "Home": ("Home", "62% · playing", "Midnight City")}[focus]
    f += L(180, 128, g, 30, col, 700)
    f += L(180, 166, prev[0].upper() if headline else prev[0], 24, P["text"], 700, fam)
    f += L(180, 198, prev[1], 13, P["red"] if focus == "Battery" else P["dim"], 600)
    f += L(180, 218, prev[2], 13, P["dim"], 500)
    f += L(180, 252, "tap to open", 11, "#6a6972", 600)
    return f

def v3():
    h = home_face(show_dots=False, extra=L(180, 20, "⌄", 16, "#6a6972", 700) + finger_swipe(300, 96, 196))
    menu = page("v3 Kadran · ana menü",
                "Sayfalar ekranın kenarında bir halka; düğme seçiciyi halkada döndürür, ortada odaktaki sayfanın önizlemesi. Yana kaydırma kalkar.",
                [dict(face=h, tag="1 · Home", title="Parmak aşağı = kadran",
                      text="Her sayfada parmak aşağı kadranı açar (saatte crown'a basmak gibi tek dönüş yolu). Sayfa noktaları ve sola/sağa sayfa geçişi yok; üstte küçük ⌄ işareti. Düğme Home'da hâlâ ses."),
                 dict(face=v3_ring_face("Battery"), arrow="aşağı", tag="2 · Kadran", title="Halkada 7 sayfa, ortada önizleme",
                      text="Seçici bulunduğun sayfadan başlar; düğme halkada döndürür, ortada odaktaki sayfanın canlı özeti (burada Battery: en düşük iki cihaz). Ortaya dokunmak açar; halkadaki bir simgeye dokunmak da doğrudan açar."),
                 dict(face=battery_face(show_dots=False, extra=L(180, 20, "⌄", 16, "#6a6972", 700)), arrow="dokun", tag="3 · Battery", title="Sayfa açılır, aşağı ile geri",
                      text="Her sayfada aynı kural: parmak aşağı = kadran. Listeli sayfalarda liste en üstteyken çalışır (listeyi düğme kaydırır).")],
                "<b>Kapatma:</b> kadran bulunduğun sayfada açılır; ortaya dokunmak hiçbir şey değiştirmeden geri döner ya da 5 sn bekle. Kadranda düğme sesi değiştirmez. "
                "<b>Home'daki kuyruk</b> (parmak yukarı) kalır; Queue halkada da var. Rozetler halkadaki simgelerde.")
    d1 = v3_ring_face("Home") + ask_overlay()
    g = game_face(extra=finger_swipe(180, 120, 210))
    gf = g + toast(300, "↓ opens the dial", P["surf2"], 170)
    hl = v3_ring_face("Inbox", headline=True)
    dur = page("v3 Kadran · çakışmalar ve stil",
               "Onay katmanı, oyun perdesi ve çizim stili kadranla nasıl yaşar.",
               [dict(face=d1, tag="Onay katmanı", title="Onay her zaman üstte",
                     text="Kadran açıkken Claude izin isterse kadran kapanır, onay katmanı açılır; karar verilince önceki sayfaya dönülür."),
                dict(face=gf, arrow_g="·", tag="Oyun perdesi", title="Perdede aşağı = kadran",
                     text="Bugün perdede parmak aşağı Home'a iner; bu yönde kadranı açar (Home dahil her sayfa bir dokunuş uzakta). Perdeye dönüş: alttaki mor şerit. Uyku yüzünden uyanınca sayfa gelir."),
                dict(face=hl, arrow_g="·", tag="Stil: Headline", title="Kadran stilin diliyle",
                     text="Halka ve simgeler aynı yerde; ortadaki ad ve özet stilin yazısıyla (Headline: dar büyük harf). Orbit'te halka zaten gezegen yörüngesi, Tuner'da ibre.")],
               "<b>Görev özeti:</b> uzak sayfa 3 tık (aşağı + çevir + dokun; simgeye doğrudan dokunma 2), Home'a dönüş 2–3 tık, ne yeni 1 tık. <b>Zayıf yan:</b> yakın sayfa da 2–3 tık (bugün 2 kaydırma); yana kaydırma alışkanlığı gider.")
    return dict(menu=menu, durum=dur)

for vid, fn in (("v1", v1), ("v2", v2), ("v3", v3)):
    os.makedirs(f"{OUT}/{vid}", exist_ok=True)
    for name, html in fn().items():
        open(f"{OUT}/{vid}/{name}.html", "w").write(html)
print("ok")
