#!/bin/bash
# T-584, reg1 (2026-12-05): the pictures' gate ON BY DEFAULT (no switch file on the device, no trace): the Flash video,
# sync, sound, lane and crash scripts of the suite in the three shells. Queued behind probe75. The build of this tree
# bundled and pushed first; the battery read before and after.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
until grep -q "^exit" $D/probe75.log 2>/dev/null; do sleep 15; done
T=$(mktemp -d)
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
printf 'ls /media/internal/.jihad-flash-* 2>/dev/null | wc -l\n' > $T/pre.sh
echo "switch files on the device: $($DS -t 20 $T/pre.sh 2>&1 | grep -v '^novacom' | tail -1)"
echo "$(date '+%F %T') started $(bat)"
build/webos-oe/make-device-bundle.sh > $D/reg1-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/reg1-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/reg1-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
IDS=flash-sync-video-h264,flash-sync-video-spark,flash-video-h264-240,flash-video-h264-360,flash-video-h264-480,flash-video-h264-mp4,flash-video-bbb-512kb,flash-video-flowplayer,flash-video-mediaelement,flash-video-real-jwplayer,flash-video-real-getty,flash-video-real-camtasia,flash-video-slow,flash-video-spark-240,flash-video-vp6-176,flash-video-controls,flash-sound-close,flash-fullscreen,flash-crash,flash-lane,flash-sync-app-keys,flash-sync-app-piano
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/reg1 --clock --only $IDS > $D/reg1.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail)' $D/reg1.out | sed 's/ — .*//' | cut -c1-90
tail -1 $D/reg1.out | cut -c1-200
for SH in enyo mochi mojo; do
  printf "grep -a 'jihad-omx' /var/palm/jihad/$SH/daemon-gpu.log | tail -n 6\n" > $T/al.sh
  echo "== $SH, the gate's last words:"; $DS -t 60 $T/al.sh 2>&1 | grep -v '^novacom' | cut -c1-300
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
