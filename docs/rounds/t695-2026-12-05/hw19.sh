#!/bin/bash
# T-711/T-713/T-697, hw19 (2026-12-06): deploy the handoffs (daemon, its content component, the shells), the overlap's
# fixes (off), the decoded queue of 10 (the platform's prefs), the adapter with them. Then: the 480-row play started 5 s
# after the load against one started with it, three each (Enyo); the eleven links-way scripts in the three shells (the
# redirect responder and the app watcher fixtures); the email menu's copy and logs scripts in Enyo as a regression.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
build/webos-oe/build-adapter-pdk.sh enyo mochi mojo > $D/hw19-adapter-build.log 2>&1; r=$?; echo "$(date '+%F %T') adapter build: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/make-device-bundle.sh > $D/hw19-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/hw19-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/hw19-push.log | cut -c1-120)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-adapter.sh enyo mochi mojo > $D/hw19-adapter-push.log 2>&1; r=$?; echo "$(date '+%F %T') adapter push: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
for V in "enyo source/Browser.js source/BrowserApp.js source/AddressInput.js source/URLSearch.js source/util.js" "mochi source/JihadBrowser.js" "mojo app/assistants/main-assistant.js app/models/jihad-url.js"; do
  build/webos-oe/push-card-js.sh $V > $D/hw19-card-${V%% *}.log 2>&1; r=$?
  echo "$(date '+%F %T') card JS ${V%% *}: exit $r $(grep -a 'PASS\|FAIL' $D/hw19-card-${V%% *}.log | tail -1 | cut -c1-100)"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
for rep in 1 2 3; do
  for id in hw-play-480-late hw-play-480-now; do
    python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/hw19-v$rep --clock --suite $D/suite11 --only $id > $D/hw19-v$rep-$id.out 2>&1
    echo "$id: $(grep -a -o 'frames=[0-9/]*' $D/hw19-v$rep/finger-enyo-$id.txt 2>/dev/null | tail -1)"
  done
done
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round docs/rounds/t714-2026-12-06/m2 --clock --match 'links-way-*' > docs/rounds/t714-2026-12-06/m2.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' docs/rounds/t714-2026-12-06/m2.out | sed 's/ — .*//' | cut -c1-110
grep -h 'CHECK FAIL' docs/rounds/t714-2026-12-06/m2/finger-*.txt 2>/dev/null | cut -c1-200 | head -40
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round docs/rounds/t714-2026-12-06/m3 --clock --only email-menu-copy,email-menu-logs,phone-menu-copy > docs/rounds/t714-2026-12-06/m3.out 2>&1
grep -E '^\[enyo\].*: (pass|fail|known|limit)' docs/rounds/t714-2026-12-06/m3.out | sed 's/ — .*//' | cut -c1-110
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
