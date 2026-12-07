#!/bin/bash
# T-697, yt6 (2026-12-07): yt5 again with the retry rule counting the pictures shown (an early end moved currentTime
# to the end in yt5 and the retry was refused): deployed, youtube-no-next in Enyo, three hardware runs. The refusal
# line now says whether the element had a start and how many pictures it showed.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t697-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
build/webos-oe/make-device-bundle.sh > $D/yt6-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/yt6-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/yt6-push.log | cut -c1-100)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-adapter.sh enyo mochi mojo > $D/yt6-adapter-push.log 2>&1; r=$?; echo "$(date '+%F %T') adapter push: exit $r"
bash tools/device/close-usb-alert.sh 60 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/yt6-nonext --clock --with internet --only youtube-no-next > $D/yt6-nonext.out 2>&1
grep -a -E '^\[enyo\].*: (pass|fail)' $D/yt6-nonext.out | sed 's/ — .*//' | cut -c1-100; grep -a -h 'CHECK FAIL' $D/yt6-nonext/finger-*.txt 2>/dev/null | cut -c1-160
novacom put file:///tmp/set-prefs.sh < tools/device/set-prefs.sh || { echo "put failed"; echo "exit 1"; exit 1; }
for k in 1 2 3; do
  tag=yt6-$k-hw1
  $DS -t 240 tools/device/finger/yt-play-hw.sh 1 1 https://m.youtube.com/watch?v=ZgZM0ewM4lU 480 $tag > $D/$tag.txt 2>&1
  echo "$(date '+%F %T') run $k: $(grep -a -o '"w":[0-9]*,"h":[0-9]*,"t":[0-9.]*,"paused":[a-z]*,"total":[0-9]*,"dropped":[0-9]*' $D/$tag.txt | head -1)"
  grep -a 'play()' $D/$tag.txt | cut -c40-150 | head -4
  for s in a b; do novacom get file:///media/internal/jihad-stream/fl-ytplay-$tag-$s.png > $D/$tag-$s.png 2>/dev/null; [ -s $D/$tag-$s.png ] || rm -f $D/$tag-$s.png; done
  novacom get file:///tmp/fl-ytlog-$tag.gz > $D/$tag-log.txt.gz 2>/dev/null
  printf 'rm -f /media/internal/jihad-stream/fl-ytplay-%s-a.png /media/internal/jihad-stream/fl-ytplay-%s-b.png /tmp/fl-ytlog-%s.gz; rmdir /media/internal/jihad-stream 2>/dev/null\n' $tag $tag $tag > $T/rm.sh
  $DS -t 20 $T/rm.sh > /dev/null 2>&1
done
printf 'rm -f /tmp/set-prefs.sh\n' > $T/clean.sh; $DS -t 20 $T/clean.sh > /dev/null 2>&1
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
