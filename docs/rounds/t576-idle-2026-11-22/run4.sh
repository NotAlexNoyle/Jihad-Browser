#!/bin/bash
# A touch costs our player frames wherever it lands (run3: taps on the system's bar took 14 % of a window, taps on the
# page 25 %, clicks put to the daemon 6 %; the stock browser's windows 5 %). The stock player runs at nice 0 beside
# LunaSysMgr's main thread (nice 5, held to core 1), ours at nice 5: when a touch gives LunaSysMgr work, the stock
# player keeps three quarters of the core and ours half. The same minutes with the player's threads at nice 0
# (JIHAD_PLAYER_NICE=0): the sky's taps, the bar's taps, and then the three games as they are played.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-idle-2026-11-22
GR="python3 -I tools/device/finger/flash/game-round.py"
JIHAD_PLAYER_NICE=0 $GR enyo $D --only age-of-war --games $D/idle-games.json --threads --label nice0-sky
JIHAD_PLAYER_NICE=0 $GR enyo $D --only age-of-war --games $D/idle-bar-games.json --threads --label nice0-bar
JIHAD_PLAYER_NICE=0 $GR enyo $D --only raft-wars,age-of-war,effing-meteors --threads --label nice0-play
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
