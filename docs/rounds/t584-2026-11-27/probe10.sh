#!/bin/bash
# T-584, probe 10 (2026-11-30): probe 9 again on the daemon that keeps the lane on a composite with nothing painted. the piano focused before its first press (suite12), and the engine's paint rects
# through jihadPageCommands.js (JIHAD_PAINT_RECTS=1, suite11: the first key in Mochi and Enyo, the two clips in Enyo).
# The daemon and its components pushed to the three shells first.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe10-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe10-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe10-push.log | cut -c1-160); the component: $(grep -c 'jihadPageCommands' $D/probe10-push.log) lines"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/probe10-focus --clock --suite $D/suite12 > $D/probe10-focus.out 2>&1
grep -E '^\[enyo\].*: (pass|fail)' $D/probe10-focus.out | sed 's/ — .*//' | cut -c1-110
python3 -I -c "
import json,sys
s=json.load(open(sys.argv[1])); print('   onsets at s:', [round(o/44100.0,2) for o in s.get('onsets',[])])" $D/probe10-focus/sound-enyo-piano-focus-first.json
grep -E 'probe|log:|tap on stage' $D/probe10-focus/finger-enyo-piano-focus-first.txt | cut -c1-150 | head -20
k=0
for run in mochi:first-key-rects mochi:first-key-rects mochi:first-key-rects enyo:first-key-rects mojo:first-key-rects enyo:late-spark-rects enyo:late-spark-rects enyo:late-h264-rects; do
  SH=${run%%:*}; id=${run#*:}; k=$((k+1)); R=$D/probe10-rects-$k-$SH-$id
  printf "grep -a -E 'long tick|plugin lane (closed|open)|lane: the next|paint rects|plugin lane: kept' /var/palm/jihad/$SH/daemon-gpu.log | tail -n 200\n" > $T/lines.sh
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite11 --only $id > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-90)"
  $DS -t 40 $T/lines.sh 2>&1 | grep -v '^novacom' > $R-lines.txt
  python3 -I $D/late-read.py $R/avsync-$SH-$id.json $R-lines.txt 2>&1 | cut -c1-300
  echo "  paint rects: watched $(grep -c 'paints are watched' $R-lines.txt); all inside $(grep -c 'all inside the' $R-lines.txt | head -1), not all inside $(grep -c 'not all inside' $R-lines.txt); kept open: $(grep -o 'kept open [0-9]* times' $R-lines.txt | tr '\n' ' ')"
  grep 'not all inside' $R-lines.txt | head -4 | cut -c1-200 | sed 's/^/    /'
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
