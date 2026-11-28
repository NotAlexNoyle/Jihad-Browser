#!/bin/bash
# T-704: plants-vs-zombies never drew (white) in any shell or the stock browser. The corpus server's log has it asking for
# its runtime library beside its page (/title/textLayout_2.0.0.232.swz, after Adobe's copy). The server now serves the
# library from the corpus (flash-serve.py, restarted here between jobs); the title played once on Enyo, its pictures kept.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t704-2026-11-27
until grep -q '^exit' docs/rounds/t584-2026-11-27/twoshells-ab.log 2>/dev/null; do sleep 30; done   # after the A/B inserted 2026-11-28 01:00
echo "$(date '+%F %T') begun"
old=$(ss -ltnp 2>/dev/null | grep ':8097 ' | sed -n 's/.*pid=\([0-9]*\).*/\1/p' | head -1)
[ -n "$old" ] && kill "$old" && sleep 1
(cd tools/host && setsid nohup python3 -I ./flash-serve.py >> /tmp/jihad-flash-serve.log 2>&1 < /dev/null &)
sleep 2; echo "server: was $old, now $(ss -ltnp 2>/dev/null | grep ':8097 ' | sed -n 's/.*pid=\([0-9]*\).*/\1/p')"
echo "--- $(date '+%F %T') pvz" >> /tmp/jihad-flash-serve.log
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/pvz --clock --with internet --only flash-title-plants-vs-zombies > $D/pvz.out 2>&1
grep -E '^\[enyo\].*: (pass|fail|known|limit)' $D/pvz.out | cut -c1-300
sed -n '/--- .* pvz/,$p' /tmp/jihad-flash-serve.log | tail -8
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
