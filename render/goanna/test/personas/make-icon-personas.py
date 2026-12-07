#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. MPL-2.0 (the pictures it draws are the project's own).
"""The five test Personas of cavekit-mojo-toolbar-icons.md (the Scope's table), as theme packages for about:personas'
Install from file (T-724; the finger fixture tools/device/finger/suite/fixtures/icon-personas.sh puts them on the
device and takes them away).

    make-icon-personas.py OUTDIR

writes jihad-icons-white.xpi, jihad-icons-black.xpi, jihad-icons-red.xpi, jihad-icons-blue-icons.xpi and
jihad-icons-ink.xpi, and prints one line for each: the file, then the 24 hex characters the browser names its copy of the
package's picture by (the picture's sha256: a Persona of one picture placed as Firefox places a header is named by that
picture, render/goanna/components/jihadPersonas.js), so the fixture removes exactly the pictures these five leave in the
profile.

Each names the kit's text colour (tab_background_text: the Persona's text colour), its accent (frame: the colour the
bar's circles wear, no `toolbar` colour being named) and, where the table has one, its toolbar text colour
(toolbar_text) or icon colour (icons). Its one picture is the accent itself, 768x60, so every Persona's picture differs
and the bar looks as a colour-only Persona's. Ink names no accent (its circles stay the framework's own); its picture is
a mid grey.
"""
import hashlib, io, json, os, sys, zipfile
from PIL import Image

PERSONAS = [
    ("white", "White", {"tab_background_text": "#A000A0", "toolbar_text": "#F0F0C8", "frame": "#1E4620"}),
    ("black", "Black", {"tab_background_text": "#141414", "frame": "#F0E68C"}),
    ("red", "Red", {"tab_background_text": "#C01010", "frame": "#A0E0E0"}),
    ("blue-icons", "Blue-icons", {"tab_background_text": "#F0D020", "icons": "#6080FF", "frame": "#503000"}),
    ("ink", "Ink", {"tab_background_text": "#3A1010"}),
]


def header(accent):
    rgb = tuple(int(accent[i:i + 2], 16) for i in (1, 3, 5))
    b = io.BytesIO()
    Image.new("RGB", (768, 60), rgb).save(b, "PNG")
    return b.getvalue()


def main(out):
    os.makedirs(out, exist_ok=True)
    for key, name, colors in PERSONAS:
        pic = header(colors.get("frame", "#606060"))
        manifest = {"manifest_version": 2, "version": "1.0", "author": "Jihad Browser",
                    "name": "Jihad icons test: " + name,
                    "browser_specific_settings": {"gecko": {"id": "{jihad-icons-test-%s}" % key}},
                    "theme": {"images": {"theme_frame": "header.png"}, "colors": colors}}
        path = os.path.join(out, "jihad-icons-%s.xpi" % key)
        with zipfile.ZipFile(path, "w", zipfile.ZIP_DEFLATED) as z:
            z.writestr(zipfile.ZipInfo("manifest.json", (2026, 12, 7, 0, 0, 0)), json.dumps(manifest, indent=1))
            z.writestr(zipfile.ZipInfo("header.png", (2026, 12, 7, 0, 0, 0)), pic)
        print("%s %s" % (os.path.basename(path), hashlib.sha256(pic).hexdigest()[:24]))


if __name__ == "__main__":
    main(sys.argv[1])
