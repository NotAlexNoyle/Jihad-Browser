#!/bin/bash
# T-584, probe 35 (2026-12-01): who holds the two cores at a first tap (probe34: the daemon's thread put off 30-50 times
# in a tick, 2 waits of its own, 3 ms). procwatch (each process's CPU ticks every 80 ms, the wall clock) beside the keys,
# once in each shell; what ran from 200 ms before the first tap to 400 ms after, and the same about the second tap.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
for SH in mochi mojo enyo; do
  R=$D/probe35-$SH
  printf 'nohup /tmp/fl-procwatch 150 /tmp/fl-procwatch-p35.log 80 > /dev/null 2>&1 < /dev/null &\necho started\n' > $T/pw.sh
  $DS -t 20 $T/pw.sh >/dev/null 2>&1
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite21 > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  novacom get file:///tmp/fl-procwatch-p35.log > $R-proc.txt < /dev/null 2>/dev/null
  python3 -I - $R/avsync-$SH-first-keys.json $R-proc.txt <<'PY'
import json,sys,collections
ev=json.load(open(sys.argv[1]))['events']
rows=[l.split() for l in open(sys.argv[2]) if l.strip()]
print('  pictures:', ' '.join(str(round(e.get('picture_wait') or -1)) for e in ev))
for i in (0,1):
    t=ev[i]['tap']; c=collections.Counter(); meta={}
    for r in rows:
        ts=int(r[0])
        if t-200 <= ts <= t+400:
            c[r[2]] += int(r[3][1:]); meta[r[2]]=' '.join(r[4:])
    tot=sum(c.values())
    print('  tap %d (picture %d ms): %d ticks in 600 ms:' % (i+1, round(ev[i].get('picture_wait') or -1), tot), ', '.join('%s %d (%s)' % (k, v, meta[k].replace('prio ','p').replace(' nice ',' n').replace(' policy ',' pol').replace(' rt ',' rt')) for k,v in c.most_common(8)))
PY
done
printf 'rm -f /tmp/fl-procwatch-p35.log\n' > $T/rm.sh; $DS -t 20 $T/rm.sh >/dev/null 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
