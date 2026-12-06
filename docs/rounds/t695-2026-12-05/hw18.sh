#!/bin/bash
# T-697, hw18 (2026-12-06): the hardware decoder's skip threshold (media.jihad-omx.skip-behind-ms) at 400, 1500 and
# 4000 ms, the CPU's way, the decoded queue 10, three times each interleaved, Enyo; each run's skips read. Nothing pushed.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
k=0
for rep in 1 2 3; do
  for th in 400 1500 4000; do
    k=$((k+1)); id=hw-play-480-sk$th
    python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/hw18-$k --clock --suite $D/suite11 --only $id > $D/hw18-$k.out 2>&1
    printf "grep -a -c 'skips to the next key picture' /var/palm/jihad/enyo/daemon-gpu.log; grep -a -c 'flush: OMX' /var/palm/jihad/enyo/daemon-gpu.log\n" > $T/s.sh
    S=$($DS -t 30 $T/s.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')
    echo "$id: $(grep -a -o 'frames=[0-9/]*' $D/hw18-$k/finger-enyo-$id.txt 2>/dev/null | tail -1) skips, flushes: $S"
  done
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
