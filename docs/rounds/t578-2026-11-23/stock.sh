#!/bin/bash
# T-578: the clips' bars rest on three stock runs (docs/rounds/t578-2026-11-17/: stock-video.json, stock-run2,
# stock-run3), whose spread is wide. Two more runs of video-round.py in the stock browser make five; bars.py then
# reads the five and prints each clip's bar (90 % of the lower of the authored rate and the median of the five).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t578-2026-11-23
bash tools/device/finger/flash/stock-bench.sh up 2>&1 | tail -1
for n in 4 5; do
  echo "== $(date) stock run $n"
  python3 -I -B tools/device/finger/flash/video-round.py stock $D/stock-run$n
done
bash tools/device/finger/flash/stock-bench.sh down 2>&1 | tail -1
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
