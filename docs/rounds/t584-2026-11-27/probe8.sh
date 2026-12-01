#!/bin/bash
# T-584, probe 8 (2026-11-30): two fixes of the daemon's. A move with no button before a raw press (the piano's first
# key was silent: the player took a press with no pointer before it for a press from nowhere), and the lane's blind
# time 500 ms after its own beat (the lane that opened after a beat was shut again by the beat's aftermath, thirteen
# closes in a clip's 28 s). Pushed to the three shells. The piano's same key twice and the two app sync scripts in
# the three shells; the clips as shipped in Enyo with their late pictures paired (late-read.py); then a sample of the
# Flash scripts that tap and three of pages' fields, the three shells.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe8-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe8-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe8-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe8-piano --clock --suite $D/suite6 --only piano-same-twice > $D/probe8-piano.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail)' $D/probe8-piano.out | sed 's/ — .*//' | cut -c1-110
for j in $D/probe8-piano/sound-*.json; do python3 -I -c "
import json,sys
s=json.load(open(sys.argv[1])); print('  ', sys.argv[1].split('/')[-1], 'onsets at s:', [round(o/44100.0,2) for o in s.get('onsets',[])])" "$j"; done
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe8-sync --clock --only flash-sync-app-piano,flash-sync-app-keys > $D/probe8-sync.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail)' $D/probe8-sync.out | cut -c1-260
echo "$(date '+%F %T') the piano and the keys done $(bat)"
printf "grep -a -E 'long tick|plugin lane (closed|open)|lane: the next' /var/palm/jihad/enyo/daemon-gpu.log | tail -n 150\n" > $T/lines.sh
for id in late-spark-a late-spark-a late-h264-a; do
  k=$((${k:-0}+1)); R=$D/probe8-late-$k-$id
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R --clock --suite $D/suite8 --only $id > $R.out 2>&1
  echo "$(grep -E '^\[enyo\].*: (pass|fail)' $R.out | sed 's/ — .*//' | cut -c1-90)"
  $DS -t 40 $T/lines.sh 2>&1 | grep -v '^novacom' > $R-lines.txt
  python3 -I $D/late-read.py $R/avsync-enyo-$id.json $R-lines.txt 2>&1 | cut -c1-300
done
echo "$(date '+%F %T') the clips done $(bat)"
# the engine's paint rects (JIHAD_PAINT_RECTS=1, suite11): the first key in Mochi and Enyo, the two clips in Enyo
for run in mochi:first-key-rects mochi:first-key-rects enyo:first-key-rects enyo:late-spark-rects enyo:late-spark-rects enyo:late-h264-rects; do
  SH=${run%%:*}; id=${run#*:}; k=$((k+1)); R=$D/probe8-rects-$k-$SH-$id
  printf "grep -a -E 'long tick|plugin lane (closed|open)|lane: the next|paint rects|plugin lane: kept' /var/palm/jihad/$SH/daemon-gpu.log | tail -n 200\n" > $T/lines.sh
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite11 --only $id > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-90)"
  $DS -t 40 $T/lines.sh 2>&1 | grep -v '^novacom' > $R-lines.txt
  python3 -I $D/late-read.py $R/avsync-$SH-$id.json $R-lines.txt 2>&1 | cut -c1-300
  echo "  paint rects: $(grep -c 'paint rects: [0-9]' $R-lines.txt) askings ($(grep -c 'all inside' $R-lines.txt) all inside, $(grep -c 'not all inside' $R-lines.txt) not); $(grep -m1 'paint rects: listening\|no chrome event' $R-lines.txt | cut -c1-90)"
  grep 'not all inside' $R-lines.txt | head -3 | cut -c1-200 | sed 's/^/    /'
done
echo "$(date '+%F %T') the paint rects done $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe8-sample --clock \
  --only flash-input-tap,flash-input-hold,flash-input-lock,flash-input-drag-page,flash-app-piano,flash-app-drums,flash-app-calculator,flash-app-paint,flash-app-form,flash-game-sound,flash-lane,flash-video-controls,flash-title-bloxorz,flash-title-crimson-room,flash-title-desktop-tower-defense,flash-title-impossible-quiz,flash-sync-video-spark,typing-caret,keyboard-fields,find-hold-menu,long-press-menu > $D/probe8-sample.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/probe8-sample.out | sed 's/ — .*//' | cut -c1-110
grep -E 'DEVICE FAIL|^report:' $D/probe8-sample.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
