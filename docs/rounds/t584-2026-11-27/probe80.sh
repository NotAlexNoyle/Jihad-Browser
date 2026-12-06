#!/bin/bash
# T-584, probe 80 (2026-12-06, 12:30 AM): the daemon pushed with (1) the hand-ins' PHASE read at a start
# (JihadOmxShim.c: which of 0, 3 or 4 chunks of silence more, three windows from 7 s; the floor not asked once it has
# said), (2) the lane's beat with the paint rects at two minutes doubling to ten (it was 30 s then every 40 s, each
# 200 to 380 ms of a movie's frames the slow way, and every script's first tap fell into the first), (3) core 1 held
# for 30 s after a movie comes to be in front and 20 s after anything a finger does in its card. Played:
#   the plain sync clip six times (Mochi and Mojo four of them: the start's silence comes there), the traces on;
#   the keys and the piano with every stage stamped, on the defaults (suite24, suite26: probe77's scripts);
#   the lane's, the sync's and the two-card scripts in the three shells.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
( cd $D && EXTRA=8 bash gate-round2.sh probe80 440 55 "mochi mojo mochi mojo enyo mochi" push > probe80-runs.log 2>&1 )
grep -q '^exit 0' $D/probe80-runs.log || { echo "the first round did not end well"; tail -3 $D/probe80-runs.log; echo "exit 1"; exit 1; }
grep -E '^\[|offsets:|onsets' $D/probe80-runs.log | cut -c1-200
grep -a -h 'phase reads\|moved down' $D/probe80-*-alsa.txt | sed 's/.*the gate: //' | cut -c1-170
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
k=0
for RUN in mochi:24:legs-keys mochi:26:piano-legs enyo:24:legs-keys mojo:24:legs-keys mojo:26:piano-legs mochi:24:legs-keys mochi:26:piano-legs enyo:26:piano-legs mojo:24:legs-keys; do
  SH=${RUN%%:*}; S=${RUN#*:}; ID=${S#*:}; S=${S%%:*}
  k=$((k+1)); R=$D/probe80-tap-$k-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite$S > $R.out 2>&1
  echo "== $k $(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  grep -E 'CHECK FAIL' $R/finger-$SH-$ID.txt 2>/dev/null | cut -c1-200
  printf "grep -a '\\\\[jihad-frame\\\\]\\\\|off the main thread\\\\|plugin lane closed\\\\|plugin lane open\\\\|the next whole frame\\\\|core hold' /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  python3 -I $D/legs.py $R/avsync-$SH-$ID.json $R-frames.txt 1,2,3
  echo "   the lane and the core before the first pen down: $(L=$(grep -n 'pen down on the movie' $R-frames.txt | head -1 | cut -d: -f1); [ -n "$L" ] && sed -n "1,${L}p" $R-frames.txt | grep -a 'plugin lane closed\|whole frame\|core hold' | tail -4 | sed 's/.*\] //' | cut -c1-90 | tr '\n' ';')"
done
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe80-reg --clock --only flash-lane,flash-lane-beside,flash-two-cards,flash-sync-app-keys,flash-sync-app-piano,flash-sync-video-spark,flash-sync-video-h264,flash-video-controls,flash-fullscreen > $D/probe80-reg.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/probe80-reg.out | sed 's/ — .*//' | cut -c1-110
grep -h 'CHECK FAIL' $D/probe80-reg/finger-*.txt 2>/dev/null | cut -c1-200
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
