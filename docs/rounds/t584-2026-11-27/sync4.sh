#!/bin/bash
# T-584, the four sync scripts in the three shells with the PCM opened ahead (2026-11-29). ahead.sh (Enyo, keys twice):
# the first key's sound 121 and 144 ms after the tap where it was 260-470, both runs passing. The T-686 closing sweep
# pushed the first shim (c9ac7089) to Mochi and Mojo; this pushes the reviewed one. Here: keys, piano, the spark clip and the H.264 clip in each shell, each
# event's picture and sound read, and the shim's lines. Queued after docs/rounds/t686-2026-11-27/close.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/close.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
pct() { bat | sed -n 's/^battery: \([0-9]*\) %.*/\1/p'; }
echo "$(date '+%F %T') begun $(bat)"
# the shim as reviewed (2026-11-29, 8:32 AM: a handle opened ahead not handed over after 120 s; a new one only after the
# player's "flash" stream closes; no overlap with a real open; -z nodelete): pushed to the three shells first
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/sync4-push.log 2>&1; echo "$(date '+%F %T') daemon + shim push: exit $? $(tail -1 $D/sync4-push.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
T=$(mktemp); trap 'rm -f "$T"' EXIT
mkdir -p $D/sync4
for s in enyo mochi mojo; do
  p=$(pct); [ -n "$p" ] && [ "$p" -lt 45 ] && { echo "battery ${p} %: stopped before $s (the 40 % rule)"; break; }
  for id in flash-sync-app-keys flash-sync-app-piano flash-sync-video-spark flash-sync-video-h264; do
    python3 -I -B tools/device/finger/finger-run.py --shells $s --round $D/sync4/$id-$s --clock --only $id > $D/sync4/$id-$s.out 2>&1
    echo "[$s] $id: $(grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/sync4/$id-$s.out | sed 's/^[^:]*: //' | cut -c1-80)"
    grep -h -E 'CHECK FAIL' $D/sync4/$id-$s/finger-*.txt 2>/dev/null | cut -c1-200 | head -2 | sed 's/^/    /'
    printf 'grep -a -E "opened ahead|player opened" /var/palm/jihad/%s/daemon-gpu.log | tail -n 3\n' "$s" > $T
    $DS -t 40 $T 2>&1 | grep -v '^novacom' | cut -c1-200 | sed 's/^/    /'
    f=$(ls $D/sync4/$id-$s/avsync-*.json 2>/dev/null | head -1)
    [ -n "$f" ] && python3 -I -c "
import json;d=json.load(open('$f'));ev=d.get('events',[])
print('    events (picture ms, sound ms, offset):', '; '.join('%s %s %s'%(e.get('picture_wait') and round(e['picture_wait']),e.get('sound_wait') and round(e['sound_wait']),e.get('offset') and round(e['offset'])) for e in ev)[:400])"
  done
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
