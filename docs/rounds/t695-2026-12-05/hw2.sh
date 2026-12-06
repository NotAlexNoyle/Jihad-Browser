#!/bin/bash
# T-695, hw2 (2026-12-06): as hw2, the engine with SharedPlanarYCbCrImage answering AsSharedPlanarYCbCrImage()
# (hw2's crash: README). The whole engine pushed (the three shells),
# then on Enyo each clip decoded by the hardware (media.jihad-omx.enabled, the module's self test first) and in
# software, captures compared (hw-compare.py); the module's own lines and the kernel's kept. Queued behind T-584's
# probe 81 and the engine's build.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' docs/rounds/t584-2026-11-27/probe81.log 2>/dev/null; do sleep 20; done
until grep -q 'engine build: exit' /tmp/claude-1000/s/261093294550/scratchpad/engine-after-bundle.log 2>/dev/null; do sleep 20; done
grep -q 'engine build: exit 0' /tmp/claude-1000/s/261093294550/scratchpad/engine-after-bundle.log || { echo 'the engine did not build'; echo 'exit 1'; exit 1; }
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
build/webos-oe/make-device-bundle.sh > $D/hw2-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/hw2-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/hw2-push.log | cut -c1-120)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
for c in 360-base 360-main 480-high 720-high; do
  for m in hw sw; do
    R=$D/hw2-$m-$c
    python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/hw2 --clock --suite $D/suite --only $m-$c > $R.out 2>&1
    echo "== $(grep -E '^\[enyo\].*: (pass|fail)' $R.out | sed 's/ — .*//' | cut -c1-80)"
    grep -hE 'CHECK FAIL' $D/hw2/finger-enyo-$m-$c.txt 2>/dev/null | cut -c1-220
    printf "grep -a 'jihad-omx\\\\]' /var/palm/jihad/enyo/daemon-gpu.log | grep -v 'the gate' | head -60\n" > $T/l.sh
    [ $m = hw ] && $DS -t 60 $T/l.sh 2>&1 | grep -v '^novacom' > $R-omx.txt && cut -c1-230 $R-omx.txt | head -40
  done
done
python3 -I $D/hw-compare.py $D/hw2 enyo
printf 'dmesg | grep -i "vidc\\|vcd\\|pmem\\|vdec" | tail -12; echo "arena lost: $(dmesg | grep -c "arena is not initialized")"\n' > $T/k.sh
$DS -t 30 $T/k.sh 2>&1 | grep -v '^novacom' | cut -c1-200
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
