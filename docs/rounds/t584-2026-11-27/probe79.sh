#!/bin/bash
# T-584, probe 79 (2026-12-05, night): the player told one steady delay under the gate (65 ms, the ALSA shim's new
# knob), the plain sync clip six times (Mochi and Mojo, where the start's silence comes, four of them). Asked of the
# traces (phase.py): does the hand-ins' arc in the frame's cycle stand still from the stream's first second (it wanders
# for six with the device's own delay told), and is the sync as before? Queued behind probe78; the daemon pushed.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' $D/probe78.log 2>/dev/null; do sleep 20; done
T=$(mktemp -d)
K=/media/internal/.jihad-flash-alsa-gate-delay-ms
unknob() { printf 'rm -f %s; ls %s 2>&1 | head -1\n' $K $K > $T/un.sh; echo "the knob removed: $($DS -t 30 $T/un.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap unknob EXIT
echo "$(date '+%F %T') start"
printf 'ls %s 2>/dev/null | wc -l\n' $K > $T/pre.sh
[ "$($DS -t 20 $T/pre.sh 2>&1 | grep -v '^novacom' | tail -1 | tr -d ' ')" = 0 ] || { echo "the knob file is there already: not this round's"; trap - EXIT; rm -rf "$T"; echo "exit 1"; exit 1; }
build/webos-oe/make-device-bundle.sh > $D/probe79-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe79-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
printf 'echo 65 > %s; cat %s\n' $K $K > $T/k.sh; echo "the knob: $($DS -t 20 $T/k.sh 2>&1 | grep -v '^novacom' | tail -1)"
( cd $D && EXTRA=8 bash gate-round2.sh probe79 440 55 "mochi mojo enyo mochi mojo mochi" > probe79-runs.log 2>&1 )
grep -E '^\[|offsets:|moved|onsets' $D/probe79-runs.log | cut -c1-200
( cd $D && python3 -I phase.py probe79-*-omx.txt | cut -c1-200 )
echo "$(date '+%F %T') ended"
echo "exit 0"
