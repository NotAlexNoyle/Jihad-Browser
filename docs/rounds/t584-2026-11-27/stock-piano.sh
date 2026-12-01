#!/bin/bash
# T-584 (2026-12-01): the piano's first press in the STOCK browser (its own BrowserServer and adapter, the same player:
# flash/stock-bench.sh's copy under a test id), as piano-same-twice presses it: one key twice, then another, the sink
# recorded, the screen pictured before the first press. Twice over. Then the bench removed.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
mkdir -p $D/stock-piano
echo "$(date '+%F %T') begun"
bash tools/device/finger/flash/stock-bench.sh up 2>&1 | tail -2
for k in 1 2; do
cat > $T/run.sh <<DEV
[ -x /tmp/hwinput ] && [ -x /tmp/finger ] || { echo "no /tmp/hwinput or /tmp/finger"; exit 1; }
APP=net.riverstonerelay.stockbench
close_all() { for pid in \$(luna-send -n 1 palm://com.palm.applicationManager/running '{}' 2>/dev/null | tr ',' '\n' | grep -A1 "\"\$APP\"" | grep processid | sed 's/.*"processid": *"\([^"]*\)".*/\1/'); do luna-send -n 1 palm://com.palm.applicationManager/close "{\"processId\":\"\$pid\"}" >/dev/null 2>&1; done; }
close_all; usleep 500000
luna-send -n 1 palm://com.palm.applicationManager/launch '{"id":"net.riverstonerelay.stockbench","params":{"target":"http://192.168.1.245:8097/title/virtual-piano"}}' >/dev/null
sleep 25
mkdir -p /media/internal/jihad-finger
luna-send -n 1 palm://com.palm.systemmanager/takeScreenShot '{"file":"/media/internal/jihad-finger/stock-piano-$k.png"}' >/dev/null 2>&1
rm -f /media/internal/jihad-finger/stock-piano-$k.raw
/tmp/hwinput record pcm_output.monitor 14000 hwinput /media/internal/jihad-finger/stock-piano-$k.raw > /tmp/fl-stock-rec.out 2>&1 &
R=\$!
usleep 1500000; /tmp/finger tap 177 352
sleep 4; /tmp/finger tap 177 352
sleep 4; /tmp/finger tap 322 352
wait \$R
cat /tmp/fl-stock-rec.out | head -3
close_all
DEV
  $DS -t 120 $T/run.sh 2>&1 | grep -v '^novacom' | cut -c1-160
  novacom get file:///media/internal/jihad-finger/stock-piano-$k.raw > $D/stock-piano/stock-piano-$k.raw 2>/dev/null
  novacom get file:///media/internal/jihad-finger/stock-piano-$k.png > $D/stock-piano/stock-piano-$k.png 2>/dev/null
  novacom run file://bin/rm -- -f /media/internal/jihad-finger/stock-piano-$k.raw /media/internal/jihad-finger/stock-piano-$k.png < /dev/null
  python3 -I tools/host/sound-read.py $D/stock-piano/stock-piano-$k.raw --json $D/stock-piano/stock-piano-$k.json 2>&1 | head -2 | cut -c1-200
  python3 -I -c "
import json,sys; s=json.load(open(sys.argv[1])); print('  run $k onsets at s:', [round(o/44100.0,2) for o in s.get('onsets',[])])" $D/stock-piano/stock-piano-$k.json
done
bash tools/device/finger/flash/stock-bench.sh down 2>&1 | tail -1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
