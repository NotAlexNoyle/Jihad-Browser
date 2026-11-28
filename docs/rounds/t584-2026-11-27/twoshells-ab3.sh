#!/bin/bash
# T-584: does the ALSA shim's 120 ms buffer starve two players? Again (ab3): the first try (twoshells-ab.sh, ab2) lost
# the device's USB after its cap-on half (which failed again: Enyo's movie 0.3 frames/s). After t704's pvz, before the
# stock gemcraft round.
# docs/rounds/review-2026-11-27/adapter2 (2026-11-28 00:52): flash-two-shells failed in the three shells (passed at
# 13:35 on 11-27, before the shim): with a movie in each of two shells, Enyo's own movie drew 60 frames in 8 s and
# dropped 130 video frames, Mojo's stood still after a card switch with its sound playing. A shorter buffer has the
# sound server wake more often for each stream; with two streams it may take what the players need. Here
# flash-two-shells in Enyo and Mojo with the cap as shipped (120 ms), then with the cap off (0: the player's own 743 ms),
# the CPU of the sound server, the players and the daemons sampled every 2 s on the device meanwhile (top).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t704-2026-11-27/pvz.log 2>/dev/null; do sleep 30; done
until novacom -l 2>/dev/null | grep -q topaz; do sleep 20; done
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') begun $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
mkdir -p $D/ab3
novacom put file:///media/internal/fl-top-log.sh < $D/top-log.sh
sampler() {   # SECONDS NAME: top every 2 s in the background on the device (top-log.sh)
  printf 'nohup sh /media/internal/fl-top-log.sh %s /media/internal/fl-top-%s.log > /dev/null 2>&1 < /dev/null &\necho started\n' "$1" "$2" > $T/s.sh
  $DS -t 20 $T/s.sh 2>&1 | tail -1
}
for cap in on off; do
  if [ $cap = off ]; then echo 0 | novacom put file:///media/internal/.jihad-flash-alsa-ms
  else novacom run file://bin/rm -- -f /media/internal/.jihad-flash-alsa-ms < /dev/null; fi
  sampler 420 $cap
  python3 -I -B tools/device/finger/finger-run.py --shells enyo,mojo --round $D/ab3/$cap --clock --only flash-two-shells > $D/ab3/$cap.out 2>&1; tail -1 $D/ab3/$cap.out
  grep -h -E 'flash-rate|wait-text|FAIL' $D/ab3/$cap/finger-*-flash-two-shells.txt 2>/dev/null | cut -c1-170 | sed "s/^/  cap $cap: /"
  printf 'while ! grep -q END /media/internal/fl-top-%s.log 2>/dev/null; do sleep 5; done; echo done\n' $cap > $T/w.sh; $DS -t 480 $T/w.sh 2>&1 | tail -1
  novacom get file:///media/internal/fl-top-$cap.log > $D/ab3/top-$cap.log
  python3 -I - $D/ab3/top-$cap.log $cap <<'PY'
import re, sys, collections
tot = collections.defaultdict(list)
for l in open(sys.argv[1], errors="replace"):
    f = l.split()
    if len(f) < 8 or not f[0].isdigit(): continue
    m = re.search(r"\s(\d+(?:\.\d+)?)%?\s+(\S*(?:pulseaudio|plugin-cont|ld-2\.23|jihad-browserserv|LunaSysMgr)\S*)", l)
    if not m: continue
    name = "pulseaudio" if "pulseaudio" in l else "daemon" if "jihad-browserserv" in l else "player" if ("plugin-cont" in l or "ld-2.23" in l) else "LunaSysMgr"
    tot[name].append(float(m.group(1)))
for k, v in sorted(tot.items()):
    print("  cap %s: %-10s %%CPU mean %.1f max %.1f over %d readings" % (sys.argv[2], k, sum(v) / len(v), max(v), len(v)))
PY
done
novacom run file://bin/rm -- -f /media/internal/.jihad-flash-alsa-ms /media/internal/fl-top-on.log /media/internal/fl-top-off.log /media/internal/fl-top-log.sh < /dev/null
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
echo "exit 0"
