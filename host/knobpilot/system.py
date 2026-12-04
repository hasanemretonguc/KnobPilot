"""Platform backend: macos.py on a Mac, linux.py elsewhere (Omarchy / Hyprland)."""
from __future__ import annotations

import sys

IS_MAC = sys.platform == "darwin"

if IS_MAC:
    from . import macos as plat
else:
    from . import linux as plat

__all__ = ["IS_MAC", "plat"]
