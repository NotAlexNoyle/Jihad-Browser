#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# legs.py (T-584, 2026-12-01): a tap's picture in its legs. legs.py AVSYNC.json FRAMELINES [TAPS]
# FRAMELINES: the daemon's "[jihad-frame]" lines (JIHAD_FRAME_GAP_MS=1: every stage of every frame, the wall clock). Per
# tap: the card's leg in (the tap to the daemon's pen down on the movie), the player's (the pen down to its next frame
# shown), the receipt (that show to the daemon's taking it), the lane (the receipt to the lane's publish), and the
# card's leg out (the publish to the picture on the screen); a stage of the next frame is taken as the reaction's.
# The lane's publish is the first after the show, either thread's (JIHAD_PLUGIN_LANE_OFFMAIN_MS: the express thread's
# comes before the main thread's receipt; "off" marks it).
import json, re, sys
ev = json.load(open(sys.argv[1]))["events"]
taps = [int(x) for x in (sys.argv[3] if len(sys.argv) > 3 else "1,2,3").split(",")]
kinds = {"pen": [], "show": [], "receipt": [], "publish": []}
sigs = {}   # a publish's picture signature (2026-12-02): the reaction is the first publish whose picture changed
offmain = set()
for line in open(sys.argv[2], errors="replace"):
    m = re.search(r"at (\d{13})", line)
    if not m: continue
    t = int(m.group(1))
    if "pen down on the movie" in line: kinds["pen"].append(t)
    elif "player's show" in line: kinds["show"].append(t)
    elif "daemon's receipt" in line: kinds["receipt"].append(t)
    elif "lane's publish" in line:
        kinds["publish"].append(t)
        ms = re.search(r"sig ([0-9a-f]{8})", line)
        if ms: sigs[t] = ms.group(1)
        if "off the main thread" in line: offmain.add(t)
def after(k, t): return next((x for x in sorted(kinds[k]) if x >= t), None)
for k in taps:
    e = ev[k - 1]; tap = e["tap"]; pic = tap + (e.get("picture_wait") or 0)
    pen = after("pen", tap - 30)
    show = after("show", pen) if pen else None
    rec = after("receipt", show) if show else None
    pub = after("publish", show) if show else None
    if sigs and pen:
        # the first publish after the pen down whose picture differs from the one before it: the reaction's
        pubs = sorted(kinds["publish"])
        prev = None
        for x in pubs:
            if x < pen - 2000: continue
            if x >= pen and prev is not None and sigs.get(x) and sigs.get(x) != sigs.get(prev):
                pub = x
                show = max([s_ for s_ in kinds["show"] if s_ <= x], default=show)
                break
            prev = x
    f = lambda a, b: "%4d" % (b - a) if a is not None and b is not None else "   ?"
    print("  tap %d: picture %3d ms = card in %s + player %s + to the card %s%s + card out %s   (the main thread's receipt %s after the show)" % (
        k, round(e.get("picture_wait") or -1), f(tap, pen), f(pen, show), f(show, pub), " off" if pub in offmain else "    ", f(pub, pic), f(show, rec)))
