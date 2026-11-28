#!/bin/bash
# flash-two-shells, the next step (2026-11-28). swap-why.sh read the swap as real: on a fresh boot the two shells' movies
# swapped OUT 16710 pages against 6470 in, in bursts of 2400 a second with the CPUs waiting on the disk 41-66 %, and the
# four runs passed; the failures of the night (52 h up) were the guard's shed with its swap rule hot three polls running,
# the movie in front ended. So the two shells are to fit: the daemon of 09:21 (pushed by busy.sh) flushes the engine's
# caches and purges its heap once its every card has been behind for 5 s, its RSS said before and after
# (jihad.memory.flushBehind, on). Here flash-two-shells (Enyo, Mojo) twice and flash-two-cards (Enyo: a card come back
# draws again), the vmstat sampler as before, and each daemon's flush and shed lines read after each run.
# Queued after docs/rounds/t594-2026-11-27/probe2.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/review-2026-11-28
until grep -q '^exit' docs/rounds/t594-2026-11-27/probe2.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
novacom put file:///media/internal/fl-vmstat-log.sh < $D/vmstat-log.sh
printf 'nohup sh /media/internal/fl-vmstat-log.sh 1500 /media/internal/fl-vmstat.log > /dev/null 2>&1 < /dev/null &\necho $! > /media/internal/fl-vmstat.pid; echo started $!\n' > $T/s.sh
$DS -t 20 $T/s.sh 2>&1 | tail -1
lines() {   # the flush and shed lines of each shell's daemon log since the run began
  for sh in enyo mojo; do
    printf "grep -a -E 'every card behind for 5 s|memory shed: [0-9e]|card frozen' /var/palm/jihad/$sh/daemon-gpu.log | tail -n 8\n" > $T/l.sh
    $DS -t 30 $T/l.sh 2>&1 | grep -v '^novacom' | cut -c1-200 | sed "s/^/  $sh: /"
  done
}
for n in 1 2; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo,mojo --round $D/behind/$n --clock --only flash-two-shells > $D/behind-$n.out 2>&1
  echo "run $n: $(tail -1 $D/behind-$n.out)"; grep -E '^\[(enyo|mojo)\].*: (pass|fail)' $D/behind-$n.out | cut -c1-100
  lines
done
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/behind/cards --clock --only flash-two-cards > $D/behind-cards.out 2>&1
echo "two cards: $(tail -1 $D/behind-cards.out)"; grep -E '^\[enyo\].*: (pass|fail)' $D/behind-cards.out | cut -c1-100
lines
printf 'kill $(cat /media/internal/fl-vmstat.pid) 2>/dev/null; echo stopped; echo END >> /media/internal/fl-vmstat.log\n' > $T/k.sh
$DS -t 20 $T/k.sh 2>&1 | tail -1
novacom get file:///media/internal/fl-vmstat.log > $D/behind-vmstat.log
python3 -I - $D/behind-vmstat.log <<'PY'
import sys
rows = [l.split() for l in open(sys.argv[1]) if l[:1].isdigit()]
rows = [list(map(int, r)) for r in rows if len(r) == 6]
win = []
for a, b in zip(rows, rows[1:]):
    dt = max(1, b[0] - a[0]); dall = max(1, b[4] - a[4])
    win.append(((b[1] - a[1]) / dt, (b[2] - a[2]) / dt, 100.0 * (b[3] - a[3]) / dall, b[5] // 1024))
if win:
    print("whole run: %d s; in %.0f, out %.0f pages; seconds over 100 pages/s %d; iowait mean %.1f %%, max %.0f %%; MemFree min %d MB" % (
        len(win), sum(w[0] for w in win), sum(w[1] for w in win), sum(1 for w in win if w[0] + w[1] > 100), sum(w[2] for w in win) / len(win), max(w[2] for w in win), min(w[3] for w in win)))
PY
novacom run file://bin/rm -- -f /media/internal/fl-vmstat-log.sh /media/internal/fl-vmstat.log /media/internal/fl-vmstat.pid < /dev/null
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
