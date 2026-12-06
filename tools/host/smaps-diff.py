#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# smaps-diff.py (T-699): which of a process's mappings grew between two readings of /proc/PID/smaps (the finger
# suite keeps both when `expect rss-within` fails: rss-<shell>-<id>-smaps0.txt at the mark, -smaps1.txt at the check).
#   smaps-diff.py SMAPS0 SMAPS1 [ROWS]
# Resident kB summed by what is mapped (a file's name; "[heap]"; "anon" for nameless memory, split by its
# permissions; SysV shared memory by its name), largest growth first, then the total.
import re, sys

def read(path):
    out, name = {}, None
    for line in open(path, errors="replace"):
        m = re.match(r"^([0-9a-f]+)-([0-9a-f]+) (\S+) \S+ \S+ \S+\s*(.*)$", line)
        if m:
            name = m.group(4).strip() or ("anon " + m.group(3))
            name = re.sub(r"^/SYSV[0-9a-f]+.*", "SysV shared memory", name)
            out.setdefault(name, [0, 0])[1] += 1
        elif line.startswith("Rss:") and name is not None:
            out[name][0] += int(line.split()[1])
    return out

a, b = read(sys.argv[1]), read(sys.argv[2])
rows = int(sys.argv[3]) if len(sys.argv) > 3 else 15
d = sorted(((b.get(k, [0, 0])[0] - a.get(k, [0, 0])[0], k) for k in set(a) | set(b)), reverse=True)
print("resident kB by mapping: at the mark, at the check, the growth (mappings then)")
for g, k in d[:rows]:
    if g <= 0: break
    print("  %8d %8d %+8d  %s (%d)" % (a.get(k, [0, 0])[0], b.get(k, [0, 0])[0], g, k[:90], b.get(k, [0, 0])[1]))
shrunk = [(g, k) for g, k in d if g < 0][-3:]
for g, k in shrunk: print("  %8d %8d %+8d  %s" % (a.get(k, [0, 0])[0], b.get(k, [0, 0])[0], g, k[:90]))
ta, tb = sum(v[0] for v in a.values()), sum(v[0] for v in b.values())
print("  total %d -> %d kB (%+d)" % (ta, tb, tb - ta))
