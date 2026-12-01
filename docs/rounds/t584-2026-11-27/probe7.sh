#!/bin/bash
# T-584, probe 7 (2026-11-30): the piano's silent first note, with the sound shim's trace (JihadAlsaShim.c, THE TRACE:
# what the player writes each half second). Enyo: the shim pushed (default off; the switch file made here and removed
# at the end), suite7 once.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
echo 'echo 1 > /media/internal/.jihad-flash-alsa-trace; ls -la /media/internal/.jihad-flash-alsa-trace' > $T/on.sh
echo 'rm -f /media/internal/.jihad-flash-alsa-trace; ls /media/internal/.jihad-flash-alsa-trace 2>&1 | tail -1' > $T/off.sh
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe7-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo > $D/probe7-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push (enyo): exit $r $(tail -1 $D/probe7-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
echo "trace on: $($DS -t 30 $T/on.sh 2>&1 | tail -1)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/probe7-1 --clock --suite $D/suite7 > $D/probe7-1.out 2>&1
grep -E '^\[enyo\].*: (pass|fail)' $D/probe7-1.out | sed 's/ — .*//' | cut -c1-110
for j in $D/probe7-1/sound-*.json; do python3 -I -c "
import json,sys
s=json.load(open(sys.argv[1])); print('  ', sys.argv[1].split('/')[-1], 'onsets at s:', [round(o/44100.0,2) for o in s.get('onsets',[])], 'peak', s.get('peak'))" "$j"; done
echo "trace off: $($DS -t 30 $T/off.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
