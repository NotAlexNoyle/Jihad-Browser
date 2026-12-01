#!/usr/bin/env python3
# late-read.py AVSYNC.json DAEMON-LINES.txt: each event of a sound-to-picture read with its offset, and beside every
# event outside the bar (45 ms early, 125 late) the daemon's lines whose stamp (the wall clock, ms) lies within the
# 600 ms before the picture: long ticks, the plugin lane's closes and opens. T-584, docs/rounds/t584-2026-11-27.
import json, re, sys
j = json.load(open(sys.argv[1])); lines = []
for l in open(sys.argv[2], errors="replace"):
    m = re.search(r"(?:ended at|\bat) (\d{13})", l)
    if m: lines.append((int(m.group(1)), l.strip()))
ev = j.get("events", [])
for e in ev:
    if e.get("offset") is None: e["offset"] = 0; e["nosound"] = True   # a tap's picture with no sound paired
print("  offsets:", " ".join(("-" if e.get("nosound") else "%.0f" % e["offset"]) for e in ev))
# a tap's event (an app's key): its picture's time is the tap's and the wait; late when the picture took over 250 ms
for e in ev:
    if "tap" in e:
        e["picture"] = e["tap"] + (e.get("picture_wait") or 0)
        if e.get("offset") is None: e["offset"] = 0
        if (e.get("picture_wait") or 0) > 250: e["offset"] = -(e["picture_wait"])   # shown as its wait, outside the bar
if ev and "tap" in ev[0]: print("  picture waits:", " ".join("%.0f" % (e.get("picture_wait") or -1) for e in ev))
t0 = ev[0]["picture"] if ev else 0
ticks = [(t, l) for t, l in lines if "long tick" in l]
print("  long ticks: %d; lane closes: %d (%s)" % (len(ticks), sum("lane closed" in l for _, l in lines),
      ", ".join(sorted(set(re.sub(r".*frames: ([^(]*) \(.*", r"\1", l) for _, l in lines if "lane closed" in l)))))
for e in ev:
    if -45 <= e["offset"] <= 125: continue
    p = e["picture"]
    print("  EVENT offset %.0f, its picture %.1f s after the first event's:" % (e["offset"], (p - t0) / 1000.0))
    near = [(t, l) for t, l in lines if min(p - 600, e.get("tap", p) - 150) <= t <= p + 100]
    for t, l in near: print("    %+5d ms: %s" % (t - p, re.sub(r"\[jihad-bs\] ", "", l)[:300]))
    if not near: print("    (no stamped line of the daemon's within 600 ms before it)")
