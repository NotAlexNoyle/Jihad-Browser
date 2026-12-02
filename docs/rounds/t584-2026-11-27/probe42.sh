#!/bin/bash
# T-584, probe 42 (2026-12-01): a first tap's picture in its legs (the card's in, the player's, the receipt, the lane,
# the card's out), against the second's and third's. The daemon pushed; the keys with every frame stamped, once in each
# shell; legs.py.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
build/webos-oe/make-device-bundle.sh > $D/probe42-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe42-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe42-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
for SH in mochi mojo enyo; do
  R=$D/probe42-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite24 > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  printf "grep -a '\\\\[jihad-frame\\\\]' /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  echo "  $(grep -c 'pen down' $R-frames.txt) pen downs, $(grep -c . $R-frames.txt) lines"
  python3 -I $D/legs.py $R/avsync-$SH-legs-keys.json $R-frames.txt 1,2,3,6
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
