#!/bin/bash
# T-584, probe 17 (2026-12-01): the lane's beat a backstop only when the paint rects know the page (its first value
# 30 s, no look after a change). The daemon pushed. The two clips three times each in Enyo with their late pictures
# paired (suite8, every long tick logged); then the lane's and the page's scripts and the first key, three shells.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
v() { grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' "$1" | sed 's/ — .*//' | cut -c1-110; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe17-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe17-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe17-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
printf "grep -a -E 'long tick|plugin lane (closed|open)|lane: the next|paint rects|plugin lane: kept' /var/palm/jihad/enyo/daemon-gpu.log | tail -n 200\n" > $T/lines.sh
for k in 1 2 3; do for id in late-spark-a late-h264-a; do
  R=$D/probe17-$k-$id
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R --clock --suite $D/suite8 --only $id > $R.out 2>&1
  echo "$(grep -E '^\[enyo\].*: (pass|fail)' $R.out | sed 's/ — .*//' | cut -c1-80)"
  $DS -t 40 $T/lines.sh 2>&1 | grep -v '^novacom' > $R-lines.txt
  python3 -I $D/late-read.py $R/avsync-enyo-$id.json $R-lines.txt 2>&1 | cut -c1-260
done; done
echo "$(date '+%F %T') the clips done $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe17-lane --clock \
  --only flash-lane,flash-lane-beside,flash-input-cover,flash-wmode,flash-page-stack,flash-two-cards,flash-video-controls,flash-text,flash-layout,flash-background-card,flash-page-verify > $D/probe17-lane.out 2>&1; v $D/probe17-lane.out
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe17-first --clock --suite $D/suite9 > $D/probe17-first.out 2>&1; v $D/probe17-first.out
for j in $D/probe17-first/avsync-*.json; do python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); print('  ', sys.argv[1].split('avsync-')[-1][:-5], 'picture waits', [round(e.get('picture_wait') or -1) for e in j['events']])" "$j"; done
grep -E 'DEVICE FAIL|^report:' $D/probe17-lane.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
