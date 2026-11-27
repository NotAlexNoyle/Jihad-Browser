#!/bin/bash
# T-699: Mojo's daemon over its memory mark at the end of flash-crash in four runs of ten (2026-11-24), Enyo's and
# Mochi's never. What was missing: a failing run's WHOLE daemon log. Ten runs of flash-crash on Mojo, each run's
# daemon log (the suite's daemon begins it afresh at every script) and its memory at the end kept beside its text;
# then three on Enyo as the control. After T-584's first round.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t699-2026-11-27
until grep -q '^exit' docs/rounds/t584-2026-11-27/round1.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun: $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
for sh in mojo mojo mojo mojo mojo mojo mojo mojo mojo mojo enyo enyo enyo; do
  k=$(( $(ls $D/run-*.out 2>/dev/null | wc -l) + 1 ))
  python3 -I -B tools/device/finger/finger-run.py --shells $sh --round $D/r$k --clock --only flash-crash > $D/run-$k.out 2>&1
  { novacom get file:///var/palm/jihad/$sh/daemon-gpu.log > $D/r$k-daemon.log; } 2>/dev/null
  gzip -9 -f $D/r$k-daemon.log
  echo "$(date '+%F %T') run $k ($sh): $(grep -h 'rss-within' $D/r$k/finger-*.txt 2>/dev/null | cut -c1-200) | $(tail -1 $D/run-$k.out | cut -c1-80)"
  bash tools/device/close-usb-alert.sh 30 | tail -1
done
echo "$(date '+%F %T') ended: $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
echo "exit 0"
