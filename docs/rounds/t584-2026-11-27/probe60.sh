#!/bin/bash
# T-584, probe 60 (2026-12-05): does the player take a NEGATIVE snd_pcm_delay? Today the answer stops at 0 and a
# hardware video's sound is held in a 220 ms line. Here: no line (lead 0), the answer 280 ms smaller and free to go
# below 0 (the new switch), the traces on: if the player takes it, the hand-in's lead on the sound heard (hold.py,
# drift.py) stays where probe59 had it (125-320 ms) with no line; if it clamps, the lead falls by some 200 ms.
# The knob files are made here and removed at the end by their names; the round refuses to start if one exists.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
M=/media/internal
printf 'ls %s/.jihad-flash-alsa-delay-ms %s/.jihad-flash-video-lead-ms %s/.jihad-flash-alsa-delay-neg 2>/dev/null | wc -l\n' $M $M $M > $T/pre.sh
n=$($DS -t 20 $T/pre.sh 2>&1 | grep -v '^novacom' | tail -1 | tr -d ' ')
[ "$n" = 0 ] || { echo "a knob file is on the device already ($n): not this round's to remove"; echo "exit 1"; exit 1; }
restore() { printf 'rm -f %s/.jihad-flash-alsa-trace %s/.jihad-flash-omx-trace %s/.jihad-flash-alsa-delay-ms %s/.jihad-flash-video-lead-ms %s/.jihad-flash-alsa-delay-neg\nluna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' $M $M $M $M $M "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
build/webos-oe/make-device-bundle.sh > $D/probe60-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe60-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe60-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
printf 'echo 1 > %s/.jihad-flash-alsa-trace; echo 1 > %s/.jihad-flash-omx-trace; echo 280 > %s/.jihad-flash-alsa-delay-ms; echo 0 > %s/.jihad-flash-video-lead-ms; echo 1 > %s/.jihad-flash-alsa-delay-neg; cat %s/.jihad-flash-alsa-delay-ms %s/.jihad-flash-video-lead-ms %s/.jihad-flash-alsa-delay-neg | tr "\\n" " "; rm -f /tmp/jihad-omx-trace.*.txt\n' $M $M $M $M $M $M $M $M > $T/tr.sh; echo "knobs (delay off, lead, below zero): $($DS -t 20 $T/tr.sh 2>&1 | grep -v '^novacom' | tail -1)"
k=0
for SH in mochi enyo; do
  k=$((k+1)); R=$D/probe60-$k-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite27 > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  printf "grep -a 'jihad-alsa\\\\|jihad-omx' /var/palm/jihad/$SH/daemon-gpu.log | tail -n 300\n" > $T/al.sh
  $DS -t 60 $T/al.sh 2>&1 | grep -v '^novacom' > $R-alsa.txt
  printf "grep -a '\\\\[jihad-frame\\\\]\\\\|plugin lane closed\\\\|plugin lane open\\\\|long tick' /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  printf 'for f in /tmp/jihad-omx-trace.*.txt; do [ -f "$f" ] || continue; echo "== $f"; cat "$f"; rm -f "$f"; done\n' > $T/ox.sh
  $DS -t 60 $T/ox.sh 2>&1 | grep -v '^novacom' > $R-omx.txt
  grep -a "delay read\|video's lead\|decoder is open" $R-alsa.txt | tail -4 | cut -c1-170 | sed 's/^/   /'
  python3 -I $D/hold.py $R-omx.txt $R/avsync-$SH-h264-legs.json $R-frames.txt > $R-hold.txt 2>&1
  sed -n '/per sync event/,$p' $R-hold.txt | cut -c1-170
done
python3 -I $D/drift.py $D/probe60-1-mochi $D/probe60-2-enyo > $D/probe60-drift.txt 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
