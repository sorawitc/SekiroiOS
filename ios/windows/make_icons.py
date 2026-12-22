"""Writes the app icon files that iOS reads from the bundle root (CFBundleIconFiles), from one 1024x1024 PNG.

    python -I make_icons.py SOURCE_1024_PNG OUT_DIR

Xcode compiles Assets.xcassets into Assets.car on a Mac; the Windows packaging has no actool, so the same sizes
go in as loose PNGs. The names are the ones make_ipa.py declares in CFBundleIcons.
"""
import os, sys
from PIL import Image

SIZES = {
    "AppIcon60x60@2x.png": 120,          # iPhone
    "AppIcon60x60@3x.png": 180,          # iPhone
    "AppIcon76x76@2x~ipad.png": 152,     # iPad
    "AppIcon83.5x83.5@2x~ipad.png": 167, # iPad Pro
}

src, out_dir = sys.argv[1:3]
os.makedirs(out_dir, exist_ok=True)
img = Image.open(src).convert("RGB")   # iOS rejects icons with an alpha channel
for name, px in SIZES.items():
    img.resize((px, px), Image.LANCZOS).save(os.path.join(out_dir, name), "PNG")
    print("icon %s (%dx%d)" % (name, px, px))
