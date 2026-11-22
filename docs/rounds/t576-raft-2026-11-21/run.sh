#!/bin/bash
# T-576 (2026-11-21, engine 0127): Raft Wars, the widest gap left against the stock browser in play (10 a second
# against 16), with each thread's CPU read over every window (game-round.py --threads, no program-counter sampler):
#   stock-threads   the stock browser on the page that cannot be zoomed (?fit=1), where its drag reaches the movie
#   enyo-threads    Enyo as shipped
#   enyo-pin        Enyo, the player's main thread held to core 1 and every thread of the daemon to core 0
#                   (JIHAD_PIN="2 1"; the masks are put back at the script's end)
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-raft-2026-11-21
GR="python3 -I tools/device/finger/flash/game-round.py"
export JIHAD_NO_PC=1
echo "== $(date) stock"
bash tools/device/finger/flash/stock-bench.sh up 2>&1 | tail -2
JIHAD_GAME_QUERY="?fit=1" $GR stock $D --only raft-wars --threads --winshots --label stock-threads
# while the stock bench is up: Fantastic Contraption on its fixed script, for the games round (the plain page: on
# ?fit=1 the stock browser never drew it, docs/rounds/t576-games-2026-11-21/stock-fantastic-contraption-first.jpg)
$GR stock docs/rounds/t576-games-2026-11-21 --only fantastic-contraption --steps --winshots
bash tools/device/finger/flash/stock-bench.sh down 2>&1 | tail -2
echo "== $(date) enyo"
$GR enyo $D --only raft-wars --threads --winshots --label enyo-threads
echo "== $(date) enyo, pinned"
JIHAD_PIN="2 1" $GR enyo $D --only raft-wars --threads --winshots --label enyo-pin
python3 -I tools/device/finger/flash/game-report.py docs/rounds/t576-games-2026-11-21 > docs/rounds/t576-games-2026-11-21/report.md
echo "== $(date) done"
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
