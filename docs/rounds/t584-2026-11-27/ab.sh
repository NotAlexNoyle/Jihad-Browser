#!/bin/bash
# T-584: the Flash player's 500 ms ALSA buffer, bounded by render/goanna/JihadAlsaShim.c (shipped as libasound.so in the
# daemon's library directory). On Enyo: the two sync videos (their scripts fixed: the recording from the movie's start)
# and the piano without the shim, then with it (cap 120 ms), then four games' minutes with sound with it (dropouts,
# clicks, impossible-quiz's tap-to-sound offset). The shim is taken out at the end: the device as it was.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t699-2026-11-27/run.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
S=flash-sync-video-spark,flash-sync-video-h264,flash-sync-app-piano
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/abA --clock --only $S > $D/abA.out 2>&1; tail -1 $D/abA.out
novacom put file:///media/internal/.jihad-libasound.tmp < build/webos-oe/out-arm/libasound-jihad.so
bash build/webos-oe/dev-sh.sh -t 60 $D/alsa-dev.sh in 2>&1 | tail -3
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/abB --clock --only $S > $D/abB.out 2>&1; tail -1 $D/abB.out
python3 -I tools/device/finger/flash/game-round.py enyo $D/gB --sound --label enyo --only impossible-quiz,helicopter,desktop-tower-defense,age-of-war > $D/gB.out 2>&1
grep -E "sound [0-9]" $D/gB.out | cut -c1-200
bash build/webos-oe/dev-sh.sh -t 60 $D/alsa-dev.sh out 2>&1 | tail -3
for r in abA abB; do python3 -I -c "
import json,sys
for t in json.load(open('$D/'+'$r'+'/finger-report.json'))['tests']:
    print('$r', t['id'], t['verdict'], ' / '.join(l[:150] for l in t['checks'] if 'av-sync' in l and ('late' in l or 'events' in l)))" 2>&1; done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
echo "exit 0"
