#!/bin/bash
# T-695, the first experiment (2026-12-05): does the device's AVC decoder give LINEAR NV12 when asked? T-594's probe
# asked 0x7FA30C00 and was refused (0x80001005); the open-source twin of this component takes two output formats, the
# tiled one and OMX_COLOR_FormatYUV420SemiPlanar (0x15) (docs/rounds/t695-2026-12-05/brief.md). If the device takes
# 0x15 and its pictures come out linear, the engine's decoder module needs no de-tile. The probe of T-594
# (tools/device/omx-probe) run as the daemon runs: the 360 clip as it comes, then asked 0x15, then the 480 clip asked
# 0x15. Queued behind probe76. Its device folder /media/internal/jihad-omx is made and removed by the device script.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
until grep -q "^exit" docs/rounds/t584-2026-11-27/probe76.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
[ -x tools/device/omx-probe/out/omx-probe ] || bash tools/device/omx-probe/build.sh
novacom run file://bin/mkdir -- -p /media/internal/jihad-omx < /dev/null
novacom put file:///media/internal/jihad-omx/omx-probe < tools/device/omx-probe/out/omx-probe
novacom run file://bin/chmod -- 755 /media/internal/jihad-omx/omx-probe < /dev/null
for c in 360 480; do novacom put file:///media/internal/jihad-omx/clip30h264-$c.h264 < ~/.cache/jihad-push-tmp/clip30h264-$c.h264; done
bash build/webos-oe/dev-sh.sh -t 300 $D/probe-dev.sh > $D/probe.txt 2>&1; echo "probe: exit $?"
grep -E "arena|== |RESULT|FAIL|STALL|reconfigured|killed|executing|event:|output format|port " $D/probe.txt | head -40
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
