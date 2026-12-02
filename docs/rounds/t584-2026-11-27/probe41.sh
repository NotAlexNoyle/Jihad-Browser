#!/bin/bash
# T-584, probe 41 (2026-12-01): why a first tap still shuts the lane with the second's look (probe40): the look's start
# against the pen down, and how long it ran. The daemon pushed; the keys once in Mojo and Mochi; the daemon's lines from
# 30 before the first press to 120 after.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
build/webos-oe/make-device-bundle.sh > $D/probe41-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe41-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe41-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
for SH in mojo mochi; do
  R=$D/probe41-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite21 > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); ev=j['events']
print('  pictures:', ' '.join(str(round(e.get('picture_wait') or -1)) for e in ev), '| first tap at', int(ev[0]['tap']))" $R/avsync-$SH-first-keys.json
  printf "L=\$(grep -a -n 'a press of' /var/palm/jihad/$SH/daemon-gpu.log | head -1 | cut -d: -f1); [ -n \"\$L\" ] && sed -n \"\$((L-30)),\$((L+120))p\" /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/first.sh
  $DS -t 60 $T/first.sh 2>&1 | grep -v '^novacom' > $R-first.txt
  grep -a 'lane look\|lane closed\|lane open\|paint rects\|a press of\|palm event 0x1 \|core hold: powerd' $R-first.txt | cut -c1-180 | head -14
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
