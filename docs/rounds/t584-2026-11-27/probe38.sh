#!/bin/bash
# T-584, probe 38 (2026-12-01): what a first press loads and collects (probe37: a first tap's daemon thread in a GC's
# unmarking and zlib's inflate, later taps not). The keys with MOZ_LOG (the module loader, the jar) and MOZ_GCTIMER, in
# Mochi and Enyo; the daemon's log from 300 lines before the first press to 300 after, kept, and its loads and GCs.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
for SH in mochi enyo; do
  R=$D/probe38-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite23 > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); ev=j['events']
print('  pictures:', ' '.join(str(round(e.get('picture_wait') or -1)) for e in ev), '| first tap at', int(ev[0]['tap']))" $R/avsync-$SH-load-keys.json
  printf "L=\$(grep -a -n 'a press of' /var/palm/jihad/$SH/daemon-gpu.log | head -1 | cut -d: -f1); [ -n \"\$L\" ] && sed -n \"\$((L-300)),\$((L+300))p\" /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/first.sh
  $DS -t 60 $T/first.sh 2>&1 | grep -v '^novacom' > $R-first.txt
  echo "  $(wc -l < $R-first.txt) lines kept; around the press:"
  grep -n 'JSComponentLoader\|nsJarProtocol\|Reason:\|Total Time\|GC(T\|a press of\|palm event 0x100' $R-first.txt | cut -c1-200 | head -40
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
