#!/usr/bin/env python3
"""Round 2 screens for issue #15: Apple Watch honeycomb launcher, three knob mappings, all 7 display styles.

Run from the repo root: python3 design/issue-15/gen2.py design/issue-15
Reuses the round 1 helpers (gen.py, everything above the v1 section).
"""
import math, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
src = open(os.path.join(HERE, "gen.py")).read().split("# ---------------------------------------------------------------- v1 Petek")[0]
sys.argv = [sys.argv[0], sys.argv[1] if len(sys.argv) > 1 else HERE]
exec(src)  # P, CSS, page, L, arc, rbtn, home_face, battery_face, finger_*, toast, ask_overlay, game_face

COND = "'Avenir Next Condensed','DIN Condensed',sans-serif"
MONO = "Menlo,'SF Mono',monospace"
CSS2 = CSS + """
.r2 .cell{width:390px}
.st .row{flex-wrap:wrap;gap:0 34px;padding:0 60px}
.st .cell{width:392px;margin-bottom:6px}
.st .dev{width:380px;height:380px}
.st .cap{margin-top:8px}
.st .cap b{font-size:15px;margin-bottom:2px}
.st .cap span{font-size:13px;line-height:1.35}
.st .top{height:60px;padding-top:18px}
"""

# ---------------------------------------------------------------- items
# name: (glyph, colour, short label for styles that write names inside bubbles)
IT = {
    "Home": ("⌂", P["amber"], "HOME"), "Inbox": ("✉", P["blue"], "INBOX"), "Claude": ("✳", P["claude"], "CLAUDE"),
    "Battery": ("▮", P["green"], "BATT"), "Queue": ("≡", P["amber"], "QUEUE"), "System": ("▦", P["teal"], "SYS"),
    "Audio": ("◉", P["blue"], "AUDIO"), "Colors": ("◐", P["dim"], "COLOR"), "Style": ("◇", P["dim"], "STYLE"),
    "Sleep": ("☾", P["dim"], "SLEEP"), "All": ("⋯", P["text"], "ALL"),
}
# axial honeycomb coordinates (q, r); Home in the middle
AX = {"Home": (0, 0), "Inbox": (1, -1), "Claude": (1, 0), "Battery": (0, 1), "Queue": (-1, 1), "System": (-1, 0),
      "Audio": (0, -1), "Colors": (1, -2), "Style": (2, -1), "Sleep": (-2, 1)}
SPIRAL = ["Home", "Inbox", "Claude", "Battery", "Queue", "System", "Audio", "Colors", "Style", "Sleep"]
BADGE = {"Inbox": ("2", P["blue"]), "Claude": ("!", P["amber"]), "Battery": ("9%", P["red"])}
LIVE = {"Home": "62% · Midnight City", "Inbox": "2 new · #raid", "Claude": "hangar waiting", "Battery": "AirPods 9%",
        "Queue": "3 songs", "System": "CPU 34%", "Audio": "Speakers", "Colors": "KnobPilot", "Style": "Halo", "Sleep": "screen off"}
S = 96  # honeycomb spacing at zoom 1


def ax_px(q, r, z=1.0):
    return S * z * (q + r / 2), S * z * 0.866 * r


def fisheye(dx, dy):
    """Apple-Watch style: full size in the middle, pulled in and shrunk toward the round edge."""
    d = math.hypot(dx, dy)
    if d <= 95:
        return dx, dy, 1.0
    rr = 95 + (d - 95) * 0.6
    k = max(0.42, 1 - (d - 95) / 150)
    return dx * rr / d, dy * rr / d, k


# ---------------------------------------------------------------- style kit
def fam(st):
    return {"headline": COND, "hifi": COND, "dotmatrix": MONO}.get(st, "Montserrat,sans-serif")


def badge2(x, y, text, col, k=1.0):
    h = 20 * max(k, .75)
    return (f'<div style="left:{x}px;top:{y}px;transform:translate(-50%,-50%);height:{h}px;min-width:{h}px;padding:0 5px;border-radius:{h/2}px;'
            f'background:{col};border:2px solid {P["bg"]};display:flex;align-items:center;justify-content:center;'
            f'font-size:{11*max(k,.8):.0f}px;font-weight:800;color:#0B0B0E;white-space:nowrap;font-family:Montserrat">{text}</div>')


def bub(st, x, y, d, name, focus=False, live=None, badge=True):
    g, col, short = IT[name]
    s = ""
    gx = d * 0.38
    if st == "halo" or st == "tuner":
        if focus:
            s += f'<div style="left:{x-d/2-6}px;top:{y-d/2-6}px;width:{d+12}px;height:{d+12}px;border-radius:50%;border:3px solid {P["text"]}"></div>'
        bw = 2 if st == "halo" else 1.5
        s += f'<div style="left:{x-d/2}px;top:{y-d/2}px;width:{d}px;height:{d}px;border-radius:50%;background:{P["surf2"] if focus else P["surf"]};border:{bw}px solid {col}"></div>'
        s += L(x, y - (d * .1 if live else 0), g, int(gx), col, 700)
    elif st == "headline":
        s += f'<div style="left:{x-d/2}px;top:{y-d/2}px;width:{d}px;height:{d}px;border-radius:50%;background:{P["text"] if focus else "#141418"};border:2px solid {P["text"] if focus else "#3a3a44"}"></div>'
        fs = max(9, d * 0.2)
        s += L(x, y - (d * .08 if d > 50 else 0), short, int(fs), "#0B0B0E" if focus else P["text"], 700, f"font-family:{COND};letter-spacing:.5px")
        if d > 50:
            s += f'<div style="left:{x-d*.18}px;top:{y+d*.12}px;width:{d*.36}px;height:3px;background:{col}"></div>'
    elif st == "bento":
        rad = d * 0.3
        if focus:
            s += f'<div style="left:{x-d/2-5}px;top:{y-d/2-5}px;width:{d+10}px;height:{d+10}px;border-radius:{rad+5}px;border:3px solid {P["text"]}"></div>'
        s += f'<div style="left:{x-d/2}px;top:{y-d/2}px;width:{d}px;height:{d}px;border-radius:{rad}px;background:{col if name not in ("Colors","Style","Sleep") else P["surf2"]}"></div>'
        s += L(x, y - (d * .1 if live else 0), g, int(gx), "#0B0B0E" if name not in ("Colors", "Style", "Sleep") else P["text"], 800)
    elif st == "dotmatrix":
        fill = (f"radial-gradient({col} 1.6px, transparent 1.8px) 0 0/6px 6px" if focus else "transparent")
        s += f'<div style="left:{x-d/2}px;top:{y-d/2}px;width:{d}px;height:{d}px;border-radius:50%;background:{fill};border:3px dotted {col}"></div>'
        if focus:
            s += f'<div style="left:{x-d*.3}px;top:{y-d*.17}px;width:{d*.6}px;height:{d*.34}px;border-radius:6px;background:{P["bg"]}"></div>'
        s += L(x, y, short if d > 46 else g, int(max(9, d * (0.16 if d > 46 else 0.36))), col if not focus else P["text"], 700, f"font-family:{MONO};letter-spacing:1px")
    elif st == "hifi":
        s += (f'<div style="left:{x-d/2}px;top:{y-d/2}px;width:{d}px;height:{d}px;border-radius:50%;'
              f'background:linear-gradient(160deg,#45454e,#1b1b20 70%);border:1px solid #5d5d66;box-shadow:inset 0 -3px 0 #0e0e12,0 3px 6px rgba(0,0,0,.6)"></div>')
        s += L(x, y + 2 - (d * .12 if live else 0), g, int(gx), col if focus else "#9a99a2", 700, f"text-shadow:{'0 0 8px '+col if focus else 'none'}")
        if focus:
            s += f'<div style="left:{x-4}px;top:{y-d/2+7}px;width:8px;height:8px;border-radius:50%;background:{col};box-shadow:0 0 6px {col}"></div>'
    elif st == "orbit":
        if focus:
            s += f'<div style="left:{x-d/2-12}px;top:{y-d/2-12}px;width:{d+24}px;height:{d+24}px;border-radius:50%;border:1.5px solid {P["text"]}"></div>'
            s += f'<div style="left:{x+d/2+6}px;top:{y-4}px;width:9px;height:9px;border-radius:50%;background:{P["text"]}"></div>'
        s += f'<div style="left:{x-d/2}px;top:{y-d/2}px;width:{d}px;height:{d}px;border-radius:50%;background:radial-gradient(circle at 35% 30%, {col}, {col}88 55%, #1a1a20 100%)"></div>'
        s += L(x, y - (d * .1 if live else 0), g, int(gx), "#0B0B0E", 800)
    if live:
        s += L(x, y + d * 0.22, live, 12, "#0B0B0E" if (st in ("bento", "orbit") or (st == "headline" and focus)) else P["text"], 700, f"font-family:{fam(st)}")
    if badge and name in BADGE:
        k = d / 74
        b = BADGE[name]
        s += badge2(x + d * 0.36, y - d * 0.36, b[0], b[1], k)
    return s


def scene(st):
    """Background furniture of the menu in each style."""
    f = ""
    if st == "tuner":
        for i in range(60):
            a = math.radians(-90 + i * 6)
            ln = 12 if i % 5 == 0 else 6
            x0, y0 = 180 + 174 * math.cos(a), 180 + 174 * math.sin(a)
            f += (f'<div style="left:{x0}px;top:{y0}px;width:2px;height:{ln}px;background:{"#d9b45a" if i % 5 == 0 else "#55545c"};'
                  f'transform-origin:1px 0;transform:rotate({i*6+180}deg)"></div>')
    if st == "orbit":
        for r in (96, 160):
            f += f'<div style="left:{180-r}px;top:{180-r}px;width:{2*r}px;height:{2*r}px;border-radius:50%;border:1px solid #2a2a32"></div>'
    if st == "dotmatrix":
        f += f'<div style="left:0;top:0;width:360px;height:360px;background:radial-gradient(#1c1c22 1px, transparent 1.4px) 0 0/8px 8px"></div>'
    return f


def name_tag(st, name, extra=None, y=318):
    """The focused item's name (+ live line), drawn in the style's language."""
    g, col, short = IT[name]
    live = extra if extra is not None else LIVE.get(name, "")
    if st == "halo":
        return L(180, y - 8, name, 15, P["text"], 700) + L(180, y + 10, live, 12, P["dim"], 500)
    if st == "headline":
        return (f'<div style="left:112px;top:{y-18}px;width:136px;height:2px;background:{P["text"]}"></div>'
                + L(180, y - 2, name.upper(), 17, P["text"], 700, f"font-family:{COND};letter-spacing:1px")
                + L(180, y + 16, live.upper(), 11, P["dim"], 700, f"font-family:{COND};letter-spacing:1px"))
    if st == "bento":
        return (f'<div style="left:110px;top:{y-18}px;width:140px;height:36px;border-radius:12px;background:{col}"></div>'
                + L(180, y - 6, name, 14, "#0B0B0E", 800) + L(180, y + 9, live, 10, "#0B0B0E", 600))
    if st == "dotmatrix":
        return L(180, y - 6, name.upper(), 14, P["text"], 700, f"font-family:{MONO};letter-spacing:2px") + L(180, y + 11, live, 11, P["dim"], 500, f"font-family:{MONO}")
    if st == "hifi":
        return (f'<div style="left:106px;top:{y-18}px;width:148px;height:36px;border-radius:6px;background:#0d0f0d;border:1.5px solid #7a7a80"></div>'
                + L(180, y - 6, name.upper(), 15, P["text"], 700, f"font-family:{COND};letter-spacing:2px")
                + L(180, y + 10, live.upper(), 10, P["green"], 700, f"font-family:{COND};letter-spacing:1px"))
    if st == "tuner":  # pill on top with a pointer, like the Tuner pages
        return (f'<div style="left:174px;top:{y-22}px;width:0;height:0;border-left:6px solid transparent;border-right:6px solid transparent;border-bottom:8px solid {col}"></div>'
                + f'<div style="left:118px;top:{y-14}px;width:124px;height:26px;border-radius:13px;background:{col}"></div>'
                + L(180, y - 1, name.upper(), 13, "#0B0B0E", 800, "letter-spacing:1px"))
    if st == "orbit":
        return L(180, y - 8, name, 15, P["text"], 600) + L(180, y + 10, live, 12, P["dim"], 500)
    return ""


def close_btn(st, y=348):
    return (f'<div style="left:165px;top:{y-15}px;width:30px;height:30px;border-radius:50%;background:{P["surf2"]};border:1px solid #4a4a54"></div>'
            + L(180, y, "✕", 12, P["text"], 700))


def menu_btn(y=338, news=True):
    """Replaces the page dots on every page: a tiny honeycomb you tap to open the menu."""
    s = f'<div style="left:158px;top:{y-12}px;width:44px;height:24px;border-radius:12px;background:{P["surf2"]}"></div>'
    for dx, dy in ((-6, -3), (6, -3), (0, 5)):
        s += f'<div style="left:{180+dx-4}px;top:{y+dy-4}px;width:8px;height:8px;border-radius:50%;background:{P["text"]}"></div>'
    if news:
        s += f'<div style="left:{196}px;top:{y-16}px;width:10px;height:10px;border-radius:50%;background:{P["amber"]};border:2px solid {P["bg"]}"></div>'
    return s


def grid(st, center=(0.0, 0.0), z=1.0, focus=None, names=None, live_center=True):
    """Honeycomb with fisheye. center = pixel offset of the point shown in the middle."""
    names = names or SPIRAL
    items = []
    for n in names:
        px, py = ax_px(*AX[n], z)
        dx, dy = px - center[0], py - center[1]
        fx, fy, k = fisheye(dx, dy)
        d = 74 * z * k
        if math.hypot(dx, dy) < 10 or n == focus:
            d = max(d, 86 * z)
        items.append((math.hypot(dx, dy), n, 180 + fx, 180 + fy, d))
    s = scene(st)
    for dist, n, x, y, d in sorted(items, reverse=True):
        lv = "62%" if (n == "Home" and live_center and d > 70 and st not in ("headline", "dotmatrix")) else None
        s += bub(st, x, y, d, n, n == focus, lv)
    return s


# ---------------------------------------------------------------- variants
def page2(title, sub, cells, foot, cls="r2"):
    return page(title, sub, cells, foot).replace("<style>" + CSS, "<style>" + CSS2).replace("<body>", f'<body class="{cls}">')


def styles_page(vid, vname, sub, face_fn, captions):
    out = {}
    for key, sts in (("stil1", [("headline", "Headline"), ("bento", "Bento"), ("dotmatrix", "Dot Matrix")]),
                     ("stil2", [("hifi", "Hi-Fi"), ("tuner", "Tuner"), ("orbit", "Orbit")])):
        cells = [dict(face=face_fn(st), tag="Stil", title=nm, text=captions[st], arrow_g="·") for st, nm in sts]
        out[key] = page2(f"{vname} · stiller {key[-1]}/2", sub, cells,
                         "<b>Halo</b> ana ekranda. Bütün stillerde yerleşim, boylar, rozetler ve davranış aynı; yalnız bubble'ın çizimi, yazı tipi ve ad etiketi stilin kitinden gelir (Battery / Queue listelerindeki gibi).")
    return out


CAP = {
    "headline": "Bubble siyah zeminde ince çerçeve, içinde dar büyük harf ad; odak beyaz dolgu. Alt çizgi + ad, sayfa başlıkları gibi.",
    "bento": "Bubble yerine renkli yuvarlak karo (Bento karoları); odak beyaz çerçeve, ad renkli kutuda.",
    "dotmatrix": "Noktalı halkalar, mono yazı; odak taramalı (halftone) dolgu. Arka planda nokta ızgarası.",
    "hifi": "Her bubble bir basma tuşu; odakta tuşun ışığı yanar, ad LCD kutusunda.",
    "tuner": "Kenarda Tuner'ın ölçeği; odaktaki ad ibreli hapta (Tuner sayfa başlığı gibi).",
    "orbit": "Bubble'lar gezegen, ortada Home güneş gibi; odak yörünge halkası ve uydu.",
}


def v4():
    bpx = tuple(v * 0.5 for v in ax_px(*AX["Battery"]))
    m1 = home_face(show_dots=False, extra=menu_btn() + finger_hold(180, 338).replace("68px", "56px"))
    m2 = grid("halo", focus="Home") + name_tag("halo", "Home", y=314) + close_btn("halo")
    m3 = grid("halo", center=bpx, focus="Battery") + name_tag("halo", "Battery", y=314) + close_btn("halo")
    menu = page2("v4 Petek · düğme kaydırır",
                 "Apple Watch'un petek ana ekranı: ortadaki bubble büyük, kenara yaklaşan küçülür. Düğme petekte gezer, petek odağı ortaya kaydırır.",
                 [dict(face=m1, tag="1 · Home", title="Sayfa noktaları yerine menü düğmesi",
                       text="Her sayfanın altında küçük petek düğmesi; dokun = menü (boş yere basılı tutmak da açar). Bekleyen bir şey varsa düğmede renkli nokta yanar. Düğme Home'da hâlâ ses, yana kaydırma sürüyor."),
                  dict(face=m2, arrow="dokun", tag="2 · Menü", title="Petek bulunduğun sayfada açılır",
                       text="10 öğe: 6 sayfa + Queue, Audio çıkışı, Colors, Style, Sleep. Kenardaki bubble'lar küçülür (fisheye). Ad ve canlı özet altta. Rozet: mesaj sayısı, Claude “!”, pil yüzdesi."),
                  dict(face=m3, arrow="çevir", tag="3 · Düğme çevrildi", title="Petek kayar, Battery ortada",
                       text="Her çentik sıradaki bubble'ı ortaya getirir (Home → Inbox → Claude → Battery …); ortaya gelen büyür, ad değişir. Ortadakine dokun = açılır (bubble büyüyerek sayfaya döner); görünen herhangi bir bubble'a dokunmak da açar.")],
                 "<b>Kapatma:</b> ✕ ya da 5 sn dokunmama = açıldığı sayfa, hiçbir şey değişmez; menüde düğme ses değiştirmez. <b>Hareket azaltma</b> açıksa bütün bubble'lar eşit boy (Apple gibi). "
                 "Menü düğmesine dokunma ile alttan yukarı çekme (ses çıkışı paneli) ayrı hareketler.")
    sty = styles_page("v4", "v4 Petek", "Aynı petek, her stil kendi çizim diliyle. Battery odakta, petek ona kaymış.",
                      lambda st: grid(st, center=bpx, focus="Battery") + name_tag(st, "Battery", y=314) + close_btn(st), CAP)
    return dict(menu=menu, **sty, durum=durum_page("v4 Petek", grid("halo", focus="Home") + name_tag("halo", "Home", y=314)))


def durum_page(vname, menu_face):
    d1 = menu_face + ask_overlay().replace("rgba(11,11,14,.94)", "rgba(11,11,14,1)")
    g = game_face(extra=toast(300, "Swipe down, then tap ⬡", P["surf2"], 210))
    bt = battery_face(show_dots=False, extra=menu_btn(news=True))
    return page2(f"{vname} · çakışmalar",
                 "Onay katmanı, oyun perdesi ve sayfalarda menü düğmesi.",
                 [dict(face=d1, tag="Onay katmanı", title="Onay her zaman üstte, arka tam karartılır",
                       text="Menü açıkken Claude izin isterse menü kapanır, onay katmanı tam ekran açılır; karar verilince menüye değil önceki sayfaya dönülür."),
                  dict(face=g, arrow_g="·", tag="Oyun perdesi", title="Perdede menü düğmesi yok",
                       text="Perdede düğme ses kalır. Perdede parmak aşağı = sayfalar (bugünkü gibi); orada menü düğmesi çalışır. Uyku yüzünden uyanınca menü değil sayfa gelir."),
                  dict(face=bt, arrow_g="·", tag="Battery sayfası", title="Düğme her sayfada aynı yerde",
                       text="Noktalar kalktı: nerede olduğunu menü söyler (petek bulunduğun sayfada açılır). Liste sayfalarında listeyi düğme kaydırır, son satır menü düğmesinin üstünde biter.")],
                 "<b>Ortak kural:</b> menü düğmesindeki renkli nokta = bir sayfada bekleyen şey var (sarı Claude, mavi mesaj, kırmızı pil); hangisi olduğu menüde rozetten okunur.")


V5_RING = ["Claude", "Inbox", "Battery", "All", "Queue", "System"]


def dyn(st, focus="Claude"):
    s = scene(st)
    cy = 160
    s += bub(st, 180, cy, 86, "Home", focus == "Home", "62%" if st not in ("headline", "dotmatrix") else None)
    for i, n in enumerate(V5_RING):
        a = math.radians(-90 + i * 60)
        x, y = 180 + 100 * math.cos(a), cy + 100 * math.sin(a)
        s += bub(st, x, y, 62, n, focus == n)
    return s


def v5():
    m1 = home_face(show_dots=False, extra=menu_btn())
    m2 = dyn("halo", "Claude") + name_tag("halo", "Claude", y=318)
    allf = grid("halo", focus="Audio") + name_tag("halo", "Audio", y=314) + close_btn("halo")
    menu = page2("v5 Akıllı petek · watchOS 27 gibi",
                 "watchOS 27'nin dinamik ızgarası: ortada Home, çevresinde şu an en çok işine yarayacak 5 sayfa, altta “All” = bütün petek.",
                 [dict(face=m1, tag="1 · Home", title="Sayfa noktaları yerine menü düğmesi",
                       text="Her sayfanın altında petek düğmesi; dokun = menü, renkli nokta = bekleyen bir şey var. Düğme Home'da ses, yana kaydırma sürüyor."),
                  dict(face=m2, arrow="dokun", tag="2 · Akıllı petek", title="Bekleyen ne varsa ilk halkada",
                       text="Halkanın sırası duruma göre: önce sıra bekleyen Claude, sonra okunmamış Inbox, düşük pil, sonra en sık açılanlar. Odak en acil olanda açılır, düğme halkada döndürür, ortadaki Home'a da gelir. Dokunma açar."),
                  dict(face=allf, arrow="All", tag="3 · Bütün petek", title="“All”: 10 öğenin hepsi",
                       text="Halkada olmayanlar (Audio, Colors, Style, Sleep) burada; düğme petekte gezer, odaktaki ortaya kayar (fisheye). ✕ ile akıllı peteğe geri.")],
                 "<b>Sabit yer:</b> Home hep ortada, “All” hep altta; yalnız ilk halkadaki 5 sayfanın sırası değişir (değişiklik menü kapalıyken olur, açıkken yer oynamaz). "
                 "<b>Kapatma:</b> menü düğmesine yeniden dokun ya da 5 sn bekle. Hareket azaltmada bubble'lar eşit boy.")
    sty = styles_page("v5", "v5 Akıllı petek", "Ortada Home, ilk halkada bekleyenler, altta All; her stil kendi diliyle. Odak Claude'da.",
                      lambda st: dyn(st, "Claude") + name_tag(st, "Claude", y=318), CAP)
    return dict(menu=menu, **sty, durum=durum_page("v5 Akıllı petek", dyn("halo", "Home")))


def v6():
    zo = 0.6
    m1 = grid("halo", z=zo, focus=None) + L(180, 314, "turn → to zoom in", 12, P["dim"], 600) + close_btn("halo")
    bpx = tuple(v * 0.5 for v in ax_px(*AX["Battery"]))
    m2 = grid("halo", center=bpx, focus="Battery") + name_tag("halo", "Battery", y=314) + close_btn("halo")
    m3 = grid("halo", center=(bpx[0] * 3.2, bpx[1] * 3.2), z=1.6, focus="Battery", names=SPIRAL)
    m3 += f'<div style="left:0;top:0;width:360px;height:360px;border-radius:50%;box-shadow:inset 0 0 60px 30px rgba(11,11,14,.9)"></div>' + L(180, 300, "keep turning → opens Battery", 12, P["text"], 700)
    menu = page2("v6 Petek · düğme yakınlaştırır",
                 "Apple Watch'ta crown'u çevirmek peteği yakınlaştırır; en sonda ortadaki uygulama açılır. Burada da düğme yakınlaştırır, parmak kaydırır.",
                 [dict(face=m1, tag="1 · Menü uzak", title="Petek uzaktan: hepsi bir bakışta",
                       text="Menü düğmesine dokunmak (ya da basılı tutmak) peteği uzak görünümde açar: 10 öğenin hepsi ve rozetler görünür, adlar yok. T3 için tek bakış."),
                  dict(face=m2, arrow="sürükle", tag="2 · Yakın", title="Parmakla kaydır, ortadakini seç",
                       text="Parmakla peteği kaydır, istediğin bubble ortaya oturur (mıknatıs). Düğmeyi saat yönüne çevirmek yakınlaştırır; ortadakinin adı ve özeti altta. Bir bubble'a dokunmak da doğrudan açar."),
                  dict(face=m3, arrow="çevir", tag="3 · Daha çok çevir", title="Ortadaki büyür ve açılır",
                       text="Yakınlaştırmayı sürdürünce ortadaki bubble ekranı doldurur ve sayfa açılır (Apple'daki gibi). Ters çevirmek uzaklaştırır; en uzakta bir çentik daha = menü kapanır.")],
                 "<b>Kapatma:</b> ✕, düğmeyi tersine çevir ya da 5 sn bekle; hiçbir şey değişmez. Menüde düğme ses değiştirmez. Hareket azaltmada yakınlaştırma yok: düğme odağı gezdirir (v4 gibi).")
    sty = styles_page("v6", "v6 Petek yakınlaştırma", "Yakın görünüm, Battery ortada; her stil kendi diliyle (uzak görünümde aynı çizim, küçük).",
                      lambda st: grid(st, center=bpx, focus="Battery") + name_tag(st, "Battery", y=314) + close_btn(st), CAP)
    return dict(menu=menu, **sty, durum=durum_page("v6 Petek yakınlaştırma", grid("halo", z=zo)))


OUT = sys.argv[1]
for vid, fn in (("v4", v4), ("v5", v5), ("v6", v6)):
    os.makedirs(f"{OUT}/{vid}", exist_ok=True)
    for name, html in fn().items():
        open(f"{OUT}/{vid}/{name}.html", "w").write(html)
print("ok")
