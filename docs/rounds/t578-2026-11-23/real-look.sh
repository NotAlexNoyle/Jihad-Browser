#!/bin/bash
# T-578, R8's real pages: a first look in Enyo at four live pages that still play a video through a Flash player
# (found 2026-11-23 by fetching: the page, its player and its video all served): how each starts and where its controls
# are, by pictures (real-look/*.test), before a script with a verdict is written for any.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t578-2026-11-23/real-look
python3 -I -B tools/device/finger/finger-run.py --shells enyo --suite $D --round $D/enyo --with internet 2>&1 | tail -1
grep -a 'CHECK\|WAIT' $D/enyo/finger-enyo-look-*.txt | cut -c1-260
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
