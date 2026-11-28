#!/bin/bash
# gemcraft in the stock browser with each window's picture (stock-gemcraft.sh's two minutes: the first black after
# Play!, the second 21.6 a second over a minute that ends on DEFEAT, its first windows 11.6 to 14.6 like ours and its
# last 25 to 27, no window's picture kept). Two minutes, both with --winshots: which windows are the battle.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t583-2026-11-25
until grep -q '^exit' docs/rounds/t584-2026-11-27/twoshells-ab3.log 2>/dev/null; do sleep 30; done   # after the A/B inserted 2026-11-28 01:05
echo "$(date '+%F %T') begun"
bash tools/device/finger/flash/stock-bench.sh up > $D/stock-up-b.log 2>&1; echo "up: exit $? $(tail -1 $D/stock-up-b.log | cut -c1-120)"
for k in 3 4; do
  python3 -I tools/device/finger/flash/game-round.py stock $D/stock --winshots --label stock$k --only gemcraft >> $D/stock-gemcraft-b.out 2>&1; tail -1 $D/stock-gemcraft-b.out | cut -c1-200
done
bash tools/device/finger/flash/stock-bench.sh down > $D/stock-down-b.log 2>&1; echo "down: exit $? $(tail -1 $D/stock-down-b.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
