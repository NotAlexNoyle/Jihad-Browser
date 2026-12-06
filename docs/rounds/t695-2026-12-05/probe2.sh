#!/bin/bash
# T-695, experiment 0, second part (2026-12-05): probe2-dev.sh on the device with the probe's new switches (the main
# and high clips with their times, dumps, the copy's time, a flush, two decoders), then each dumped picture against
# FFmpeg's on the host (tools/host/omx-picture-compare.py; a picture written beside it to be looked at). Queued behind
# T-584's probe 77.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
until grep -q '^exit' docs/rounds/t584-2026-11-27/probe77.log 2>/dev/null; do sleep 20; done
echo "$(date '+%F %T') start"
C=~/.cache/jihad-push-tmp
novacom run file://bin/mkdir -- -p /media/internal/jihad-omx < /dev/null
novacom put file:///media/internal/jihad-omx/omx-probe < tools/device/omx-probe/out/omx-probe
novacom run file://bin/chmod -- 755 /media/internal/jihad-omx/omx-probe < /dev/null
for c in 360 480 360-main 480-high 720-high; do novacom put file:///media/internal/jihad-omx/clip30h264-$c.h264 < $C/clip30h264-$c.h264; done
for c in 360-main 480-high 720-high; do novacom put file:///media/internal/jihad-omx/clip30h264-$c.pts < $C/clip30h264-$c.pts; done
bash build/webos-oe/dev-sh.sh -t 600 $D/probe2-dev.sh > $D/probe2.txt 2>&1; echo "probe: exit $?"
mkdir -p $D/dumps
for f in $(grep -o 'd-[a-z0-9]*-[0-9]*\.raw' $D/probe2.txt | sort -u); do novacom get file:///media/internal/jihad-omx/$f > $D/dumps/$f < /dev/null; done
ls -la $D/dumps | tail -n +2 | cut -c24-
printf 'rm -rf /media/internal/jihad-omx; ls -d /media/internal/jihad-omx 2>&1 | head -1\n' > $D/.rm.sh; bash build/webos-oe/dev-sh.sh -t 30 $D/.rm.sh 2>&1 | grep -v '^novacom' | tail -1; rm -f $D/.rm.sh
grep -E "^== |RESULT|FAIL|STALL|killed|output format|reconfigured|pictures' times|copied out|the flush|flush after|on from|picture [0-9]+:|the first picture|arena" $D/probe2.txt | cut -c1-260
# each dump against FFmpeg's picture of its time (the format by the run's own "reconfigured" line)
cmp1() {   # RUN W H CLIP
  local fmt=tile; grep -A12 "^== $1 " $D/probe2.txt | grep -m1 'reconfigured' | grep -q 'colour format 0x15' && fmt=nv12
  local st sl; st=$(grep -A12 "^== $1 " $D/probe2.txt | grep -m1 'reconfigured' | sed -E 's/.*stride ([0-9]+) slice ([0-9]+).*/\1/'); sl=$(grep -A12 "^== $1 " $D/probe2.txt | grep -m1 'reconfigured' | sed -E 's/.*stride ([0-9]+) slice ([0-9]+).*/\2/')
  for f in $D/dumps/d-$1-*.raw; do
    [ -s "$f" ] || continue
    n=${f##*-}; n=${n%.raw}; t=$(grep -A30 "^== $1 " $D/probe2.txt | grep -m1 "picture $n: time" | sed -E 's/.*time ([0-9]+) us.*/\1/')
    echo "-- $1 picture $n ($fmt, stride $st slice $sl, time $t us)"
    OMX_STRIDE=$st OMX_SLICE=$sl python3 -I tools/host/omx-picture-compare.py $f $2 $3 $fmt $C/$4.h264 "$t" $D/dumps/d-$1-$n.png 2>&1 | cut -c1-200
  done
}
cmp1 main360 640 360 clip30h264-360-main
cmp1 high480 854 480 clip30h264-480-high
cmp1 high720 1280 720 clip30h264-720-high
cmp1 lin360 640 360 clip30h264-360-main
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
