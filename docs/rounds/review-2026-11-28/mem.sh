#!/bin/bash
# R10, two shells' memory (2026-11-28): flash-two-shells fails by real memory pressure (swap-why.sh, behind.sh): each
# shell's daemon holds 120-200 MB with its movie. What a daemon's resident set is made of: tools/device/mem-anatomy.sh
# samples every daemon's and player's /proc/<pid>/smaps every 10 s on the device (by kind: libxul, lib, anon, heap,
# shm, dev, file; RSS, PSS, private dirty, swap) during one flash-two-shells run (Enyo, Mojo); each process's kinds at
# its own largest moment are printed. Queued after docs/rounds/t705-2026-11-27/samorost3.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/review-2026-11-28
until grep -q '^exit' docs/rounds/t705-2026-11-27/samorost3.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
novacom put file:///media/internal/fl-mem-anatomy.sh < tools/device/mem-anatomy.sh
printf 'nohup sh /media/internal/fl-mem-anatomy.sh 900 10 /media/internal/fl-mem.log > /dev/null 2>&1 < /dev/null &\necho $! > /media/internal/fl-mem.pid; echo started $!\n' > $T/s.sh
$DS -t 20 $T/s.sh 2>&1 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mojo --round $D/mem --clock --only flash-two-shells > $D/mem.out 2>&1
echo "flash-two-shells: $(tail -1 $D/mem.out)"; grep -E '^\[(enyo|mojo)\].*: (pass|fail)' $D/mem.out | cut -c1-100
# behind-ab.sh (13:13): the device stopped answering USB in the first two-shells run (errno 110, "device not
# responding") and came back minutes later; the sampler on the device writes on, so the device is waited for (10 min)
for i in $(seq 1 60); do $DS -t 15 tools/device/battery.sh > /dev/null 2>&1 && break; sleep 10; done
echo "the device answers: $(bat)"
printf 'kill $(cat /media/internal/fl-mem.pid) 2>/dev/null; echo stopped\n' > $T/k.sh
$DS -t 20 $T/k.sh 2>&1 | tail -1
novacom get file:///media/internal/fl-mem.log > $D/mem-anatomy.log
novacom run file://bin/rm -- -f /media/internal/fl-mem-anatomy.sh /media/internal/fl-mem.log /media/internal/fl-mem.pid < /dev/null
echo "$(grep -c . $D/mem-anatomy.log) lines sampled"
python3 -I - $D/mem-anatomy.log <<'PY'
import sys, collections
rows = [l.split() for l in open(sys.argv[1]) if l[:1].isdigit()]
tot = collections.defaultdict(int); kinds = collections.defaultdict(dict)
for t, pid, who, kind, rss, pss, pd, sw in rows:
    tot[(pid, who, t)] += int(rss); kinds[(pid, who, t)][kind] = (int(rss), int(pss), int(pd), int(sw))
peak = {}
for (pid, who, t), v in tot.items():
    if (pid, who) not in peak or v > tot[(pid, who, peak[(pid, who)])]: peak[(pid, who)] = t
for (pid, who), t in sorted(peak.items(), key=lambda x: x[0][1]):
    k = kinds[(pid, who, t)]
    print("%s (pid %s) at its peak, %d MB resident:" % (who, pid, tot[(pid, who, t)] // 1024))
    for kind, (rss, pss, pd, sw) in sorted(k.items(), key=lambda x: -x[1][0]):
        print("   %-7s rss %6d kB  pss %6d  private dirty %6d  swap %6d" % (kind, rss, pss, pd, sw))
PY
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
