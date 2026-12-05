#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# anchor.py (T-584, 2026-12-05): from a pause/resume/seek run's traces (suite29, probe67/68), where the stream's
# sound sits in the frames written after each: the beeps' onsets (the ALSA shim's "trace onset") against their known
# moments in the clip give, per sound stream and per stretch between seeks, the stream time of "frame 0" of the frames
# written; laid against what the shims can see at the moment: the frames written and the last delay told at a drop,
# the frames written at a flush, the first timestamps handed in after.   anchor.py RUN   (RUN-alsa.txt, RUN-omx.txt)
import re, sys
SYNC_T = [1.0000, 2.7083, 4.0833, 6.9167, 8.2917, 10.5833, 12.2083, 14.9167, 16.4167, 18.7917, 20.5000, 23.0833, 24.5833, 27.0000]
RATE, PRIME = 44100, 1105
r = sys.argv[1]
streams = []   # each: {"open": wall, "onsets": [(frame, wall)], "drop": (written, told, wall)}
for line in open(r + "-alsa.txt", errors="replace"):
    m = re.search(r"trace \+\d+ ms: (open|drop|close) \(result -?\d+\); (\d+) frames written, the last delay told (-?\d+) frames, at (\d+)", line)
    if m:
        what, wr, told, wall = m.group(1), int(m.group(2)), int(m.group(3)), int(m.group(4))
        if what == "open": streams.append({"open": wall, "onsets": [], "drop": None})
        elif what == "drop" and streams and not streams[-1]["drop"]: streams[-1]["drop"] = (wr, told, wall)
        continue
    m = re.search(r"trace onset at frame (\d+) .*, at (\d+)", line)
    if m and streams: streams[-1]["onsets"].append((int(m.group(1)), int(m.group(2))))
cmds, etbs = [], []
for line in open(r + "-omx.txt", errors="replace"):
    p = line.split()
    if len(p) < 3 or not p[0].isdigit(): continue
    kv = dict(x.split("=", 1) for x in p[3:] if "=" in x)
    w = None
    if "w" in kv and "age" in kv: w = int(kv["w"]) + int(kv["age"]) * RATE // 1000000   # the frames written by now, about
    if p[2] in ("CMD", "GET", "FREE"): cmds.append((int(p[0]), p[2], kv.get("c"), kv.get("p"), w))
    if p[2] == "ETB": etbs.append((int(p[0]), int(kv["ts"]), int(kv["len"]), w))
def stretches(on):
    # runs of onsets whose spacings match consecutive beeps of the clip: (first beep index, [(frame, wall)])
    out, i = [], 0
    while i < len(on):
        best = None
        for k in range(len(SYNC_T)):
            n = 1
            while i + n < len(on) and k + n < len(SYNC_T) and abs((on[i + n][0] - on[i][0]) - (SYNC_T[k + n] - SYNC_T[k]) * RATE) < 300: n += 1
            if best is None or n > best[1]: best = (k, n)
        out.append((best[0], on[i:i + best[1]])); i += best[1]
    return out
for si, s in enumerate(streams):
    print("sound stream %d, opened at %d:" % (si + 1, s["open"]))
    for k, seg in stretches(s["onsets"]):
        if len(seg) < 2: print("   a lone onset at frame %d (not placed)" % seg[0][0]); continue
        f0 = round(sum(SYNC_T[k + j] * RATE + PRIME - seg[j][0] for j in range(len(seg))) / len(seg))   # the stream's sample at frame 0
        t0 = (f0 - PRIME) * 1000.0 / RATE
        print("   beeps %d-%d (%.3f s on): frame 0 is the stream's %.1f ms (sample %d); first of them at frame %d, wall %d" % (
            k + 1, k + len(seg), SYNC_T[k], t0, f0, seg[0][0], seg[0][1]))
        # the hand-ins around this stretch's start: the first after the wall time at which frame 0 (or this stretch's first sound) was written
        s["seg_" + str(k)] = (f0, t0)
    if s["drop"]:
        wr, told, wall = s["drop"]
        print("   dropped at %d: %d frames written (the last delay told %d frames = %.0f ms)" % (wall, wr, told, told * 1000.0 / RATE))
print("the decoder: " + "; ".join("%d %s%s%s%s" % (c[0], c[1], " c=" + c[2] if c[2] else "", " p=" + c[3] if c[3] else "", " w~%d" % c[4] if c[4] is not None else "") for c in cmds if c[1] != "CMD" or c[2] in ("1",) or (c[2] == "0" and c[3] == "4")))
prev = None
for (wall, ts, ln, w) in etbs:
    if prev is None or ts < prev[1] or ts - prev[1] > 200 or wall - prev[0] > 400:
        print("   hand-in at %d: ts %d (after ts %s, %s ms on the wall clock), len %d%s" % (wall, ts, prev[1] if prev else "-", wall - prev[0] if prev else "-", ln, ", w~%d" % w if w is not None else ""))
    prev = (wall, ts)
