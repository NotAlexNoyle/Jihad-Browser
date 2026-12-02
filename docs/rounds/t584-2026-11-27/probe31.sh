#!/bin/bash
# T-584, probe 31 (2026-12-01): where a first tap goes in each shell (probe30: Mochi's first picture 210-363 ms, Enyo's
# and Mojo's 94-166, every later one 45-60). The keys with every pump over 30 ms told, once in each shell; the daemon's
# log from 60 lines before the first press to 60 after, kept.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
for SH in mochi enyo mojo; do
  R=$D/probe31-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite21 > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); ev=j['events']
print('  pictures:', ' '.join(str(round(e.get('picture_wait') or -1)) for e in ev), '| first tap at', int(ev[0]['tap']))" $R/avsync-$SH-first-keys.json
  printf "L=\$(grep -a -n 'a press of' /var/palm/jihad/$SH/daemon-gpu.log | head -1 | cut -d: -f1); [ -n \"\$L\" ] && sed -n \"\$((L-60)),\$((L+60))p\" /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/first.sh
  $DS -t 40 $T/first.sh 2>&1 | grep -v '^novacom' > $R-first.txt
  echo "  $(wc -l < $R-first.txt) lines kept"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
