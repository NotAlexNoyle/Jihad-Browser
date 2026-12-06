#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# phase.py (T-584, 2026-12-05): the hand-ins' PHASE. The player hands a compressed picture in as its own stream clock
# crosses a frame's boundary (then up to some 25 ms late), so a hand-in's timestamp less the written clock, taken
# modulo the frame's period, sits in one arc of the cycle with a sharp upper edge, whatever whole number of frames the
# hand-in's level wanders by. The edge moves with the stream time: a start's extra silence of n chunks of 1024 frames
# moves it by n * 23.22 ms modulo the period.
#   phase.py OMX.txt [ALSA.txt]   per window of 48 hand-ins from 1 s on: the arc's upper edge (ms in the cycle)
# The written clock as the shim keeps it: the least of (a reading's moment less the frames written) over the last 64
# readings in which the count had grown. ALSA.txt gives the run's beep onset (the silence known: 48278 is a usual run).
import re, sys
def edges(f, win=48, start_ms=1000):
    rows = []; ring = []; lastw = -1; t0 = None
    for l in open(f, errors="replace"):
        p = l.split()
        if len(p) < 4 or not p[0].isdigit() or p[2] != "ETB": continue
        m = re.search(r"ts=(-?\d+) len=(\d+).*snd w=(-?\d+) dev=(-?\d+) line=(-?\d+) rate=(\d+) age=(-?\d+)", l)
        if not m: continue
        ts, ln, w, dev, line, rate, age = map(int, m.groups())
        if ln <= 0 or rate <= 0 or w <= 0: continue
        t = int(p[1]) / 1000.0
        if t0 is None: t0 = t
        if w != lastw: ring.append(t - age / 1000.0 - w * 1000.0 / rate); ring = ring[-64:]; lastw = w
        E = min(ring)
        rows.append((t - t0, ts, ts - (t - E)))
    if len(rows) < 100: return None, []
    tss = sorted(r[1] for r in rows); frame = (tss[-1] - tss[0]) / float(len(tss) - 1)
    out = []
    rs = [r for r in rows if r[0] >= start_ms]
    for i in range(0, len(rs) - win + 1, win):
        ph = [r[2] % frame for r in rs[i:i + win]]
        # the emptiest arc of a third of the cycle: its middle is where the cycle is cut
        best = None
        for k in range(int(frame * 2)):
            s = k / 2.0; n = sum(1 for x in ph if (x - s) % frame < frame / 3.0)
            if best is None or n < best[0]: best = (n, s)
        cut = (best[1] + frame / 6.0) % frame
        un = sorted((x - cut) % frame for x in ph)
        out.append(((un[int(len(un) * 0.9)] + cut) % frame, best[0]))
    return frame, out
if __name__ == "__main__":
    args = sys.argv[1:]
    for f in args:
        if not f.endswith("-omx.txt"): continue
        frame, e = edges(f)
        if frame is None: continue
        on = ""
        try:
            m = re.search(r"onset at frame (\d+)", open(f.replace("-omx.txt", "-alsa.txt"), errors="replace").read()); on = m.group(1) if m else ""
        except OSError: pass
        print("%-24s frame %.2f onset %-6s edges: %s" % (f[:-8], frame, on, " ".join("%4.1f" % x for x, n in e)))
