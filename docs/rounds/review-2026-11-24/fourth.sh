#!/bin/bash
# 2026-11-25 01:05. Mojo's flash-crash with its daemon's log (66 MB over the mark with the blocker's look put off:
# what else grows); Mochi's flash-background-card twice more (its clip did not start once); Mochi's reload button
# (the card's JS with the label's fix pushed, chrome-buttons with the keyboard's check in the three shells); then
# T-579: the music player's ten minutes in the three shells and a game's sound (the internet).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/review-2026-11-24; T=docs/rounds/t579-2026-11-25; mkdir -p $T
FR="python3 -I -B tools/device/finger/finger-run.py"
batt() { echo "battery ($1): $(bash build/webos-oe/dev-sh.sh -t 20 tools/device/battery.sh 2>&1 | tr '\n' ' ' | cut -c1-300)"; }
show() { grep -a 'FAIL\|CHECKS' $1/finger-*.txt 2>/dev/null | grep -v daemon-tail | sed "s#$1/finger-##" | cut -c1-300; }
bash tools/device/close-usb-alert.sh 60 | tail -1
batt before
$FR --shells mojo --round $D/mojo3 --clock --only flash-crash > $D/mojo3.out 2>&1; tail -1 $D/mojo3.out
novacom get file:///var/palm/jihad/mojo/daemon-gpu.log 2>/dev/null | grep -a -i 'blocker\|purge\|memory\|jihad-flash\|load done\|update\|cache\|gc\b\|heap' | cut -c1-220 > $D/mojo3-daemon.txt; wc -l < $D/mojo3-daemon.txt
show $D/mojo3
for k in 1 2; do $FR --shells mochi --round $D/mochi-behind$k --clock --only flash-background-card > $D/mochi-behind$k.out 2>&1; tail -1 $D/mochi-behind$k.out; show $D/mochi-behind$k; done
bash build/webos-oe/push-card-js.sh mochi source/JihadBrowser.js > $D/mochi-push.log 2>&1; echo "card push exit $?"; tail -2 $D/mochi-push.log | cut -c1-200
sed -i -E 's/(on device "[^"]*") \{[0-9a-f]+.*$/\1 {the device}/' $D/mochi-push.log
bash tools/device/close-usb-alert.sh 120 | tail -1
$FR --shells mochi,enyo,mojo --round $D/buttons --clock --only chrome-buttons > $D/buttons.out 2>&1; tail -1 $D/buttons.out
show $D/buttons
batt "before T-579"
$FR --shells enyo,mochi,mojo --round $T/music --clock --only flash-app-music-10min > $T/music.out 2>&1; tail -1 $T/music.out
show $T/music
$FR --shells enyo,mochi,mojo --round $T/game-sound --clock --with internet --only flash-game-sound > $T/game-sound.out 2>&1; tail -1 $T/game-sound.out
show $T/game-sound
batt after
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit $?"
