#!/bin/bash
# probe2 (2026-11-28): probe.sh again with each decode's output whole: probe-dev.sh kept its first 45 lines, which the
# decoder's 35-line component list nearly filled, so everything after "executing" (the event, the RESULT) was cut and
# the files deleted. Queued last, after the Mojo handoff read.
# T-594: the OMX probe again (2026-11-11's two decodes hung with nothing written: stdout block-buffered into a killed
# process). The probe now writes each line at once, gives up on a stall after 5 s with what it saw, and follows the
# output port's change. Last in the device queue.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t594-2026-11-27
until grep -q "^exit" docs/rounds/handoffs-2026-11-28/mojo-read.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
novacom run file://bin/mkdir -- -p /media/internal/jihad-omx < /dev/null
novacom put file:///media/internal/jihad-omx/omx-probe < tools/device/omx-probe/out/omx-probe
novacom run file://bin/chmod -- 755 /media/internal/jihad-omx/omx-probe < /dev/null
for c in 360 480; do novacom put file:///media/internal/jihad-omx/clip30h264-$c.h264 < ~/.cache/jihad-push-tmp/clip30h264-$c.h264; done
bash build/webos-oe/dev-sh.sh -t 300 $D/probe2-dev.sh > $D/probe2.txt 2>&1; echo "probe: exit $?"
cat $D/probe2.txt | grep -E "arena|== |RESULT|FAIL|STALL|reconfigured|killed|executing|event:" | head -30
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
