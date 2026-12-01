#!/bin/bash
# T-584, probe 6 (2026-11-30): the piano's silent first note. The control movie with its MP3 key pressed first, and
# the piano's first key twice, in Enyo; each twice over (a first press comes once a load).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
for k in 1 2; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/probe6-$k --clock --suite $D/suite6 > $D/probe6-$k.out 2>&1
  grep -E '^\[enyo\].*: (pass|fail)' $D/probe6-$k.out | sed 's/ — .*//' | cut -c1-110
  for j in $D/probe6-$k/sound-*.json; do python3 -I -c "
import json,sys
s=json.load(open(sys.argv[1])); print('  ', sys.argv[1].split('/')[-1], 'onsets at s:', [round(o/44100.0,2) for o in s.get('onsets',[])], 'peak', s.get('peak'))" "$j"; done
  for j in $D/probe6-$k/avsync-*.json; do python3 -I -c "
import json,sys
a=json.load(open(sys.argv[1])); t0=a.get('t0',0)
print('  ', sys.argv[1].split('/')[-1], [(round((e['tap']-t0)/1000.0,2), e.get('picture_wait'), e.get('sound_wait')) for e in a.get('events',[])])" "$j"; done
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
