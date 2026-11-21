#!/bin/bash
# T-576, QWOP: what the two outcomes are. A minute with a picture after every window, on the job's daemon (wjob) and on
# a hand-started one with v10 preloaded (wv10: the daemon's mmap and munmap as glibc 2.8 has them), and the player's
# own log of the first input events it was handed (keys-<label>.txt).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-qwop-2026-11-21b
HL=/media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser/deviceroot/hl
TC=build/webos-oe/toolchain/out-toolchain/x-tools/arm-webos-linux-gnueabi/bin/arm-webos-linux-gnueabi-gcc
T=$(mktemp -d)
pull() { printf 'grep -a "palm key\\|palm event\\|arrow keys\\|keyDown\\|keyUp\\|\\[jihad-bs\\] key" %s | tail -120\n' "$1" > $T/pull.sh; bash build/webos-oe/dev-sh.sh -t 30 $T/pull.sh > $D/keys-$2.txt 2>&1; }
echo "== $(date) the job's daemon"
python3 -I tools/device/finger/flash/game-round.py enyo $D --only qwop --seconds 60 --winshots --label wjob
pull /var/palm/jihad/enyo/daemon.log wjob
echo "== $(date) a hand daemon, v10"
$TC -O2 -march=armv7-a -mfloat-abi=softfp -std=gnu99 -shared -fPIC -Wall -o $T/jihad-pre-v10.so $D/src/v10.c -lpthread -ldl || exit 1
novacom put file://$HL/jihad-pre-v10.so < $T/jihad-pre-v10.so
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank LD_PRELOAD=$HL/jihad-pre-v10.so 2>&1 | tail -1
python3 -I tools/device/finger/flash/game-round.py enyo $D --only qwop --seconds 60 --winshots --label wv10
pull /var/palm/jihad/enyo/daemon-gpu.log wv10
bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
printf 'rm -f %s/jihad-pre-v10.so\n' "$HL" > $T/rm.sh; bash build/webos-oe/dev-sh.sh -t 20 $T/rm.sh
rm -rf $T
bash tools/device/close-usb-alert.sh 60
echo "== $(date) done"
