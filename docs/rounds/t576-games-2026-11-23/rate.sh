#!/bin/bash
# T-576: run.sh's minutes have a picture after every window, which costs a game frames (Age of War 14.2 a second
# there, 16.8 and 17.6 without pictures the same afternoon: docs/rounds/t576-count-2026-11-22, play6, play7), and
# the stock browser's entries of these games are of several days and both ways. The rate like for like: the five
# games judged against the stock browser's rate, with no pictures, in the stock browser and in the three shells,
# one after the other. cp keeps run.sh's entries (the sheets' numbers) as <shell>-pictures.json.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-games-2026-11-23
GR="python3 -I -B tools/device/finger/flash/game-round.py"
LIST=age-of-war,raft-wars,effing-meteors,indestructo-copter,paper-airplane
for f in stock enyo mochi mojo; do cp $D/$f.json $D/$f-pictures.json; done
echo "== $(date) stock"; bash tools/device/finger/flash/stock-bench.sh up 2>&1 | tail -1
$GR stock $D --only $LIST,desktop-tower-defense
bash tools/device/finger/flash/stock-bench.sh down 2>&1 | tail -1
for sh in enyo mochi mojo; do echo "== $(date) $sh"; $GR $sh $D --only $LIST; done
python3 -I -B tools/device/finger/flash/game-report.py $D > $D/report.md
echo "== $(date) done: $(tail -1 $D/report.md)"
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
