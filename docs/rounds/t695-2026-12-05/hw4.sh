#!/bin/bash
# T-696, hw4 (2026-12-06): the engine with the give-back, the watcher and the test hooks (its review's fixes in:
# review-t696-2026-12-06.md) pushed whole (the three shells), then on Enyo: suite3 (software by itself at a failed
# open, a hung open, an error and no pictures in mid-stream; the decoder given back at a pause and behind another
# card; two videos at once), and as a regression the first suite's 360 main and 720 high and suite2's steps and
# Media Source change of size, in hardware. Queued behind T-584's probe 83.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' docs/rounds/t584-2026-11-27/probe83.log 2>/dev/null; do sleep 20; done
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
build/webos-oe/make-device-bundle.sh > $D/hw4-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/hw4-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/hw4-push.log | cut -c1-120)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
run() {  # SUITE ID
  R=$D/hw4-$2
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/hw4 --clock --merge --suite $D/$1 --only $2 > $R.out 2>&1
  echo "== $(grep -E '^\[enyo\].*: (pass|fail)' $R.out | sed 's/ — .*//' | cut -c1-80)"
  grep -hE 'CHECK FAIL' $D/hw4/finger-enyo-$2.txt 2>/dev/null | cut -c1-220
  grep -a -o 'frames=[0-9/]* first=[0-9]*ms' $D/hw4/finger-enyo-$2.txt 2>/dev/null | tail -1
  grep -a -o 'stall=[0-9]* [a-z]*' $D/hw4/finger-enyo-$2.txt 2>/dev/null | tail -1
  grep -a -o 'tm [a-z]*=[0-9a-z]* [a-z]*' $D/hw4/finger-enyo-$2.txt 2>/dev/null | sort -u | tr '\n' ';'
  printf "grep -a 'jihad-omx\\\\]' /var/palm/jihad/enyo/daemon-gpu.log | grep -v 'the gate' | head -90\n" > $T/l.sh
  $DS -t 60 $T/l.sh 2>&1 | grep -v '^novacom' > $R-omx.txt && grep -v 'the port says\|core:\|selftest\|out: time\|reconfigure\|event:' $R-omx.txt | cut -c1-230 | head -22
}
for id in fb-open-fail fb-open-hang fb-error fb-no-picture gb-pause gb-behind two-videos; do run suite3 $id; done
for id in hw-360-main hw-720-high; do run suite $id; done
for id in hw-steps hw-mse-switch; do run suite2 $id; done
printf 'dmesg | grep -i "vidc\\|vcd\\|pmem\\|vdec" | tail -6; echo "arena lost: $(dmesg | grep -c "arena is not initialized")"\n' > $T/k.sh
$DS -t 30 $T/k.sh 2>&1 | grep -v '^novacom' | cut -c1-200
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
