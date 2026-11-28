#!/bin/bash
# T-584: the shim's two changes of 2026-11-28 (pushed by docs/rounds/t686-2026-11-27/fills2.sh with the daemon):
#  - the delay the player reads, 60 ms off by default (delay-ab.sh: the spark clip from 64 ms early to 3);
#  - the hardware video's lead: while the player's process holds /dev/msm_vidc_dec its sound passes through a queue of
#    220 ms (silence first), the player told only of the device's delay (H.264 at 60 ms off was 199 early: about +20
#    is expected). Tested on the host with a fake ALSA (partial and failed writes): 9702 frames of silence, then the
#    player's sound unbroken.
# The two sync clips and the two sync apps (keys, piano: a game's sounds must not move, nor be led: no decoder there)
# in the three shells, each shell's shim lines read. Queued after bejeweled-2's bj3.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q '^exit' docs/rounds/t702-2026-11-27/bj3.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') begun $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
S=flash-sync-video-spark,flash-sync-video-h264,flash-sync-app-keys,flash-sync-app-piano
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/lead --clock --only $S > $D/lead.out 2>&1; tail -1 $D/lead.out
for sh in enyo mochi mojo; do
  printf "grep -a 'jihad-alsa' /var/palm/jihad/$sh/daemon-gpu.log | tail -n 8\n" > $T/al.sh
  $DS -t 30 $T/al.sh 2>&1 | cut -c1-200 | sed "s/^/  $sh: /"
done
python3 -I - $D/lead <<'PY'
import json, os, sys
d = sys.argv[1]
for t in json.load(open(os.path.join(d, "finger-report.json")))["tests"]:
    p = os.path.join(d, "avsync-%s-%s.json" % (t["shell"], t["id"]))
    if not os.path.exists(p): print("  %s %s: %s (no avsync file)" % (t["shell"], t["id"], t.get("verdict"))); continue
    j = json.load(open(p))
    print("  %-5s %-24s %-5s paired %s median %s min %s max %s" % (t["shell"], t["id"], t.get("verdict"), j.get("paired"), j.get("offset_median"), j.get("offset_min"), j.get("offset_max")))
PY
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
echo "exit 0"
