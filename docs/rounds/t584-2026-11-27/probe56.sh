#!/bin/bash
# T-584, probe 56 (2026-12-02): the player's main thread in its long gaps (probe55: a late H.264 picture after a 93 ms gap
# between the player's shows, the daemon and the card on time): waiting for a core, asleep, or in the kernel. pcwatch on
# the player (pcwait-player.sh) beside the stamped H.264 clip in Mochi twice and Enyo once; gapstate.py.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
k=0
for SH in mochi enyo mochi; do
  k=$((k+1)); R=$D/probe56-$k-$SH
  printf 'rm -f /tmp/fl-pc-p56.txt /tmp/fl-pc-p56.txt.maps; nohup sh /tmp/fl-pcwait-player.sh %s 120 /tmp/fl-pc-p56.txt > /dev/null 2>&1 < /dev/null &\necho started\n' $SH > $T/pw.sh
  $DS -t 20 $T/pw.sh >/dev/null 2>&1
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite27 > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  sleep 5
  novacom get file:///tmp/fl-pc-p56.txt > $R-pc.txt < /dev/null 2>/dev/null; novacom get file:///tmp/fl-pc-p56.txt.maps > $R-pc.txt.maps < /dev/null 2>/dev/null
  printf "grep -a '\\\\[jihad-frame\\\\]' /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); print('   offsets:', ' '.join('-' if e.get('offset') is None else str(round(e['offset'])) for e in j['events']))" $R/avsync-$SH-h264-legs.json
  python3 -I $D/vlegs.py $R/avsync-$SH-h264-legs.json $R-frames.txt
  echo "  $(head -1 $R-pc.txt | cut -c1-60); $(grep -c . $R-pc.txt) lines"
  python3 -I $D/gapstate.py $R-frames.txt $R-pc.txt 70 | head -14
done
printf 'rm -f /tmp/fl-pc-p56.txt /tmp/fl-pc-p56.txt.maps\n' > $T/rm.sh; $DS -t 20 $T/rm.sh >/dev/null 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
