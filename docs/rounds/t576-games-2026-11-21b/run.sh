#!/bin/bash
# T-576, the games round on engine 0128 and the daemon of 2026-11-21 evening (the plugin lane's whole-frame beat backs
# off while the page stands still; a press on a movie no longer starts the page's selection drag), with the scripts
# rewritten that day from the windows' pictures (docs/rounds/t576-windows-2026-11-21). Every game that is not a
# recorded limit, in the three shells, each window's numbers and the lane's line kept (json "wins", "lane").
#   stock.json  docs/rounds/t576-games-2026-11-21's (the drag games on the page that cannot be zoomed), GemCraft again
#               (its script's start changed)
#   soft.json   the same round's, the games whose scripts changed and the drag games again
#   <shell>-hw  the keys games on the emulated hardware keyboard; <shell>: every game as a person without one plays it
# The limits' entries are the earlier round's, copied.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-games-2026-11-21b; O=docs/rounds/t576-games-2026-11-21
F=tools/device/finger/suite/fixtures/kernel-kbd.sh
GR="python3 -I tools/device/finger/flash/game-round.py"
ALL=achievement-unlocked,age-of-war,alien-hominid,bloons-td-5,bloxorz,bubble-tanks-2,crimson-room,desktop-tower-defense,effing-meteors,fancy-pants-1,fantastic-contraption,fireboy-watergirl,flight-of-the-hamsters,gemcraft,happy-wheels-demo,helicopter,hobo-2,impossible-quiz,indestructo-copter,motherload,papas-burgeria,paper-airplane,qwop,raft-wars,ragdoll-cannon-2,red-ball-4-v3,robot-unicorn-attack,sas-zombie-assault,super-mario-flash,wonderputt
KEYS=achievement-unlocked,alien-hominid,bloxorz,bubble-tanks-2,fancy-pants-1,fireboy-watergirl,happy-wheels-demo,hobo-2,motherload,qwop,red-ball-4-v3,robot-unicorn-attack,sas-zombie-assault,super-mario-flash
SOFT=qwop,sas-zombie-assault,happy-wheels-demo,fancy-pants-1,red-ball-4-v3,bloons-td-5,fantastic-contraption,paper-airplane,raft-wars,ragdoll-cannon-2
batt() { bash build/webos-oe/dev-sh.sh -t 30 $O/batt.sh 2>&1 | tail -1; }
for f in stock soft enyo mochi mojo enyo-hw mochi-hw mojo-hw; do [ -f $D/$f.json ] || cp $O/$f.json $D/$f.json; done
echo "== $(date) stock, GemCraft; $(batt)"
bash tools/device/finger/flash/stock-bench.sh up 2>&1 | tail -2
$GR stock $D --only gemcraft
bash tools/device/finger/flash/stock-bench.sh down 2>&1 | tail -2
echo "== $(date) kernel keyboard up"; bash $F up enyo
echo "== $(date) soft; $(batt)"
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_GPU_COMPOSITOR=0 2>&1 | tail -2
JIHAD_KERNEL_KEYS=1 $GR enyo $D --only $SOFT --label soft
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -2
for sh in enyo mochi mojo; do echo "== $(date) $sh-hw; $(batt)"; JIHAD_KERNEL_KEYS=1 $GR $sh $D --only $KEYS --label $sh-hw; done
echo "== $(date) kernel keyboard down"; bash $F down enyo
for sh in enyo mochi mojo; do echo "== $(date) $sh; $(batt)"; $GR $sh $D --only $ALL --winshots; python3 -I tools/device/finger/flash/game-sheets.py $D --label $sh --prune > /dev/null; done
python3 -I tools/device/finger/flash/game-report.py $D > $D/report.md
echo "== $(date) done: $(tail -1 $D/report.md); $(batt)"
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
