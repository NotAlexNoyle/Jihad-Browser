#!/bin/bash
# T-584, probe 81 (2026-12-06, 2 AM): (1) the gate with 15 output buffers more where it had 8 (JihadOmxShim.c: probe80's
# single events 118 to 144 ms after their pictures were pictures "sent early for want of buffers", 20 to 534 of 716 a
# run); (2) the first key's way out of the card in Mojo (65 and 86 ms where 21 is usual): the keys with one tap on the
# page under the movie first (suite34), beside the plain script; (3) the sync scripts in the three shells.
# Waits for the decoder module's round (t695 hw1) to end: one device round at a time.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' docs/rounds/t695-2026-12-05/hw1.log 2>/dev/null; do sleep 20; done
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
( cd $D && EXTRA=15 bash gate-round2.sh probe81 440 55 "mochi mojo mochi mojo enyo mochi" push > probe81-runs.log 2>&1 )
grep -q '^exit 0' $D/probe81-runs.log || { echo "the first round did not end well"; tail -3 $D/probe81-runs.log; echo "exit 1"; exit 1; }
grep -E '^\[|offsets:|onsets' $D/probe81-runs.log | cut -c1-200
grep -a -h 'phase reads\|moved down\|pictures at their moment' $D/probe81-*-alsa.txt | sed 's/.*the gate: //' | cut -c1-170
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
k=0
for RUN in mojo:34:legs-keys-pretap mojo:24:legs-keys mojo:34:legs-keys-pretap mochi:34:legs-keys-pretap mojo:24:legs-keys enyo:34:legs-keys-pretap; do
  SH=${RUN%%:*}; S=${RUN#*:}; ID=${S#*:}; S=${S%%:*}
  k=$((k+1)); R=$D/probe81-tap-$k-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite$S > $R.out 2>&1
  echo "== $k $(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  grep -E 'CHECK FAIL' $R/finger-$SH-$ID.txt 2>/dev/null | cut -c1-200
  printf "grep -a '\\\\[jihad-frame\\\\]\\\\|off the main thread\\\\|plugin lane closed\\\\|plugin lane open\\\\|the next whole frame\\\\|core hold' /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  python3 -I $D/legs.py $R/avsync-$SH-$ID.json $R-frames.txt 1,2,3
  echo "   the lane and the core before the first pen down: $(L=$(grep -n 'pen down on the movie' $R-frames.txt | head -1 | cut -d: -f1); [ -n "$L" ] && sed -n "1,${L}p" $R-frames.txt | grep -a 'plugin lane closed\|whole frame\|core hold' | tail -4 | sed 's/.*\] //' | cut -c1-90 | tr '\n' ';')"
done
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe81-reg --clock --only flash-sync-app-keys,flash-sync-app-piano,flash-sync-video-spark,flash-sync-video-h264,flash-video-controls > $D/probe81-reg.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/probe81-reg.out | sed 's/ — .*//' | cut -c1-110
grep -h 'CHECK FAIL' $D/probe81-reg/finger-*.txt 2>/dev/null | cut -c1-200
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
