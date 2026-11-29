#!/bin/bash
# T-584, the first sound's cost (2026-11-29). beat8: a new player's first key sounds 470 ms (fresh) and 228 ms (5 h up)
# after the tap, the later keys 90-150; the player's stream appears in the sound server only at that first sound (the
# player opens its PCM lazily). The shim (render/goanna/JihadAlsaShim.c, built 08:01) now says, once a stream, how long
# the open, the setup and the prepare took and when the first write came and how long it held the player. Pushed with
# the daemon (no change to the daemon since fix3); then the keys script twice in Enyo, the shim's lines read. Also the
# one Mojo script mojo4 could not run (it needs the internet). Queued after docs/rounds/t686-2026-11-27/mojo5.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
R=docs/rounds/t686-2026-11-27
until grep -q '^exit' $R/mojo5.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
pct() { bat | sed -n 's/^battery: \([0-9]*\) %.*/\1/p'; }
echo "$(date '+%F %T') begun $(bat)"
p=$(pct); [ -n "$p" ] && [ "$p" -lt 45 ] && { echo "battery ${p} %: not begun (the 40 % rule)"; echo "exit 0"; exit 0; }
python3 -I -B tools/device/finger/finger-run.py --shells mojo --with internet --round $R/mojo4-runs/mojo-address-typing --clock --only mojo-address-typing > $R/mojo4-runs/mojo-address-typing.out 2>&1
echo "[mojo] mojo-address-typing: $(grep -E '^\[mojo\].*: (pass|fail|known|limit|not run)' $R/mojo4-runs/mojo-address-typing.out | sed 's/^[^:]*: //' | cut -c1-60)"
grep -h -E 'CHECK FAIL|DEVICE FAIL' $R/mojo4-runs/mojo-address-typing/finger-*.txt 2>/dev/null | cut -c1-220 | head -3 | sed 's/^/    /'
build/webos-oe/push-engine-update.sh --daemon-only enyo > $D/first-push.log 2>&1; echo "$(date '+%F %T') daemon + shim push: exit $? $(tail -1 $D/first-push.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
T=$(mktemp); trap 'rm -f "$T"' EXIT
for k in 1 2; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/first$k --clock --only flash-sync-app-keys > $D/first$k.out 2>&1
  echo "[enyo] flash-sync-app-keys ($k): $(grep -E '^\[enyo\].*: (pass|fail|known|limit)' $D/first$k.out | sed 's/^[^:]*: //' | cut -c1-80)"
  # read on the device: the shim's lines come at the first sound, maybe before the kept tail's 400 lines
  printf 'grep -a -E "\\[jihad-alsa\\]|raised to 100" /var/palm/jihad/enyo/daemon-gpu.log | tail -n 10\n' > $T
  $DS -t 40 $T 2>&1 | grep -v '^novacom' | cut -c1-200 | sed 's/^/    /'
  f=$(ls $D/first$k/avsync-*.json 2>/dev/null | head -1)
  [ -n "$f" ] && python3 -I -c "
import json;d=json.load(open('$f'));t0=d['events'][0]['tap']
print('    keys (s, picture ms, sound ms, offset):', '; '.join('%.1f %s %s %s'%((e['tap']-t0)/1000,e['picture_wait'] and round(e['picture_wait']),e['sound_wait'] and round(e['sound_wait']),e['offset'] and round(e['offset'])) for e in d['events']))"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
