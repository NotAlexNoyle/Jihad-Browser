#!/bin/bash
# T-714, m10 (2026-12-07): the daemon with the view's restore fixed (m9: the card's echo of the reset, a scroll to 0,0,
# was taken for the person's move and the view was left at the top) deployed with the adapter; then links-guard-view and
# links-guard-rate (the page's refresh loop bound 2.9 s: at 2.2 s the device's loads launched nothing) in the three
# shells, and links-guard-long in Mochi (m8: its page never read ready, once).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/t714-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
build/webos-oe/build-adapter-pdk.sh enyo mochi mojo > $R/m10-adapter-build.log 2>&1; r=$?; echo "$(date '+%F %T') adapter build: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/make-device-bundle.sh > $R/m10-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $R/m10-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $R/m10-push.log | cut -c1-90)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-adapter.sh enyo mochi mojo > $R/m10-adapter-push.log 2>&1; r=$?; echo "$(date '+%F %T') adapter push: exit $r"
bash tools/device/close-usb-alert.sh 60 | tail -1
for sh in enyo mochi mojo; do
  python3 -I -B tools/device/finger/finger-run.py --shells $sh --round $R/m10 --clock --only links-guard-view,links-guard-rate > $R/m10-$sh.out 2>&1
  grep -E "^\[$sh\].*: (pass|fail|known|limit)" $R/m10-$sh.out | sed 's/ — .*//' | cut -c1-110
  grep -h 'CHECK FAIL' $R/m10/finger-$sh-*.txt 2>/dev/null | cut -c1-180 | head -12
done
python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $R/m10 --clock --only links-guard-long > $R/m10-long.out 2>&1
grep -E "^\[mochi\].*: (pass|fail|known|limit)" $R/m10-long.out | sed 's/ — .*//' | cut -c1-110
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
