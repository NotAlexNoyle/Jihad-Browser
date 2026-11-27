#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# av-sync.py -- a sound against the picture that shows its event, with no ear and no eye (cavekit-flash.md R14, T-584).
# One clock joins the two: gettimeofday, which the sink's recorder (hwinput record ... FILE, its FILE.t), the frame
# sampler (fbstream -C REGION -T FILE) and the finger's trace all keep.
#
#   av-sync.py --sound RAW --pic TL [--sink-lat FILE] [--taps MS,MS,...] [--json OUT]
#   av-sync.py --self
#
# What it reads:
#   the first sample's time   RAW.t holds every read's "bytes-so-far microseconds". A read returns no sooner than its last
#                             sample was mixed, so (a read's time - the samples so far) is the first sample's time or
#                             later, for every read; the lowest of them is taken. It holds whatever piece size the
#                             server chose: the read that empties a piece comes just after that piece was mixed. The
#                             first read's time less one read (hwinput's own t0 line) is printed beside it.
#   the sink's latency        what the monitor records is what the sink MIXED; the speaker plays it the sink's latency
#                             later. FILE holds `pactl list sinks`' State and Latency lines before and after: the
#                             running sink's latency, the mean of the two readings, is added to every sound. Without the
#                             file nothing is added, and the line says so.
#   the sounds                sound-read.py's onsets (the level out of silence: under 1 % of the peak for 50 ms, then
#                             over 5 %).
#   the pictures              TL's reads: "us flipped luma hash", one at every frame the card showed and at least every
#                             200 ms.
#
# Two ways to pair them:
#   flashes (no --taps)       a picture event is the region's light rising from dark to bright (over the middle of the
#                             reads' tenth percentile and their highest): a sync clip's white frame. Each is paired with
#                             the sound onset nearest to it within 400 ms.
#   taps (--taps)             each tap's first picture that differs from the last one before the tap, and its first
#                             sound after the tap: the picture's wait is the game's input-to-picture latency, the sound's
#                             wait against it is the sync.
# The offset printed is the sound as heard less the picture as shown: negative, the sound comes first (early).
# R14's bar (the owner, 2026-11-27: "not noticable at all"): at most 45 ms early and 125 ms late.
# Run with python3 -I.
import argparse, importlib.util, json, os, re, statistics, sys
import numpy as np

RATE = 44100
HERE = os.path.dirname(os.path.abspath(__file__))
_spec = importlib.util.spec_from_file_location("sound_read", os.path.join(HERE, "sound-read.py"))
SR = importlib.util.module_from_spec(_spec); _spec.loader.exec_module(SR)


def first_sample_ms(tpath):
    """The first sample's time (ms) by the lowest of (a burst's first read time - the samples at its end), and the first
    read's own estimate. A piece the server hands over is read in a burst of reads with no wait between them (under 2 ms
    apart): the burst's first read is when the piece came, its last read's count is where the piece ended. Taking every
    read alone would charge the burst's own draining to the clock."""
    reads = []
    for line in open(tpath):
        p = line.split()
        if len(p) == 2: reads.append((int(p[0]), int(p[1]) / 1000.0))
    if not reads: return None, None
    best = None; k = 0
    while k < len(reads):
        j = k
        while j + 1 < len(reads) and reads[j + 1][1] - reads[j][1] < 2.0: j += 1
        v = reads[k][1] - reads[j][0] / 4.0 / RATE * 1000.0
        if best is None or v < best: best = v
        k = j + 1
    return best, reads[0][1] - 1024 * 1000.0 / RATE


def sink_latency_ms(path):
    """The running sink's latency in ms, the mean of the readings before and after (None when unread)."""
    if not path or not os.path.exists(path): return None, "no reading of the sink's latency"
    run, other = [], []
    state = None
    for line in open(path, errors="replace"):
        m = re.search(r"State:\s*(\S+)", line)
        if m: state = m.group(1); continue
        m = re.search(r"Latency:\s*(\d+)\s*usec", line)
        if m: (run if state == "RUNNING" else other).append(int(m.group(1)) / 1000.0)
    vals = run or other
    if not vals: return None, "no latency in the reading"
    return sum(vals) / len(vals), ("the running sink's" if run else "no sink was running; the highest") + " latency %.1f ms over %d readings" % (sum(vals) / len(vals), len(vals))


def read_pictures(path):
    rows = []
    for line in open(path):
        p = line.split()
        if len(p) != 4: continue
        rows.append((int(p[0]) / 1000.0, int(p[1]), int(p[2]), p[3]))
    return sorted(rows)   # a minute's windows are separate files put together: their names do not sort by time


def flash_events(rows):
    """The times (ms) the region's light rose from dark to bright."""
    if len(rows) < 4: return []
    lum = sorted(r[2] for r in rows)
    lo, hi = lum[len(lum) // 10], lum[-1]
    if hi - lo < 40: return []
    mid = (lo + hi) / 2.0
    ev, bright = [], rows[0][2] > mid
    for t, _f, l, _h in rows:
        if not bright and l > mid: ev.append(t); bright = True
        elif bright and l < mid: bright = False
    return ev


def pair_flashes(pics, sounds, window=400.0):
    out = []
    for p in pics:
        near = [s for s in sounds if abs(s - p) <= window]
        if near: out.append((p, min(near, key=lambda s: abs(s - p))))
        else: out.append((p, None))
    return out


def tap_pairs(taps, rows, sounds, window=1500.0, still=250.0):
    """Each tap's first changed picture and first sound. A tap's picture is timed only when the region was read within
    `still` ms before it and held still there: on a picture that moves by itself the next frame differs whatever the
    finger did (such a tap is "moving"), and with no read just before it (a window's first action, as the frame reader
    starts) there is nothing to differ from ("unread")."""
    out = []
    for t in taps:
        before = [r for r in rows if t - still <= r[0] < t]
        after = [r for r in rows if t <= r[0] <= t + window]
        pic, why = None, ""
        if not before: why = "unread"
        elif len(set(r[3] for r in before)) > 1: why = "moving"
        elif after:
            h0 = before[-1][3]
            for r in after:
                if r[3] != h0: pic = r[0]; break
        snd = next((s for s in sounds if t <= s <= t + window), None)
        out.append((t, pic, snd, why))
    return out


def analyse(raw, tl, sink_lat=None, taps=None):
    t0, t0_first = first_sample_ms(raw + ".t")
    lat, lat_line = sink_latency_ms(sink_lat)
    a = np.fromfile(raw, dtype="<i2").astype(np.int32)
    ch = a.reshape(-1, 2) if a.size % 2 == 0 else a[:-1].reshape(-1, 2)
    mono = (ch[:, 0] + ch[:, 1]) // 2
    onsets = SR.onsets(mono, RATE)
    add = lat or 0.0
    heard = [t0 + x * 1000.0 / RATE + add for x in onsets]
    rows = read_pictures(tl)
    res = {"t0": round(t0, 1), "t0_first_read": round(t0_first, 1) if t0_first is not None else None, "sink_latency": lat,
           "sink_line": lat_line, "onsets": len(onsets), "reads": len(rows), "flips": sum(r[1] for r in rows), "events": []}
    if taps is None:
        for p, s in pair_flashes(flash_events(rows), heard):
            res["events"].append({"picture": round(p, 1), "sound": None if s is None else round(s, 1), "offset": None if s is None else round(s - p, 1)})
    else:
        for t, p, s, why in tap_pairs(taps, rows, [h - add for h in heard]):
            e = {"tap": t, "picture_wait": None if p is None else round(p - t, 1), "sound_wait": None if s is None else round(s + add - t, 1)}
            if why: e["not_timed"] = why
            e["offset"] = None if (p is None or s is None) else round(s + add - p, 1)
            res["events"].append(e)
    offs = [e["offset"] for e in res["events"] if e["offset"] is not None]
    res["paired"] = len(offs)
    if offs: res.update({"offset_median": round(statistics.median(offs), 1), "offset_min": min(offs), "offset_max": max(offs)})
    waits = [e["picture_wait"] for e in res["events"] if e.get("picture_wait") is not None]
    if waits: res.update({"picture_wait_median": round(statistics.median(waits), 1), "picture_wait_max": max(waits)})
    return res


def report(res):
    L = ["av-sync: first sample at %s ms by the reads' lowest (%s by the first read's), %s; %d sounds, %d reads, %d flips" %
         (res["t0"], res["t0_first_read"], res["sink_line"], res["onsets"], res["reads"], res["flips"])]
    if res["paired"]:
        L.append("  %d of %d events paired: the sound %.1f ms after its picture at the median, from %.1f to %.1f (negative: early)" %
                 (res["paired"], len(res["events"]), res["offset_median"], res["offset_min"], res["offset_max"]))
    else: L.append("  none of %d events paired with a sound" % len(res["events"]))
    nt = [e.get("not_timed") for e in res["events"] if e.get("not_timed")]
    if nt: L.append("  taps whose picture was not timed: %d moving (the picture changed by itself just before), %d unread" % (nt.count("moving"), nt.count("unread")))
    if "picture_wait_median" in res:
        L.append("  a tap's first changed picture %.1f ms after it at the median, %.1f at most" % (res["picture_wait_median"], res["picture_wait_max"]))
    for e in res["events"][:30]: L.append("    " + json.dumps(e))
    return "\n".join(L)


def selftest():
    import tempfile
    ok = True
    def check(name, cond, got=""):
        nonlocal ok
        print(("ok   " if cond else "FAIL ") + name + (" (" + str(got) + ")" if got != "" else ""))
        ok = ok and cond
    d = tempfile.mkdtemp()
    T0 = 1_000_000.0                  # the first sample's true time (ms)
    secs = 12; n = RATE * secs
    beeps = [1.0 + 2.0 * k for k in range(6)]   # seconds into the recording
    mono = np.zeros(n, np.int32)
    for b in beeps:
        i = int(b * RATE); m = int(0.08 * RATE)
        mono[i:i + m] = (12000 * np.sin(2 * np.pi * 1000 * np.arange(m) / RATE)).astype(np.int32)
    raw = os.path.join(d, "s.raw"); np.stack([mono, mono], 1).astype("<i2").tofile(raw)
    # the server hands pieces of 2 s; each comes 3 ms after its last sample was mixed, read in 4096-byte reads in a row
    with open(raw + ".t", "w") as f:
        got = 0; piece = 2 * RATE * 4
        while got < n * 4:
            end = min(got + piece, n * 4); ready = T0 + end / 4.0 / RATE * 1000.0 + 3.0
            k = got
            while k < end:
                k = min(k + 4096, end); f.write("%d %d\n" % (k, int((ready + 0.05 * ((k - got) // 4096)) * 1000)))
            got = end
    t0, t0f = first_sample_ms(raw + ".t")
    check("the first sample's time from 2 s pieces within 4 ms", abs(t0 - T0) <= 4.0, round(t0 - T0, 2))
    check("  (the first read's own estimate is seconds off there)", t0f - T0 > 1000, round(t0f - T0, 1))
    lat = os.path.join(d, "lat")
    open(lat, "w").write("before \tState: SUSPENDED\nbefore \tLatency: 0 usec, configured 0 usec\nbefore \tState: RUNNING\nbefore \tLatency: 40000 usec, configured 50000 usec\n"
                         "after \tState: RUNNING\nafter \tLatency: 44000 usec, configured 50000 usec\n")
    L, _ = sink_latency_ms(lat)
    check("the running sink's latency, the mean of before and after", abs(L - 42.0) < 0.01, L)
    # the pictures: white at each beep's time less 30 ms (so the sound, heard 42 ms after it is mixed, is 72 ms late)
    tl = os.path.join(d, "p.tl")
    with open(tl, "w") as f:
        t = T0 - 500.0
        while t < T0 + secs * 1000:
            white = any(0 <= t - (T0 + b * 1000 - 30) < 84 for b in beeps)
            f.write("%d 1 %d %08x\n" % (int(t * 1000), 230 if white else 12, int(t) & 0xffffffff)); t += 1000 / 30.0
    r = analyse(raw, tl, lat)
    check("six flashes, each paired", r["paired"] == 6 and len(r["events"]) == 6, (r["paired"], len(r["events"])))
    check("the offset is the sound heard less the picture shown: 72 ms within a frame", r["paired"] and abs(r["offset_median"] - 72) <= 34, r.get("offset_median"))
    # taps: a picture change 50 ms after each tap, its sound mixed 20 ms after the tap
    taps = [T0 + 500 + 2000 * k for k in range(5)]
    mono2 = np.zeros(n, np.int32)
    for tp in taps:
        i = int((tp + 20 - T0) / 1000 * RATE); m = int(0.06 * RATE)
        mono2[i:i + m] = (9000 * np.sin(2 * np.pi * 700 * np.arange(m) / RATE)).astype(np.int32)
    raw2 = os.path.join(d, "s2.raw"); np.stack([mono2, mono2], 1).astype("<i2").tofile(raw2)
    open(raw2 + ".t", "w").write(open(raw + ".t").read())
    tl2 = os.path.join(d, "p2.tl")
    with open(tl2, "w") as f:
        t = T0 - 500.0; k = 0
        while t < T0 + secs * 1000:
            h = sum(1 for tp in taps if t >= tp + 50)
            f.write("%d 1 100 %08x\n" % (int(t * 1000), h)); t += 1000 / 30.0
    r2 = analyse(raw2, tl2, lat, taps)
    check("five taps, each with a picture and a sound", r2["paired"] == 5, r2["paired"])
    check("  the picture's wait 50 ms within a frame", abs(r2["picture_wait_median"] - 50) <= 34, r2["picture_wait_median"])
    check("  the sound heard 62 ms after the tap: 12 ms after its picture, within a frame", abs(r2["offset_median"] - 12) <= 34, r2["offset_median"])
    tl4 = os.path.join(d, "p4.tl")
    with open(tl4, "w") as f:
        t = T0 - 500.0; k = 0
        while t < T0 + secs * 1000:
            f.write("%d 1 100 %08x\n" % (int(t * 1000), k)); t += 1000 / 30.0; k += 1
    r4 = analyse(raw2, tl4, lat, taps)
    check("on a picture that moves by itself no tap's picture is timed", r4["paired"] == 0 and all(e.get("not_timed") == "moving" for e in r4["events"]), [e.get("not_timed") for e in r4["events"]])
    # a recording with no picture events pairs nothing
    tl3 = os.path.join(d, "p3.tl"); open(tl3, "w").write("".join("%d 1 50 00000001\n" % int((T0 + 33 * i) * 1000) for i in range(300)))
    r3 = analyse(raw, tl3, lat)
    check("a region that never lights pairs nothing", r3["paired"] == 0 and r3["events"] == [], r3["paired"])
    print("all passed" if ok else "FAILED")
    return 0 if ok else 1


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--sound"); ap.add_argument("--pic"); ap.add_argument("--sink-lat"); ap.add_argument("--taps", default="")
    ap.add_argument("--json"); ap.add_argument("--self", action="store_true")
    o = ap.parse_args()
    if o.self: return selftest()
    if not o.sound or not o.pic: ap.error("--sound and --pic, or --self")
    taps = [float(x) for x in o.taps.split(",") if x] if o.taps else None
    res = analyse(o.sound, o.pic, o.sink_lat, taps)
    print(report(res))
    if o.json: json.dump(res, open(o.json, "w"), indent=1)
    return 0


if __name__ == "__main__":
    sys.exit(main())
