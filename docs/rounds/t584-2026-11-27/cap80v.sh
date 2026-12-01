#!/bin/bash
# T-584 (2026-12-01): the sound buffer's cap at 80 ms (probe16: the piano 2 of 2 and the keys 2 of 2 where 120 gave 0
# and 1, no dropout or click) checked in the three shells on the sound scripts that run longest or open and close their
# streams: the tone read for dropouts and clicks, the MP3 player, the long sound and a video, the drums, a card behind
# another app, the stream's close; and the four sync scripts. The cap set by its switch file (the shim reads it at a
# player's start), removed at the end.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
echo 'echo 80 > /media/internal/.jihad-flash-alsa-ms; cat /media/internal/.jihad-flash-alsa-ms' > $T/on.sh
echo 'rm -f /media/internal/.jihad-flash-alsa-ms; ls /media/internal/.jihad-flash-alsa-ms 2>&1 | tail -1' > $T/off.sh
echo "$(date '+%F %T') begun $(bat)"
echo "cap file: $($DS -t 30 $T/on.sh 2>&1 | tail -1)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/cap80v --clock \
  --only flash-sound-read,flash-app-mp3,flash-sound,flash-app-drums,flash-sound-background,flash-sound-close,flash-sync-app-piano,flash-sync-app-keys,flash-sync-video-spark,flash-sync-video-h264 > $D/cap80v.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/cap80v.out | sed 's/ — .*//' | cut -c1-110
for f in $D/cap80v/sound-*.json; do python3 -I -c "
import json,sys; q=json.load(open(sys.argv[1])); print('  ', sys.argv[1].split('sound-')[-1][:-5], 'dropouts %d clicks %d onsets %d' % (len(q.get('dropouts',[])), len(q.get('clicks',[])), len(q.get('onsets',[]))))" "$f"; done
for f in $D/cap80v/avsync-*.json; do python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); print('  ', sys.argv[1].split('avsync-')[-1][:-5], 'offsets', ' '.join(('-' if e.get('offset') is None else '%.0f' % e['offset']) for e in j['events']))" "$f"; done
grep -h 'given .* (cap' $D/cap80v/finger-*-daemon-tail.txt 2>/dev/null | sort | uniq -c | head -3 | cut -c1-140
echo "cap file removed: $($DS -t 30 $T/off.sh 2>&1 | tail -1)"
grep -E 'DEVICE FAIL|^report:' $D/cap80v.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
