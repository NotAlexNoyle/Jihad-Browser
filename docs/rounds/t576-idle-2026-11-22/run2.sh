#!/bin/bash
# Age of War left alone again in Enyo, now with the screen's counts in every control and window (CNT): do four taps
# on the sky, where the game has nothing, cost its windows frames against its own controls? (The stock browser's
# windows read as its controls did: 26.8, 26.4, 24.0 against 25.6, 27.6, 28.6.) Twice.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-idle-2026-11-22
until grep -q '^exit' docs/rounds/t576-scripts-2026-11-22/x6.log 2>/dev/null; do sleep 20; done
for n in 2 3; do python3 -I tools/device/finger/flash/game-round.py enyo $D --only age-of-war --games $D/idle-games.json --threads --label enyo-idle$n; done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
