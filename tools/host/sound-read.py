#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# sound-read.py -- what a recording of the output sink holds, with no ear (cavekit-flash.md R14, T-584): dropouts, clicks
# and onsets counted from the samples. The recording is raw s16le stereo at 44100 Hz, the sink's monitor as the device's
# `hwinput record SOURCE MS STREAM FILE` writes it (what PulseAudio hands the codec, after every stream's volume).
#
#   sound-read.py FILE [--t0 MS] [--taps MS,MS,...] [--json OUT] [--rate 44100]
#   sound-read.py --self        the detectors against planted faults and against sounds that are not faults
#
# What is counted, and what is only named:
#   dropout  the sound stops between two samples, the samples stand still (at zero, or at the last value) for 2 ms to 2 s,
#            and it goes on where it stopped: the first sample after the gap continues the wave before it. That is a
#            player or a sound server that ran dry (the data came late, none of it was lost).
#   click    one step between two samples far larger than the wave's steps on both sides of it (16 times the larger of
#            the two sides' usual step, and at least 3 % of full scale), with the wave smooth before and after: a buffer
#            dropped, repeated or joined to another. A drum's attack is not one (the steps stay large after it), nor is
#            the edge of a dropout (counted there).
#   cut      the sound stops and starts as abruptly as a dropout's but does not go on where it stopped (a new sound, or
#            the same one from its start). A game's beeps do this by design; a skipped buffer does too. Named with its
#            time, never counted as a fault: the content decides, and a person or the title's own file can say.
#            (A sound that ends at the very point of its wave where the next begins reads as a dropout: the samples
#            cannot tell the two apart. A title that reads dropouts at an even beat is heard in its file first.)
#   edge     a click's step with sound on one side of it only: a sound that begins or ends between two samples (a tone
#            cut off, as the ten minute clip's is every five seconds). The content's own. Named, never counted.
# What it does not find, measured (the review of 2026-11-24b, G-007): a join in bright content (a 3 kHz tone: the wave's
# own steps are as large as a join's), about half the joins in music; and a gap whose samples were lost, not late, is
# a cut, not a dropout: on a steady sound `cuts` is counted too (expect sound-read cuts 0), on a title it cannot be.
#   onset    the level rising out of silence (below 1 % of the recording's peak for 50 ms, then above 5 %): the times, in
#            the device's clock when --t0 gives the first sample's millisecond, for a sound against the frame that shows
#            its event. --taps prints the first onset after each tap.
# The recorder's own losses are not seen here: a recorder that read too slowly has samples missing with no gap in them.
# The frames it reports against the time it ran say that (hwinput's line), not this tool.
# Run with python3 -I.
import argparse, json, sys
import numpy as np

RATE = 44100


def read_pcm(path):
    a = np.fromfile(path, dtype="<i2")
    a = a[: len(a) // 2 * 2].reshape(-1, 2).astype(np.int32)
    return a


def runs_of(mask):
    # [start, end) of every run of True
    if not mask.any(): return []
    d = np.diff(np.concatenate(([0], mask.astype(np.int8), [0])))
    return list(zip(np.flatnonzero(d == 1), np.flatnonzero(d == -1)))


def level(x, a, b):
    a = max(0, a); b = min(len(x), b)
    if b <= a: return 0.0
    return float(np.sqrt(np.mean(np.square(x[a:b].astype(np.float64)))))


def gaps(ch, rate):
    # runs in which the samples stand still, 2 ms to 2 s long, with sound close before and after: each classed as a
    # dropout (the wave goes on where it stopped), a cut (it does not) or neither (the sound faded out or in: an end)
    n = len(ch); out = []
    still = np.concatenate(([False], np.diff(ch) == 0))
    lo, hi = int(rate * 0.002), int(rate * 2.0)
    for s, e in runs_of(still):
        s -= 1   # the run holds the sample it stands at
        if e - s < lo or e - s > hi or s < int(rate * 0.06) or e > n - int(rate * 0.06): continue
        w2, w50 = int(rate * 0.002), int(rate * 0.05)
        before2, before50 = level(ch, s - w2, s), level(ch, s - w50 - w2, s - w2)
        after2, after50 = level(ch, e, e + w2), level(ch, e + w2, e + w2 + w50)
        peak = float(np.max(np.abs(ch))) or 1.0
        loud = 0.01 * peak
        # abrupt on both sides: the 2 ms next to the gap as loud as a quarter of the 50 ms beyond them, and sound at all
        abrupt_in = before2 > loud and before2 > 0.25 * before50
        abrupt_out = after2 > loud and after2 > 0.25 * after50
        if not (abrupt_in and abrupt_out): continue
        # a wave's own flat top: held away from zero at the height of everything around it (a square wave, a sine
        # clipped at full scale). Every half wave of those stands still for milliseconds with sound on both sides,
        # and each read as a dropout or a cut (the review of 2026-11-24b, G-006: 1176 in six seconds of a 100 Hz
        # square). What this gives up: a gap that holds its last value, cut within a tenth of the wave's crest.
        if abs(int(ch[s])) > 2 and abs(int(ch[s])) >= 0.9 * float(np.max(np.abs(ch[max(0, s - w50): e + w50]))): continue
        # goes on where it stopped: the first sample after the gap is the one the wave before it was about to make (the
        # last sample that moved, plus its step), within the size of the wave's own steps there. A gap held at zero
        # has its last moving sample one before the run; a gap held at the last value has it at the run's start.
        last = s - 1 if (abs(int(ch[s])) <= 2 and abs(int(ch[s - 1])) > 2) else s
        slope_in = int(ch[last]) - int(ch[last - 1])
        usual = max(float(np.median(np.abs(np.diff(ch[max(0, last - 64): last + 1])))), float(np.median(np.abs(np.diff(ch[e: e + 65])))), 1.0)
        goes_on = abs(int(ch[e]) - (int(ch[last]) + slope_in)) <= max(3.0 * usual, 0.005 * peak)
        out.append({"kind": "dropout" if goes_on else "cut", "at": int(s), "len": int(e - s)})
    return out


def clicks(ch, rate, skip):
    # one step far larger than the steps around it, the wave smooth on both sides; `skip`: sample ranges of gaps, whose
    # edges are theirs
    d = np.abs(np.diff(ch)).astype(np.float64); n = len(d); out = []
    if n < 2000: return out
    peak = float(np.max(np.abs(ch))) or 1.0
    floor = max(0.03 * 32768, 0.05 * peak)
    # the largest step near each sample but its own (40 before, 40 after, the two next to it left out): an attack
    # keeps stepping, a click stands alone
    from numpy.lib.stride_tricks import sliding_window_view as swv
    # 10 ms each side: a square wave's edges come every half wave, each a step as large as the last, and a wave of
    # 50 Hz or more has its next edge inside that (G-006: 1055 clicks in six seconds of a 440 Hz square)
    W = int(rate * 0.010)
    m = swv(d, W - 1).max(axis=1)                   # m[j] = max d[j .. j+W-2]
    near = np.zeros(n); i0, i1 = W + 1, n - W - 1
    near[i0:i1] = np.maximum(m[i0 - W: i1 - W], m[i0 + 2: i1 + 2])   # d[i-W .. i-2] and d[i+2 .. i+W]
    cand = np.flatnonzero((d > floor) & (d > 3.0 * near))
    last = -10000
    for i in cand:
        if i - last < int(rate * 0.005): continue          # one click, however its ringing reads
        if i < W + 2 or i > n - W - 2: continue          # the recording's first and last 10 ms have no neighbours to read
        if any(a - 4 <= i <= b + 4 for a, b in skip): continue
        before = float(np.median(d[i - 130: i - 2])); after = float(np.median(d[i + 3: i + 131]))
        if d[i] > 16.0 * max(before, after, 1.0):
            # sound on both sides of it (20 ms each, within a factor of four): a step where a sound simply begins or ends
            # is that sound's edge, the content's own (an "edge": named, not counted)
            lb, la = level(ch, i - 884, i - 2), level(ch, i + 4, i + 886)
            edge = min(lb, la) < 0.25 * max(lb, la)
            out.append({"at": int(i + 1), "step": int(d[i]), "edge": bool(edge)}); last = i
    return out


def onsets(ch, rate):
    # the level rising out of 50 ms of silence: windows of 2 ms
    w = int(rate * 0.002); k = len(ch) // w
    if k < 30: return []
    env = np.max(np.abs(ch[: k * w]).reshape(k, w), axis=1).astype(np.float64)
    peak = float(env.max())
    if peak < 50: return []
    quiet, loud = 0.01 * peak, 0.05 * peak
    out = []; run = 25; pending = -1   # the recording's start counts as silence only if it is silent
    if env[0] >= quiet: run = 0
    for i in range(k):
        if env[i] < quiet:
            run += 1
            if pending >= 0 and i - pending > 10: pending = -1   # it rose and fell back: no sound began
            continue
        if run >= 25: pending = i                              # out of 50 ms of silence
        run = 0
        if pending >= 0 and env[i] > loud and i - pending <= 10:
            out.append(int(pending * w + int(np.argmax(np.abs(ch[pending * w: (pending + 1) * w]) > quiet)))); pending = -1
    return out


def read(a, rate=RATE):
    res = {"frames": int(len(a)), "seconds": round(len(a) / rate, 3), "peak": int(np.max(np.abs(a))) if len(a) else 0,
           "dropouts": [], "cuts": [], "clicks": [], "edges": [], "onsets": []}
    if len(a) < rate // 10: return res
    # too quiet to read: at a peak of a few dozen the samples move in steps of one, and every step stands still
    if res["peak"] < 200: res["quiet"] = True; return res
    seen = []
    for c in (0, 1):
        ch = a[:, c]
        g = gaps(ch, rate)
        for x in g:
            # the two channels' gaps at one place are one gap
            if any(abs(x["at"] - y["at"]) < 64 and y["kind"] == x["kind"] for y in seen): continue
            seen.append(x); res["dropouts" if x["kind"] == "dropout" else "cuts"].append({"at": x["at"], "len": x["len"]})
        skip = [(x["at"], x["at"] + x["len"]) for x in g]
        for x in clicks(ch, rate, skip):
            k = "edges" if x.pop("edge") else "clicks"
            if any(abs(x["at"] - y["at"]) < int(rate * 0.005) for y in res[k]): continue
            res[k].append(x)
    mono = (a[:, 0] + a[:, 1]) // 2
    res["onsets"] = onsets(mono, rate)
    for k in ("dropouts", "cuts", "clicks", "edges"): res[k].sort(key=lambda x: x["at"])
    return res


def ms(n, rate, t0): return round(n * 1000.0 / rate + (t0 or 0))


def report(res, rate, t0, taps):
    if res.get("quiet"): return ["sound: %.1f s, peak %d: too quiet to read (a peak under 200 of 32768)" % (res["seconds"], res["peak"])]
    L = ["sound: %.1f s, peak %d: dropouts %d, clicks %d; named, not counted: cuts %d, edges %d; onsets %d" %
         (res["seconds"], res["peak"], len(res["dropouts"]), len(res["clicks"]), len(res["cuts"]), len(res["edges"]), len(res["onsets"]))]
    for x in res["dropouts"][:20]: L.append("  dropout at %d ms, %.1f ms long" % (ms(x["at"], rate, t0), x["len"] * 1000.0 / rate))
    for x in res["clicks"][:20]: L.append("  click at %d ms, a step of %d" % (ms(x["at"], rate, t0), x["step"]))
    for x in res["edges"][:20]: L.append("  edge at %d ms, a step of %d (a sound begins or ends there)" % (ms(x["at"], rate, t0), x["step"]))
    for x in res["cuts"][:20]: L.append("  cut at %d ms, %.1f ms long" % (ms(x["at"], rate, t0), x["len"] * 1000.0 / rate))
    if res["onsets"]: L.append("  onsets at ms: " + " ".join(str(ms(x, rate, t0)) for x in res["onsets"][:40]))
    for t in taps:
        nxt = [ms(x, rate, t0) for x in res["onsets"] if ms(x, rate, t0) >= t]
        L.append("  tap at %d ms: %s" % (t, "the first sound %d ms after it" % (nxt[0] - t) if nxt else "no sound begins after it"))
    return L


# --- the detectors against planted faults and against sounds that are not faults ---------------------------------
def _tone(sec, hz=440.0, amp=9000, rate=RATE, phase=0.0):
    t = np.arange(int(sec * rate)) / rate
    return (amp * np.sin(2 * np.pi * hz * t + phase)).astype(np.int32)


def _music(sec, rate=RATE, seed=3):
    # three partials that drift and a drum every 0.4 s (a fast attack over a millisecond, a noisy decay): sound with
    # transients of its own
    r = np.random.RandomState(seed); t = np.arange(int(sec * rate)) / rate
    x = 5000 * np.sin(2 * np.pi * 220 * t) + 3000 * np.sin(2 * np.pi * 331 * t + 1.0) + 2000 * np.sin(2 * np.pi * 523 * t * (1 + 0.002 * np.sin(2 * np.pi * 0.7 * t)))
    for k in range(int(sec / 0.4)):
        s = int((0.1 + 0.4 * k) * rate); n = int(0.12 * rate)
        if s + n > len(x): break
        env = np.minimum(np.arange(n) / (0.001 * rate), 1.0) * np.exp(-np.arange(n) / (0.03 * rate))
        x[s: s + n] += 9000 * env * r.uniform(-1, 1, n)
    return x.astype(np.int32)


def _stereo(x): return np.stack((x, x), axis=1)


def self_test():
    fails = 0

    def check(name, cond, detail=""):
        nonlocal fails
        print(("ok   " if cond else "FAIL ") + name + (": " + detail if detail else ""))
        if not cond: fails += 1

    def brief(r): return "dropouts %d clicks %d cuts %d onsets %d" % (len(r["dropouts"]), len(r["clicks"]), len(r["cuts"]), len(r["onsets"]))

    # 1. clean sounds read clean
    tone = _tone(6.0); r = read(_stereo(tone)); check("a clean tone", not r["dropouts"] and not r["clicks"] and not r["cuts"], brief(r))
    mus = _music(8.0); r = read(_stereo(mus)); check("clean music with drums", not r["dropouts"] and not r["clicks"], brief(r))
    # 2. a dropout: the wave held at zero for 23 ms and going on where it stopped (the data late, none lost)
    for name, base in (("a tone", tone), ("music", mus)):
        at = int(2.3371 * RATE); n = int(0.023 * RATE)
        x = np.concatenate((base[:at], np.zeros(n, np.int32), base[at:]))
        r = read(_stereo(x)); ok = len(r["dropouts"]) == 1 and abs(r["dropouts"][0]["at"] - at) <= 2 and abs(r["dropouts"][0]["len"] - n) <= 2 and not r["clicks"]
        check("a dropout of 23 ms in " + name, ok, brief(r) + (" at %d for %d (planted %d for %d)" % (r["dropouts"][0]["at"], r["dropouts"][0]["len"], at, n) if r["dropouts"] else ""))
        # the last value held, as a sound card that repeats its buffer's end does
        # (cut at mid-height: a gap held within a tenth of the wave's crest is taken for a flat top, as the header says)
        peak0 = int(np.max(np.abs(base))); at2 = at
        while not (0.2 * peak0 < abs(int(base[at2 - 1])) < 0.5 * peak0): at2 += 1
        x = np.concatenate((base[:at2], np.full(n, base[at2 - 1], np.int32), base[at2:]))
        r = read(_stereo(x)); check("a dropout holding the last value in " + name, len(r["dropouts"]) == 1 and not r["clicks"], brief(r))
    # 3. two dropouts and a click in a minute of music: each where planted, nothing else
    long = _music(60.0, seed=5); a1, a2, ck = int(11.2 * RATE) + 7, int(40.05 * RATE) + 3, int(25.5 * RATE)
    x = np.concatenate((long[:a1], np.zeros(441, np.int32), long[a1:a2], np.zeros(2205, np.int32), long[a2:]))
    x = np.concatenate((x[:ck], x[ck + 700:]))   # 700 samples dropped: the wave joined to a later part of itself
    r = read(_stereo(x))
    check("two dropouts in a minute of music", len(r["dropouts"]) == 2 and abs(r["dropouts"][0]["at"] - a1) <= 2 and abs(r["dropouts"][1]["at"] - (a2 + 441 - 700)) <= 2 and not r["cuts"], brief(r))
    check("a join (700 samples dropped) is one click, where planted", len(r["clicks"]) == 1 and abs(r["clicks"][0]["at"] - ck) <= 2, brief(r) + " " + str(r["clicks"][:3]))
    # 4. a click: one sample thrown far off in a tone
    x = tone.copy(); x[int(3.1 * RATE)] += 14000
    r = read(_stereo(x)); check("one sample off in a tone", len(r["clicks"]) == 1 and abs(r["clicks"][0]["at"] - int(3.1 * RATE)) <= 2 and not r["dropouts"], brief(r))
    # 5. not faults: beeps that start at their first sample after a silence (a game's sounds), a fade out and in, a tone
    #    broken by a fifth of a second of silence that starts again from its start (the ten minute clip's)
    beep = _tone(0.1513, 880.0)   # ending mid-wave: a beep that ends and begins at the same point of its wave is, in the
    # samples, a tone with a dropout in it; nothing here can tell those two apart, and the header says so
    x = np.concatenate([np.concatenate((beep, np.zeros(int(0.08 * RATE), np.int32))) for _ in range(20)])
    r = read(_stereo(x)); check("beeps with silence between are not dropouts", not r["dropouts"] and not r["clicks"], brief(r))
    check("  and each beep after a silence of 50 ms or more is an onset", len(r["onsets"]) == 19, "onsets %d" % len(r["onsets"]))
    fade = np.concatenate((np.linspace(1, 0, RATE // 2), np.zeros(RATE // 5), np.linspace(0, 1, RATE // 2)))
    x = (_tone(len(fade) / RATE)[: len(fade)] * fade).astype(np.int32)
    r = read(_stereo(x)); check("a fade out, a silence and a fade in", not r["dropouts"] and not r["clicks"] and not r["cuts"], brief(r))
    seg = _tone(1.0007, 440.0, phase=0.9)   # not a whole number of waves: its end is not its start
    x = np.concatenate((seg, np.zeros(RATE // 5, np.int32), seg, np.zeros(RATE // 5, np.int32), seg))
    r = read(_stereo(x)); check("a tone that starts again from its start after 0.2 s is a cut, not a dropout", not r["dropouts"] and len(r["cuts"]) == 2, brief(r))
    x = np.concatenate((_tone(1.0, 440.0, phase=np.pi / 2), np.zeros(RATE // 2, np.int32)))   # cut at its crest
    r = read(_stereo(x)); check("a tone cut off mid-wave is an edge, not a click", not r["clicks"] and len(r["edges"]) == 1, brief(r) + " edges %d" % len(r["edges"]))
    # 5b. waves with flat tops and steps of their own: a square wave (a chiptune's voice, the repository's own PCM test
    #     movie), a sine clipped at full scale, a hum too quiet to read
    t = np.arange(6 * RATE) / RATE
    for hz in (100, 440):
        sq = np.where(np.sin(2 * np.pi * hz * t) >= 0, 8000, -8000).astype(np.int32)
        r = read(_stereo(sq)); check("a %d Hz square wave is neither dropouts nor clicks" % hz, not r["dropouts"] and not r["clicks"] and not r["cuts"], brief(r))
    cl = np.clip(60000 * np.sin(2 * np.pi * 100 * t), -32767, 32767).astype(np.int32)
    r = read(_stereo(cl)); check("a sine clipped at full scale", not r["dropouts"] and not r["clicks"] and not r["cuts"], brief(r))
    hum = (30 * np.sin(2 * np.pi * 30 * t)).astype(np.int32)
    r = read(_stereo(hum)); check("a hum at a peak of 30 is too quiet to read", r.get("quiet") is True and not r["dropouts"], brief(r))
    # 6. silence, and a recording too short to read
    r = read(_stereo(np.zeros(RATE * 2, np.int32))); check("silence", not r["dropouts"] and not r["clicks"] and not r["onsets"], brief(r))
    r = read(_stereo(np.zeros(100, np.int32))); check("a tenth of a second or less reads nothing", r["frames"] == 100 and not r["onsets"])
    # 7. a tap's sound: the first onset after the tap's time, in the device's clock
    x = np.concatenate((np.zeros(int(1.25 * RATE), np.int32), _tone(0.3, 660.0)))
    r = read(_stereo(x)); L = report(r, RATE, 1000000, [1001000])
    check("the first sound after a tap", any("the first sound 2" in l and "ms after it" in l for l in L), L[-1].strip())
    print("%d failed" % fails)
    return 1 if fails else 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("file", nargs="?"); ap.add_argument("--t0", type=int, default=0); ap.add_argument("--taps", default="")
    ap.add_argument("--json", default=""); ap.add_argument("--rate", type=int, default=RATE); ap.add_argument("--self", action="store_true", dest="self_")
    o = ap.parse_args()
    if o.self_: return self_test()
    if not o.file: ap.error("a recording, or --self")
    a = read_pcm(o.file); res = read(a, o.rate)
    taps = [int(x) for x in o.taps.split(",") if x]
    for l in report(res, o.rate, o.t0, taps): print(l)
    if o.json:
        res["t0"] = o.t0
        with open(o.json, "w") as f: json.dump(res, f)
    return 0


if __name__ == "__main__":
    sys.exit(main())
