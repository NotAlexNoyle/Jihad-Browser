#!/bin/bash
# T-705: samorost-intro with its scenes in the corpus (served beside the page by flash-serve.py's asset fallback, the
# server restarted by t704's pvz.sh). A minute with each window's picture on Enyo (does lyzar1.swf come after the
# intro, does the play's tapping reach it), then the script in the three shells.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t705-2026-11-27
until grep -q '^exit' docs/rounds/t594-2026-11-27/probe.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
echo "--- $(date '+%F %T') samorost" >> /tmp/jihad-flash-serve.log
python3 -I tools/device/finger/flash/game-round.py enyo $D/plays --winshots --label s1 --only samorost-intro > $D/plays.out 2>&1; tail -1 $D/plays.out | cut -c1-200
python3 -I -B tools/device/finger/finger-run.py --round $D/whole --clock --with internet --only flash-title-samorost-intro > $D/whole.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/whole.out | cut -c1-300
sed -n '/--- .* samorost/,$p' /tmp/jihad-flash-serve.log | grep MISS | sort | uniq -c | head
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
