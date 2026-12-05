#!/bin/bash
# T-584, probe 67 (2026-12-05, the frames written at a drop and the sound's clock at each command traced now; three shells twice): a pause, a resume and a seek of the H.264 sync clip with both shims' traces on (the
# shipped settings: the 220 ms line, the delay 60 ms off): what the player calls on its sound stream and its decoder at
# each, and the hand-in's level before and after (the anchor a gate at the decoder's output would need).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
M=/media/internal
restore() { printf 'rm -f %s/.jihad-flash-alsa-trace %s/.jihad-flash-omx-trace\nluna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' $M $M "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
build/webos-oe/make-device-bundle.sh > $D/probe68-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe68-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe68-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
printf 'echo 1 > %s/.jihad-flash-alsa-trace; echo 1 > %s/.jihad-flash-omx-trace; ls %s/.jihad-flash-* | tr "\\n" " "; rm -f /tmp/jihad-omx-trace.*.txt\n' $M $M $M > $T/tr.sh; echo "switch files on the device: $($DS -t 20 $T/tr.sh 2>&1 | grep -v '^novacom' | tail -1)"
k=0
for SH in mochi enyo mojo mochi enyo mojo; do
  k=$((k+1)); R=$D/probe68-$k-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite29 > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  printf "grep -a 'jihad-alsa\\\\|jihad-omx' /var/palm/jihad/$SH/daemon-gpu.log | tail -n 1200\n" > $T/al.sh
  $DS -t 60 $T/al.sh 2>&1 | grep -v '^novacom' > $R-alsa.txt
  printf 'for f in /tmp/jihad-omx-trace.*.txt; do [ -f "$f" ] || continue; echo "== $f"; cat "$f"; rm -f "$f"; done\n' > $T/ox.sh
  $DS -t 60 $T/ox.sh 2>&1 | grep -v '^novacom' > $R-omx.txt
  echo "   the sound stream's calls: $(grep -a 'trace +.*: \(open\|prepare\|drop\|close\)\|lead ended\|decoder is open' $R-alsa.txt | sed 's/.*jihad-alsa\] //' | cut -c1-60 | tr '\n' ';')"
  echo "   onsets (frame written, wall ms): $(grep -a 'trace onset\|trace +.*: open\|trace +.*: drop' $R-alsa.txt | sed -e 's/.*onset at frame \([0-9]*\).*, at \([0-9]*\)/\1@\2/' -e 's/.*trace \(+[0-9]* ms: [a-z]*\).*/[\1]/' | tr '\n' ' ')"
  echo "   the decoder's commands: $(grep -a ' CMD \| GET \| FREE ' $R-omx.txt | awk '{print $1, $3, $4, $5}' | tr '\n' ';')"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
