#!/bin/bash
# T-584, probe 87 (2026-12-06): the start's silence at its root. A stream's first writes paced no faster than they
# play (the ALSA shim's measurement switch, 25 ms apart, eight writes): does the stream's sound then join the mix at
# one steady chunk (the beeps' onsets in the frames written: 48278 usual, 51350 and 52374 with silence more)? The
# daemon built here (the steady-delay switch out, the pace in) and pushed; the plain clip eight times in Mochi and
# Mojo with the pace, then four times without it on the same daemon. Queued behind probe 86.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' $D/probe86.log 2>/dev/null; do sleep 20; done
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
build/webos-oe/in-container.sh --arm build/webos-oe/build-daemon-arm.sh > $D/probe87-build.log 2>&1; r=$?; echo "$(date '+%F %T') daemon build: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
T=$(mktemp -d)
M=/media/internal
off() { printf 'rm -f %s/.jihad-flash-alsa-pace-ms %s/.jihad-flash-alsa-pace-n; ls %s/.jihad-flash-* 2>/dev/null | wc -l\n' $M $M $M > $T/off.sh; echo "the switch off: $($DS -t 20 $T/off.sh 2>&1 | grep -v '^novacom' | tail -1) knob file(s) left"; }
trap 'off; rm -rf "$T"' EXIT
sum() { grep -E '^\[|offsets:|onsets' $D/$1-runs.log | cut -c1-200; grep -a -h 'phase reads\|moved down\|paced\|its first write' $D/$1-*-alsa.txt | sed 's/.*the gate: //' | cut -c1-150 | sort | uniq -c | sort -rn | head -12; }
# the push first, with no switch (gate-round2 refuses nothing of ours: the pace's files are not in its list)
( cd $D && EXTRA=15 bash gate-round2.sh probe87n 440 55 "mochi mojo mochi mojo" push > probe87n-runs.log 2>&1 )
grep -q '^exit 0' $D/probe87n-runs.log || { echo "the first round did not end well"; tail -3 $D/probe87n-runs.log; echo "exit 1"; exit 1; }
sum probe87n
printf 'echo 25 > %s/.jihad-flash-alsa-pace-ms; cat %s/.jihad-flash-alsa-pace-ms\n' $M $M > $T/on.sh
echo "the switch on: $($DS -t 20 $T/on.sh 2>&1 | grep -v '^novacom' | tail -1) ms"
( cd $D && EXTRA=15 bash gate-round2.sh probe87p 440 55 "mochi mojo mochi mojo mochi mojo mochi mojo" > probe87p-runs.log 2>&1 )
sum probe87p
off
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
