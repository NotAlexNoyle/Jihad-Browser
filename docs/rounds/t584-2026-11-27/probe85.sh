#!/bin/bash
# T-584, probe 85 (2026-12-06): (1) the start's silence told sooner: under the gate the player told one steady delay
# (the ALSA shim's measurement switch, 125 ms: where its own smoothed reading settles; probe79's 65 ms brought the
# hand-ins 90 to 200 ms early and the gate, with 8 buffers then, ran out) and the phase read from 2 s, four runs of
# the plain clip in Mochi and Mojo; (2) the clip encoded straight to MP4 with the traces, three shells (probe82: Enyo
# late throughout, no trace); (3) the reordered clip, 30 pictures a second and 1280x720 in the three shells on
# today's daemon (R14's "other clips"). Queued behind T-696's hw6 (its push brings the daemon with the switch).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' docs/rounds/t695-2026-12-05/hw6.log 2>/dev/null; do sleep 20; done
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
T=$(mktemp -d)
M=/media/internal
off() { printf 'rm -f %s/.jihad-flash-alsa-steady-ms %s/.jihad-flash-omx-gate-phase-from-ms; ls %s/.jihad-flash-* 2>/dev/null | wc -l\n' $M $M $M > $T/off.sh; echo "the switches off: $($DS -t 20 $T/off.sh 2>&1 | grep -v '^novacom' | tail -1) knob file(s) left"; }
trap 'off; rm -rf "$T"' EXIT
printf 'echo 125 > %s/.jihad-flash-alsa-steady-ms; echo 2000 > %s/.jihad-flash-omx-gate-phase-from-ms; cat %s/.jihad-flash-alsa-steady-ms %s/.jihad-flash-omx-gate-phase-from-ms | tr "\\n" " "\n' $M $M $M $M > $T/on.sh
echo "the switches on: $($DS -t 20 $T/on.sh 2>&1 | grep -v '^novacom' | tail -1)"
( cd $D && EXTRA=15 bash gate-round2.sh probe85s 440 55 "mochi mojo mochi mojo" > probe85s-runs.log 2>&1 )
grep -E '^\[|offsets:|onsets' $D/probe85s-runs.log | cut -c1-200
grep -a -h 'phase reads\|moved down\|pictures at their moment\|delay read' $D/probe85s-*-alsa.txt | sed 's/.*the gate: //' | cut -c1-170
for i in 1-mochi 2-mojo 3-mochi 4-mojo; do echo "   $i PHASE: $(grep -a ' PHASE ' $D/probe85s-$i-omx.txt | sed 's/.*PHASE edge=\([0-9]*\) .*n=\(-*[0-9]*\) .*/\1:\2/' | head -14 | tr '\n' ' ')"; done
off
( cd $D && EXTRA=15 SUITE=suite35 ID=h264-sync-direct bash gate-round2.sh probe85d 440 55 "enyo mochi mojo" > probe85d-runs.log 2>&1 )
grep -E '^\[|offsets:|onsets' $D/probe85d-runs.log | cut -c1-200
grep -a -h 'phase reads\|moved down\|pictures at their moment' $D/probe85d-*-alsa.txt | sed 's/.*the gate: //' | cut -c1-170
grep -a -h ' START ' $D/probe85d-*-omx.txt | awk '{print $4,$5}' | sort | uniq -c
for S in 31-main 31-30 31-720; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe85-s$S --clock --suite $D/suite$S > $D/probe85-s$S.out 2>&1
  grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/probe85-s$S.out | sed 's/ — .*//' | cut -c1-110
  grep -h -o 'AVSYNC[^|]*|[^|]*' $D/probe85-s$S/finger-report.md | sed 's/.*| //' | cut -c1-150
done
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
