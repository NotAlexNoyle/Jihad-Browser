#!/bin/bash
# T-584, probe 20 (2026-12-01): where a late single picture is held. Each stage of a movie's frame logs its gaps of
# 100 ms or more with the wall clock (JIHAD_FRAME_GAP_MS: the player's show in the plugin child, the daemon's receipt
# of it, the lane's publish to the card), beside the main thread's long ticks; late-read.py lays them against each
# event outside the bar. Full push (the instrument is in the engine and the daemon; off unless asked). Spark four
# times and H.264 three in Enyo, Spark twice in Mochi.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe20-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/probe20-push.log 2>&1; r=$?; echo "$(date '+%F %T') full push: exit $r $(tail -1 $D/probe20-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
bash tools/device/close-usb-alert.sh 60 | tail -1
k=0
for run in enyo:gap-spark enyo:gap-h264 enyo:gap-spark enyo:gap-h264 enyo:gap-spark enyo:gap-h264 enyo:gap-spark mochi:gap-spark mochi:gap-spark; do
  SH=${run%%:*}; id=${run#*:}; k=$((k+1)); R=$D/probe20-$k-$SH-$id
  printf "grep -a -E 'long tick|plugin lane (closed|open)|jihad-frame' /var/palm/jihad/$SH/daemon-gpu.log | tail -n 300\n" > $T/lines.sh
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite17 --only $id > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  $DS -t 40 $T/lines.sh 2>&1 | grep -v '^novacom' > $R-lines.txt
  python3 -I $D/late-read.py $R/avsync-$SH-$id.json $R-lines.txt 2>&1 | cut -c1-250
  echo "  gaps in the run: player $(grep -c "player's show gap" $R-lines.txt), receipt $(grep -c "daemon's receipt gap" $R-lines.txt), publish $(grep -c "lane's publish gap" $R-lines.txt)"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
