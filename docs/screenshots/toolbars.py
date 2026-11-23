#!/usr/bin/env python3
"""Compose the README's toolbar pictures from raw device screenshots: the top of each interface's card, oldest
interface first (Mojo, Enyo, Mochi). The toolbar is the subject: a strip is the system's bar, the interface's own
bar and a few rows of the page under it.

Usage: toolbars.py SHOTS_DIR OUT.webp [SUFFIX] [bold font .ttf]

SHOTS_DIR holds mojo-SUFFIX.png, enyo-SUFFIX.png and mochi-SUFFIX.png (SUFFIX defaults to "relay") as the device's
screenshot service writes them: 1024x768, the raw framebuffer, on its side for a card in portrait, which is how the
device stood (TOOLBARS_LANDSCAPE=1 for shots of a device on its long side). A file SHOTS_DIR/SUFFIX.txt, if there,
gives each strip's caption after the interface's name, one line each: "mojo: Bubble Lagoon". A 768x1024 frame
as finger-run.py keeps it (FINGER_KEEP_PNG=1: the framebuffer, upright, the system's bar not in it) is taken too.

Mojo's buttons float over the foot of its card, far from its address bar: its strip is the top of the screen, a
marked break, and the foot of the screen (from mojo-SUFFIX-foot.png where there is one: the same card scrolled to the
page's end). Needs Pillow with WebP support.
"""
import os, sys
from PIL import Image, ImageDraw, ImageFont

SH, OUT = sys.argv[1:3]
SUFFIX = sys.argv[3] if len(sys.argv) > 3 else "relay"
FONT = sys.argv[4] if len(sys.argv) > 4 else "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf"
BG, FG, DIM, PAD, BREAK = (24, 26, 30), (236, 236, 236), (120, 124, 132), 14, 16
# what of each screenshot is shown: rows from the top and, for Mojo, rows from the foot
STRIPS = [("Jihad Mojo", "mojo", 86, 72), ("Jihad Enyo", "enyo", 112, 0), ("Jihad Mochi", "mochi", 100, 0)]


def shot(name, part=""):
    im = Image.open(os.path.join(SH, "%s-%s%s.png" % (name, SUFFIX, part))).convert("RGB")
    if im.size == (1024, 768) and not os.environ.get("TOOLBARS_LANDSCAPE"):
        im = im.rotate(-90, expand=True)   # the raw framebuffer is landscape; a portrait card comes out on its side
    return im


notes = {}
try:
    for line in open(os.path.join(SH, SUFFIX + ".txt")):
        if ":" in line: notes[line.split(":", 1)[0].strip()] = line.split(":", 1)[1].strip()
except OSError:
    pass
font, small = ImageFont.truetype(FONT, 28), ImageFont.truetype(FONT.replace("-Bold", ""), 20)
parts, width = [], 0
for title, name, top, foot in STRIPS:
    im = shot(name)
    w, h = im.size
    # a frame read from the framebuffer itself (finger-run.py's kept frame) has no system bar: its rows are black
    # and are left out, the strip being the interface's own bar
    skip = 0
    while skip < 40 and im.crop((0, skip, w, skip + 1)).convert("L").getextrema()[1] < 10: skip += 1
    top -= skip
    strip = Image.new("RGB", (w, top + (BREAK + foot if foot else 0)), BG)
    strip.paste(im.crop((0, skip, w, skip + top)), (0, 0))
    if foot:
        # the break: three dots, so the two parts read as the top and the foot of one screen
        d = ImageDraw.Draw(strip)
        for k in (-1, 0, 1): d.ellipse((w // 2 + k * 14 - 2, top + BREAK // 2 - 2, w // 2 + k * 14 + 2, top + BREAK // 2 + 2), fill=DIM)
        # the foot from NAME-SUFFIX-foot.png where there is one: the same card with the page scrolled to its end, so
        # the buttons stand over the page's quiet foot and not over its text (Mojo's own bar goes with a scroll)
        fim = shot(name, "-foot") if os.path.exists(os.path.join(SH, "%s-%s-foot.png" % (name, SUFFIX))) else im
        strip.paste(fim.crop((0, h - foot, w, h)), (0, top + BREAK))
    parts.append((title, notes.get(name, ""), strip)); width = max(width, w)
height = sum(40 + s.size[1] + PAD for _, _, s in parts) + PAD // 2
out = Image.new("RGB", (width + 2 * PAD, height), BG)
d, y = ImageDraw.Draw(out), PAD // 2
for title, note, strip in parts:
    d.text((PAD, y), title, font=font, fill=FG)
    if note: d.text((PAD + d.textlength(title + "  ", font=font), y + 8), note, font=small, fill=DIM)
    y += 40
    out.paste(strip, (PAD, y)); y += strip.size[1] + PAD
out.save(OUT, "WEBP", quality=90, method=6)
print(OUT, out.size)
