#!/bin/bash
# gemcraft's new play (a gem made and dragged to a tower: the game battles for the minute) runs 12-14 changed pictures a
# second in the three shells against a bar of 27 (nine tenths of 30 authored: the stock browser's stored minute was
# 0, its old play never left the menu). R3's bar wants the stock browser's own minute of the same play: played here on
# the stock browser under its test app id (stock-bench.sh), twice. After after-rerun.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t583-2026-11-25
until grep -q '^exit' $D/after-rerun.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
bash tools/device/finger/flash/stock-bench.sh up > $D/stock-up.log 2>&1; echo "up: exit $? $(tail -1 $D/stock-up.log | cut -c1-120)"
python3 -I tools/device/finger/flash/game-round.py stock $D/stock --winshots --label stock1 --only gemcraft > $D/stock-gemcraft.out 2>&1; tail -1 $D/stock-gemcraft.out | cut -c1-200
python3 -I tools/device/finger/flash/game-round.py stock $D/stock --label stock2 --only gemcraft >> $D/stock-gemcraft.out 2>&1; tail -1 $D/stock-gemcraft.out | cut -c1-200
python3 -I tools/device/finger/flash/game-sheets.py $D/stock --label stock1 --prune > /dev/null 2>&1
bash tools/device/finger/flash/stock-bench.sh down > $D/stock-down.log 2>&1; echo "down: exit $? $(tail -1 $D/stock-down.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
