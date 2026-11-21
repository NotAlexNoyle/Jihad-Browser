#!/bin/bash
# T-576, QWOP's player memory: what in the mmap shim keeps it flat. A preloaded library per run, five minutes each:
#   v0   an empty library (LD_PRELOAD's presence alone)
#   v1   mmap, mmap64, munmap and mremap handed straight to the kernel, with no lock and no bookkeeping
#   v2   mmap and mmap64 alone; v3 munmap alone; v4 mremap alone
# usage: run-bisect.sh <dir with v0.c v1.c> v0 v1 ...
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-qwop-2026-11-21b; SRC=$1; shift
HL=/media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser/deviceroot/hl
TC=build/webos-oe/toolchain/out-toolchain/x-tools/arm-webos-linux-gnueabi/bin/arm-webos-linux-gnueabi-gcc
T=$(mktemp -d)
for v in "$@"; do
  echo "== $(date) $v"
  $TC -O2 -march=armv7-a -mfloat-abi=softfp -std=gnu99 -shared -fPIC -Wall -o $T/jihad-pre-$v.so $SRC/$v.c -lpthread || exit 1
  novacom put file://$HL/jihad-pre-$v.so < $T/jihad-pre-$v.so
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-start.sh enyo about:blank LD_PRELOAD=$HL/jihad-pre-$v.so 2>&1 | tail -1
  python3 -I tools/device/finger/flash/game-round.py enyo $D --only qwop --seconds 150 --smaps --label $v
  bash build/webos-oe/dev-sh.sh -t 180 tools/device/finger/daemon-stop.sh enyo 2>&1 | tail -1
  printf 'rm -f %s/jihad-pre-%s.so\nls %s/ | grep -c jihad-pre\n' "$HL" "$v" "$HL" > $T/rm.sh; bash build/webos-oe/dev-sh.sh -t 20 $T/rm.sh
done
rm -rf $T
bash tools/device/close-usb-alert.sh 60
echo "== $(date) done"
