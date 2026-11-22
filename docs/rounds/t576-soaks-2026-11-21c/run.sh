#!/bin/bash
# T-576: is the memory that grows with a game's restarts the player's own? Red Ball 4, 15 minutes from the emulated
# hardware keyboard (the stock browser takes its keys from one), in the stock browser (its player lives in
# /usr/bin/BrowserServer: stock-rss.txt, a sample every 30 s) and in Enyo (enyo-hw.json).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-soaks-2026-11-21c
F=tools/device/finger/suite/fixtures/kernel-kbd.sh
T=$(mktemp -d)
echo "== $(date) kernel keyboard up"; bash $F up enyo
echo "== $(date) stock"
bash tools/device/finger/flash/stock-bench.sh up 2>&1 | tail -1
bash build/webos-oe/dev-sh.sh -t 30 $D/sampler.sh 1200 | tail -1
JIHAD_KERNEL_KEYS=1 python3 -I tools/device/finger/flash/game-round.py stock $D --only red-ball-4-v3 --seconds 450
printf 'cat /media/internal/jihad-rss.txt; rm -f /media/internal/jihad-rss.txt\n' > $T/pull.sh; bash build/webos-oe/dev-sh.sh -t 30 $T/pull.sh > $D/stock-rss.txt 2>&1
bash tools/device/finger/flash/stock-bench.sh down 2>&1 | tail -1
echo "== $(date) enyo, hardware keys"
JIHAD_KERNEL_KEYS=1 python3 -I tools/device/finger/flash/game-round.py enyo $D --only red-ball-4-v3 --seconds 450 --smaps --label enyo-hw
echo "== $(date) kernel keyboard down"; bash $F down enyo
rm -rf $T
bash tools/device/close-usb-alert.sh 60
echo "== $(date) done"
