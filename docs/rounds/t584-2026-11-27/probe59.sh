#!/bin/bash
# T-584, probe 59 (2026-12-05): the hardware decoder's hold of each picture, timed in the player's process. The OpenMAX
# core shim (render/goanna/JihadOmxShim.c, shipped as libmm-omxcore.so: the name the player dlopens first) traces each
# compressed picture handed to the decoder (ETB), each decoded one handed back (FBD) and each output buffer returned
# (FTB), with the sound's clock from the ALSA shim (jihad_alsa_clock). The daemon and both shims pushed; the trace
# switch files made here and removed at the end; the stamped H.264 clip in the three shells, Mochi twice.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
restore() { printf 'rm -f /media/internal/.jihad-flash-alsa-trace /media/internal/.jihad-flash-omx-trace\nluna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
build/webos-oe/make-device-bundle.sh > $D/probe59-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe59-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe59-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
printf 'echo 1 > /media/internal/.jihad-flash-alsa-trace; echo 1 > /media/internal/.jihad-flash-omx-trace; cat /media/internal/.jihad-flash-alsa-trace /media/internal/.jihad-flash-omx-trace | tr "\\n" " "; rm -f /tmp/jihad-omx-trace.*.txt\n' > $T/tr.sh; echo "trace switches: $($DS -t 20 $T/tr.sh 2>&1 | grep -v '^novacom' | tail -1)"
k=0
for SH in mochi enyo mojo mochi; do
  k=$((k+1)); R=$D/probe59-$k-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite27 > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  printf "grep -a 'jihad-alsa\\\\|jihad-omx' /var/palm/jihad/$SH/daemon-gpu.log | tail -n 300\n" > $T/al.sh
  $DS -t 60 $T/al.sh 2>&1 | grep -v '^novacom' > $R-alsa.txt
  printf "grep -a '\\\\[jihad-frame\\\\]\\\\|plugin lane closed\\\\|plugin lane open\\\\|long tick' /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  # the trace files are this shim's own names (/tmp/jihad-omx-trace.<pid>.txt): read, then removed by that name
  printf 'for f in /tmp/jihad-omx-trace.*.txt; do [ -f "$f" ] || continue; echo "== $f"; cat "$f"; rm -f "$f"; done\n' > $T/ox.sh
  $DS -t 60 $T/ox.sh 2>&1 | grep -v '^novacom' > $R-omx.txt
  echo "   the trace: $(grep -c ' ETB ' $R-omx.txt) ETB, $(grep -c ' FBD ' $R-omx.txt) FBD, $(grep -c ' FTB ' $R-omx.txt) FTB; $(grep -a 'jihad-omx' $R-alsa.txt | tail -1 | cut -c1-120)"
  python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); print('   offsets:', ' '.join('-' if e.get('offset') is None else str(round(e['offset'])) for e in j['events']))" $R/avsync-$SH-h264-legs.json
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
