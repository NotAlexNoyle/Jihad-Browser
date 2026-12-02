#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# pcread.py (T-584, 2026-12-01; the HOST side of pcwatch.c): a thread's sampled program counters around taps, named.
#   pcread.py AVSYNC.json PCWATCH.txt [TAPS] [BEFORE_MS] [AFTER_MS] [SYMDIR]
# SYMDIR: copies of the device's own libraries (stripped): a PC there is named by the nearest exported symbol below it.
# For each tap of TAPS (1-based, default "1,2"), the samples from BEFORE_MS before the tap to AFTER_MS after it
# (default 50, 400): how many in each state (R running or runnable, S sleeping, D waiting in the kernel), and the
# functions the running ones were in (libxul and the daemon by addr2line against the unstripped host builds; any other
# library by its name and offset). Samples are some 2-3 ms apart, so each counts that long.
import bisect, collections, json, os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
A2L = os.path.join(ROOT, "build/webos-oe/toolchain/out-toolchain/x-tools/arm-webos-linux-gnueabi/bin/arm-webos-linux-gnueabi-addr2line")
HOST = {"libxul.so": os.path.join(ROOT, "build/webos-oe/out-arm/obj-jihad-goanna-arm-pgo/toolkit/library/libxul.so"),
        "jihad-browserserver": os.path.join(ROOT, "build/webos-oe/out-arm/jihad-browserserver-arm")}

ev = json.load(open(sys.argv[1]))["events"]
samples, maps, inmaps = [], [], False
for line in open(sys.argv[2], errors="replace"):
    line = line.rstrip("\n")
    if line == "maps:": inmaps = True; continue
    if inmaps:
        f = line.split()
        if len(f) >= 6 and "x" in f[1]:
            lo, hi = (int(x, 16) for x in f[0].split("-"))
            maps.append((lo, hi, int(f[2], 16), f[5]))
        continue
    f = line.split()
    if len(f) == 3: samples.append((int(f[0]), f[1], int(f[2], 16)))
if not maps and os.path.exists(sys.argv[2] + ".maps"):
    for line in open(sys.argv[2] + ".maps", errors="replace"):
        f = line.split()
        if len(f) >= 6 and "x" in f[1]:
            lo, hi = (int(x, 16) for x in f[0].split("-"))
            maps.append((lo, hi, int(f[2], 16), f[5]))
maps.sort()
starts = [m[0] for m in maps]

def where(pc):
    i = bisect.bisect_right(starts, pc) - 1
    if i < 0 or pc >= maps[i][1]: return ("?", pc)
    lo, hi, off, path = maps[i]
    return (os.path.basename(path), pc - lo + off)

taps = [int(x) for x in (sys.argv[3] if len(sys.argv) > 3 else "1,2").split(",")]
before = int(sys.argv[4]) if len(sys.argv) > 4 else 50
after = int(sys.argv[5]) if len(sys.argv) > 5 else 400
want = collections.defaultdict(set)
picked = {}
for k in taps:
    t = ev[k - 1]["tap"]
    s = [x for x in samples if t - before <= x[0] <= t + after]
    picked[k] = s
    for _, st, pc in s:
        lib, off = where(pc)
        if lib in HOST: want[lib].add(off)
SYMDIR = sys.argv[6] if len(sys.argv) > 6 else ""
NM = A2L.replace("addr2line", "nm")
dynsyms = {}
def nearest(lib, off):
    if lib not in dynsyms:
        path = os.path.join(SYMDIR, lib) if SYMDIR else ""
        rows = []
        if path and os.path.exists(path):
            out = subprocess.run([NM, "-D", "-n", "--defined-only", "-C", path], capture_output=True, text=True).stdout
            for line in out.split("\n"):
                f = line.split(None, 2)
                if len(f) == 3 and f[1] in "TtWw":
                    rows.append((int(f[0], 16), f[2]))
        dynsyms[lib] = rows
    rows = dynsyms[lib]
    if not rows: return ""
    i = bisect.bisect_right([r[0] for r in rows], off) - 1
    return ("~" + rows[i][1])[:90] if i >= 0 else ""
names = {}
for lib, offs in want.items():
    offs = sorted(offs)
    out = subprocess.run([A2L, "-f", "-C", "-e", HOST[lib]] + ["0x%x" % o for o in offs], capture_output=True, text=True).stdout.split("\n")
    for i, o in enumerate(offs):
        fn = out[2 * i] if 2 * i < len(out) else "?"
        names[(lib, o)] = fn[:90]
for k in taps:
    s = picked[k]
    e = ev[k - 1]
    st = collections.Counter(x[1] for x in s)
    print("tap %d (picture %s ms): %d samples, states %s" % (k, round(e.get("picture_wait") or -1), len(s), dict(st)))
    fn = collections.Counter()
    for _, state, pc in s:
        lib, off = where(pc)
        fn[(state, lib, names.get((lib, off), "?") if lib in HOST else nearest(lib, off))] += 1
    for (state, lib, name), n in fn.most_common(25):
        print("   %3d %s %-22s %s" % (n, state, lib[:22], name))
