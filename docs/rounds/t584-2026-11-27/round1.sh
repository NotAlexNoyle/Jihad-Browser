#!/bin/bash
# T-584's first round on the device (cavekit-flash.md R14), after T-583's chain (after-rerun.sh):
#   sync     the two sync clips and the piano in the three shells (av-sync: the white frame's beep, the key's note)
#   probe    twelve games' minutes on Enyo with the sink recorded (game-round.py --sound): which take a tap with a sound
#            out of silence on a still picture (the two games of R14's sync), and the dropouts and clicks of every
#            minute (R14's second criterion: five games)
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t583-2026-11-25/stock-gemcraft.log 2>/dev/null; do sleep 30; done   # after the stock browser's gemcraft (T-583)
echo "$(date '+%F %T') begun: $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/sync --clock --only flash-sync-video-spark,flash-sync-video-h264,flash-sync-app-piano > $D/sync.out 2>&1; tail -1 $D/sync.out
python3 -I tools/device/finger/flash/game-round.py enyo $D/probe --sound --label enyo --only crimson-room,impossible-quiz,bloxorz,desktop-tower-defense,age-of-war,wonderputt,samorost-intro,alien-hominid,helicopter,fancy-pants-1,papas-burgeria,bubble-tanks-2 > $D/probe.out 2>&1; grep -c sound $D/probe.out
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended: $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
echo "exit 0"
