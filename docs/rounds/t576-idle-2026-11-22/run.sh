#!/bin/bash
# T-576: is the gap to the stock browser in play, or in the player's own pace? Age of War started as ever and then left
# alone (the minute's taps fall on the sky, where the game has nothing): the battle goes on by itself. The stock
# browser and Enyo, the thread sampler on.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-idle-2026-11-22
GR="python3 -I tools/device/finger/flash/game-round.py"
echo "== $(date) enyo"; $GR enyo $D --only age-of-war --games $D/idle-games.json --threads --winshots --label enyo-idle
echo "== $(date) stock"
bash tools/device/finger/flash/stock-bench.sh up 2>&1 | tail -2
$GR stock $D --only age-of-war --games $D/idle-games.json --threads --winshots --label stock-idle
bash tools/device/finger/flash/stock-bench.sh down 2>&1 | tail -2
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
