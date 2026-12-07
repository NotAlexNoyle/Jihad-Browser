#!/bin/bash
# T-696, hw22 (2026-12-07): the Hardware video decoding row deployed (the bundle: the settings page and the platform's
# prefs; the adapter with it), then settings-hwvideo-row in the three shells (the row off: no decoder made; on: one made).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
build/webos-oe/make-device-bundle.sh > $D/hw22-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/hw22-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/hw22-push.log | cut -c1-90)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-adapter.sh enyo mochi mojo > $D/hw22-adapter-push.log 2>&1; r=$?; echo "$(date '+%F %T') adapter push: exit $r"
bash tools/device/close-usb-alert.sh 60 | tail -1
for sh in enyo mochi mojo; do
  python3 -I -B tools/device/finger/finger-run.py --shells $sh --round $D/hw22 --clock --only settings-hwvideo-row > $D/hw22-$sh.out 2>&1
  grep -a -E "^\[$sh\].*: (pass|fail)" $D/hw22-$sh.out | sed 's/ — .*//' | cut -c1-100
  grep -h 'CHECK FAIL' $D/hw22/finger-$sh-*.txt 2>/dev/null | cut -c1-170 | head -6
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
