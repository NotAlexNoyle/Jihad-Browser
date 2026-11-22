#!/bin/bash
# T-576, the drag and hold games read again (2026-11-21, engine 0127). The rest of the round stands as read on
# 2026-11-19/20 (docs/rounds/t576-games-2026-11-19: nothing those minutes depend on has changed since), so its results
# are copied here and these games' minutes replace theirs:
#   stock.json   the four drag games on a page that cannot be zoomed and does not scroll (flash-serve.py ?fit=1:
#                isis's adapter hands the pen's press, moves and release to such a page, so a drag may reach the movie
#                in the stock browser, which has no gesture lock and until now panned its page and stayed on a menu)
#   soft.json, enyo.json, mochi.json, mojo.json   the six drag and hold games with the gesture lock taken by one tap
#                and no system keyboard up (game-round.py raised it for every locked game until 2026-11-21)
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-games-2026-11-21; O=docs/rounds/t576-games-2026-11-19
GR="python3 -I tools/device/finger/flash/game-round.py"
G=fantastic-contraption,helicopter,indestructo-copter,paper-airplane,raft-wars,ragdoll-cannon-2
batt() { bash build/webos-oe/dev-sh.sh -t 30 $D/batt.sh 2>&1 | tail -1; }
for f in stock soft enyo mochi mojo enyo-hw mochi-hw mojo-hw; do [ -f $D/$f.json ] || cp $O/$f.json $D/$f.json; done
echo "== $(date) stock, the drag games on the page that cannot be zoomed; $(batt)"
bash tools/device/finger/flash/stock-bench.sh up 2>&1 | tail -2
JIHAD_GAME_QUERY="?fit=1" $GR stock $D --only raft-wars,ragdoll-cannon-2,paper-airplane,fantastic-contraption --steps --winshots
bash tools/device/finger/flash/stock-bench.sh down 2>&1 | tail -2
echo "== $(date) soft; $(batt)"
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank JIHAD_GPU_COMPOSITOR=0 2>&1 | tail -2
$GR enyo $D --only $G --label soft
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -2
for sh in enyo mochi mojo; do echo "== $(date) $sh; $(batt)"; $GR $sh $D --only $G --winshots; done
python3 -I tools/device/finger/flash/game-report.py $D > $D/report.md
echo "== $(date) done: $(tail -1 $D/report.md); $(batt)"
bash tools/device/close-usb-alert.sh 60
