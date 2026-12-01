#!/bin/bash
# T-584, probe 12 (2026-12-01): does the piano's first press sound when the pointer moved a second before it? suite13
# in Enyo: the move on the key, on the stage's corner, outside the movie.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/probe12 --clock --suite $D/suite13 > $D/probe12.out 2>&1
grep -E '^\[enyo\].*: (pass|fail)' $D/probe12.out | sed 's/ — .*//' | cut -c1-110
for j in $D/probe12/sound-*.json; do python3 -I -c "
import json,sys
s=json.load(open(sys.argv[1])); print('  ', sys.argv[1].split('/')[-1], 'onsets at s:', [round(o/44100.0,2) for o in s.get('onsets',[])])" "$j"; done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
