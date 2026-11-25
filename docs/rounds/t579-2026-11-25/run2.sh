#!/bin/bash
# 2026-11-25 02:25. Mojo's flash-crash with the daemon's memory read after every step (three runs, each daemon's log
# kept: where do the 43 to 66 MB come), then the music player's ten minutes again in the three shells on the quiet wait
# that keeps the clock (the first run's wait of 600 s took 930 and the track of 630 s was over before the last check).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/review-2026-11-24; T=docs/rounds/t579-2026-11-25
FR="python3 -I -B tools/device/finger/finger-run.py"
LOOK=/tmp/claude-1000/-home-notalexnoyle-eclipse-workspace-Jihad/432ebdfd-41a2-4cee-9727-e7c0fd36d262/scratchpad/looksuite
batt() { echo "battery ($1): $(bash build/webos-oe/dev-sh.sh -t 20 tools/device/battery.sh 2>&1 | tr '\n' ' ' | cut -c1-300)"; }
bash tools/device/close-usb-alert.sh 60 | tail -1
batt before
for k in 1 2 3; do
  $FR --suite $LOOK --shells mojo --round $D/mojo-look$k --clock --no-end-check > $D/mojo-look$k.out 2>&1; tail -1 $D/mojo-look$k.out
  novacom get file:///var/palm/jihad/mojo/daemon-gpu.log 2>/dev/null | grep -a -i 'blocker\|purge\|memory\|jihad-flash\|load done\|update\|shed\|flush\|GC\|cycle' | grep -v 'texture source' | cut -c1-200 > $D/mojo-look$k-daemon.txt
  grep -a 'rss-within\|marked\|CLOCK [0-9]* s: line [0-9]* \(plugin-signal\|chrome\|tap\)' $D/mojo-look$k/finger-mojo-flash-crash-look.txt | sed 's/CHECK ok [0-9]*-rss-within: the daemon.s resident memory //' | cut -c1-90 | tr '\n' ';' | cut -c1-1800; echo
done
batt "before the music"
$FR --shells enyo,mochi,mojo --round $T/music2 --clock --only flash-app-music-10min > $T/music2.out 2>&1; tail -1 $T/music2.out
grep -a 'FAIL\|CHECKS\|audio-watched\|sound' $T/music2/finger-*.txt | sed "s#$T/music2/finger-##" | cut -c1-260
batt after
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit $?"
