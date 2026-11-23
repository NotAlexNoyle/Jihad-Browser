#!/bin/bash
# Where a tap's cost lies. Age of War left alone in Enyo (run2: its windows of four taps on the sky show 19 to 24
# frames a second against 28 to 30 in its controls; the stock browser's windows read as its controls). The same
# minute with the four "taps" as clicks put to the daemon itself (`enyo-click`: no touch, no card), and as a finger's
# taps on the system's bar at the top of the screen (`enyo-bar`: a touch that never comes to the card's page).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-idle-2026-11-22
GR="python3 -I tools/device/finger/flash/game-round.py"
until [ -s /tmp/claude-1000/-home-notalexnoyle-eclipse-workspace-Jihad/432ebdfd-41a2-4cee-9727-e7c0fd36d262/scratchpad/wifi/probe.out ]; do sleep 15; done; sleep 20
$GR enyo $D --only age-of-war --games $D/idle-click-games.json --threads --label enyo-click
$GR enyo $D --only age-of-war --games $D/idle-bar-games.json --threads --label enyo-bar
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
