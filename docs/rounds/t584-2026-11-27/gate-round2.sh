#!/bin/bash
# T-584 (2026-12-05): a round of the pictures' gate on the H.264 sync clip, both shims' traces on.
#   gate-round.sh NAME LEADMS PASTMS "SHELLS..." [push]
# NAME: the round's name (its outputs docs/rounds/t584-2026-11-27/NAME-<k>-<shell>*); LEADMS the sound's line with the
# gate on; PASTMS the gate's moment; SHELLS in the order played; "push": the bundle made and the daemon pushed first.
# The knob files are made here and removed at the end by their names; the round refuses to start if one exists.
set -u
NAME=$1; LEAD=$2; PAST=$3; SHELLS=$4; PUSH=${5:-}
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
M=/media/internal
KN="$M/.jihad-flash-omx-gate $M/.jihad-flash-omx-gate-ms $M/.jihad-flash-video-gate-lead-ms $M/.jihad-flash-omx-gate-extra $M/.jihad-flash-video-start-hold-ms $M/.jihad-flash-omx-gate-for-sound-ms"
FORSOUND=${FORSOUND:-0}   # a component's first pictures wait for its sound stream, this long at most (ms)
HOLD=${HOLD:-0}   # the sound stream's start held this long (ms), from the environment
EXTRA=${EXTRA:-6} # the output buffers asked beyond the component's own
SUITE=${SUITE:-suite27}; ID=${ID:-h264-legs}   # the script played (its suite directory here, its id)
printf 'ls %s 2>/dev/null | wc -l\n' "$KN" > $T/pre.sh
n=$($DS -t 20 $T/pre.sh 2>&1 | grep -v '^novacom' | tail -1 | tr -d ' ')
[ "$n" = 0 ] || { echo "a knob file is on the device already ($n): not this round's to remove"; echo "exit 1"; exit 1; }
restore() { printf 'rm -f %s/.jihad-flash-alsa-trace %s/.jihad-flash-omx-trace %s\nluna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' $M $M "$KN" "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
if [ "$PUSH" = push ]; then
  build/webos-oe/make-device-bundle.sh > $D/$NAME-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
  [ $r -eq 0 ] || { echo "exit 1"; exit 1; }
  build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/$NAME-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/$NAME-push.log | cut -c1-160)"
  [ $r -eq 0 ] || { echo "exit 1"; exit 1; }
fi
printf 'echo 1 > %s/.jihad-flash-alsa-trace; echo 1 > %s/.jihad-flash-omx-trace; echo 1 > %s/.jihad-flash-omx-gate; echo %s > %s/.jihad-flash-omx-gate-ms; echo %s > %s/.jihad-flash-video-gate-lead-ms; echo %s > %s/.jihad-flash-video-start-hold-ms; echo %s > %s/.jihad-flash-omx-gate-extra; echo %s > %s/.jihad-flash-omx-gate-for-sound-ms; ls %s/.jihad-flash-* | tr "\\n" " "; rm -f /tmp/jihad-omx-trace.*.txt\n' $M $M $M $PAST $M $LEAD $M $HOLD $M $EXTRA $M $FORSOUND $M $M > $T/tr.sh
echo "== the gate, the line $LEAD ms, the moment $PAST ms past: $($DS -t 20 $T/tr.sh 2>&1 | grep -v '^novacom' | tail -1)"
k=0; RUNS=""
for SH in $SHELLS; do
  k=$((k+1)); R=$D/$NAME-$k-$SH; RUNS="$RUNS $R"
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/$SUITE > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  printf "grep -a 'jihad-alsa\\\\|jihad-omx' /var/palm/jihad/$SH/daemon-gpu.log | tail -n 700\n" > $T/al.sh
  $DS -t 60 $T/al.sh 2>&1 | grep -v '^novacom' > $R-alsa.txt
  printf "grep -a '\\\\[jihad-frame\\\\]\\\\|plugin lane closed\\\\|plugin lane open\\\\|long tick' /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  printf 'for f in /tmp/jihad-omx-trace.*.txt; do [ -f "$f" ] || continue; echo "== $f"; cat "$f"; rm -f "$f"; done\n' > $T/ox.sh
  $DS -t 60 $T/ox.sh 2>&1 | grep -v '^novacom' > $R-omx.txt
  grep -a "jihad-omx\] the gate\|gate stands aside\|line cut" $R-alsa.txt | tail -7 | cut -c1-290 | sed 's/.*jihad-[a-z]*\] /   /'
  echo "   $(grep -a ' PORT raise ' $R-omx.txt | tail -1 | awk '{print $3,$4,$5,$6,$7,$8}'); ALLOCB on the output port: $(grep -c 'ALLOCB port=1' $R-omx.txt)"
  python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); print('   offsets:', ' '.join('-' if e.get('offset') is None else str(round(e['offset'])) for e in j['events']))" $R/avsync-$SH-$ID.json
  python3 -I $D/hold.py $R-omx.txt $R/avsync-$SH-$ID.json $R-frames.txt > $R-hold.txt 2>&1
  sed -n '3,5p' $R-hold.txt | cut -c1-200 | sed 's/^/   /'
done
for r in $RUNS; do echo "   $(basename $r) the beeps' onsets in the frames written: $(grep -a 'trace onset' $r-alsa.txt | sed 's/.*onset at frame \([0-9]*\).*/\1/' | head -3 | tr '\n' ' ')"; done
[ "$ID" = h264-legs ] && ( cd $D && python3 -I calib.py $(for r in $RUNS; do basename $r; done) 2>&1 | cut -c1-230 )
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
