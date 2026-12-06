#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# faults.py (T-584, probe88): the system's page faults around each pen down on a movie.
#   faults.py WATCH.txt FRAMES.txt [BEFORE_MS] [AFTER_MS]
# WATCH.txt: lines "W <uptime s> <epoch s> <pgmajfault> <pgfault> <pswpin>" every 100 ms (the device's /proc/vmstat);
# FRAMES.txt: the daemon's "[jihad-frame] a pen down on the movie at <epoch ms>" lines. The uptime is put on the wall
# clock by the samples where the epoch second turns; each pen down gets the faults in its window.
import sys
w = []
for l in open(sys.argv[1], errors="replace"):
    f = l.split()
    if len(f) == 6 and f[0] == "W":
        try: w.append((float(f[1]), int(f[2]), int(f[3]), int(f[4]), int(f[5])))
        except ValueError: pass
offs = [w[i][1] - w[i][0] for i in range(1, len(w)) if w[i][1] != w[i - 1][1]]
if not w or not offs: print("no samples"); sys.exit(1)
off = sorted(offs)[len(offs) // 2]   # epoch = uptime + off, to some 0.1 s
before = float(sys.argv[3]) if len(sys.argv) > 3 else 500; after = float(sys.argv[4]) if len(sys.argv) > 4 else 300
taps = []
for l in open(sys.argv[2], errors="replace"):
    if "a pen down on the movie at" in l:
        taps.append(int(l.split()[-1]) / 1000.0)
def at(t, k):   # the counter k at wall time t (the last sample before)
    v = None
    for s in w:
        if s[0] + off <= t: v = s[k]
        else: break
    return v
for i, t in enumerate(taps[:4]):
    a, b = t - before / 1000.0, t + after / 1000.0
    d = [None if at(b, k) is None or at(a, k) is None else at(b, k) - at(a, k) for k in (2, 3, 4)]
    print("tap %d: from %d ms before to %d after: major faults %s, faults %s, swapped in %s" % (i + 1, before, after, d[0], d[1], d[2]))
# a quiet stretch for scale: the same window length, 3 s before the first tap
if taps:
    t = taps[0] - 3
    d = [at(t + (before + after) / 1000.0, k) - at(t, k) for k in (2, 3, 4)]
    print("quiet window 3 s before tap 1: major faults %s, faults %s, swapped in %s" % tuple(d))
