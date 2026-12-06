#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# hw-compare.py (T-695): the captures of a round's hardware runs against its software runs of the same clips
# (suite/hw-*.test and sw-*.test; jihad-hwvideo.html's "cap t=<time> <w>x<h> sum=<n> grid=<8x8 means of R, G, B>").
#   hw-compare.py ROUND_DIR [SHELL]
# Per clip and capture: the sizes, the sums' difference in parts of a million, and the largest difference between the
# two grids' cells (of 255). The same decoder output through the same conversion gives 0 and 0.
import glob, os, re, sys
d = sys.argv[1]; shell = sys.argv[2] if len(sys.argv) > 2 else "*"
def caps(path):
    out = {}
    for l in open(path, errors="replace"):
        m = re.search(r"cap t=([0-9.]+) (\d+)x(\d+) sum=(\d+) grid=([0-9a-f]+)", l)
        if m: out[m.group(1)] = (int(m.group(2)), int(m.group(3)), int(m.group(4)), m.group(5))
    return out
bad = 0
for hw in sorted(glob.glob(os.path.join(d, "finger-%s-hw-*.txt" % shell))):
    if hw.endswith("-daemon-tail.txt"): continue
    sw = hw.replace("-hw-", "-sw-")
    name = os.path.basename(hw)[7:-4]
    if not os.path.exists(sw): print("%-22s no software run beside it" % name); continue
    a, b = caps(hw), caps(sw)
    if not a or not b: print("%-22s captures: hardware %d, software %d" % (name, len(a), len(b))); bad += 1; continue
    for t in sorted(set(a) | set(b), key=float):
        if t not in a or t not in b: print("%-22s t=%s: only in the %s run" % (name, t, "hardware" if t in a else "software")); bad += 1; continue
        (w1, h1, s1, g1), (w2, h2, s2, g2) = a[t], b[t]
        cell = max(abs(int(g1[i:i + 2], 16) - int(g2[i:i + 2], 16)) for i in range(0, min(len(g1), len(g2)), 2))
        ppm = abs(s1 - s2) * 1e6 / max(1, s2)
        ok = (w1, h1) == (w2, h2) and cell <= 2 and ppm <= 2000
        bad += 0 if ok else 1
        print("%-22s t=%-7s %dx%d / %dx%d  sums differ %.0f ppm, the grids by %d of 255 at most: %s" % (name, t, w1, h1, w2, h2, ppm, cell, "the same picture" if ok else "DIFFERENT"))
sys.exit(1 if bad else 0)
