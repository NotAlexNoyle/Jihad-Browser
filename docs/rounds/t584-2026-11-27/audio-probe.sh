#!/bin/bash
# T-584 audio probe (queued after docs/rounds/t679-2026-11-27/rerun.sh), from round 2's readings:
#  1. the first sound after a quiet spell (Enyo, suite3/keys-idle.test): key 0 after the load, after 15 s of quiet, twice
#     3 s apart, key 2 after 12 s more; the sound server's streams every 250 ms (pa-log.sh) and the daemon's audio lines
#     (its watch's "raised to 100 % as it opened", the shim's "[jihad-alsa]", the clicks) kept beside it;
#  2. why the stock browser's recordings were silent (round 2: peak 0 on both sync clips and both games): the same
#     stream log over its two sync clips, to read whether its player's stream is there and at what volume.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t679-2026-11-27/rerun.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun battery: $(bat)"
novacom put file:///media/internal/fl-pa-log.sh < $D/pa-log.sh
mkdir -p $D/r3probe $D/vsync3
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
palog() { printf 'nohup sh /media/internal/fl-pa-log.sh %s /media/internal/fl-pa-%s.log > /dev/null 2>&1 < /dev/null &\necho started\n' "$1" "$2" > $T/pa.sh; $DS -t 20 $T/pa.sh 2>&1 | tail -1; }

palog 90 enyo
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/r3probe --clock --suite $D/suite3 > $D/r3probe.out 2>&1; tail -1 $D/r3probe.out
grep -h -E 'log: |onsets|AVSYNC' $D/r3probe/finger-enyo-keys-idle.txt 2>/dev/null | cut -c1-260
printf "grep -a -n -E 'flash audio|jihad-alsa|clickAt|stage tap|plugin lane open' /var/palm/jihad/enyo/daemon-gpu.log | tail -n 120\n" > $T/dl.sh
$DS -t 30 $T/dl.sh > $D/r3probe/enyo-daemon-audio.txt 2>&1; wc -l < $D/r3probe/enyo-daemon-audio.txt
sleep 20
novacom get file:///media/internal/fl-pa-enyo.log > $D/r3probe/pa-enyo.log; echo "enyo stream log: $(grep -c '^T ' $D/r3probe/pa-enyo.log) readings, $(tail -1 $D/r3probe/pa-enyo.log)"

bash tools/device/finger/flash/stock-bench.sh up 2>&1 | tail -1
palog 200 stock
python3 -I tools/device/finger/flash/video-round.py stock $D/vsync3 --sync > $D/vsync3-stock.out 2>&1; grep -E '^gen-sync' $D/vsync3-stock.out
bash tools/device/finger/flash/stock-bench.sh down 2>&1 | tail -1
printf 'while ! grep -q END /media/internal/fl-pa-stock.log 2>/dev/null; do sleep 5; done; echo done\n' > $T/w.sh; $DS -t 240 $T/w.sh 2>&1 | tail -1
novacom get file:///media/internal/fl-pa-stock.log > $D/vsync3/pa-stock.log; echo "stock stream log: $(grep -c '^T ' $D/vsync3/pa-stock.log) readings"
grep -E 'Sink Input #|Volume: 0|Corked|application.name|process.id' $D/vsync3/pa-stock.log | sort | uniq -c | sort -rn | head -12
novacom run file://bin/rm -- -f /media/internal/fl-pa-log.sh /media/internal/fl-pa-enyo.log /media/internal/fl-pa-stock.log < /dev/null
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended battery: $(bat)"
echo "exit 0"
