#!/bin/bash
# T-584, the H.264 clip's spread (2026-11-29). This morning (lead.sh, 9:37 AM, the daemon of 08:48): Enyo's H.264
# offsets 21 33 -3 47 64 29 36 1. Today with the PCM opened ahead, the clock hold on cpu0 alone and a fresh restart:
# sync4 22..73 then 186-205; h264x -205..-1 and -160..31. The open-ahead A/B'd here (its file knob, no rebuild):
# off, on, off, on, Enyo, each run's offsets read. Queued after docs/rounds/t686-2026-11-27/keyboard.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/keyboard.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') begun $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
k=0
for v in 0 1 0 1; do
  k=$((k+1))
  echo "echo $v > /media/internal/.jihad-flash-alsa-preopen" | novacom run file://bin/sh > /dev/null 2>&1
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/h264ab-$k --clock --only flash-sync-video-h264 > $D/h264ab-$k.out 2>&1
  r=$(grep -E '^\[enyo\].*: (pass|fail|known|limit)' $D/h264ab-$k.out | sed 's/^[^:]*: //' | cut -c1-12)
  o=$(python3 -I -c "
import json,glob
for f in glob.glob('$D/h264ab-$k/avsync-enyo-*.json'):
  j=json.load(open(f)); print(' '.join('-' if e.get('offset') is None else '%.0f'%e['offset'] for e in j['events']))")
  echo "preopen $v (run $k): $r  $o"
done
novacom run file://bin/rm -- -f /media/internal/.jihad-flash-alsa-preopen < /dev/null
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
