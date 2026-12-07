#!/bin/bash
# T-711..T-714, m4 (2026-12-07): after the bench's reboot. Deploy T-712 (the daemon, its content component, the adapter
# with it, the three shells' card JS), then the eleven links-way scripts in Enyo, Mochi and Mojo (the app watcher fixed:
# a pipe, no mkfifo on the device), the menus' regression (Enyo), then T-697's YouTube round (yt1).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/t714-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
build/webos-oe/build-adapter-pdk.sh enyo mochi mojo > $R/m4-adapter-build.log 2>&1; r=$?; echo "$(date '+%F %T') adapter build: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/make-device-bundle.sh > $R/m4-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $R/m4-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $R/m4-push.log | cut -c1-100)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-adapter.sh enyo mochi mojo > $R/m4-adapter-push.log 2>&1; r=$?; echo "$(date '+%F %T') adapter push: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
for V in "enyo source/Browser.js source/BrowserApp.js source/AddressInput.js source/URLSearch.js source/util.js" "mochi source/JihadBrowser.js source/JihadWebView.js" "mojo app/assistants/main-assistant.js app/models/jihad-url.js"; do
  build/webos-oe/push-card-js.sh $V > $R/m4-card-${V%% *}.log 2>&1; r=$?
  echo "$(date '+%F %T') card JS ${V%% *}: exit $r $(grep -a 'PASS\|FAIL' $R/m4-card-${V%% *}.log | tail -1 | cut -c1-90)"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
for sh in enyo mochi mojo; do
  python3 -I -B tools/device/finger/finger-run.py --shells $sh --round $R/m4 --clock --match 'links-way-*' > $R/m4-$sh.out 2>&1
  grep -E "^\[$sh\].*: (pass|fail|known|limit)" $R/m4-$sh.out | sed 's/ — .*//' | cut -c1-110
  grep -h 'CHECK FAIL' $R/m4/finger-$sh-*.txt 2>/dev/null | cut -c1-180 | head -20
  echo "$(date '+%F %T') $sh done $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
done
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R/m3 --clock --only email-menu-copy,email-menu-logs,phone-menu-copy > $R/m3.out 2>&1
grep -E '^\[enyo\].*: (pass|fail|known|limit)' $R/m3.out | sed 's/ — .*//' | cut -c1-110
bash docs/rounds/t697-2026-12-06/yt1.sh > docs/rounds/t697-2026-12-06/yt1.log 2>&1
tail -14 docs/rounds/t697-2026-12-06/yt1.log
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
