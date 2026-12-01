#!/bin/bash
# T-584, probe 24 (2026-12-01): why core 1 still flapped under the daemon's hold (probe23): the hold's every reply from
# powerd logged. One Spark run in Enyo with cpuwatch; the hold's lines and core 1's changes laid side by side.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "MPD on (the round's end): $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tail -1)"; rm -rf "$T"; }
trap restore EXIT
echo "$(date '+%F %T') begun"
build/webos-oe/make-device-bundle.sh > $D/probe24-bundle.log 2>&1 && build/webos-oe/push-engine-update.sh --daemon-only enyo > $D/probe24-push.log 2>&1; echo "push: exit $? $(tail -1 $D/probe24-push.log | cut -c1-100)"
R=$D/probe24
printf 'nohup /tmp/fl-cpuwatch 130 /tmp/fl-cpuwatch-p24.log > /dev/null 2>&1 < /dev/null &\necho started\n' > $T/cw.sh; $DS -t 20 $T/cw.sh >/dev/null 2>&1
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R --clock --suite $D/suite17 --only gap-spark > $R.out 2>&1
grep -E '^\[enyo\].*: (pass|fail)' $R.out | sed 's/ — .*//' | cut -c1-80
printf "grep -a -n -E 'core hold|engine up; serving|card connected|load done' /var/palm/jihad/enyo/daemon-gpu.log | tail -n 20\n" > $T/lines.sh
$DS -t 40 $T/lines.sh 2>&1 | grep -v '^novacom' | cut -c1-200
novacom get file:///tmp/fl-cpuwatch-p24.log > $R-cpu.txt < /dev/null 2>/dev/null
grep cpu1 $R-cpu.txt | tr '\n' ' ' | cut -c1-1200; echo
printf 'rm -f /tmp/fl-cpuwatch-p24.log\n' > $T/rm.sh; $DS -t 20 $T/rm.sh >/dev/null 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
