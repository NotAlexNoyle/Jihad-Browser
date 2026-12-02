#!/bin/bash
# T-584, probe 58 (2026-12-02): an H.264 clip's start against its steady state at the sound's clock (the shim's trace
# with the device's own delay and the lead's line every quarter second, the wall clock): the first event 47-206 ms late
# where the clip settles at +30. The daemon (and its shim) pushed; the trace's switch file made here and removed at the
# end; the stamped H.264 clip, Mochi twice, Enyo once.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
restore() { printf 'rm -f /media/internal/.jihad-flash-alsa-trace\nluna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
build/webos-oe/make-device-bundle.sh > $D/probe58-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe58-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe58-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
printf 'echo 1 > /media/internal/.jihad-flash-alsa-trace; cat /media/internal/.jihad-flash-alsa-trace\n' > $T/tr.sh; echo "trace switch: $($DS -t 20 $T/tr.sh 2>&1 | grep -v '^novacom' | tail -1)"
k=0
for SH in mochi enyo mochi; do
  k=$((k+1)); R=$D/probe58-$k-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite27 > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  printf "grep -a 'jihad-alsa' /var/palm/jihad/$SH/daemon-gpu.log | tail -n 300\n" > $T/al.sh
  $DS -t 60 $T/al.sh 2>&1 | grep -v '^novacom' > $R-alsa.txt
  python3 -I - $R/avsync-$SH-h264-legs.json $R-alsa.txt <<'PY'
import json,sys,re
ev=json.load(open(sys.argv[1]))['events']
print('   offsets:', ' '.join('-' if e.get('offset') is None else str(round(e['offset'])) for e in ev))
tr=[(int(m.group(3)),int(m.group(1)),int(m.group(2))) for m in (re.search(r"device's delay (-?\d+) ms, the lead's line (-?\d+) ms, at (\d{13})", l) for l in open(sys.argv[2])) if m]
t0=ev[0]['picture'] if ev and ev[0].get('picture') else None
for l in open(sys.argv[2]):
    if 'lead' in l and 'trace' not in l: print('   ', l.strip()[:150])
if t0:
    near=[x for x in tr if t0-3000 <= x[0] <= t0+6000]
    print('   the trace around the first event (ms from it: device delay / line):', ' '.join('%+d:%d/%d' % (x[0]-t0, x[1], x[2]) for x in near[:40]))
PY
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
