#!/bin/bash
# T-584: does the device's player time a video's pictures by snd_pcm_delay? (queued after audio-probe.sh; the shim of
# 841f2745 reaches the device with the t679 re-run's push.) The two sync clips in Enyo with the shim taking 0, 60 and
# 200 ms off each delay answer (/media/internal/.jihad-flash-alsa-delay-ms, read at each stream's setup). If the player
# times its pictures by that clock, the sound-before-picture offsets move by about those amounts (spark's -60 to 0 and
# +140); if not, nothing moves. The shim's own lines say whether the player asked at all. The file is removed at the end.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' $D/audio-probe.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') begun $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
printf "grep -a 'jihad-alsa' /var/palm/jihad/enyo/daemon-gpu.log | tail -n 6\n" > $T/al.sh
S=flash-sync-video-spark,flash-sync-video-h264
for ms in 0 60 200; do
  if [ $ms = 0 ]; then novacom run file://bin/rm -- -f /media/internal/.jihad-flash-alsa-delay-ms < /dev/null
  else echo $ms | novacom put file:///media/internal/.jihad-flash-alsa-delay-ms; fi
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/dl$ms --clock --only $S > $D/dl$ms.out 2>&1; tail -1 $D/dl$ms.out
  $DS -t 30 $T/al.sh 2>&1 | cut -c1-200 | sed "s/^/  $ms ms: /"
  python3 -I -c "
import json
for t in json.load(open('$D/dl$ms/finger-report.json'))['tests']:
    j = json.load(open('$D/dl$ms/avsync-enyo-%s.json' % t['id']))
    print('  $ms ms', t['id'], 'paired', j.get('paired'), 'median', j.get('offset_median'), 'min', j.get('offset_min'), 'max', j.get('offset_max'))" 2>&1
done
novacom run file://bin/rm -- -f /media/internal/.jihad-flash-alsa-delay-ms < /dev/null
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
echo "exit 0"
