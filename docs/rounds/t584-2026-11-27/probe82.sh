#!/bin/bash
# T-584, probe 82 (2026-12-06, 4:30 AM): the daemon with the fixes of the review of probe80's change (the hold's
# stamps on one clock, phSaid, no phase above 480 rows, the start rule to 130 ms, the first lane's paints known, the
# late look 3 s, the 30 s per page, the raised count kept) and a movie's page ACTIVATED AHEAD of its first tap.
# Played: the plain clip three times with the traces; the keys with every stage stamped, no tap before (Mojo three
# times, Mochi, Enyo); the sync, lane, two-card, 480-row, focus and keys scripts in the three shells; the clip
# encoded straight to an MP4 (suite35); the pause and seek with no finger (suite32).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
( cd $D && EXTRA=15 bash gate-round2.sh probe82 440 55 "mochi mojo enyo" push > probe82-runs.log 2>&1 )
grep -q '^exit 0' $D/probe82-runs.log || { echo "the first round did not end well"; tail -3 $D/probe82-runs.log; echo "exit 1"; exit 1; }
grep -E '^\[|offsets:|onsets' $D/probe82-runs.log | cut -c1-200
grep -a -h 'phase reads\|moved down\|pictures at their moment' $D/probe82-*-alsa.txt | sed 's/.*the gate: //' | cut -c1-170
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
k=0
for RUN in mojo:24:legs-keys mochi:24:legs-keys mojo:24:legs-keys enyo:24:legs-keys mojo:24:legs-keys; do
  SH=${RUN%%:*}; S=${RUN#*:}; ID=${S#*:}; S=${S%%:*}
  k=$((k+1)); R=$D/probe82-tap-$k-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite$S > $R.out 2>&1
  echo "== $k $(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  grep -E 'CHECK FAIL' $R/finger-$SH-$ID.txt 2>/dev/null | cut -c1-200
  printf "grep -a '\\\\[jihad-frame\\\\]\\\\|off the main thread\\\\|plugin lane closed\\\\|plugin lane open\\\\|the next whole frame\\\\|core hold' /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  python3 -I $D/legs.py $R/avsync-$SH-$ID.json $R-frames.txt 1,2,3
  echo "   the lane and the core before the first pen down: $(L=$(grep -n 'pen down on the movie' $R-frames.txt | head -1 | cut -d: -f1); [ -n "$L" ] && sed -n "1,${L}p" $R-frames.txt | grep -a 'plugin lane closed\|whole frame\|core hold' | tail -4 | sed 's/.*\] //' | cut -c1-90 | tr '\n' ';')"
done
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe82-reg --clock --only flash-sync-app-keys,flash-sync-app-piano,flash-sync-video-spark,flash-sync-video-h264,flash-video-controls,flash-lane,flash-two-cards,flash-video-h264-480,flash-focus-field,flash-input-keys > $D/probe82-reg.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/probe82-reg.out | sed 's/ — .*//' | cut -c1-110
grep -h 'CHECK FAIL' $D/probe82-reg/finger-*.txt 2>/dev/null | cut -c1-200
for S in 35 32; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe82-s$S --clock --suite $D/suite$S > $D/probe82-s$S.out 2>&1
  grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/probe82-s$S.out | sed 's/ — .*//' | cut -c1-110
  grep -h -o 'CHECK [a-zA-Z ]*[0-9]*-av-sync-\(early\|late\)-max[^(]*' $D/probe82-s$S/finger-report.md | cut -c1-170
done
printf 'grep -a -c "activated ahead" /var/palm/jihad/*/daemon-gpu.log; grep -a "core hold: core 1" /var/palm/jihad/mojo/daemon-gpu.log | tail -4; ls -la /media/internal/.jihad-flash-* 2>/dev/null\n' > $T/e.sh
$DS -t 30 $T/e.sh 2>&1 | grep -v '^novacom' | cut -c1-200
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
