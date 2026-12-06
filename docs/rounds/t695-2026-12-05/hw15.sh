#!/bin/bash
# T-697, hw15 (2026-12-06): the decoded-picture queue for a hardware decoder (media.video-queue.hw-accel-size), 3
# (upstream) against 10 (the software queue), by the GPU's and the CPU's way, each three times interleaved, Enyo; each
# run's skips to a key picture (with how far behind) read from the daemon's log. Nothing pushed.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' $D/hw14.log 2>/dev/null; do sleep 20; done
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
k=0
for rep in 1 2 3; do
  for id in hw-play-480-q3-gpu hw-play-480-q10-gpu hw-play-480-q3-cpu hw-play-480-q10-cpu; do
    k=$((k+1)); R=$D/hw15-$k-$id
    python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/hw15-$k --clock --suite $D/suite11 --only $id > $R.out 2>&1
    printf "grep -a -c 'skips to the next key picture' /var/palm/jihad/enyo/daemon-gpu.log; grep -a 'skips to the next key picture' /var/palm/jihad/enyo/daemon-gpu.log | head -1 | sed 's/.*the video //' | cut -c1-40\n" > $T/s.sh
    S=$($DS -t 30 $T/s.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')
    echo "$id: $(grep -a -o 'frames=[0-9/]*' $D/hw15-$k/finger-enyo-$id.txt 2>/dev/null | tail -1) skips: $S"
  done
done
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
