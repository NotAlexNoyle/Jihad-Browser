#!/bin/bash
# After p3: paper-airplane's throws came every other window and the windows between sat on the title (PLAY AGAIN
# at a window's middle, nothing after it). Tried: PLAY AGAIN first, the throw right after it, in every window.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t583-2026-11-25/plays
while ps -eo args | grep -q '[r]eview-2026-11-27/adapter.sh\|[t]700-2026-11-27/diag.sh'; do sleep 30; done
echo "$(date '+%F %T') begun"
python3 -I tools/device/finger/flash/game-round.py enyo $D --games $D/p4-games.json --winshots --label p4w --only paper-airplane
python3 -I tools/device/finger/flash/game-sheets.py $D --label p4w --prune > /dev/null
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
