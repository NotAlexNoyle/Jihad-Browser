#!/bin/bash
# T-697, yt4 (2026-12-07): yt-play-hw.sh (the job daemon, the card launched with its target, the tap at 25 s) twice with the
# hardware decoder, each run's daemon log kept whole: yt2's hardware runs stayed at 0:00 while yt3's finger runs (a hand
# daemon, the tap on the video's rect) played 2 of 2. Screenshots as yt2.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t697-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
novacom put file:///tmp/set-prefs.sh < tools/device/set-prefs.sh || { echo "put failed"; echo "exit 1"; exit 1; }
k=0
for hw in 1 1; do
  k=$((k+1)); tag=yt4-$k-hw$hw
  $DS -t 240 tools/device/finger/yt-play-hw.sh $hw 1 https://m.youtube.com/watch?v=ZgZM0ewM4lU 480 $tag > $D/$tag.txt 2>&1
  echo "$(date '+%F %T') run $k hw=$hw: $(grep -a -o '"w":[0-9]*,"h":[0-9]*,"t":[0-9.]*,"paused":[a-z]*,"total":[0-9]*,"dropped":[0-9]*' $D/$tag.txt | head -1)"
  for s in a b; do novacom get file:///media/internal/jihad-stream/fl-ytplay-$tag-$s.png > $D/$tag-$s.png 2>/dev/null; [ -s $D/$tag-$s.png ] || rm -f $D/$tag-$s.png; done
  novacom get file:///tmp/fl-ytlog-$tag.gz > $D/$tag-log.txt.gz 2>/dev/null
  echo "   log: $(zcat $D/$tag-log.txt.gz 2>/dev/null | grep -a -c .) lines; $(grep -a 'play()' $D/$tag.txt | head -3 | cut -c40-120 | tr '\n' ' ')"
  printf 'rm -f /media/internal/jihad-stream/fl-ytplay-%s-a.png /media/internal/jihad-stream/fl-ytplay-%s-b.png /tmp/fl-ytlog-%s.gz; rmdir /media/internal/jihad-stream 2>/dev/null\n' $tag $tag $tag > $T/rm.sh
  $DS -t 20 $T/rm.sh > /dev/null 2>&1
done
printf 'rm -f /tmp/set-prefs.sh\n' > $T/clean.sh; $DS -t 20 $T/clean.sh > /dev/null 2>&1
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
