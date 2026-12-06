#!/bin/bash
# T-695, hw3 (2026-12-06): engine 0146 as hw2 left it on the device. On Enyo the first suite again (its "fail" in hw2
# was the scripts' own log pattern: brackets read as a set) and suite2: Media Source Extensions, a change of size in
# mid-stream, a pause, a resume and seeks timed, the sound against the picture, and a straight play's frame counts at
# 360, 480 and 720 rows; each in hardware and in software, the captures compared. Queued behind T-584's probe 82.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' docs/rounds/t584-2026-11-27/probe82.log 2>/dev/null; do sleep 20; done
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
for S in suite suite2; do
  for f in $D/$S/hw-*.test; do
    c=$(basename $f .test); c=${c#hw-}
    for m in hw sw; do
      R=$D/hw3-$m-$c
      python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/hw3 --clock --merge --suite $D/$S --only $m-$c > $R.out 2>&1
      echo "== $(grep -E '^\[enyo\].*: (pass|fail)' $R.out | sed 's/ — .*//' | cut -c1-80)"
      grep -hE 'CHECK FAIL' $D/hw3/finger-enyo-$m-$c.txt 2>/dev/null | cut -c1-220
      grep -a -o 'frames=[0-9/]* first=[0-9]*ms' $D/hw3/finger-enyo-$m-$c.txt 2>/dev/null | tail -1
      grep -a -o 'tm [a-z]*=[0-9a-z]* [a-z]*' $D/hw3/finger-enyo-$m-$c.txt 2>/dev/null | sort -u | tr '\n' ';'
      grep -a -h -o 'the sound [-0-9.]* ms after its picture at the median, from [-0-9.]* to [-0-9.]*' $D/hw3/finger-enyo-$m-$c.txt 2>/dev/null | tail -1
      printf "grep -a 'jihad-omx\\\\]' /var/palm/jihad/enyo/daemon-gpu.log | grep -v 'the gate' | head -80\n" > $T/l.sh
      [ $m = hw ] && $DS -t 60 $T/l.sh 2>&1 | grep -v '^novacom' > $R-omx.txt && grep -v 'the port says\|core:\|selftest' $R-omx.txt | cut -c1-200 | head -24
    done
  done
done
python3 -I $D/hw-compare.py $D/hw3 enyo
printf 'dmesg | grep -i "vidc\\|vcd\\|pmem\\|vdec" | tail -6; echo "arena lost: $(dmesg | grep -c "arena is not initialized")"\n' > $T/k.sh
$DS -t 30 $T/k.sh 2>&1 | grep -v '^novacom' | cut -c1-200
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
