#!/bin/bash
# T-584, probe 62 (2026-12-05): two first tries, each on the H.264 sync clip with both shims' traces, Mochi and Enyo.
#   eof:  each compressed buffer marked a whole picture on its way in (.jihad-flash-omx-eof): does the decoder hand
#         picture N back without waiting for N+2?
#   gate: the pictures' gate as first built (.jihad-flash-omx-gate; the line 400 ms, the moment 30 ms past): what the
#         player and the decoder do with pictures held (the port has 9 output buffers), and the offsets.
# The knob files are made here and removed at the end by their names; the round refuses to start if one exists.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
M=/media/internal
KN="$M/.jihad-flash-omx-eof $M/.jihad-flash-omx-gate $M/.jihad-flash-omx-gate-ms $M/.jihad-flash-video-gate-lead-ms"
printf 'ls %s 2>/dev/null | wc -l\n' "$KN" > $T/pre.sh
n=$($DS -t 20 $T/pre.sh 2>&1 | grep -v '^novacom' | tail -1 | tr -d ' ')
[ "$n" = 0 ] || { echo "a knob file is on the device already ($n): not this round's to remove"; echo "exit 1"; exit 1; }
restore() { printf 'rm -f %s/.jihad-flash-alsa-trace %s/.jihad-flash-omx-trace %s\nluna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' $M $M "$KN" "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
build/webos-oe/make-device-bundle.sh > $D/probe62-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe62-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe62-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
k=0
for CASE in eof gate; do
  if [ $CASE = eof ]; then SET="rm -f $M/.jihad-flash-omx-gate; echo 1 > $M/.jihad-flash-omx-eof"; else SET="rm -f $M/.jihad-flash-omx-eof; echo 1 > $M/.jihad-flash-omx-gate"; fi
  printf 'echo 1 > %s/.jihad-flash-alsa-trace; echo 1 > %s/.jihad-flash-omx-trace; %s; ls %s/.jihad-flash-* | tr "\\n" " "; rm -f /tmp/jihad-omx-trace.*.txt\n' $M $M "$SET" $M > $T/tr.sh
  echo "== $CASE: $($DS -t 20 $T/tr.sh 2>&1 | grep -v '^novacom' | tail -1)"
  for SH in mochi enyo; do
    k=$((k+1)); R=$D/probe62-$k-$CASE-$SH
    python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite27 > $R.out 2>&1
    echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
    printf "grep -a 'jihad-alsa\\\\|jihad-omx' /var/palm/jihad/$SH/daemon-gpu.log | tail -n 300\n" > $T/al.sh
    $DS -t 60 $T/al.sh 2>&1 | grep -v '^novacom' > $R-alsa.txt
    printf "grep -a '\\\\[jihad-frame\\\\]\\\\|plugin lane closed\\\\|plugin lane open\\\\|long tick' /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/fr.sh
    $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
    printf 'for f in /tmp/jihad-omx-trace.*.txt; do [ -f "$f" ] || continue; echo "== $f"; cat "$f"; rm -f "$f"; done\n' > $T/ox.sh
    $DS -t 60 $T/ox.sh 2>&1 | grep -v '^novacom' > $R-omx.txt
    grep -a "jihad-omx\|video's lead\|decoder is open" $R-alsa.txt | tail -4 | cut -c1-230 | sed 's/^/   /'
    echo "   the trace: $(grep -c ' ETB ' $R-omx.txt) ETB, $(grep -c ' FBD ' $R-omx.txt) FBD, $(grep -c ' DLV ' $R-omx.txt) DLV"
    python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); print('   offsets:', ' '.join('-' if e.get('offset') is None else str(round(e['offset'])) for e in j['events']))" $R/avsync-$SH-h264-legs.json
    python3 -I $D/hold.py $R-omx.txt $R/avsync-$SH-h264-legs.json $R-frames.txt > $R-hold.txt 2>&1
    sed -n '3,6p' $R-hold.txt | cut -c1-200 | sed 's/^/   /'
  done
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
