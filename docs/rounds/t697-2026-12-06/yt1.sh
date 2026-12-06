#!/bin/bash
# T-697, yt1 (2026-12-06): YouTube's watch page (m.youtube.com, the lite technique, rows capped at 480), the play tapped,
# 60 s measured, in Enyo: the hardware decoder on, off, on (yt-play-hw.sh); each run's frame counts from the page's
# probe, the format fetched, the decoder module's lines. Waits for no other round: run it alone.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t697-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
novacom put file:///tmp/set-prefs.sh < tools/device/set-prefs.sh || { echo "put failed"; echo "exit 1"; exit 1; }
k=0
for hw in 1 0 1; do
  k=$((k+1))
  $DS -t 240 tools/device/finger/yt-play-hw.sh $hw 1 > $D/yt1-$k-hw$hw.txt 2>&1
  echo "$(date '+%F %T') run $k hw=$hw: $(grep -a -o '"frames[^}]*\|dropped[^,]*\|total[^,]*' $D/yt1-$k-hw$hw.txt | head -3 | tr '\n' ' ')"
  grep -a 'probe \|itag\|jihad-omx' $D/yt1-$k-hw$hw.txt | head -8 | cut -c1-200
done
printf 'rm -f /tmp/set-prefs.sh\n' > /tmp/claude-1000/s/261093294550/scratchpad/yt1-clean.sh
$DS -t 20 /tmp/claude-1000/s/261093294550/scratchpad/yt1-clean.sh > /dev/null 2>&1
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
