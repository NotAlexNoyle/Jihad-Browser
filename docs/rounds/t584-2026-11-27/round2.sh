#!/bin/bash
# T-584 round 2 (cavekit-flash.md R14): the ALSA shim shipped to the three shells (push-engine-update.sh carries it beside
# the daemon now), then in each shell the piano (its recording long enough for six keys now) and the two sync videos, the
# first-tap probe on Enyo, two games' minutes with sound in each shell (dropouts and clicks with the smaller buffer), and
# the stock browser's readings for R14's comparison: the two sync videos by video-round.py --sync (and Enyo's by the same
# tool), impossible-quiz's minute with sound. The stock bench app is removed at the end.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t679-2026-11-27/run.log 2>/dev/null; do sleep 30; done
bat() { bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun battery: $(bat)"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/push2.log 2>&1; echo "$(date '+%F %T') push: exit $? $(tail -1 $D/push2.log | cut -c1-160)"
bash build/webos-oe/dev-sh.sh -t 30 $D/shim-dev.sh 2>&1 | tail -3
echo "  the host's: $(md5sum build/webos-oe/out-arm/libasound-jihad.so | cut -c1-32)"
S=flash-sync-app-piano,flash-sync-app-keys,flash-sync-video-spark,flash-sync-video-h264
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/r2 --clock --only $S > $D/r2.out 2>&1; tail -1 $D/r2.out
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/r2probe --clock --suite $D/suite > $D/r2probe.out 2>&1; tail -1 $D/r2probe.out
grep -h -E 'WAIT ok|FAIL' $D/r2probe/finger-enyo-piano-first.txt 2>/dev/null | cut -c1-220
echo "$(date '+%F %T') battery: $(bat)"
for sh in enyo mochi mojo; do
  python3 -I tools/device/finger/flash/game-round.py $sh $D/g2 --sound --label $sh --only impossible-quiz,desktop-tower-defense > $D/g2-$sh.out 2>&1
  grep -E "sound [0-9]" $D/g2-$sh.out | sed "s/^/$sh /" | cut -c1-220
done
echo "$(date '+%F %T') battery: $(bat)"
bash tools/device/finger/flash/stock-bench.sh up 2>&1 | tail -2
python3 -I tools/device/finger/flash/video-round.py stock $D/vsync --sync > $D/vsync-stock.out 2>&1; grep -E '^gen-sync' $D/vsync-stock.out
python3 -I tools/device/finger/flash/video-round.py enyo $D/vsync --sync > $D/vsync-enyo.out 2>&1; grep -E '^gen-sync' $D/vsync-enyo.out
python3 -I tools/device/finger/flash/game-round.py stock $D/g2 --sound --label stock --only impossible-quiz,helicopter > $D/g2-stock.out 2>&1
grep -E "sound [0-9]" $D/g2-stock.out | sed "s/^/stock /" | cut -c1-220
bash tools/device/finger/flash/stock-bench.sh down 2>&1 | tail -1
python3 -I -c "
import json
for t in json.load(open('$D/r2/finger-report.json'))['tests']:
    print('r2', t['id'], t.get('shell',''), t['verdict'], ' / '.join(l[:150] for l in t['checks'] if 'av-sync' in l and ('late' in l or 'early' in l or 'events' in l)))" 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended battery: $(bat)"
echo "exit 0"
