#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# bar-self.py -- bar-read.py against bars drawn here as the card would show them (the reader's own test, on the host):
# the seven on the framework's circles over a dark page with no Persona, and on each test Persona's accent circles with
# the card's own tint (tint-harness.cjs --dump), their pressed and disabled looks, and a stream of the bar through a
# theme change. Each of bar-read.py's checks must pass on these, and the planted faults must fail.
#
#   node tint-harness.cjs --dump DUMP && bar-self.py DUMP
import os, shutil, struct, subprocess, sys, tempfile
import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
sys.path.insert(0, HERE)
import iconlib as IL

SDK = os.path.expanduser("~/eclipse-workspace/webos-sdk-redux/0.4/share/framework/mojo/506/images")
ICONS = ["back", "forward", "home", "new", "bookmark", "share", "find"]
PAGE = (24, 24, 24)
ACCENT = {"White": "#1E4620", "Black": "#F0E68C", "Red": "#A0E0E0", "Blue-icons": "#503000"}


def grey(n):
    return IL.load(os.path.join(SDK if n in ("back", "forward", "new") else os.path.join(ROOT, "app-mojo", "images"), "menu-icon-%s.png" % n))


def tinted(dump, persona, n):
    return np.frombuffer(open(os.path.join(dump, "%s-%s.rgba" % (persona, n)), "rb").read(), np.uint8).reshape(64, 32, 4).astype(np.float64)


def bar(sprites, persona=None, pressed=None, disabled=(), shift=(0, 0), page=PAGE):
    # the bar as the screen's rows 940..1023, every button where the chrome table has it (plus SHIFT)
    btn = IL.load(os.path.join(SDK, "palm-menu-button.png"))
    a = np.empty((84, 768, 3)); a[...] = page
    for i, n in enumerate(ICONS):
        p = pressed == n
        circ = IL.stock_button(btn, page, band=50 if p else 0) if persona is None else IL.themed_button(IL.hex_rgb(ACCENT[persona]), page, pressed=p)
        b = IL.shown(IL.frame(sprites[n], 1 if p else 0), circ, 0.4 if n in disabled else 1.0)
        x, y = 222 + 54 * i - 25 + shift[0], 983 - 25 - 940 + shift[1]
        a[y:y + 50, x:x + 50] = b
    return np.clip(np.round(a), 0, 255).astype(np.uint8)


def main():
    dump = sys.argv[1]
    d = tempfile.mkdtemp(prefix="bar-self-")
    g = {n: grey(n) for n in ICONS}
    save = lambda name, a: Image.fromarray(a).save(os.path.join(d, "t-" + name + ".png"))
    save("none", bar(g, shift=(1, -1)))
    save("none-dis", bar(g, disabled=("back", "forward", "share"), shift=(1, -1)))
    for n in ICONS:
        save("p-none-" + n, bar(g, pressed=n, shift=(1, -1)))
    for P in ACCENT:
        t = {n: tinted(dump, P, n) for n in ICONS}
        save(P, bar(t, P, shift=(1, -1)))
        save(P + "-dis", bar(t, P, disabled=("back", "forward", "share"), shift=(1, -1)))
        for n in ICONS:
            save("p-%s-%s" % (P, n), bar(t, P, pressed=n, shift=(1, -1)))
    # a planted fault: home left grey under Red (a second look)
    t = {n: tinted(dump, "Red", n) for n in ICONS}; t["home"] = g["home"]
    save("Red-fault", bar(t, "Red", shift=(1, -1)))
    # the review of Tier 103: the bar over a white page (R1's white rule); a press and a disable that changed nothing
    # (the normal frame kept for each: F1); Ink left grey as the card leaves it, and Ink wrongly worn, dark red on the
    # framework's dark circles (F2); White's tint against a bar left grey is read with `tint none White` (F10)
    save("none-white", bar(g, shift=(1, -1), page=(255, 255, 255)))
    redbar = bar({n: tinted(dump, "Red", n) for n in ICONS}, "Red", shift=(1, -1))
    for n in ICONS:
        save("p-fake-" + n, bar(g, shift=(1, -1)))
        save("p-fakeRed-" + n, redbar)
    save("Ink", bar(g, shift=(1, -1)))
    save("Ink-fault", bar({n: tinted(dump, "Ink", n) for n in ICONS}, shift=(1, -1)))
    # a stream through none -> Red: grey frames, the touch at 1000, a frame where only back has turned (planted in the
    # second stream), then Red's
    x0, y0, x1, y1 = 190, 950, 580, 1016
    def crops(path, frames):
        with open(path, "wb") as f:
            f.write(b"FBX1" + struct.pack("<4I", x0, y0, x1, y1))
            for tms, a in frames:
                c = a[y0 - 940:y1 - 940, x0:x1]
                bgrx = np.dstack([c[..., 2], c[..., 1], c[..., 0], np.zeros(c.shape[:2], np.uint8)])
                f.write(struct.pack("<QI", tms, 0) + bgrx.tobytes())
        open(path[:-6] + ".fin", "w").write("# press\n1000 1 384 935 1\n1080 1 384 935 -1\n")
    none, red = bar(g, shift=(1, -1)), bar({n: tinted(dump, "Red", n) for n in ICONS}, "Red", shift=(1, -1))
    half = {n: (tinted(dump, "Red", n) if n == "back" else g[n]) for n in ICONS}
    crops(os.path.join(d, "t-crops-1.crops"), [(900, none), (1100, none), (1300, red)] + [(1400 + 100 * k, red) for k in range(25)])
    crops(os.path.join(d, "t-crops-2.crops"), [(900, none), (1100, bar(half, None, shift=(1, -1))), (1300, red)] + [(1400 + 100 * k, red) for k in range(25)])
    runs = [("r1 none", True), ("equal none none", True), ("equal Red none", False), ("disabled none none-dis none none", True),
            ("pressed none p-none- none none", True), ("change 1 none none Red", True), ("change 2 none none Red", False),
            ("tint Red-fault Red none", False), ("r1-white none-white", True), ("r1 none-white", False),
            ("pressed none p-fake- none none", False), ("disabled none none none none", False),
            ("pressed Red p-fakeRed- Red none", False), ("disabled Red Red Red none", False),
            ("equal Ink none", True), ("equal Ink-fault none", False), ("tint none White none", False)]
    for P in ACCENT:
        runs += [("tint %s %s none" % (P, P), True), ("disabled %s %s-dis %s none" % (P, P, P), True), ("pressed %s p-%s- %s none" % (P, P, P), True)]
    bad = 0
    for args, want in runs:
        r = subprocess.run([sys.executable, "-I", os.path.join(HERE, "bar-read.py"), "--dir", d, "--prefix", "t-", "--framework", SDK] + args.split(), capture_output=True, text=True)
        lines = [l for l in r.stdout.splitlines() if l.startswith("CHECK")]
        ok = bool(lines) and all(l.startswith("CHECK ok") for l in lines)
        good = ok == want
        bad += 0 if good else 1
        print("%s %-40s %s" % ("as wanted" if good else "WRONG    ", args, "passes" if ok else "fails"))
        for l in lines if (not good or not want or os.environ.get("BAR_SELF_VERBOSE")) else []:
            print("      " + l[:240])
        if r.stderr.strip():
            print("      stderr: " + r.stderr.strip()[-400:])
    print("%d run(s) not as wanted%s" % (bad, (" (frames in %s)" % d) if bad else ""))
    if not bad:
        shutil.rmtree(d, ignore_errors=True)
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
