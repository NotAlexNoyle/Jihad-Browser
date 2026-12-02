#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# gapstate.py (T-584, 2026-12-02): the player's main thread during each long gap between its shows. gapstate.py
# FRAMELINES PCWATCH.txt [MIN_GAP_MS]: for each gap of MIN_GAP_MS (70) or more between two "player's show" stamps, the
# pcwatch samples inside it: their states (R running or waiting for a core, S asleep, D in the kernel) and libraries.
import bisect, collections, os, re, sys
shows = sorted(int(m.group(1)) for m in (re.search(r"player's show gap \d+ ms at (\d{13})", l) for l in open(sys.argv[1], errors="replace")) if m)
mn = int(sys.argv[3]) if len(sys.argv) > 3 else 70
samples, maps = [], []
for line in open(sys.argv[2], errors="replace"):
    f = line.split()
    if len(f) == 3 and f[0].isdigit(): samples.append((int(f[0]), f[1], int(f[2], 16)))
mp = sys.argv[2] + ".maps"
if os.path.exists(mp):
    for line in open(mp, errors="replace"):
        f = line.split()
        if len(f) >= 6 and "x" in f[1]:
            lo, hi = (int(x, 16) for x in f[0].split("-")); maps.append((lo, hi, os.path.basename(f[5])))
maps.sort(); starts = [m[0] for m in maps]; ts = [s[0] for s in samples]
def lib(pc):
    i = bisect.bisect_right(starts, pc) - 1
    return maps[i][2] if i >= 0 and pc < maps[i][1] else "?"
allc = collections.Counter(s[1] for s in samples)
print("  all samples: %s" % dict(allc))
for a, b in zip(shows, shows[1:]):
    if b - a < mn: continue
    i0, i1 = bisect.bisect_left(ts, a), bisect.bisect_right(ts, b)
    c = collections.Counter((s[1], lib(s[2])) for s in samples[i0:i1])
    print("  gap %d ms at %d: %s" % (b - a, a, ", ".join("%s %s %d" % (st, l, n) for (st, l), n in c.most_common(5))))
