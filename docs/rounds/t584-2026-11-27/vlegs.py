#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# vlegs.py (T-584, 2026-12-02): a movie's sync events (av-sync's flashes) against the stamped stages (JIHAD_FRAME_GAP_MS=1:
# the player's shows, the daemon's receipts, the lane's signed publishes). For each event outside R14's bar (or all, with
# "all"): the publish that put its picture up (the last before the picture, a signature change), the card's leg out,
# the show and receipt before that publish, and the player's show gaps just before it (a stalled player has a long
# one).   vlegs.py AVSYNC.json FRAMELINES [all]
import json, re, sys, bisect
j = json.load(open(sys.argv[1])); ev = j["events"]
show, rec, pub, sig = [], [], [], {}
for line in open(sys.argv[2], errors="replace"):
    m = re.search(r"at (\d{13})", line)
    if not m: continue
    t = int(m.group(1))
    if "player's show" in line: show.append(t)
    elif "daemon's receipt" in line: rec.append(t)
    elif "lane's publish" in line:
        pub.append(t); ms = re.search(r"sig ([0-9a-f]{8})", line)
        if ms: sig[t] = ms.group(1)
show.sort(); rec.sort(); pub.sort()
def before(a, t): i = bisect.bisect_right(a, t) - 1; return a[i] if i >= 0 else None
def gaps_before(a, t, n=3):
    i = bisect.bisect_right(a, t) - 1
    return [a[k] - a[k - 1] for k in range(max(1, i - n + 1), i + 1)] if i >= 1 else []
alln = len(sys.argv) > 3 and sys.argv[3] == "all"
for k, e in enumerate(ev):
    off = e.get("offset")
    if not alln and (off is None or -45 <= off <= 125): continue
    P = e.get("picture")
    if P is None: continue
    p = before(pub, P - 5)
    s = before(show, p) if p else None
    r = before(rec, p) if p else None
    print("  event %2d: offset %s; card out %s ms, the publish %s ms after the show (receipt %s), the player's last show gaps %s" % (
        k + 1, "-" if off is None else round(off), (P - p) if p else "?", (p - s) if p and s else "?",
        (r - s) if r and s else "?", gaps_before(show, s) if s else "?"))
