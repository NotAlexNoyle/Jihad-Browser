#!/bin/bash
# T-682..T-684: the offer's sheet and key pictured again in the three shells, now that the offer reaches its card
# (c66cf108, pushed by scripts2.sh; the first probe found every offer untold). The card JS is the first probe's.
# Queued after docs/rounds/t584-2026-11-27/delay-ab.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' docs/rounds/t584-2026-11-27/delay-ab.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --suite $D/suite --round $D/probe2 --clock --only login-offer-probe > $D/probe2.out 2>&1; tail -1 $D/probe2.out
grep -h -E 'WAIT ok|FAIL' $D/probe2/finger-*-login-offer-probe.txt 2>/dev/null | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
