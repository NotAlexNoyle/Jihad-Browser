#!/bin/bash
# The whole round's two fails after rerun-b, both Enyo, both passing in Mochi and Mojo and on Enyo in rerun-a:
# indestructo-copter's spacing (p90 108 ms for a bound of 103) and achievement-unlocked-hw's minute against the stored
# middle (14.8 for 17.4). Each played twice more on Enyo, merged into whole/ (its last run stands in the table).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t583-2026-11-25
until grep -q '^exit' $D/stock-gemcraft.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
for k in 1 2; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/whole --merge --clock --with internet --only flash-title-indestructo-copter,flash-title-achievement-unlocked-hw > $D/rerun-c$k.out 2>&1
  echo "$(date '+%F %T') pass $k: $(grep -E '^\[enyo\].*: (pass|fail|known|limit)' $D/rerun-c$k.out | sed 's/ (.*//' | tr '\n' ' ')"
done
python3 -I tools/host/flash-table.py $D/whole 2>&1 | tail -1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
