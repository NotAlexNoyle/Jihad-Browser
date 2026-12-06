#!/bin/bash
# T-696 / T-695, hw6 (2026-12-06): the daemon whose children take none of its descriptors (hw5: the sound level's
# script held the vendor decoder's pipe and OMX_FreeHandle stood 9 to 13 s behind another card) and the engine with the
# video sink's lead (media.jihad.video-lead-ms; hw3: a <video>'s sound 110 ms before its picture). Pushed whole, then on
# Enyo: the card behind another twice, the error in mid-stream, a pause, two videos, a straight play (its close at the
# clip's end); the sync clip with the lead at 110 ms and without, in hardware and in software.
# Queued behind T-584's probe 84.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' docs/rounds/t584-2026-11-27/probe84.log 2>/dev/null; do sleep 20; done
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
build/webos-oe/make-device-bundle.sh > $D/hw6-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/hw6-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/hw6-push.log | cut -c1-120)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
run() {  # SUITE ID
  R=$D/hw6-$2
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/hw6 --clock --merge --suite $D/$1 --only $2 > $R.out 2>&1
  echo "== $(grep -E '^\[enyo\].*: (pass|fail)' $R.out | sed 's/ — .*//' | cut -c1-80)"
  grep -hE 'CHECK FAIL' $D/hw6/finger-enyo-$2.txt 2>/dev/null | cut -c1-220
  grep -a -o 'frames=[0-9/]* first=[0-9]*ms' $D/hw6/finger-enyo-$2.txt 2>/dev/null | tail -1
  grep -a -o 'stall=[0-9]* [a-z]*' $D/hw6/finger-enyo-$2.txt 2>/dev/null | tail -1
  grep -a -o 'tm [a-z]*=[0-9a-z]* [a-z]*' $D/hw6/finger-enyo-$2.txt 2>/dev/null | sort -u | tr '\n' ';'
  printf "grep -a 'jihad-omx\\\\]' /var/palm/jihad/enyo/daemon-gpu.log | grep -v 'the gate' | head -90\n" > $T/l.sh
  $DS -t 60 $T/l.sh 2>&1 | grep -v '^novacom' > $R-omx.txt && grep -v 'the port says\|core:\|selftest\|out: time\|reconfigure\|event:' $R-omx.txt | cut -c1-230 | head -22
}
for id in gb-behind gb-behind fb-error gb-pause two-videos; do run suite3 $id; done
for id in hw-play-360-main hw-sync-lead sw-sync-lead hw-sync sw-sync; do
  run suite2 $id
  grep -a -h -o 'the sound [-0-9.]* ms after its picture at the median, from [-0-9.]* to [-0-9.]*' $D/hw6/finger-report.md 2>/dev/null | tail -1
done
grep -h -o '| enyo | [a-z-]*sync[a-z-]* [^|]*| \*\*[a-z]*\*\* |[^|]*| CHECK [^|]*' $D/hw6/finger-report.md | cut -c1-260
printf 'dmesg | grep -i "vidc\\|vcd\\|pmem\\|vdec" | tail -6; echo "arena lost: $(dmesg | grep -c "arena is not initialized")"\n' > $T/k.sh
$DS -t 30 $T/k.sh 2>&1 | grep -v '^novacom' | cut -c1-200
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
