#!/bin/bash
# T-580's last reading again, then the review's fixes (2026-11-24 evening). run7.sh's twenty cycles passed in eight of
# nine runs; the ninth, Mojo's game, lost only its memory reading to the tool (a forked child taken for the daemon,
# fixed in fl_daemon_pid): that one script again, on the build the other eight ran on, BEFORE the new build is pushed.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t580-2026-11-24
python3 -I -B tools/device/finger/finger-run.py --shells mojo --round $D/final-cycles3 --clock --only flash-life-cycles-game > $D/final-cycles3.out 2>&1; tail -1 $D/final-cycles3.out
grep -a 'FAIL\|CHECKS\|rss-within\|marked' $D/final-cycles3/finger-*.txt | grep -v daemon-tail | sed "s#$D/final-cycles3/finger-##" | cut -c1-300
echo "== the review's verify.sh"
bash docs/rounds/review-2026-11-24/verify.sh
