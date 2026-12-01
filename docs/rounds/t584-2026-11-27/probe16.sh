#!/bin/bash
# T-584, probe 16 (2026-12-01): the sound buffer's cap (the shim's JIHAD_FLASH_ALSA_MS) at 120 (the default), 80 and
# 60 ms in Enyo, script by script by turns: the piano's and the keys' sound against their pictures, the Spark clip, a
# game's minute with sound (dropouts and clicks: the risk of a smaller buffer). Twice over.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
for k in 1 2; do
for id in flash-sync-app-piano flash-sync-app-keys flash-sync-video-spark flash-game-sound; do for cap in 120 80 60; do
  t=cap$cap-$id; R=$D/probe16-$k-$t
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R --clock --suite $D/suite16 --only $t > $R.out 2>&1
  line="$(grep -E '^\[enyo\].*: (pass|fail|limit|known)' $R.out | sed 's/ — .*//' | cut -c8-70)"
  extra=$(python3 -I -c "
import json,sys,os
a=sys.argv[1]; s=sys.argv[2]; out=[]
if os.path.exists(a):
    j=json.load(open(a)); out.append('offsets ' + ' '.join(('-' if e.get('offset') is None else '%.0f' % e['offset']) for e in j['events']))
if os.path.exists(s):
    q=json.load(open(s)); out.append('dropouts %d clicks %d onsets %d' % (len(q.get('dropouts',[])), len(q.get('clicks',[])), len(q.get('onsets',[]))))
print(' | '.join(out))" $R/avsync-enyo-$t.json $R/sound-enyo-$t.json 2>&1 | tail -1)
  echo "$line | $extra" | cut -c1-230
done; done
echo "$(date '+%F %T') pass $k done $(bat)"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
