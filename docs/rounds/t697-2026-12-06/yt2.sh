#!/bin/bash
# T-697, yt2 (2026-12-07): YouTube's watch page, the play tapped, 60 s measured (yt-play-hw.sh), the hardware decoder on,
# off, on, off, on; each run's two screenshots (30 s into the play and at its end) brought to the host. yt1 (04:47 AM):
# one hardware run at 360p dropped 2 of 709, one found the video paused at 0, the software run gave no probe.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t697-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
novacom put file:///tmp/set-prefs.sh < tools/device/set-prefs.sh || { echo "put failed"; echo "exit 1"; exit 1; }
k=0
for hw in 1 0 1 0 1; do
  k=$((k+1)); tag=yt2-$k-hw$hw
  $DS -t 240 tools/device/finger/yt-play-hw.sh $hw 1 https://m.youtube.com/watch?v=ZgZM0ewM4lU 480 $tag > $D/$tag.txt 2>&1
  echo "$(date '+%F %T') run $k hw=$hw: $(grep -a -o '"w":[0-9]*,"h":[0-9]*,"t":[0-9.]*,"paused":[a-z]*,"total":[0-9]*,"dropped":[0-9]*' $D/$tag.txt | head -1)"
  for s in a b; do novacom get file:///media/internal/jihad-stream/fl-ytplay-$tag-$s.png > $D/$tag-$s.png 2>/dev/null; [ -s $D/$tag-$s.png ] || rm -f $D/$tag-$s.png; done
  printf 'rm -f /media/internal/jihad-stream/fl-ytplay-%s-a.png /media/internal/jihad-stream/fl-ytplay-%s-b.png\n' $tag $tag > $T/rm.sh
  $DS -t 20 $T/rm.sh > /dev/null 2>&1
done
printf 'rm -f /tmp/set-prefs.sh\n' > $T/clean.sh; $DS -t 20 $T/clean.sh > /dev/null 2>&1
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
