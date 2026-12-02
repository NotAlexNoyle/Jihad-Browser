#!/bin/bash
# T-584, probe 50 (2026-12-01): is core 1 off line at Mochi's first tap (the system's compositor, LunaSysMgr, runs on
# core 1 whenever it is on line; probe48/49: Mochi's first picture on the card late, the card's own thread asleep). The
# keys and the piano in Mochi twice each with cpuwatch: core 1 at each run's first three taps, and when it came back.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
k=0
for ID in flash-sync-app-keys flash-sync-app-piano flash-sync-app-keys flash-sync-app-piano; do
  k=$((k+1)); R=$D/probe50-$k-$ID
  printf 'nohup /tmp/fl-cpuwatch 140 /tmp/fl-cpuwatch-p50.log > /dev/null 2>&1 < /dev/null &\necho started\n' > $T/cw.sh
  $DS -t 20 $T/cw.sh >/dev/null 2>&1
  python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $R --clock --only $ID > $R.out 2>&1
  echo "$(grep -E "^\[mochi\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  sleep 3
  novacom get file:///tmp/fl-cpuwatch-p50.log > $R-cpu.txt < /dev/null 2>/dev/null
  python3 -I - $R/avsync-mochi-$ID.json $R-cpu.txt <<'PY'
import json,sys,re
ev=[e for e in json.load(open(sys.argv[1]))['events'] if 'tap' in e]
c1=[(int(m.group(2)),m.group(1)) for m in (re.search(r'cpu1 online (\d) at (\d+)', l) for l in open(sys.argv[2])) if m]
def state(t):
    s='?'
    for ts,v in c1:
        if ts>t: break
        s=v
    return s
for i,e in enumerate(ev[:3]):
    t=e['tap']; nxt=next(((ts-t) for ts,v in c1 if ts>t and v=='1'), None)
    print('   tap %d: picture %d ms, core 1 %s at the tap%s' % (i+1, round(e.get('picture_wait') or -1), 'ON' if state(t)=='1' else 'OFF' if state(t)=='0' else '?', '' if state(t)!='0' else ', on line %s ms after' % nxt))
PY
done
printf 'rm -f /tmp/fl-cpuwatch-p50.log\n' > $T/rm.sh; $DS -t 20 $T/rm.sh >/dev/null 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
