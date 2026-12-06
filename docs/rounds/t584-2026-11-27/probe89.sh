#!/bin/bash
# T-584, probe 89 (2026-12-06): the first writes paced by default under the gate (the daemon hw11 pushed). The plain
# clip eight times in Mochi and Mojo (the start's onset each time), the other clips (reordered as FLV and as straight
# MP4, 30 a second, 720 rows), the pause and seek with no finger, and the video and app sync scripts in the three
# shells. Queued behind probe 88.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' $D/probe88.log 2>/dev/null; do sleep 20; done
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
( cd $D && EXTRA=15 bash gate-round2.sh probe89 440 55 "mochi mojo mochi mojo mochi mojo mochi mojo" > probe89-runs.log 2>&1 )
grep -E '^\[|offsets:|onsets' $D/probe89-runs.log | cut -c1-200
grep -a -h 'phase reads\|moved down\|paced' $D/probe89-*-alsa.txt | sed 's/.*the gate: //' | cut -c1-120 | sort | uniq -c | sort -rn | head -8
for S in 31-main 31-30 31-720 35 32; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe89-s$S --clock --suite $D/suite$S > $D/probe89-s$S.out 2>&1
  grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/probe89-s$S.out | sed 's/ — .*//' | cut -c1-110
  grep -h -o '[0-9]* of [0-9]* events paired: the sound [-0-9.]* ms after its picture at the median, from [-0-9.]* to [-0-9.]*' $D/probe89-s$S/finger-report.md | cut -c1-150
done
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe89-reg --clock --only flash-sync-video-h264,flash-sync-video-spark,flash-sync-app-keys,flash-sync-app-piano,flash-video-controls > $D/probe89-reg.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/probe89-reg.out | sed 's/ — .*//' | cut -c1-110
grep -h 'CHECK FAIL' $D/probe89-reg/finger-*.txt 2>/dev/null | cut -c1-200
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
