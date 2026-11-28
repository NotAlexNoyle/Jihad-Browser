#!/bin/bash
# R10, what a daemon is made of, with one shell (2026-11-28). mem.sh (2:28-2:47 PM): flash-two-shells (Enyo, Mojo) froze
# the device: the sampler on it wrote at 10-17 s apart, then nothing for 1020 s (the device 7 h up, 100-200 MB in swap
# before the run); Enyo's run failed after 89 s, Mojo's after 1036 s, both "device not responding", and the sampler
# named the daemons wrongly (a daemon starts through the bundled ld.so: mem-anatomy.sh reads the binary from the whole
# line now). Here one shell, so the device stays whole: the sampler every 5 s over flash-sync-video-spark-long in
# Enyo (the spark clip, 28 s recorded), each process's resident set over time and its kinds at its peak.
# Queued after docs/rounds/t705-2026-11-27/samorost4.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/review-2026-11-28
until grep -q '^exit' docs/rounds/t705-2026-11-27/samorost4.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
printf "echo \"\$(grep -E '^(MemFree|Cached|SwapFree):' /proc/meminfo | tr -s ' ' | tr '\\\\n' ' ')load \$(cut -d' ' -f1-3 /proc/loadavg)\"\n" > $T/m.sh
echo "before: $($DS -t 30 $T/m.sh 2>&1 | grep -v '^novacom' | tail -1)"
novacom put file:///media/internal/fl-mem-anatomy.sh < tools/device/mem-anatomy.sh
printf 'nohup sh /media/internal/fl-mem-anatomy.sh 400 5 /media/internal/fl-mem.log > /dev/null 2>&1 < /dev/null &\necho $! > /media/internal/fl-mem.pid; echo started $!\n' > $T/s.sh
$DS -t 20 $T/s.sh 2>&1 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo --suite docs/rounds/t584-2026-11-27/suite4 --round $D/mem2 --clock --only flash-sync-video-spark-long > $D/mem2.out 2>&1
echo "spark: $(tail -1 $D/mem2.out)"
echo "after: $($DS -t 30 $T/m.sh 2>&1 | grep -v '^novacom' | tail -1)"
printf 'kill $(cat /media/internal/fl-mem.pid) 2>/dev/null; echo stopped\n' > $T/k.sh
$DS -t 20 $T/k.sh 2>&1 | tail -1
novacom get file:///media/internal/fl-mem.log > $D/mem2-anatomy.log
novacom run file://bin/rm -- -f /media/internal/fl-mem-anatomy.sh /media/internal/fl-mem.log /media/internal/fl-mem.pid < /dev/null
echo "$(grep -c . $D/mem2-anatomy.log) lines sampled"
python3 -I - $D/mem2-anatomy.log <<'PY'
import sys, collections
rows = [l.split() for l in open(sys.argv[1]) if l[:1].isdigit()]
tot = collections.defaultdict(int); kinds = collections.defaultdict(dict); times = collections.defaultdict(list)
for t, pid, who, kind, rss, pss, pd, sw in rows:
    tot[(pid, who, t)] += int(rss); kinds[(pid, who, t)][kind] = (int(rss), int(pss), int(pd), int(sw))
for (pid, who, t) in sorted(tot, key=lambda k: int(k[2])):
    times[(pid, who)].append((int(t), tot[(pid, who, t)]))
for (pid, who), ser in sorted(times.items(), key=lambda x: x[0][1]):
    t0 = ser[0][0]
    print("%s (pid %s): resident MB over time: %s" % (who, pid, " ".join("%d:%d" % (t - t0, v // 1024) for t, v in ser[::max(1, len(ser) // 16)])))
    t = max(ser, key=lambda x: x[1])[0]
    print("   at its peak (%d s in), %d MB:" % (t - t0, tot[(pid, who, str(t))] // 1024))
    for kind, (rss, pss, pd, sw) in sorted(kinds[(pid, who, str(t))].items(), key=lambda x: -x[1][0]):
        print("     %-7s rss %6d kB  pss %6d  private dirty %6d  swap %6d" % (kind, rss, pss, pd, sw))
PY
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
