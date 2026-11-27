#!/bin/bash
# T-687 on the device: the daemon's getImageInfoAtPoint and saveImageAtPoint (the daemon the T-679 run pushes is the tree's
# of 2026-11-27 15:05 and carries them: push-engine-update.sh takes the CURRENT out-arm daemon). image-menu-daemon in the
# three shells. After the T-686 probe.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t687-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/probe.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/runs --clock --only image-menu-daemon > $D/runs.out 2>&1; tail -1 $D/runs.out
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
