#!/bin/bash
# T-584, probe 55 (2026-12-02): H.264's late pictures (probe54: 2 of 6, single pictures 52-148 ms late, once the sound
# 206 ms late) laid against the stamped stages (vlegs.py): the player, the daemon or the card. The clip stamped, Mochi
# three times, Enyo and Mojo once.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
k=0
for SH in mochi enyo mochi mojo mochi; do
  k=$((k+1)); R=$D/probe55-$k-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite27 > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  printf "grep -a '\\\\[jihad-frame\\\\]\\\\|plugin lane closed\\\\|plugin lane open\\\\|long tick' /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); print('   offsets:', ' '.join('-' if e.get('offset') is None else str(round(e['offset'])) for e in j['events']))" $R/avsync-$SH-h264-legs.json
  python3 -I $D/vlegs.py $R/avsync-$SH-h264-legs.json $R-frames.txt
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
