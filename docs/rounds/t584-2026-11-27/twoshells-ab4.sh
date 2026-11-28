#!/bin/bash
# T-584: does the ALSA shim's 120 ms buffer starve two players? Third try (ab4). The first two (ab2, ab3) lost the device's
# USB right after their cap-on half (novacomd: errno 110 timeouts through the two-shells runs only, 00:59-01:03 and
# 01:10-01:16; none in round 2's single movies), and their cap-on halves failed again (a movie standing still after a
# card switch). Here: tonight's daemon and bundle pushed first (the rest of the queue runs on them), then the cap OFF
# half first, then the cap on half, each after the device is back on USB, with the CPU read from /proc before and
# after each (cpu-snap.sh, two short sessions: no sampler loading the device). After the stock gemcraft round.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t583-2026-11-25/stock-gemcraft-b.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
online() { until novacom -l 2>/dev/null | grep -q topaz; do sleep 15; done; sleep 10; }
online
echo "$(date '+%F %T') begun $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/push-ab4.log 2>&1; echo "$(date '+%F %T') push: exit $? $(tail -1 $D/push-ab4.log | cut -c1-160)"
mkdir -p $D/ab4
for cap in off on; do
  online
  if [ $cap = off ]; then echo 0 | novacom put file:///media/internal/.jihad-flash-alsa-ms
  else novacom run file://bin/rm -- -f /media/internal/.jihad-flash-alsa-ms < /dev/null; fi
  a=$($DS -t 30 $D/cpu-snap.sh 2>&1 | grep '^SNAP')
  python3 -I -B tools/device/finger/finger-run.py --shells enyo,mojo --round $D/ab4/$cap --clock --only flash-two-shells > $D/ab4/$cap.out 2>&1; tail -1 $D/ab4/$cap.out
  online
  b=$($DS -t 30 $D/cpu-snap.sh 2>&1 | grep '^SNAP')
  grep -h -E 'flash-rate|wait-text|wait-changed|FAIL' $D/ab4/$cap/finger-*-flash-two-shells.txt 2>/dev/null | grep -v 'frame kept' | cut -c1-170 | sed "s/^/  cap $cap: /"
  echo "  cap $cap: $a"; echo "  cap $cap: $b"
  python3 -I - "$a" "$b" $cap <<'PY'
import sys
def kv(s): return {k: int(v) for k, v in (x.split("=") for x in s.split()[2:])} if s.startswith("SNAP") else {}
a, b = kv(sys.argv[1]), kv(sys.argv[2])
if a and b and b["all"] > a["all"]:
    d = b["all"] - a["all"]
    print("  cap %s: busy %.0f %%, pulseaudio %.1f %%, players %.1f %%, daemons %.1f %%, LunaSysMgr %.1f %% of the machine's time (the players' and daemons' counts lose any that ended)" % (
        sys.argv[3], 100.0 * (b["busy"] - a["busy"]) / d, *[100.0 * (b[k] - a[k]) / d for k in ("pulse", "players", "daemons", "sysmgr")]))
PY
  grep -a -c 'errno 110' /tmp/claude-1000/-home-notalexnoyle-eclipse-workspace-Jihad/54edbb70-d4b2-4b5a-8c1c-2a16671c9a26/tasks/b1s39ekgq.output 2>/dev/null | sed "s/^/  cap $cap: novacomd's errno 110 lines so far: /"
done
online
novacom run file://bin/rm -- -f /media/internal/.jihad-flash-alsa-ms < /dev/null
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
echo "exit 0"
