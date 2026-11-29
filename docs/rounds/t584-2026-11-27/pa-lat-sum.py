#!/usr/bin/env python3
# pa-lat-sum.py LOG: a summary of pa-lat.sh's readings (T-584 beat8): the streams' buffer and sink latency while a
# stream is open and not corked (median, p90, max, in ms), and each sink's configured latency and range as read.
import re
import sys
from collections import Counter


def stats(v):
    if not v:
        return "none"
    v = sorted(v)
    return "n %d, median %.1f, p90 %.1f, max %.1f ms" % (len(v), v[len(v) // 2], v[int(len(v) * 0.9)], v[-1])


buf, sink, cur, conf, apps = [], [], [], Counter(), Counter()
corked = False
readings = 0
for line in open(sys.argv[1], errors="replace"):
    line = line.strip()
    if line.startswith("T "):
        readings += 1
        continue
    if line.startswith("Sink Input #"):
        corked = False
        continue
    if line.startswith("Corked:"):
        corked = line.endswith("yes")
        continue
    m = re.match(r"Buffer Latency: (\d+) usec", line)
    if m and not corked:
        buf.append(int(m.group(1)) / 1000)
        continue
    m = re.match(r"Sink Latency: (\d+) usec", line)
    if m and not corked:
        sink.append(int(m.group(1)) / 1000)
        continue
    m = re.match(r'application\.(name|process\.binary) = "(.*)"', line)
    if m:
        apps[m.group(2)] += 1
        continue
    if line.startswith("P "):
        m = re.search(r"Latency: (\d+) usec, configured (\d+) usec", line)
        if m:
            if int(m.group(1)) > 0:
                cur.append(int(m.group(1)) / 1000)
            conf["pactl configured %.1f ms" % (int(m.group(2)) / 1000)] += 1
        continue
    if line.startswith("S "):
        s = line[2:].strip()
        m = re.match(r"current latency: ([\d.]+) ms", s)
        if m and float(m.group(1)) > 0:
            cur.append(float(m.group(1)))
        elif "configured latency" in s or "fixed latency" in s:
            conf[s] += 1
print("readings %d" % readings)
print("streams' buffer latency (uncorked): %s" % stats(buf))
print("streams' sink latency (uncorked):   %s" % stats(sink))
print("sinks' current latency (> 0):       %s" % stats(cur))
for k, n in conf.most_common(6):
    print("  %4d x %s" % (n, k))
for k, n in apps.most_common(4):
    print("  stream of %s (%d readings)" % (k, n))
