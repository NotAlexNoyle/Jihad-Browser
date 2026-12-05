#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# hold.py (T-584, 2026-12-05): the hardware decoder's hold of each picture, from the OpenMAX shim's trace
# (render/goanna/JihadOmxShim.c: ETB a compressed picture in, FBD the decoded one out, FTB its buffer returned), laid
# against the sound's clock (the ALSA shim's reading on each line) and, with av-sync's events and the stamped frame
# lines, against each sync event's picture on the screen.
#   hold.py OMX.txt [AVSYNC.json [FRAMELINES]]
# Prints: the decoder's hold (FBD - ETB of the same timestamp) over the clip; the player's hand-in against the sound
# (the picture's timestamp less the sound position the player believes and the one heard, at the ETB); how long the
# player keeps a decoded picture (FTB - FBD of its buffer); and per sync event (the clip's white frames, SYNC_T of
# tools/host/flash-video-clips.sh) the legs: in, decoded, the player's next show, the picture on the screen, the offset.
import bisect, json, re, sys

SYNC_T = [1.0000, 2.7083, 4.0833, 6.9167, 8.2917, 10.5833, 12.2083, 14.9167, 16.4167, 18.7917, 20.5000, 23.0833, 24.5833, 27.0000]
OFF_MS = 60   # the ALSA shim's delay knob: the player is told the device's delay less this, not below 0

def snd(line):
    m = re.search(r"snd w=(-?\d+) dev=(-?\d+) line=(-?\d+) rate=(\d+) age=(-?\d+)", line)
    if not m: return None
    w, dev, ln, rate, age = map(int, m.groups())
    if rate <= 0: return None
    k = 1000.0 / rate
    # ms of the player's own sound: heard now, and what the player believes is heard now (both moved on by the reading's age)
    return {"heard": (w - ln - dev) * k + age / 1000.0, "believed": w * k - max(0.0, dev * k - OFF_MS) + age / 1000.0,
            "dev": dev * k, "line": ln * k, "age": age / 1000.0}

etb, fbd, ftb, other, dlv = {}, [], [], [], {}
for line in open(sys.argv[1], errors="replace"):
    p = line.split()
    if len(p) < 3 or not p[0].isdigit(): continue
    wall, what = int(p[0]), p[2]
    kv = dict(x.split("=", 1) for x in p[3:] if "=" in x)
    if what == "ETB" and int(kv.get("len", "0")) > 0:
        etb.setdefault(int(kv["ts"]), (wall, snd(line), int(kv.get("flags", "0"), 16)))
    elif what == "FBD" and int(kv.get("len", "0")) > 0:
        fbd.append((wall, int(kv["ts"]), kv.get("buf"), snd(line)))
    elif what == "FTB": ftb.append((wall, kv.get("buf")))
    elif what == "DLV": dlv[int(kv["ts"])] = wall   # the gate handed the picture to the player (FBD: the decoder made it)
    elif what in ("CMD", "EVT", "PORT", "GET", "FREE"): other.append(line.strip())

def stats(a):
    a = sorted(a); n = len(a)
    return "n %d: min %d, median %d, p90 %d, max %d" % (n, a[0], a[n // 2], a[min(n - 1, int(n * 0.9))], a[-1]) if n else "n 0"

print("the trace: %d pictures in, %d out, %d buffers returned; the port: %s" % (
    len(etb), len(fbd), len(ftb), "; ".join(x.split(" ", 2)[2] for x in other if " PORT " in x)[:200]))
ts_sorted = sorted(etb)
if len(ts_sorted) > 2:
    d = [ts_sorted[i + 1] - ts_sorted[i] for i in range(len(ts_sorted) - 1)]
    print("the timestamps: first %d, last %d, the usual step %d (so a unit of %s)" % (
        ts_sorted[0], ts_sorted[-1], sorted(d)[len(d) // 2], "us" if sorted(d)[len(d) // 2] > 5000 else "ms?"))
if dlv:
    g = [dlv[ts] - w for (w, ts, b, s) in fbd if ts in dlv]
    print("the gate's wait, DLV - FBD (ms):", stats(g), "; at once (under 3 ms): %d of %d" % (sum(1 for x in g if x < 3), len(g)))
skips = [(ts_sorted[i], ts_sorted[i + 1]) for i in range(len(ts_sorted) - 1) if ts_sorted[i + 1] - ts_sorted[i] > 1.5 * 42] if len(ts_sorted) > 2 else []
print("pictures the player never handed in (a step in the timestamps): %d steps %s" % (len(skips), skips[:8]))
hold = [(w, ts, w - etb[ts][0]) for (w, ts, b, s) in fbd if ts in etb]
print("the decoder's hold, FBD - ETB (ms):", stats([h for _, _, h in hold]))
if hold:
    t0 = hold[0][0]; per = {}
    for w, ts, h in hold: per.setdefault((w - t0) // 2000, []).append(h)
    print("   by two seconds (min-max):", " ".join("%d-%d" % (min(v), max(v)) for _, v in sorted(per.items())))
# how many pictures are inside the decoder when one comes out (its pipeline's depth)
ein = sorted(v[0] for v in etb.values())
depth = [bisect.bisect_right(ein, w) - i - 1 for i, (w, ts, b, s) in enumerate(fbd)]
if depth: print("pictures inside the decoder as one comes out:", stats(depth))
# the gap between the decoder's outputs
if len(fbd) > 2: print("between two pictures out (ms):", stats([fbd[i + 1][0] - fbd[i][0] for i in range(len(fbd) - 1)]))
# the player's hand-in against the sound: timestamp less the sound's position, at the ETB
step = sorted(ts_sorted[i + 1] - ts_sorted[i] for i in range(len(ts_sorted) - 1))[len(ts_sorted) // 2] if len(ts_sorted) > 2 else 42
U = 1000.0 if step > 5000 else 1.0   # the timestamps' unit: us by the standard, ms from this player
lead_b = [ts / U - v[1]["believed"] for ts, v in etb.items() if v[1]]
lead_h = [ts / U - v[1]["heard"] for ts, v in etb.items() if v[1]]
if lead_b:
    print("handed in ahead of the sound the player believes (ms):", stats([round(x) for x in lead_b]))
    print("handed in ahead of the sound heard (ms):", stats([round(x) for x in lead_h]))
out_h = [(ts / U - s["heard"]) for (w, ts, b, s) in fbd if s]
if out_h: print("decoded ahead of the sound heard (ms; below 0: the picture is late before the player has it):", stats([round(x) for x in out_h]))
# how long the player keeps a decoded picture: the next FTB of its buffer
fby = {}
for w, b in ftb: fby.setdefault(b, []).append(w)
keep = []
for w, ts, b, s in fbd:
    a = fby.get(b, []); i = bisect.bisect_left(a, w)
    if i < len(a): keep.append(a[i] - w)
if keep: print("the player keeps a decoded picture, FTB - FBD (ms):", stats(keep))

if len(sys.argv) > 2:
    ev = json.load(open(sys.argv[2]))["events"]
    show, pub = [], []
    if len(sys.argv) > 3:
        for line in open(sys.argv[3], errors="replace"):
            m = re.search(r"at (\d{13})", line)
            if not m: continue
            if "player's show" in line: show.append(int(m.group(1)))
            elif "lane's publish" in line:
                ms = re.search(r"sig ([0-9a-f]{8})", line)
                pub.append((int(m.group(1)), ms.group(1) if ms else ""))
        show.sort(); pub.sort()
    sigs = [x[1] for x in pub]
    base = max(set(sigs), key=sigs.count) if sigs else ""   # the black picture's signature: the most seen
    lens = {}
    for line in open(sys.argv[1], errors="replace"):
        m = re.search(r" ETB ts=(-?\d+) len=(\d+)", line)
        if m: lens.setdefault(int(m.group(1)), int(m.group(2)))
    fts = {ts: (w, b, s) for (w, ts, b, s) in fbd}
    print("per sync event (the white frame: the first long compressed picture at its moment): the hand-in's lead on the sound heard (ts - heard at ETB);")
    print("  the decoder's hold (ETB to FBD); FBD to the player's show of it; show to the lane's publish; publish to the screen; the sum; the offset")
    rows = []
    for k, T in enumerate(SYNC_T):
        want = T * 1000 * (U / 1.0 if U == 1.0 else 1000.0)
        cand = [ts for ts in ts_sorted if want - step <= ts <= want + 3 * step and lens.get(ts, 0) > 100]
        if not cand or cand[0] not in fts: print("  %2d (%.3f s): no white picture found in the trace" % (k + 1, T)); continue
        ts = cand[0]; E, sE, _ = etb[ts][0], etb[ts][1], 0; F0, b, sF = fts[ts]
        F = dlv.get(ts, F0)   # with the gate: when the player got it
        # the first publish after the FBD whose signature is not the black picture's, and the player's last show before it
        P1 = next((t for (t, g) in pub if F <= t <= F + 400 and g != base), None)
        i = bisect.bisect_right(show, P1) - 1 if P1 else -1
        S = show[i] if i >= 0 and show[i] >= F - 2 else None
        e = next((x for x in ev if x.get("picture") and P1 and P1 - 5 <= x["picture"] <= P1 + 120), None)
        P = e["picture"] if e else None
        off = e.get("offset") if e else None
        lead = (ts / U - sE["heard"]) if sE else None
        gw = F - F0
        rows.append((lead, F0 - E, gw, (S - F) if S else None, (P1 - S) if S and P1 else None, (P - P1) if P and P1 else None, (P - E) if P else None, off))
        f = lambda v: "   -" if v is None else "%4d" % round(v)
        print("  %2d (%.3f s): lead %s | hold %s | gate %s | to show %s | to publish %s | to screen %s | sum %s | offset %s" % (
            k + 1, T, f(lead), f(F0 - E), f(gw), f((S - F) if S else None), f((P1 - S) if S and P1 else None), f((P - P1) if P and P1 else None), f((P - E) if P else None), f(off)))
    for name, j in (("lead", 0), ("hold", 1), ("gate", 2), ("to show", 3), ("to publish", 4), ("to screen", 5), ("sum", 6), ("offset", 7)):
        v = [r[j] for r in rows if r[j] is not None]
        if v: print("  %-10s min %4d  max %4d  spread %4d" % (name, min(v), max(v), max(v) - min(v)))
