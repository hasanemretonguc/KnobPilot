"""Album art for the Home page background: fetch, crop, blur, darken, encode as RGB565."""
from __future__ import annotations

import io
import logging
import urllib.request
from typing import Optional

from PIL import Image, ImageFilter

from .paths import HOME

log = logging.getLogger("artwork")

SIZE = 360          # full panel resolution, drawn 1:1 on the knob
DARKEN = 0.6        # keep white text readable on top
BLUR = 0            # sharp; darkening alone keeps text readable


def _spotify_art() -> Optional[bytes]:
    from . import macos

    url = macos.osascript('tell application "Spotify" to return artwork url of current track')
    if not url.startswith("https://"):
        return None
    try:
        with urllib.request.urlopen(url, timeout=5) as r:
            return r.read()
    except OSError as e:
        log.debug("spotify art fetch failed: %s", e)
        return None


def _music_art() -> Optional[bytes]:
    path = HOME / "music_art.bin"
    script = f'''
tell application "Music"
    if (count of artworks of current track) is 0 then return "none"
    set d to raw data of artwork 1 of current track
end tell
set f to open for access POSIX file "{path}" with write permission
set eof f to 0
write d to f
close access f
return "ok"
'''
    from . import macos

    if macos.osascript(script, timeout=4) != "ok":
        return None
    try:
        return path.read_bytes()
    except OSError:
        return None


def _url_art(url: str) -> Optional[bytes]:
    """MPRIS mpris:artUrl: file:// (browsers, local players) or http(s) (Spotify)."""
    from urllib.parse import unquote, urlparse

    u = urlparse(url)
    try:
        if u.scheme == "file":
            with open(unquote(u.path), "rb") as f:
                return f.read()
        if u.scheme in ("http", "https"):
            with urllib.request.urlopen(url, timeout=5) as r:
                return r.read()
    except OSError as e:
        log.debug("art fetch failed (%s): %s", url, e)
    return None


def fetch(source: str, art_b64: str = "", art_url: str = "") -> Optional[bytes]:
    if art_url:
        return _url_art(art_url)
    if art_b64:
        import base64

        try:
            return base64.b64decode(art_b64)
        except ValueError:
            return None
    if source == "Spotify":
        return _spotify_art()
    if source == "Music":
        return _music_art()
    return None


def to_rgb565(raw: bytes) -> Optional[bytes]:
    try:
        img = Image.open(io.BytesIO(raw)).convert("RGB")
    except Exception as e:
        log.debug("bad artwork image: %s", e)
        return None
    w, h = img.size
    side = min(w, h)
    img = img.crop(((w - side) // 2, (h - side) // 2, (w + side) // 2, (h + side) // 2))
    img = img.resize((SIZE, SIZE), Image.LANCZOS)
    if BLUR:
        img = img.filter(ImageFilter.GaussianBlur(BLUR))
    img = img.point(lambda v: int(v * DARKEN))
    out = bytearray(SIZE * SIZE * 2)
    i = 0
    for r, g, b in img.getdata():
        v = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)
        out[i] = v & 0xFF          # little-endian, LVGL native RGB565
        out[i + 1] = v >> 8
        i += 2
    return bytes(out)
