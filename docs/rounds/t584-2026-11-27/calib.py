#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# calib.py (T-584, 2026-12-05): per run, what the sound's real lag is against the shims' clocks, and what else in the
# traces moves with it. c: the median over the sync events after 7 s of (offset - lead + sum), lead being ts less
# "written - line - reported delay" at the white picture's hand-in and sum its way from the hand-in to the screen (so c
# is how much later the sound is really heard than that clock says). cw: the same against the written clock alone
# (ts less written, no reported delay). dev: the reported delay's median after 8 s. gapA: the sound's first write
# after the first hand-in (ms). top2: the highest ts less written at a hand-in in the first two seconds.
#   calib.py RUN...   (RUN-omx.txt, RUN/avsync-<shell>-h264-legs.json, RUN-frames.txt)
import bisect, json, re, sys
SYNC_T = [1.0000, 2.7083, 4.0833, 6.9167, 8.2917, 10.5833, 12.2083, 14.9167, 16.4167, 18.7917, 20.5000, 23.0833, 24.5833, 27.0000]
med = lambda a: sorted(a)[len(a) // 2] if a else None
for r in sys.argv[1:]:
    sh = r.split("-")[-1]
    ev = json.load(open("%s/avsync-%s-h264-legs.json" % (r, sh)))["events"]
    pub = []
    for line in open(r + "-frames.txt", errors="replace"):
        m = re.search(r"at (\d{13})", line)
        if m and "lane's publish" in line:
            g = re.search(r"sig ([0-9a-f]{8})", line); pub.append((int(m.group(1)), g.group(1) if g else ""))
    pub.sort(); sigs = [x[1] for x in pub]; base = max(set(sigs), key=sigs.count)
    etb, fbd, dlv, devs, first_etb, first_snd = {}, {}, {}, [], None, None
    for line in open(r + "-omx.txt", errors="replace"):
        p = line.split()
        if len(p) < 3 or not p[0].isdigit(): continue
        kv = dict(x.split("=", 1) for x in p[3:] if "=" in x)
        wall, mono = int(p[0]), int(p[1])
        if p[2] == "ETB" and int(kv["len"]) > 0:
            if first_etb is None: first_etb = mono
            s = None
            if "w" in kv:
                k = 1000.0 / int(kv["rate"]); w, dev, ln, age = int(kv["w"]) * k, int(kv["dev"]) * k, int(kv["line"]) * k, int(kv["age"]) / 1000.0
                s = (w, dev, ln, age)
                if first_snd is None: first_snd = (mono, w, age)
                devs.append((mono, dev))
            etb.setdefault(int(kv["ts"]), (wall, mono, s, int(kv["len"])))
        elif p[2] == "FBD" and int(kv["len"]) > 0: fbd[int(kv["ts"])] = wall
        elif p[2] == "DLV": dlv[int(kv["ts"])] = wall
    tsl = sorted(etb)
    cs, cws = [], []
    for T in SYNC_T:
        if T < 7: continue
        cand = [ts for ts in tsl if T * 1000 - 42 <= ts <= T * 1000 + 126 and etb[ts][3] > 100]
        if not cand or cand[0] not in fbd: continue
        ts = cand[0]; E, mono, s, _ = etb[ts]
        if not s: continue
        F = dlv.get(ts, fbd[ts])
        P1 = next((t for (t, g) in pub if F <= t <= F + 400 and g != base), None)
        e = next((x for x in ev if x.get("picture") and P1 and P1 - 5 <= x["picture"] <= P1 + 120), None)
        if not e or e.get("offset") is None: continue
        w, dev, ln, age = s
        lead = ts - (w - ln - dev + age); leadw = ts - (w - ln + age)
        summ = e["picture"] - E
        cs.append(e["offset"] - lead + summ); cws.append(e["offset"] - leadw + summ)
    t0 = first_etb
    dev8 = med([d for (m, d) in devs if m - t0 > 8e6])
    top2 = max([ts - (v[2][0] + v[2][3]) for ts, v in etb.items() if v[2] and v[1] - t0 < 2e6] or [0])
    offs = [e["offset"] for e in ev if e.get("offset") is not None]
    print("%-24s c %4s (%s..%s, n %d) | cw %4s | dev %4s | sound's first write %4d ms after the first hand-in | top2 %5d | offsets %d..%d median %d" % (
        r, round(med(cs)) if cs else "-", round(min(cs)) if cs else "-", round(max(cs)) if cs else "-", len(cs), round(med(cws)) if cws else "-",
        round(dev8) if dev8 else "-", (first_snd[0] - first_snd[2] * 1000 - t0) / 1000 if first_snd else -1, top2, min(offs), max(offs), med(offs)))
