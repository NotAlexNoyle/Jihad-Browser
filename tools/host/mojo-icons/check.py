#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# check.py -- cavekit-mojo-toolbar-icons.md R1's measurable criteria on the host (T-722): the package's four icons
# against the framework's back, forward and new card, each drawn as the card draws it with no Persona (on the
# framework's own circle, palm-menu-button.png, over a page), and read with the kit's words (iconlib.py). The framework's
# pictures are the device's own where the fixture icon-personas has pulled them (~/.cache/jihad-mojo-icons/framework),
# else the SDK's copy, read here for reference only; R1's device reading is the finger script mojo-toolbar-icons.test
# (T-724), on the device's own framework.
#
#   check.py [--sdk SDK_IMAGES] [--images DIR] [--pages white,dark] [--package DIR]
#
# Every criterion is printed with its numbers, PASS or FAIL (DEVICE: read on the device only); the exit status is 1 when
# any fails. The page under the bar changes what shows through the framework's circle (its alpha is 0.75-0.95): R1 is
# read over a dark page (#181818, about:personas'), and over a white page the redrawn four are held to the framework's
# own spread there (the farthest of back, forward and new card from back's thirds and light ratio, never closer than the
# kit's 6 points and 10 %), since over white the framework's own new card misses back's by 6.0 points and 0.891.
# R1's criteria and how each is read here:
#   same-glyph   back, forward and new card are the framework's own: the package draws them from the framework's
#                stylesheet (no picture of its own), so on the host the shown button IS the framework's; DEVICE: the
#                finger script reads it against the reference frame
#   no-copy      no image in the package has the shape of the framework's back, forward or new card (alpha over half
#                the same, within 1 px at the outline), in either frame, at any place in the image
#   box          every icon's picture is the framework's canvas, 32x64 (its box 32x32 as the framework back's)
#   size         each glyph's width and height within 2 px of the span of the framework's three
#   centre       each glyph's centre within 2 px of the framework back glyph's, from its box's corner
#   hueless      each mid-tone's channel spread under 12
#   thirds       each glyph's top third and bottom third within 6 points of lightness of the back glyph's
#   ratio        each light ratio within 10 % of the back icon's
#   bevel        each glyph's lightest side the back glyph's
import argparse, os, sys
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
sys.path.insert(0, HERE)
import iconlib as IL

SDK = os.path.expanduser("~/eclipse-workspace/webos-sdk-redux/0.4/share/framework/mojo/506/images")
CACHE = os.path.join(os.environ.get("XDG_CACHE_HOME", os.path.expanduser("~/.cache")), "jihad-mojo-icons", "framework")
PAGES = {"white": (255, 255, 255), "dark": (24, 24, 24)}
SEVEN = ("back", "forward", "home", "new", "bookmark", "share", "find")
FRAMEWORK = ("back", "forward", "new")


def pictures(sdk, images):
    out = {}
    for n in SEVEN:
        out[n] = IL.load(os.path.join(sdk if n in FRAMEWORK else images, "menu-icon-%s.png" % n))
    return out


def readings(pics, btn, page):
    bare = IL.stock_button(btn, page)
    out = {}
    for n, sp in pics.items():
        shown = IL.shown(IL.frame(sp, 0), bare)
        mask = IL.glyph_mask(shown, bare=bare)
        out[n] = IL.measure(shown, mask)
    return out


def no_copy(package, sdk):
    # every PNG of the package, every 32x32 window of it, against the framework's three (both frames)
    refs = []
    for n in FRAMEWORK:
        sp = IL.load(os.path.join(sdk, "menu-icon-%s.png" % n))
        refs += [(n, i, IL.frame(sp, i)) for i in (0, 1)]
    found, files = [], 0
    for dp, _dn, fns in os.walk(package):
        for fn in fns:
            if not fn.lower().endswith(".png"):
                continue
            files += 1
            im = IL.load(os.path.join(dp, fn))
            h, w = im.shape[:2]
            if h < 32 or w < 32:
                continue
            # a window can have a reference's shape only when its count of opaque pixels is within the two outlines'
            # rings (three of the reference's ring, generously) of the reference's count: the summed table finds those windows, the shape test reads them
            op = (im[..., 3] > 128).astype(np.int64)
            S = np.zeros((h + 1, w + 1), np.int64); S[1:, 1:] = op.cumsum(0).cumsum(1)
            cnt = S[32:, 32:] - S[:-32, 32:] - S[32:, :-32] + S[:-32, :-32]
            for n, i, ref in refs:
                rm = IL.opaque_mask(ref); slack = int(3 * IL.ring(rm).sum())
                ys, xs = np.nonzero(np.abs(cnt - int(rm.sum())) <= slack)
                for y, x in zip(ys, xs):
                    win = im[y:y + 32, x:x + 32]
                    same, _d = IL.same_shape(win, ref)
                    if same:
                        found.append("%s at %d,%d has the shape of %s (frame %d)" % (os.path.relpath(os.path.join(dp, fn), package), x, y, n, i))
    return files, found


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--sdk", default=CACHE if all(os.path.exists(os.path.join(CACHE, f)) for f in ("palm-menu-button.png", "menu-icon-back.png", "menu-icon-forward.png", "menu-icon-new.png")) else SDK); ap.add_argument("--images", default=os.path.join(ROOT, "app-mojo", "images"))
    ap.add_argument("--package", default=os.path.join(ROOT, "app-mojo")); ap.add_argument("--pages", default="white,dark")
    o = ap.parse_args()
    btn = IL.load(os.path.join(o.sdk, "palm-menu-button.png"))
    pics = pictures(o.sdk, o.images)
    fails = 0

    def say(ok, name, text):
        nonlocal fails
        # ok: True or False, or a word for a reading that is not judged here (DEVICE: on the device; INFO: the
        # framework's own, which sets the white page's spread)
        label = ok if isinstance(ok, str) else ("PASS" if ok else "FAIL")
        fails += 1 if label == "FAIL" else 0
        print("%-6s %-11s %s" % (label, name, text))

    print("the framework's pictures: %s" % ("the device's own, pulled by the fixture (%s)" % o.sdk if o.sdk == CACHE else "the SDK's copy (%s): the fixture icon-personas pulls the device's" % o.sdk))
    say("DEVICE", "same-glyph", "back, forward, new card: the framework's own files, drawn by the framework's stylesheet (the package has no picture of them); the finger script reads them against the reference frame")
    files, found = no_copy(o.package, o.sdk)
    say(not found, "no-copy", "%d PNG files of %s searched at every place: %s" % (files, os.path.relpath(o.package, ROOT), "; ".join(found[:6]) or "none has the shape of back, forward or new card"))
    sizes = {n: sp.shape[:2] for n, sp in pics.items()}
    say(all(s == (64, 32) for s in sizes.values()), "box", "canvases " + ", ".join("%s %dx%d" % (n, s[1], s[0]) for n, s in sizes.items()) + " (the framework back's 32x64: a 32x32 box)")
    for pname in o.pages.split(","):
        r = readings(pics, btn, PAGES[pname])
        b = r["back"]
        print("-- over a %s page: back's glyph %dx%d centre %.1f,%.1f, thirds %.1f / %.1f, ratio %.3f, bevel %s" %
              (pname, b["width"], b["height"], b["centre"][0], b["centre"][1], b["top"], b["bottom"], b["ratio"], b["bevel"]))
        ws = [r[n]["width"] for n in FRAMEWORK]; hs = [r[n]["height"] for n in FRAMEWORK]
        tt, tr, judged = 6.0, 0.10, SEVEN
        if pname == "white":   # the framework's own spread on this page; the redrawn four judged by it
            tt = max(6.0, max(max(abs(r[n]["top"] - b["top"]), abs(r[n]["bottom"] - b["bottom"])) for n in FRAMEWORK))
            tr = max(0.10, max(abs(r[n]["ratio"] / b["ratio"] - 1) for n in FRAMEWORK))
            judged = tuple(n for n in SEVEN if n not in FRAMEWORK)
            print("   over white the framework's own spread: thirds %.2f points, light ratio %.1f %% (new card's), the redrawn four held to it" % (tt, tr * 100))
        wlo, whi, hlo, hhi = min(ws) - 2, max(ws) + 2, min(hs) - 2, max(hs) + 2
        for n in SEVEN:
            m = r[n]
            say(wlo <= m["width"] <= whi and hlo <= m["height"] <= hhi, "size", "%-8s %s %2dx%-2d (width %d..%d, height %d..%d)" % (n, pname, m["width"], m["height"], wlo, whi, hlo, hhi))
        for n in SEVEN:
            m = r[n]; dx = m["centre"][0] - b["centre"][0]; dy = m["centre"][1] - b["centre"][1]
            say(abs(dx) <= 2 and abs(dy) <= 2, "centre", "%-8s %s %.1f,%.1f (back's %.1f,%.1f: %+.1f, %+.1f)" % (n, pname, m["centre"][0], m["centre"][1], b["centre"][0], b["centre"][1], dx, dy))
        for n in SEVEN:
            m = r[n]
            say(m["spread"] < 12, "hueless", "%-8s %s mid-tone %s spread %.1f" % (n, pname, ",".join("%.0f" % v for v in m["mid"]), m["spread"]))
        for n in SEVEN:
            m = r[n]; dt, db = m["top"] - b["top"], m["bottom"] - b["bottom"]
            ok = abs(dt) <= tt + 1e-9 and abs(db) <= tt + 1e-9
            say(ok if n in judged else ("INFO" if not ok else True), "thirds", "%-8s %s top %.1f (%+.1f) bottom %.1f (%+.1f) (within %.2f)" % (n, pname, m["top"], dt, m["bottom"], db, tt))
        for n in SEVEN:
            m = r[n]; q = m["ratio"] / b["ratio"]
            ok = abs(q - 1) <= tr + 1e-9
            say(ok if n in judged else ("INFO" if not ok else True), "ratio", "%-8s %s %.3f (%.3f of back's, within %.1f %%)" % (n, pname, m["ratio"], q, tr * 100))
        for n in SEVEN:
            m = r[n]
            say(m["bevel"] == b["bevel"], "bevel", "%-8s %s lightest side %s (%s)" % (n, pname, m["bevel"], ", ".join("%s %.1f" % (k, v) for k, v in m["sides"].items())))
    print("%d criterion reading(s) failed" % fails)
    sys.exit(1 if fails else 0)


if __name__ == "__main__":
    main()
