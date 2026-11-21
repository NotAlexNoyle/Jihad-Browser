#!/bin/bash
# T-576, QWOP's player memory on the job's daemon (it grew 35 -> 65 MB in the 15-minute soak of 2026-11-21,
# docs/rounds/t576-soaks-2026-11-21b, and stayed flat in the 10 minutes on a hand-started daemon with the mmap shim,
# docs/rounds/t576-qwop-2026-11-21): which of the two differences it is. Five minutes each (30 windows):
#   hand.json   a hand-started Enyo daemon (daemon-start.sh), no shim
#   job.json    the job's daemon
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-qwop-2026-11-21b
echo "== $(date) hand daemon, no shim"
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank 2>&1 | tail -2
python3 -I tools/device/finger/flash/game-round.py enyo $D --only qwop --seconds 150 --smaps --label hand
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -2
echo "== $(date) the job's daemon"
python3 -I tools/device/finger/flash/game-round.py enyo $D --only qwop --seconds 150 --smaps --label job
bash tools/device/close-usb-alert.sh 60
echo "== $(date) done"
