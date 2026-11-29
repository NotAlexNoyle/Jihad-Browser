#!/bin/bash
# T-584, the open-ahead kept out of a hardware video (2026-11-29). h264ab.sh (Enyo, H.264): the handle handed over
# 2 of 2 failing with swings (-128..99; -257 then a drift to 152), the real open 1 pass (1..95) and 1 single first-event
# outlier (-115); with today's earlier three runs the handed-over handle failed five of five. The shim (14:45) makes the
# real open when the player's hardware decoder is open at its open. Here: pushed to the three shells; Enyo's H.264 three
# times, Mochi's and Mojo's once, and Enyo's keys once (the fast path kept for sound with no video). Queued after
# docs/rounds/t686-2026-11-27/bookmark-look.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/bookmark-look.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') begun $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/h264v-push.log 2>&1; echo "push: exit $? $(tail -1 $D/h264v-push.log | cut -c1-100)"
bash tools/device/close-usb-alert.sh 60 | tail -1
T=$(mktemp); trap 'rm -f "$T"' EXIT
k=0
for sr in enyo:flash-sync-video-h264 enyo:flash-sync-video-h264 enyo:flash-sync-video-h264 mochi:flash-sync-video-h264 mojo:flash-sync-video-h264 enyo:flash-sync-app-keys; do
  k=$((k+1)); s=${sr%%:*}; id=${sr#*:}
  python3 -I -B tools/device/finger/finger-run.py --shells $s --round $D/h264v-$k --clock --only $id > $D/h264v-$k.out 2>&1
  r=$(grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/h264v-$k.out | sed 's/^[^:]*: //' | cut -c1-12)
  o=$(python3 -I -c "
import json,glob
for f in glob.glob('$D/h264v-$k/avsync-*.json'):
  j=json.load(open(f)); print(' '.join('-' if e.get('offset') is None else '%.0f'%e['offset'] for e in j['events']))")
  printf 'grep -a "player opened flash" /var/palm/jihad/%s/daemon-gpu.log | tail -n 1\n' "$s" > $T
  w=$($DS -t 30 $T 2>&1 | grep -v '^novacom' | sed 's/.*the player opened flash for playback in //' | cut -c1-110)
  echo "[$s] $id ($k): $r  $o"
  echo "    open: $w"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
