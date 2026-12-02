#!/bin/bash
# T-584, probe 33 (2026-12-01): the daemon's waits on the player at a first tap (the engine's own count, read from
# libxul into the long-pump line). The daemon pushed. The keys with every pump over 30 ms told, once in each shell; the
# daemon's log from 60 lines before the first press to 60 after, kept.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
build/webos-oe/make-device-bundle.sh > $D/probe33-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe33-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe33-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
for SH in mochi mojo enyo; do
  R=$D/probe33-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite21 > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); ev=j['events']
print('  pictures:', ' '.join(str(round(e.get('picture_wait') or -1)) for e in ev), '| first tap at', int(ev[0]['tap']))" $R/avsync-$SH-first-keys.json
  printf "grep -a \"count of waits\" /var/palm/jihad/$SH/daemon-gpu.log | head -1; L=\$(grep -a -n 'a press of' /var/palm/jihad/$SH/daemon-gpu.log | head -1 | cut -d: -f1); [ -n \"\$L\" ] && sed -n \"\$((L-60)),\$((L+60))p\" /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/first.sh
  $DS -t 60 $T/first.sh 2>&1 | grep -v '^novacom' > $R-first.txt
  echo "  $(head -1 $R-first.txt | cut -c1-100)"
  grep -h 'waits on the player' $R-first.txt | head -6 | cut -c1-200
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
