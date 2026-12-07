#!/bin/bash
# T-697, yt12 (2026-12-07): YouTube's starting quality written as 480 rows when none is kept (jihadWebCompat.js YT_LITE;
# yt11: in landscape full screen "large" was offered and "medium" picked). Deployed (the bundle, the adapter with it);
# youtube-no-next (Enyo), the inline player's levels and pick (yt-quality-why), then landscape full screen twice
# (yt-land-480, a 3:33 video, 60 s of frames).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t697-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
build/webos-oe/make-device-bundle.sh > $D/yt12-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/yt12-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/yt12-push.log | cut -c1-90)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-adapter.sh enyo mochi mojo > $D/yt12-adapter-push.log 2>&1; r=$?; echo "$(date '+%F %T') adapter push: exit $r"
bash tools/device/close-usb-alert.sh 60 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/yt12-nonext --clock --with internet --only youtube-no-next > $D/yt12-nonext.out 2>&1
grep -a -E '^\[enyo\].*: (pass|fail)' $D/yt12-nonext.out | sed 's/ — .*//' | cut -c1-100
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/yt12-why --clock --with internet --suite $D/suite12 --only yt-quality-why > $D/yt12-why.out 2>&1
grep -a 'probe \(levels\|device\)' $D/yt12-why/finger-enyo-yt-quality-why.txt | cut -c1-300
for k in 1 2; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/yt12-$k --clock --with internet --suite $D/suite12 --only yt-land-480 > $D/yt12-$k.out 2>&1
  grep -a -E '^\[enyo\].*: (pass|fail)' $D/yt12-$k.out | sed 's/ — .*//' | cut -c1-100
  grep -a 'probe \(levels\|levels2\|frames0\|frames60\)' $D/yt12-$k/finger-enyo-yt-land-480.txt | cut -c1-300
done
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
