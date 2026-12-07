#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# bar-read.py -- the finger round's reader of Mojo's bottom bar (cavekit-mojo-toolbar-icons.md R1-R3, T-724): what the
# device SHOWED, read from frames the round kept, with the kit's words (iconlib.py). finger-run.py calls it for each
# `expect icons KIND ...` line of a script, after the device session, and puts its CHECK lines in the report.
#
#   bar-read.py --dir DIR --prefix PREFIX [--framework DIR] KIND ARGS...
#
# The frames are DIR/PREFIX<NAME>.png: the bar as the runner keeps it from a kept frame (`icons NAME`, `press X Y NAME`),
# the portrait screen's rows 940..1023 at its full width, lossless. A stream of the bar is DIR/PREFIX crops-K.crops
# (fbstream -X, the K-th `stream-start ... -X` of the script) with the finger's trace beside it (.fin).
#
# Where each icon is: the seven buttons stand at the chrome table's centres (fingerlib.sh: mojo back 222 ... search 546,
# y 983; 54 px apart, 50x50), each button found to the pixel by matching the framework's circle (palm-menu-button.png,
# over the page colour read in the gap between two buttons) within 4 px of its centre, on the frame with no Persona;
# the icon's box stands at 9,9 in its button (global-menus.css). The glyph is the kit's rule, the circle's own colour
# read per pixel from that circle model (iconlib.glyph_mask says why: the framework's circle is not flat), and every
# reading under a Persona is made on the positions so found, as the kit has it.
#
# KIND (each prints CHECK ok|FAIL lines; the caller prefixes the script's line):
#   r1 FRAME                 R1 on FRAME (no Persona, over a dark page): sizes, centres, hueless, thirds, ratio, bevel
#                            against back
#   r1-white FRAME           R1 over a white page: the same, the thirds and the light ratio held to the framework's own
#                            spread on that frame (the farthest of back, forward and new card from back's), never closer
#                            than the kit's 6 points and 10 %
#   same FRAME REF           back, forward and new card's glyphs in FRAME within 8 levels a channel of REF's (the
#                            reference frame, a PNG path from the repository's root, taken before T-722 was built)
#   equal FRAME BASE         all seven within 8 levels of BASE (R2: Default look gives back R1's grey)
#   tint FRAME PERSONA BASE  R2 on FRAME under PERSONA (White, Black, Red, Blue-icons), on BASE's glyph positions
#   disabled ENABLED DISABLED PERSONA BASE   R3: back, forward and share disabled against enabled, alike, and shown
#   pressed NORMAL PREFIX PERSONA BASE       R3: each of the seven held (frames PREFIX<icon>) against NORMAL, alike,
#                            and shown: back's reading changes by 5 % or more (3 points under a dark tint), so a frame
#                            that changed nothing cannot pass
#   change K BASE FROM TO    R3: the stream K around a theme change (FROM and TO: none or a Persona): from the finger's
#                            first touch in it to 2 s after, no frame with one icon in TO's state and another in FROM's;
#                            from 2 s after, every frame with all seven in TO's state
import argparse, os, struct, sys
import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
sys.path.insert(0, HERE)
import iconlib as IL

BAR_Y0 = 940                     # the kept bar: portrait rows 940..1023
CENTRES = [222 + 54 * i for i in range(7)]
CY = 983
ICONS = ["back", "forward", "home", "new", "bookmark", "share", "find"]
FRAMEWORK = ("back", "forward", "new")
# the kit's four test Personas (cavekit-mojo-toolbar-icons.md, the Scope's table): the tint is the icon colour, else
# the toolbar text colour, else the text colour
PERSONAS = {
    "White": {"text": "#A000A0", "toolbar_text": "#F0F0C8", "icons": None, "accent": "#1E4620"},
    "Black": {"text": "#141414", "toolbar_text": None, "icons": None, "accent": "#F0E68C"},
    "Red": {"text": "#C01010", "toolbar_text": None, "icons": None, "accent": "#A0E0E0"},
    "Blue-icons": {"text": "#F0D020", "toolbar_text": None, "icons": "#6080FF", "accent": "#503000"},
    # the fifth: no accent, its tint not standing out from the framework's circles (read with `equal`: left grey)
    "Ink": {"text": "#3A1010", "toolbar_text": None, "icons": None, "accent": None},
}
CACHE = os.path.join(os.environ.get("XDG_CACHE_HOME", os.path.expanduser("~/.cache")), "jihad-mojo-icons", "framework")
SDK = os.path.expanduser("~/eclipse-workspace/webos-sdk-redux/0.4/share/framework/mojo/506/images")


def tint_of(name):
    p = PERSONAS[name]
    return IL.hex_rgb(p["icons"] or p["toolbar_text"] or p["text"])


class Bar:
    def __init__(self, a, desc, y0=BAR_Y0, x0=0):
        self.a, self.desc, self.y0, self.x0 = a, desc, y0, x0

    def button(self, cx, cy):
        # the 50x50 button whose top left is (cx-25, cy-25) on the screen
        x, y = cx - 25 - self.x0, cy - 25 - self.y0
        return self.a[y:y + 50, x:x + 50]


def load_frame(d, prefix, name):
    p = os.path.join(d, prefix + name + ".png")
    if not os.path.exists(p):
        raise SystemExit("CHECK FAIL icons: no kept frame %s (the script's `icons %s`)" % (os.path.basename(p), name))
    return Bar(np.asarray(Image.open(p).convert("RGB"), dtype=np.float64), name)


def picture_dir(fw):
    for d in (fw, CACHE, SDK):
        if d and os.path.exists(os.path.join(d, "palm-menu-button.png")):
            return d
    raise SystemExit("CHECK FAIL icons: no framework pictures (the fixture icon-personas pulls the device's into %s)" % CACHE)


class Layout:
    # each button found on the frame with no Persona: its offset, the bare circle there, the glyph positions
    def __init__(self, base, fw):
        self.fw = picture_dir(fw)
        btn = IL.load(os.path.join(self.fw, "palm-menu-button.png"))
        self.found = []
        for i, cx in enumerate(CENTRES):
            gx = cx + 27   # the gap between this button and the next (2 px margins each side)
            page = np.median(base.a[CY - 10 - base.y0:CY + 10 - base.y0, gx - base.x0], axis=0)
            bare = IL.stock_button(btn, page)
            outside = np.ones((50, 50), bool); outside[9:41, 9:41] = False
            best = None
            for dy in range(-4, 5):
                for dx in range(-4, 5):
                    b = base.button(cx + dx, CY + dy)
                    if b.shape[:2] != (50, 50):
                        continue
                    err = float(np.abs(b - bare)[outside].mean())
                    if best is None or err < best[0]:
                        best = (err, dx, dy)
            err, dx, dy = best
            shown = base.button(cx + dx, CY + dy)
            mask = IL.glyph_mask(shown, bare=bare)
            self.found.append({"cx": cx + dx, "cy": CY + dy, "dx": dx, "dy": dy, "err": err, "bare": bare, "mask": mask})

    def btn(self, bar, i):
        f = self.found[i]
        return bar.button(f["cx"], f["cy"])

    def read(self, bar, i):
        return IL.measure(self.btn(bar, i), self.found[i]["mask"])

    def where(self):
        return ", ".join("%s %d,%d" % (ICONS[i], f["cx"] - 16, f["cy"] - 16) for i, f in enumerate(self.found))


def say(ok, name, text):
    print("CHECK %s icons-%s: %s" % ("ok" if ok else "FAIL", name, text))
    return ok


def f1(v):
    return "%.1f" % v


# --- R1 ----------------------------------------------------------------------------------------------------------------
def r1(lay, frame, white=False):
    r = [lay.read(frame, i) for i in range(7)]
    if any(m is None for m in r):
        return say(False, "r1", "an icon with no glyph: " + ", ".join(ICONS[i] for i, m in enumerate(r) if m is None))
    b = r[0]
    tt, tr, page = 6.0, 0.10, ""
    if white:   # the framework's own spread on this frame, never under the kit's own tolerance
        fw = [r[ICONS.index(n)] for n in FRAMEWORK]
        tt = max(6.0, max(max(abs(m["top"] - b["top"]), abs(m["bottom"] - b["bottom"])) for m in fw))
        tr = max(0.10, max(abs(m["ratio"] / b["ratio"] - 1) for m in fw))
        page = " (white page: the framework's own spread, thirds %.1f points, ratio %.1f %%)" % (tt, tr * 100)
    say(all(f["err"] < 12 for f in lay.found), "box", "the seven boxes 32x32 at the framework's place in each button (" + lay.where() +
        "; each button's circle matched within %s levels a pixel)" % f1(max(f["err"] for f in lay.found)))
    ws = [r[ICONS.index(n)]["width"] for n in FRAMEWORK]; hs = [r[ICONS.index(n)]["height"] for n in FRAMEWORK]
    say(all(min(ws) - 2 <= m["width"] <= max(ws) + 2 and min(hs) - 2 <= m["height"] <= max(hs) + 2 for m in r), "size",
        "glyphs " + ", ".join("%s %dx%d" % (ICONS[i], m["width"], m["height"]) for i, m in enumerate(r)) + " (width %d..%d, height %d..%d)" % (min(ws) - 2, max(ws) + 2, min(hs) - 2, max(hs) + 2))
    say(all(abs(m["centre"][0] - b["centre"][0]) <= 2 and abs(m["centre"][1] - b["centre"][1]) <= 2 for m in r), "centre",
        "centres " + ", ".join("%s %s,%s" % (ICONS[i], f1(m["centre"][0]), f1(m["centre"][1])) for i, m in enumerate(r)) + " (back's within 2)")
    say(all(m["spread"] < 12 for m in r), "hueless", "mid-tone spreads " + ", ".join("%s %s" % (ICONS[i], f1(m["spread"])) for i, m in enumerate(r)) + " (under 12)")
    say(all(abs(m["top"] - b["top"]) <= tt + 1e-9 and abs(m["bottom"] - b["bottom"]) <= tt + 1e-9 for m in r), "thirds",
        "thirds " + ", ".join("%s %s/%s" % (ICONS[i], f1(m["top"]), f1(m["bottom"])) for i, m in enumerate(r)) + " (back's within %.1f points)%s" % (tt, page))
    say(all(abs(m["ratio"] / b["ratio"] - 1) <= tr + 1e-9 for m in r), "ratio",
        "light ratios " + ", ".join("%s %.3f" % (ICONS[i], m["ratio"]) for i, m in enumerate(r)) + " (back's within %.1f %%)%s" % (tr * 100, page))
    say(all(m["bevel"] == b["bevel"] for m in r), "bevel", "lightest sides " + ", ".join("%s %s" % (ICONS[i], m["bevel"]) for i, m in enumerate(r)))


def same(lay, frame, ref, which):
    worst = []
    for n in which:
        i = ICONS.index(n)
        a = lay.btn(frame, i)[9:41, 9:41]; b = lay.btn(ref, i)[9:41, 9:41]; m = lay.found[i]["mask"]
        worst.append((n, float(np.abs(a - b)[m].max()) if m.any() else 999.0))
    return say(all(w <= 8 for _n, w in worst), "same", "against %s, the largest difference a channel on each glyph: " % ref.desc +
               ", ".join("%s %d" % (n, w) for n, w in worst) + " (8 or less)")


# --- R2 ----------------------------------------------------------------------------------------------------------------
def pictures(fw):
    d = picture_dir(fw)
    out = {}
    for n in ICONS:
        out[n] = IL.frame(IL.load(os.path.join(d if n in FRAMEWORK else os.path.join(ROOT, "app-mojo", "images"), "menu-icon-%s.png" % n)), 0)
    return out


def state(m, own, tint):
    # the Scope's two states, which exclude one another: in R1's grey, or in a tint T
    if m["spread"] < 12 and abs(m["light"] - own["light"]) <= 6:
        return "grey"
    if tint is not None and IL.has_hue(tint):
        h, _s, l = IL.hsl(tint)
        if m["spread"] >= 12 and m["sat"] >= 25 and IL.hue_diff(m["hue"], h) <= 8 and ((l > 50) == (m["light"] > 50)):
            return "tint"
    return "neither"


def tint(lay, frame, persona, base, fw):
    P = PERSONAS[persona]; T = tint_of(persona); th, ts, tl = IL.hsl(T); hued = IL.has_hue(T); dark = tl < 20
    r = [lay.read(frame, i) for i in range(7)]; own = [lay.read(base, i) for i in range(7)]
    tag = persona + ": "
    if hued:
        say(all(m["spread"] >= 12 and m["sat"] >= 25 for m in r), "has-hue", tag + "saturations " + ", ".join("%s %s" % (ICONS[i], f1(m["sat"])) for i, m in enumerate(r)) + " (25 or more, each with a hue)")
        say(all(IL.hue_diff(m["hue"], th) <= 8 for m in r), "hue", tag + "hues " + ", ".join("%s %s" % (ICONS[i], f1(m["hue"])) for i, m in enumerate(r)) + " (the tint's %s within 8)" % f1(th))
        span = max(IL.hue_diff(a["hue"], b["hue"]) for a in r for b in r)
        say(span <= 4, "one-tint", tag + "the seven hues within %s degrees of one another (4 or less)" % f1(span))
    else:
        say(all(m["spread"] < 12 for m in r), "no-hue", tag + "spreads " + ", ".join("%s %s" % (ICONS[i], f1(m["spread"])) for i, m in enumerate(r)) + " (under 12: the tint has no hue)")
    say(all((m["light"] > 50) == (tl > 50) for m in r), "side", tag + "lightness " + ", ".join("%s %s" % (ICONS[i], f1(m["light"])) for i, m in enumerate(r)) + " (%s 50, as the tint's %s)" % ("above" if tl > 50 else "at most", f1(tl)))
    if P["icons"]:
        texth = IL.hsl(IL.hex_rgb(P["text"]))[0]
        say(all(IL.hue_diff(m["hue"], texth) > 90 for m in r), "icons-first", tag + "every hue more than 90 degrees from the text colour's %s (the nearest %s)" % (f1(texth), f1(min(IL.hue_diff(m["hue"], texth) for m in r))))
    if P["toolbar_text"]:
        bh, texth = IL.hsl(IL.hex_rgb(P["toolbar_text"]))[0], IL.hsl(IL.hex_rgb(P["text"]))[0]
        say(all(IL.hue_diff(m["hue"], bh) <= 8 and IL.hue_diff(m["hue"], texth) > 90 for m in r), "toolbar-first",
            tag + "every hue within 8 degrees of the toolbar text colour's %s and more than 90 from the text colour's %s" % (f1(bh), f1(texth)))
    b = r[0]
    say(all(abs(m["top"] - b["top"]) <= 6 and abs(m["bottom"] - b["bottom"]) <= 6 for m in r), "one-shade", tag + "thirds " + ", ".join("%s %s/%s" % (ICONS[i], f1(m["top"]), f1(m["bottom"])) for i, m in enumerate(r)) + " (back's within 6 points)")
    if dark:
        say(all(m["top"] - m["bottom"] >= 4 and np.sign(m["top"] - m["bottom"]) == np.sign(o["top"] - o["bottom"]) for m, o in zip(r, own)), "shading",
            tag + "thirds apart " + ", ".join("%s %s" % (ICONS[i], f1(m["top"] - m["bottom"])) for i, m in enumerate(r)) + " (4 points or more, the same way round as with no Persona)")
    else:
        say(all(abs(m["ratio"] / o["ratio"] - 1) <= 0.1 for m, o in zip(r, own)), "shading",
            tag + "light ratios against their own with no Persona " + ", ".join("%s %.3f" % (ICONS[i], m["ratio"] / o["ratio"]) for i, (m, o) in enumerate(zip(r, own))) + " (within 10 %)")
    # no second look: the picture's opaque pixels glyph and its clear ones not, against this Persona's circle (the kit's
    # rule: flat, read 2 px left of the box), the picture's 1 px outline not judged
    pics = pictures(fw); bad = []; judged = 0
    for i, n in enumerate(ICONS):
        shown = lay.btn(frame, i)
        region = (np.abs(shown[9:41, 9:41] - shown[9:41, 7][:, None, :]) > 8).any(axis=-1)
        op, cl = IL.opaque_mask(pics[n]), IL.clear_mask(pics[n])
        skip = IL.ring(op)
        wrong = ((op & ~region) | (cl & region)) & ~skip
        judged += int(((op | cl) & ~skip).sum())
        if wrong.any():
            bad.append("%s %d" % (n, int(wrong.sum())))
    say(not bad, "one-look", tag + "%d pixels judged in the seven pictures; wrong: %s" % (judged, ", ".join(bad) or "none"))


# --- R3 ----------------------------------------------------------------------------------------------------------------
def alike(name, rows, dark, what):
    # the kit's R3: the fractions within 10 % of one another (the changes within 3 points under a dark tint), and the state
    # shows: back's own reading changes by 5 % or more of itself (3 points or more under a dark tint)
    v = [x[2] if dark else x[1] for x in rows]
    lo, hi = min(v), max(v)
    ok = (hi - lo <= 3) if dark else (lo > 0 and hi <= lo * 1.1)
    say(ok, name, what + ": " + ", ".join("%s %s" % (n, ("%+.1f" % c) if dark else "%.3f" % f) for n, f, c in rows) +
        (" (within 3 points of one another)" if dark else " (within 10 %% of one another: %.3f)" % (hi / max(lo, 1e-9))))
    b = [x for x in rows if x[0] == "back"][0]
    shows = abs(b[2]) >= 3 if dark else abs(b[1] - 1) >= 0.05
    return say(shows, name + "-shows", what + ": back's reading " + (("%+.1f points (3 or more)" % b[2]) if dark else ("%.3f of itself (5 %% or more from 1)" % b[1])))


def dark_of(persona):
    return persona in PERSONAS and IL.hsl(tint_of(persona))[2] < 20


def disabled(lay, en, dis, persona):
    rows = []
    for n in ("back", "forward", "share"):
        i = ICONS.index(n); a, b = lay.read(en, i), lay.read(dis, i)
        rows.append((n, b["mean_light"] / a["mean_light"], b["mean_light"] - a["mean_light"]))
    alike("disabled", rows, dark_of(persona), persona + ": disabled " + ("less" if dark_of(persona) else "over") + " enabled")


def pressed(lay, d, prefix, normal, pname, persona):
    rows = []
    for i, n in enumerate(ICONS):
        a, b = lay.read(normal, i), lay.read(load_frame(d, prefix, pname + n), i)
        rows.append((n, b["mean_light"] / a["mean_light"], b["mean_light"] - a["mean_light"]))
    alike("pressed", rows, dark_of(persona), persona + ": pressed " + ("less" if dark_of(persona) else "over") + " not")


def crops(path):
    b = open(path, "rb").read()
    if b[:4] != b"FBX1":
        raise SystemExit("CHECK FAIL icons-change: %s is not a crops file" % path)
    x0, y0, x1, y1 = struct.unpack_from("<4I", b, 4)
    w, h = x1 - x0, y1 - y0; n = w * h * 4; p = 20; out = []
    while p + 12 + n <= len(b):
        t, _yo = struct.unpack_from("<QI", b, p); p += 12
        px = np.frombuffer(b, np.uint8, n, p).reshape(h, w, 4)[:, :, [2, 1, 0]].astype(np.float64); p += n
        out.append((t, Bar(px, "sample at %d" % t, y0=y0, x0=x0)))
    return out


def change(lay, d, prefix, k, base, frm, to):
    path = os.path.join(d, prefix + "crops-%s.crops" % k)
    if not os.path.exists(path):
        return say(False, "change", "no stream %s of the bar (stream-start ... -X)" % k)
    samples = crops(path)
    downs = [int(l.split()[0]) for l in open(path[:-6] + ".fin", errors="replace") if len(l.split()) == 5 and l.split()[4] == "1"] if os.path.exists(path[:-6] + ".fin") else []
    if not downs or not samples:
        return say(False, "change", "stream %s: %d samples, %d touches: no change to time" % (k, len(samples), len(downs)))
    t0 = downs[0]
    own = [lay.read(base, i) for i in range(7)]
    tint_to = None if to == "none" else tint_of(to); tint_from = None if frm == "none" else tint_of(frm)
    want = "grey" if to == "none" else "tint"; old = "grey" if frm == "none" else "tint"
    mixed, late, after = [], [], 0
    for t, bar in samples:
        if t < t0:
            continue
        st_new = [state(lay.read(bar, i), own[i], tint_to) for i in range(7)]
        st_old = [state(lay.read(bar, i), own[i], tint_from) for i in range(7)]
        is_new = [s == want for s in st_new]; is_old = [s == old for s in st_old]
        if any(is_new) and any(o and not nw for o, nw in zip(is_old, is_new)):
            mixed.append("%d ms: new %s, old %s" % (t - t0, ",".join(ICONS[i] for i in range(7) if is_new[i]), ",".join(ICONS[i] for i in range(7) if is_old[i] and not is_new[i])))
        if t >= t0 + 2000:
            after += 1
            if not all(is_new) or any(o and not nw for o, nw in zip(is_old, is_new)):
                late.append("%d ms: %s" % (t - t0, ", ".join("%s %s" % (ICONS[i], st_new[i]) for i in range(7))))
    n_in = sum(1 for t, _ in samples if t0 <= t < t0 + 2000)
    say(not mixed, "together", "%s to %s: %d frames of the bar from the touch to 2 s after, none with one icon in the new state and another in the old%s" % (frm, to, n_in, (": " + "; ".join(mixed[:3])) if mixed else ""))
    say(after > 0 and not late, "reached", "%s to %s: %d frames from 2 s after the touch, every icon %s%s" % (frm, to, after, "grey" if want == "grey" else "in " + to + "'s tint", (": " + "; ".join(late[:3])) if late else ""))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dir", required=True); ap.add_argument("--prefix", default=""); ap.add_argument("--framework", default="")
    ap.add_argument("kind"); ap.add_argument("args", nargs="*")
    o = ap.parse_args()
    a = o.args
    fr = lambda n: load_frame(o.dir, o.prefix, n)
    if o.kind == "r1":
        r1(Layout(fr(a[0]), o.framework), fr(a[0]))
    elif o.kind == "r1-white":
        r1(Layout(fr(a[0]), o.framework), fr(a[0]), white=True)
    elif o.kind == "same":
        p = a[1] if os.path.isabs(a[1]) else os.path.join(ROOT, a[1])
        if not os.path.exists(p):
            return say(False, "same", "no reference frame %s (the bar before T-722, kept on the device first)" % a[1])
        im = np.asarray(Image.open(p).convert("RGB"), dtype=np.float64)
        ref = Bar(im, os.path.relpath(p, ROOT), y0=0 if im.shape[0] == 1024 else BAR_Y0)
        same(Layout(ref, o.framework), fr(a[0]), ref, FRAMEWORK)
    elif o.kind == "equal":
        base = fr(a[1]); same(Layout(base, o.framework), fr(a[0]), base, ICONS)
    elif o.kind == "tint":
        base = fr(a[2]); tint(Layout(base, o.framework), fr(a[0]), a[1], base, o.framework)
    elif o.kind == "disabled":
        base = fr(a[3]); disabled(Layout(base, o.framework), fr(a[0]), fr(a[1]), a[2])
    elif o.kind == "pressed":
        base = fr(a[3]); pressed(Layout(base, o.framework), o.dir, o.prefix, fr(a[0]), a[1], a[2])
    elif o.kind == "change":
        base = fr(a[1]); change(Layout(base, o.framework), o.dir, o.prefix, a[0], base, a[2], a[3])
    else:
        say(False, o.kind, "bar-read.py knows r1, r1-white, same, equal, tint, disabled, pressed, change")


if __name__ == "__main__":
    main()
