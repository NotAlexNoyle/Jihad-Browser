#!/bin/bash
# J-016 A/B: flash-two-shells fails in the three shells since adapter2 pushed J-016's adapter (2026-11-28 00:13; it
# passed 11-27 13:35 with the adapter before it), with a movie drawing 0-1 frames/s from its start, taps unread, and
# the device's USB timing out (novacomd errno 110) through the runs. The ALSA shim is ruled out (ab4: as bad with its
# cap off) and the machine was 40-48 % busy. Here the adapter with only J-016 reverted (a pen down on a frozen card
# thaws it directly, as 99c17dd4 did; built 01:58 into adapter-deps/ab-j016-off, the tree's own source otherwise),
# flash-two-shells in Enyo and Mojo, then tonight's adapter (J-016, the tree's build) back and the same again.
# After bj2; t693's kinds waits on it.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/review-2026-11-27
until grep -q '^exit' docs/rounds/t702-2026-11-27/bj2.log 2>/dev/null; do sleep 30; done
online() { until novacom -l 2>/dev/null | grep -q topaz; do sleep 15; done; sleep 10; }
online
echo "$(date '+%F %T') begun $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
mkdir -p $R/adapter-ab
for a in off on; do
  online
  if [ $a = off ]; then ADAPTER_DIR=build/webos-oe/adapter-deps/ab-j016-off build/webos-oe/push-adapter.sh enyo mochi mojo > $R/adapter-ab/push-$a.log 2>&1
  else build/webos-oe/push-adapter.sh enyo mochi mojo > $R/adapter-ab/push-$a.log 2>&1; fi
  echo "$(date '+%F %T') J-016 $a pushed: exit $? $(tail -1 $R/adapter-ab/push-$a.log | cut -c1-140)"
  online
  bash tools/device/close-usb-alert.sh 60 | tail -1
  python3 -I -B tools/device/finger/finger-run.py --shells enyo,mojo --round $R/adapter-ab/$a --clock --only flash-two-shells > $R/adapter-ab/$a.out 2>&1; tail -1 $R/adapter-ab/$a.out
  grep -h -E 'flash-rate|wait-text|wait-changed|FAIL|CHECKS' $R/adapter-ab/$a/finger-*-flash-two-shells.txt 2>/dev/null | grep -v 'frame kept' | cut -c1-170 | sed "s/^/  J-016 $a: /"
  grep -a -c 'errno 110' /tmp/claude-1000/-home-notalexnoyle-eclipse-workspace-Jihad/54edbb70-d4b2-4b5a-8c1c-2a16671c9a26/tasks/b1s39ekgq.output 2>/dev/null | sed "s/^/  J-016 $a: novacomd's errno 110 lines so far: /"
done
online
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
echo "exit 0"
