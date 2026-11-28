#!/bin/bash
# bj4 (2026-11-28): bj3 again with Back to Game added to the play (the upsell after Play Again held the windows), into
# base4/. Queued after review-2026-11-28/behind.sh.
# T-702: bejeweled-2's new play (Play Again first in each window: 859a2ff8), a minute in each shell and in the stock
# browser, each window pictured, into base/ as <label>.json: read from its sheets, then folded into the baseline with
# flash-baseline.py --from docs/rounds/t702-2026-11-27/base --only bejeweled-2. Queued after review-2026-11-28 swap-why.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t702-2026-11-27
until grep -q "^exit" docs/rounds/review-2026-11-28/behind.log 2>/dev/null; do sleep 30; done
bat() { bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun battery: $(bat)"
for s in enyo mochi mojo; do
  python3 -I tools/device/finger/flash/game-round.py $s $D/base4 --winshots --label $s --only bejeweled-2 > $D/base4-$s.out 2>&1; echo "$s: $(tail -1 $D/base4-$s.out | cut -c1-200)"
done
bash tools/device/finger/flash/stock-bench.sh up > $D/stock-up-4.log 2>&1; echo "up: exit $?"
python3 -I tools/device/finger/flash/game-round.py stock $D/base4 --winshots --label stock --only bejeweled-2 > $D/base4-stock.out 2>&1; echo "stock: $(tail -1 $D/base4-stock.out | cut -c1-200)"
bash tools/device/finger/flash/stock-bench.sh down > $D/stock-down-4.log 2>&1; echo "down: exit $?"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended battery: $(bat)"
echo "exit 0"
