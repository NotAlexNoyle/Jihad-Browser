#!/bin/bash
# The stock browser's minute of the same three games with the screen's counts in every control and window (CNT):
# is our deficit there with nothing touched too, or under input alone?
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-account-2026-11-22
until grep -q '^exit' docs/rounds/t576-scripts-2026-11-22/x3.log 2>/dev/null; do sleep 20; done
bash tools/device/finger/flash/stock-bench.sh up 2>&1 | tail -1
python3 -I tools/device/finger/flash/game-round.py stock $D --only raft-wars,age-of-war,effing-meteors --threads --label stock1
bash tools/device/finger/flash/stock-bench.sh down 2>&1 | tail -1
python3 -I tools/device/finger/flash/game-round.py enyo $D --only raft-wars,age-of-war,effing-meteors --threads --label acct2
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
