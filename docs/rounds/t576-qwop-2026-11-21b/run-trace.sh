#!/bin/bash
# T-576, QWOP's player memory: where its anonymous mappings come from. render/goanna/test/mmaptrace_shim.c preloaded into
# a hand-started Enyo daemon (active in plugin-container alone), QWOP played 5 minutes (--smaps), the daemon stopped and the
# shim removed; the shim's last summary pulled here (mmaptrace.txt), and the player library for its symbols.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-qwop-2026-11-21b
HL=/media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser/deviceroot/hl
TC=build/webos-oe/toolchain/out-toolchain/x-tools/arm-webos-linux-gnueabi/bin/arm-webos-linux-gnueabi-gcc
T=$(mktemp -d)
$TC -O2 -march=armv7-a -mfloat-abi=softfp -std=gnu99 -shared -fPIC -Wall -o $T/jihad-mmaptrace.so docs/rounds/t576-qwop-2026-11-21b/src/v11.c -lpthread -ldl || exit 1
novacom put file://$HL/jihad-mmaptrace.so < $T/jihad-mmaptrace.so
printf 'mkdir -p /media/internal/jihad-stream; rm -f /media/internal/jihad-stream/mmaptrace.*.txt\n' > $T/clean.sh; bash build/webos-oe/dev-sh.sh -t 20 $T/clean.sh
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank LD_PRELOAD=$HL/jihad-mmaptrace.so 2>&1 | tail -3
echo "== $(date) qwop"
python3 -I tools/device/finger/flash/game-round.py enyo $D --only qwop --seconds 150 --smaps --label v11
# the summary pulled BEFORE daemon-stop.sh, which deletes /media/internal/jihad-stream (the 2026-11-21 review, F-006)
printf 'ls -la /media/internal/jihad-stream/mmaptrace.*.txt\nfor f in /media/internal/jihad-stream/mmaptrace.*.txt; do echo "== $f"; cat $f; done\nrm -f /media/internal/jihad-stream/mmaptrace.*.txt\ngrep -a "mmaptrace" /var/palm/jihad/enyo/daemon-gpu.log | tail -5\n' > $T/pull.sh
bash build/webos-oe/dev-sh.sh -t 30 $T/pull.sh > $D/mmaptrace-v11.txt 2>&1
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -2
printf 'rm -f %s/jihad-mmaptrace.so\nls %s/jihad-mmaptrace.so 2>&1\n' "$HL" "$HL" > $T/rm.sh; bash build/webos-oe/dev-sh.sh -t 20 $T/rm.sh
rm -rf $T
bash tools/device/close-usb-alert.sh 60
