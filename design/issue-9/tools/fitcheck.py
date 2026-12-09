#!/usr/bin/env python3
"""Measure every face of the issue-9 mocks in headless Chrome and report what does not fit the 360px round panel.

Checks per face (all in face coordinates, centre 180,180):
  OUT   a glyph box of a text has a corner outside the safe circle (r = 180 - MARGIN)
  CLIP  a text element is cut without an ellipsis (scrollWidth > clientWidth, overflow hidden)
  TAP   a filled/outlined control (button, tile, pill) has its inner area outside the visible circle
  OVER  glyph boxes of two different texts overlap
Usage: fitcheck.py [vid ...]   (default: all variants that have html)
"""
import glob, json, os, re, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MARGIN = 6
CHROME = sorted(Path.home().glob("Library/Caches/ms-playwright/chromium_headless_shell-*/chrome-headless-shell-*/chrome-headless-shell"))[-1]

JS = r"""
<script>
window.addEventListener('load', () => setTimeout(() => {
  const M = %MARGIN%, R = 180;
  const res = [];
  document.querySelectorAll('.cell').forEach((cell, ci) => {
    const face = cell.querySelector('.face'); if (!face) return;
    const title = (cell.querySelector('.cap b') || {}).textContent || ('face ' + ci);
    const fr = face.getBoundingClientRect();
    const rel = r => ({x0: r.left - fr.left, y0: r.top - fr.top, x1: r.right - fr.left, y1: r.bottom - fr.top});
    const out = (x, y, rr) => Math.hypot(x - 180, y - 180) > rr;
    const issues = [];
    const texts = [];
    // text glyph boxes
    const walker = document.createTreeWalker(face, NodeFilter.SHOW_TEXT);
    let n;
    while ((n = walker.nextNode())) {
      const t = n.textContent.trim(); if (!t) continue;
      const el = n.parentElement;
      if (getComputedStyle(el).visibility === 'hidden' || +getComputedStyle(el).opacity === 0) continue;
      // skip texts inside scaled previews (mini)
      let p = el, scaled = false;
      while (p && p !== face) { if ((p.style.transform || '').includes('scale')) { scaled = true; break; } p = p.parentElement; }
      if (scaled) continue;
      const range = document.createRange(); range.selectNodeContents(n);
      const rects = [...range.getClientRects()];
      // only the visible part of a text whose box is clipped by an overflow:hidden ancestor with ellipsis
      let clipEl = el; while (clipEl && clipEl !== face && getComputedStyle(clipEl).overflow !== 'hidden') clipEl = clipEl.parentElement;
      const cr = clipEl && clipEl !== face ? clipEl.getBoundingClientRect() : null;
      rects.forEach(r0 => {
        let r = r0;
        if (cr) r = {left: Math.max(r.left, cr.left), right: Math.min(r.right, cr.right), top: Math.max(r.top, cr.top), bottom: Math.min(r.bottom, cr.bottom)};
        if (r.right - r.left < 1 || r.bottom - r.top < 1) return;
        const b = rel(r);
        // glyph box: trim line-height padding (~18% top/bottom)
        const h = b.y1 - b.y0, pad = h * 0.18;
        const g = {x0: b.x0, x1: b.x1, y0: b.y0 + pad, y1: b.y1 - pad};
        texts.push({t: t.slice(0, 40), el, g});
        // SPILL: glyphs outside the nearest filled box (pill, tile, button) that holds them
        let box = el;
        while (box && box !== face) { const bs = getComputedStyle(box); if (box.tagName === 'DIV' && (bs.backgroundColor !== 'rgba(0, 0, 0, 0)' || bs.boxShadow.includes('inset') || bs.borderStyle !== 'none')) break; box = box.parentElement; }
        if (box && box !== face) { const bb = rel(box.getBoundingClientRect());
          const sp = Math.max(bb.x0 - g.x0, g.x1 - bb.x1, bb.y0 - g.y0, g.y1 - bb.y1);
          if (sp > -3) issues.push({k: sp > 1 ? 'SPILL' : 'TIGHT', t: t.slice(0, 40), d: +sp.toFixed(1)}); }
        const corners = [[g.x0, g.y0], [g.x1, g.y0], [g.x0, g.y1], [g.x1, g.y1]];
        const worst = Math.max(...corners.map(([x, y]) => Math.hypot(x - 180, y - 180)));
        if (worst > R - M) issues.push({k: 'OUT', t: t.slice(0, 40), d: +(worst - (R - M)).toFixed(1), box: [g.x0, g.y0, g.x1, g.y1].map(v => Math.round(v))});
      });
      const cs = getComputedStyle(el);
      // WRAP: a text that breaks onto a second line where no multi-line block (line clamp, break-all) is meant
      let multi = false, q = el;
      while (q && q !== face) { const qs = getComputedStyle(q); if (qs.webkitLineClamp && qs.webkitLineClamp !== 'none' || qs.wordBreak === 'break-all') { multi = true; break; } q = q.parentElement; }
      const lines = new Set(rects.filter(r => r.width > 1).map(r => Math.round(r.top)));
      if (!multi && !el.closest('svg') && lines.size > 1) issues.push({k: 'WRAP', t: t.slice(0, 40), d: lines.size});
      if (cs.overflow === 'hidden' && cs.textOverflow !== 'ellipsis' && el.scrollWidth > el.clientWidth + 1 && !cs.webkitLineClamp?.match(/\d/))
        issues.push({k: 'CLIP', t: t.slice(0, 40), d: el.scrollWidth - el.clientWidth});
    }
    // svg text
    face.querySelectorAll('svg text').forEach(tx => {
      const b = rel(tx.getBoundingClientRect());
      const corners = [[b.x0, b.y0], [b.x1, b.y0], [b.x0, b.y1], [b.x1, b.y1]];
      const worst = Math.max(...corners.map(([x, y]) => Math.hypot(x - 180, y - 180)));
      // curved text sits on the bezel on purpose: only flag the straight texts and curved ones beyond the panel
      const curved = !!tx.querySelector('textPath');
      if (!curved && worst > R - M) issues.push({k: 'OUT', t: tx.textContent.slice(0, 40), d: +(worst - (R - M)).toFixed(1)});
      if (curved) {
        // sample along the path: use the glyph extents per char
        const len = tx.getNumberOfChars ? tx.getNumberOfChars() : 0;
        for (let i = 0; i < len; i++) { try { const e = tx.getExtentOfChar(i); const m = tx.getScreenCTM();
          const pts = [[e.x, e.y], [e.x + e.width, e.y], [e.x, e.y + e.height], [e.x + e.width, e.y + e.height]].map(([x, y]) => { const p = new DOMPoint(x, y).matrixTransform(m); return [p.x - fr.left, p.y - fr.top]; });
          const w = Math.max(...pts.map(([x, y]) => Math.hypot(x - 180, y - 180)));
          if (w > R - 2) { issues.push({k: 'OUT', t: tx.textContent.slice(0, 40) + ' (kavisli)', d: +(w - (R - 2)).toFixed(1)}); break; } } catch (e) {} }
      }
      texts.push({t: tx.textContent.slice(0, 40), el: tx, g: b});
    });
    // controls: elements with a background or border and a size typical for a button/tile
    face.querySelectorAll('div').forEach(d => {
      const cs = getComputedStyle(d);
      const hasFill = cs.backgroundColor !== 'rgba(0, 0, 0, 0)' || cs.boxShadow.includes('inset') || cs.borderStyle !== 'none';
      const r = d.getBoundingClientRect();
      if (!hasFill || r.width < 30 || r.height < 24 || r.width > 340) return;
      if (!d.textContent.trim() && !d.querySelector('svg')) return;     // decorative block
      let p = d, scaled = false;
      while (p && p !== face) { if ((p.style.transform || '').includes('scale')) { scaled = true; break; } p = p.parentElement; }
      if (scaled) return;
      const b = rel(r);
      const rad = Math.min(parseFloat(cs.borderTopLeftRadius) || 0, r.width / 2, r.height / 2);
      // inner rectangle = box inset by 30% of the corner radius; must lie inside the visible panel (r=180)
      const i = rad * 0.3;
      const corners = [[b.x0 + i, b.y0 + i], [b.x1 - i, b.y0 + i], [b.x0 + i, b.y1 - i], [b.x1 - i, b.y1 - i]];
      const worst = Math.max(...corners.map(([x, y]) => Math.hypot(x - 180, y - 180)));
      if (worst > R - 2) issues.push({k: 'TAP', t: d.textContent.trim().slice(0, 30), d: +(worst - (R - 2)).toFixed(1), box: [b.x0, b.y0, b.x1, b.y1].map(v => Math.round(v))});
    });
    // overlaps between different texts
    for (let a = 0; a < texts.length; a++) for (let c = a + 1; c < texts.length; c++) {
      const A = texts[a], B = texts[c];
      if (A.el === B.el || A.el.contains(B.el) || B.el.contains(A.el)) continue;
      if (!!A.el.closest('.ovl') !== !!B.el.closest('.ovl')) continue;   // a transient overlay covers the page on purpose
      const ox = Math.min(A.g.x1, B.g.x1) - Math.max(A.g.x0, B.g.x0), oy = Math.min(A.g.y1, B.g.y1) - Math.max(A.g.y0, B.g.y0);
      if (ox > 3 && oy > 3) issues.push({k: 'OVER', t: A.t + ' ⟷ ' + B.t, d: Math.round(Math.min(ox, oy))});
    }
    res.push({face: title, issues});
  });
  const pre = document.createElement('pre'); pre.id = 'fitres'; pre.textContent = JSON.stringify(res); document.body.appendChild(pre);
}, 400));
</script>
"""


def check(html):
    src = Path(html).read_text().replace("</body>", JS.replace("%MARGIN%", str(MARGIN)) + "</body>")
    tmp = Path(html).with_name("_fit_" + Path(html).name)
    tmp.write_text(src)
    try:
        out = subprocess.run([str(CHROME), "--disable-gpu", "--hide-scrollbars", "--window-size=1440,900",
                              f"--user-data-dir={tempfile.mkdtemp(prefix='fit-')}", "--virtual-time-budget=5000",
                              "--dump-dom", tmp.resolve().as_uri()], capture_output=True, text=True, timeout=90).stdout
    finally:
        tmp.unlink()
    m = re.search(r'<pre id="fitres">(.*?)</pre>', out, re.S)
    if not m:
        return [{"face": "?", "issues": [{"k": "ERR", "t": "no result", "d": 0}]}]
    import html as H
    return json.loads(H.unescape(m.group(1)))


if __name__ == "__main__":
    vids = sys.argv[1:] or sorted(p.name for p in ROOT.glob("v[0-9]*") if p.is_dir())
    total = 0
    for vid in vids:
        for html in sorted((ROOT / vid).glob("*.html")):
            for f in check(html):
                for i in f["issues"]:
                    total += 1
                    print(f"{vid}/{html.stem:6} | {f['face'][:34]:34} | {i['k']:4} {i['d']:>5} | {i['t']}" + (f"  {i.get('box')}" if i.get('box') else ""))
    print("toplam", total)
