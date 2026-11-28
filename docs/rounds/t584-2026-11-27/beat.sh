#!/bin/bash
# T-584: the late single picture of round 3 (Enyo's spark event 9, 267 ms) came with the plugin lane's beat ("the time
# is up" after 241 frames, damage none) and a tick of 237 ms. The spark clip in Enyo with every tick of 100 ms or more
# logged (suite4: JIHAD_TICK_LONG_MS=100): which half of the tick (the event pump or the paint), against the lane's lines.
# Queued after docs/rounds/t702-2026-11-27/bj4.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t702-2026-11-27/bj4.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
python3 -I -B tools/device/finger/finger-run.py --shells enyo --suite $D/suite4 --round $D/beat --clock --only flash-sync-video-spark-long > $D/beat.out 2>&1; tail -1 $D/beat.out
T=$(mktemp); trap 'rm -f "$T"' EXIT
printf "grep -a -E 'long tick|plugin lane (closed|open)|lane: the next' /var/palm/jihad/enyo/daemon-gpu.log | tail -n 40\n" > "$T"
bash build/webos-oe/dev-sh.sh -t 30 "$T" 2>&1 | grep -v '^novacom' | cut -c1-200
python3 -I -c "
import json; j=json.load(open('$D/beat/avsync-enyo-flash-sync-video-spark-long.json')); print('offsets', ' '.join('%.0f' % e['offset'] for e in j['events']))" 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
