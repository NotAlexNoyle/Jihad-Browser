#!/bin/bash
# flash-two-shells' failures (2026-11-27/28: adapter2 Mochi, ab4 Enyo, adapter-ab "J-016 off" Enyo) were each the
# memory guard's shed ("memory shed: ended 1 Flash player(s)") with 357-397 MB available, on its swap rule (over 1024
# pages swapped in or out per 5 s, twice running) with the browser's processes together over the share (330 MB: two
# daemons and two players); the passing runs had no shed. J-016 is not the cause. Before the rule is changed: which way
# the pages went (in: other apps' pages coming back, which no shed of ours relieves; out: the kernel making room, the
# eMMC stall's onset on 2026-11-08) and whether the CPUs waited on the disk. flash-two-shells in Enyo and Mojo, twice,
# with vmstat-log.sh sampling every second on the device; the device rebooted at 7:45 AM (fresh swap).
# Queued after the logins' second round (t686 fills2).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/review-2026-11-28
until grep -q '^exit' docs/rounds/t686-2026-11-27/fills2.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
novacom put file:///media/internal/fl-vmstat-log.sh < $D/vmstat-log.sh
printf 'nohup sh /media/internal/fl-vmstat-log.sh 1200 /media/internal/fl-vmstat.log > /dev/null 2>&1 < /dev/null &\necho $! > /media/internal/fl-vmstat.pid; echo started $!\n' > $T/s.sh
$DS -t 20 $T/s.sh 2>&1 | tail -1
for n in 1 2; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo,mojo --round $D/swap-why/$n --clock --only flash-two-shells > $D/swap-why-$n.out 2>&1
  echo "run $n: $(tail -1 $D/swap-why-$n.out)"; grep -E '^\[(enyo|mojo)\]' $D/swap-why-$n.out | cut -c1-100
  grep -h -E 'memory shed: [0-9]|memory pressure: [0-9]' $D/swap-why/$n/finger-*-daemon-tail.txt 2>/dev/null | cut -c1-200
done
# the sampler stopped by its pid (written at its start), its log copied and fetched
printf 'kill $(cat /media/internal/fl-vmstat.pid) 2>/dev/null; echo stopped; echo END >> /media/internal/fl-vmstat.log\n' > $T/k.sh
$DS -t 20 $T/k.sh 2>&1 | tail -1
novacom get file:///media/internal/fl-vmstat.log > $D/swap-why-vmstat.log
python3 -I - $D/swap-why-vmstat.log <<'PY'
import sys
rows = [l.split() for l in open(sys.argv[1]) if l[:1].isdigit()]
rows = [list(map(int, r)) for r in rows if len(r) == 6]
win = []
for a, b in zip(rows, rows[1:]):
    dt = max(1, b[0] - a[0]); dall = max(1, b[4] - a[4])
    win.append((b[0], (b[1] - a[1]) / dt, (b[2] - a[2]) / dt, 100.0 * (b[3] - a[3]) / dall, b[5] // 1024))
hot = [w for w in win if w[1] + w[2] > 100]
print("seconds %d, over 100 pages/s: %d" % (len(win), len(hot)))
for t, i, o, io, mf in hot[:60]:
    print("  %d in %5.0f out %5.0f /s, iowait %3.0f %%, MemFree %d MB" % (t, i, o, io, mf))
if win:
    print("whole run: in %.0f, out %.0f pages; iowait mean %.1f %%, max %.0f %%; MemFree min %d MB" % (
        sum(w[1] for w in win), sum(w[2] for w in win), sum(w[3] for w in win) / len(win), max(w[3] for w in win), min(w[4] for w in win)))
PY
novacom run file://bin/rm -- -f /media/internal/fl-vmstat-log.sh /media/internal/fl-vmstat.log /media/internal/fl-vmstat.pid < /dev/null
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
