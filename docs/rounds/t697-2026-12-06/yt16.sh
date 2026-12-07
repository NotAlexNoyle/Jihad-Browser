#!/bin/bash
# T-697, yt16 (2026-12-07): yt16 again with its fixes: youtube-seek-quality (a left Shift, the gesture a person makes
# in the quality menu, before each change) in the three shells; youtube-first-frame hardware and software in Enyo,
# twice more each; youtube-10min in Enyo on Big Buck Bunny (the live stream fails in software too: T-721).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t697-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
for sh in enyo mochi mojo; do
  python3 -I -B tools/device/finger/finger-run.py --shells $sh --round $D/yt16 --clock --with internet --only youtube-seek-quality > $D/yt16-sq-$sh.out 2>&1
  grep -a -E "^\[$sh\].*: (pass|fail)" $D/yt16-sq-$sh.out | sed 's/ — .*//' | cut -c1-100
  grep -h 'CHECK FAIL' $D/yt16/finger-$sh-youtube-seek-quality.txt 2>/dev/null | cut -c1-170 | head -6
done
for k in 1 2; do
  for v in hw sw; do
    python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/yt16-ff$k --clock --with internet --only youtube-first-frame-$v > $D/yt16-ff$k-$v.out 2>&1
    echo "first frame $v $k: $(grep -a -E '^\[enyo\].*: (pass|fail)' $D/yt16-ff$k-$v.out | sed 's/ — .*//; s/^.*: //' | cut -c1-40) $(grep -a 'probe ' $D/yt16-ff$k/finger-enyo-youtube-first-frame-$v.txt | tail -2 | cut -c1-200 | tr '\n' ' ')"
  done
done
echo "$(date '+%F %T') before ten minutes $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/yt16-10 --clock --with internet --only youtube-10min > $D/yt16-10.out 2>&1
grep -a -E '^\[enyo\].*: (pass|fail)' $D/yt16-10.out | sed 's/ — .*//' | cut -c1-100
grep -a 'probe min\|cpu \|CHECK FAIL' $D/yt16-10/finger-enyo-youtube-10min.txt | cut -c1-200 | head -30
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
