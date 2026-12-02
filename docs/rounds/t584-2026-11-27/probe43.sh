#!/bin/bash
# T-584, probe 43 (2026-12-01): the state after the first-tap probes: the engine without the GC change (0143 dropped), the
# daemon without the look changes (dropped: no effect, probe30/40/41), the instruments kept (0142 jihad_ipc_waits, the
# pen down's stamp). The engine and daemon pushed; the lane's, the sound's and the sync scripts in the three shells.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
v() { grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' "$1" | sed 's/ — .*//' | cut -c1-110; }
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe43-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r; GC pref in goanna.js: $(grep -c interslice build/webos-oe/device-bundle/defaults/pref/goanna.js 2>/dev/null || echo 0)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/probe43-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/probe43-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe43-reg --clock --only flash-lane,flash-lane-beside,flash-sound,flash-sound-close,flash-sync-app-keys,flash-sync-app-piano,flash-two-cards > $D/probe43-reg.out 2>&1; v $D/probe43-reg.out
grep -E 'DEVICE FAIL|^report:' $D/probe43-reg.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
