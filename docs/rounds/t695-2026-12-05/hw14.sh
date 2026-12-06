#!/bin/bash
# T-697/T-718, hw14 (2026-12-06): the engine with the rotation fix (no DEAA on the daemon's GPU path) and the hardware
# decoder's skip threshold (400 ms), the daemon with the overlap of the frame turnaround (JIHAD_GPU_OVERLAP, off by
# default), each after its review's fixes; pushed whole with the adapter. Then on Enyo: the rotation page in hardware
# and software (suite9); the 480-row play by the GPU's and the CPU's way (the threshold now on), with the overlap on
# both ways and at zoom 1, a verify run of the overlap, and a run with the pipeline's timeline lines (suite10); the
# daemon's overlap and cpu-bands lines and the timeline kept. Waits for T-714's m1 and the go file.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' docs/rounds/t714-2026-12-06/m1.log 2>/dev/null && [ -f /tmp/claude-1000/s/261093294550/scratchpad/hw14.go ]; do sleep 20; done
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
build/webos-oe/build-adapter-pdk.sh enyo mochi mojo > $D/hw14-adapter-build.log 2>&1; r=$?; echo "$(date '+%F %T') adapter build: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/make-device-bundle.sh > $D/hw14-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/hw14-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/hw14-push.log | cut -c1-120)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-adapter.sh enyo mochi mojo > $D/hw14-adapter-push.log 2>&1; r=$?; echo "$(date '+%F %T') adapter push: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
bash tools/device/close-usb-alert.sh 60 | tail -1
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
run() {  # SUITE ID
  R=$D/hw14-$2
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/hw14 --clock --merge --suite $D/$1 --only $2 > $R.out 2>&1
  echo "== $(grep -E '^\[enyo\].*: (pass|fail|known|limit)' $R.out | sed 's/ — .*//' | cut -c1-80)"
  grep -hE 'CHECK FAIL' $D/hw14/finger-enyo-$2.txt 2>/dev/null | cut -c1-200
  grep -a -o 'frames=[0-9/]* first=[0-9]*ms' $D/hw14/finger-enyo-$2.txt 2>/dev/null | tail -1 | sed 's/^/   /'
  printf "grep -a 'T-697 overlap\\\\|cpu bands:\\\\|verify\\\\|Skipping\\\\|flush:\\\\|jihad-tl\\\\]\\\\|long tick\\\\|paint pipeline\\\\|gap hist' /var/palm/jihad/enyo/daemon-gpu.log | tail -n 20000 | gzip -c > /tmp/fl-hw14.gz\n" > $T/g.sh
  $DS -t 90 $T/g.sh > /dev/null 2>&1; novacom get file:///tmp/fl-hw14.gz > $R-lines.txt.gz < /dev/null 2>/dev/null
  zcat $R-lines.txt.gz 2>/dev/null | grep -a 'T-697 overlap:\|cpu bands:\|verify.*differ\|flush:' | tail -3 | cut -c1-230 | sed 's/^/   /'
}
run suite9 hw-rotate; run suite9 sw-rotate
run suite2 hw-play-480-high; run suite8 hw-play-480-high-cpu
for id in hw-play-480-ov-cpu hw-play-480-ov-gpu hw-play-480-vp-ov-cpu hw-play-480-ov-verify hw-play-480-timeline; do run suite10 $id; done
printf 'rm -f /tmp/fl-hw14.gz\n' > $T/rm.sh; $DS -t 20 $T/rm.sh > /dev/null 2>&1
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
