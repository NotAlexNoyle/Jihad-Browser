#!/bin/bash
# T-702: bejeweled-2 is the arcade's Action build. CLASSIC and BUY NOW are placed as a character the movie does not define;
# ACTION is the only button. The play now taps ACTION, then the tutorial's skip. First a minute with each window's
# picture on Enyo (the play judged from its pictures), then the title's script in the three shells, then the stock
# browser's minute of the new play (its stored minute was of the old play: the menu).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t702-2026-11-27
until grep -q '^exit' docs/rounds/t584-2026-11-27/twoshells-ab4.log 2>/dev/null; do sleep 30; done   # after the A/B inserted 2026-11-28 01:20
echo "$(date '+%F %T') begun"
python3 -I tools/device/finger/flash/game-round.py enyo $D/plays --winshots --label bj --only bejeweled-2 > $D/plays.out 2>&1; tail -1 $D/plays.out | cut -c1-200
python3 -I -B tools/device/finger/finger-run.py --round $D/whole --clock --with internet --only flash-title-bejeweled-2 > $D/whole.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/whole.out | cut -c1-300
bash tools/device/finger/flash/stock-bench.sh up > $D/stock-up.log 2>&1; echo "up: exit $?"
python3 -I tools/device/finger/flash/game-round.py stock $D/stock --winshots --label stock1 --only bejeweled-2 > $D/stock.out 2>&1; tail -1 $D/stock.out | cut -c1-200
bash tools/device/finger/flash/stock-bench.sh down > $D/stock-down.log 2>&1; echo "down: exit $?"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
