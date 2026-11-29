#!/bin/bash
# T-584, the player's PCM opened ahead (2026-11-29). first.sh (8:08 AM, Enyo, twice): the player opens "flash" for
# playback at its first sound, and that open takes 159-160 ms; the setup and first write 2-14 ms; the first key's sound
# came 260-273 ms after its tap, the later ones 93-136. The shim (08:2x) now opens that PCM when it is loaded and after
# each close, and hands the handle to the player's open. Here: the daemon and shim pushed to Enyo, the keys script
# twice, the shim's lines and each key's picture and sound read. Queued after docs/rounds/t686-2026-11-27/refill.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/refill.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
pct() { bat | sed -n 's/^battery: \([0-9]*\) %.*/\1/p'; }
echo "$(date '+%F %T') begun $(bat)"
p=$(pct); [ -n "$p" ] && [ "$p" -lt 45 ] && { echo "battery ${p} %: not begun (the 40 % rule)"; echo "exit 0"; exit 0; }
build/webos-oe/push-engine-update.sh --daemon-only enyo > $D/ahead-push.log 2>&1; echo "$(date '+%F %T') daemon + shim push: exit $? $(tail -1 $D/ahead-push.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
T=$(mktemp); trap 'rm -f "$T"' EXIT
for k in 1 2; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/ahead$k --clock --only flash-sync-app-keys > $D/ahead$k.out 2>&1
  echo "[enyo] flash-sync-app-keys ($k): $(grep -E '^\[enyo\].*: (pass|fail|known|limit)' $D/ahead$k.out | sed 's/^[^:]*: //' | cut -c1-80)"
  printf 'grep -a -E "\\[jihad-alsa\\]|raised to 100" /var/palm/jihad/enyo/daemon-gpu.log | tail -n 10\n' > $T
  $DS -t 40 $T 2>&1 | grep -v '^novacom' | cut -c1-220 | sed 's/^/    /'
  f=$(ls $D/ahead$k/avsync-*.json 2>/dev/null | head -1)
  [ -n "$f" ] && python3 -I -c "
import json;d=json.load(open('$f'));t0=d['events'][0]['tap']
print('    keys (s, picture ms, sound ms, offset):', '; '.join('%.1f %s %s %s'%((e['tap']-t0)/1000,e['picture_wait'] and round(e['picture_wait']),e['sound_wait'] and round(e['sound_wait']),e['offset'] and round(e['offset'])) for e in d['events']))"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
