#!/bin/bash
# T-584, probe 77 (2026-12-05): residue 1, a page's first tap, on today's build (engine 0144, the gate on). reg1 had
# three first taps out of nine app runs (Enyo's keys: the sound 152 ms after its picture; Mochi's keys: the picture 170
# ms after the tap, the sound before it; Mochi's piano: the picture 420 ms). The keys and the piano with every stage
# stamped (suite24, suite26; legs.py), the daemon's lines around each first press kept: which leg holds a slow first
# tap now. Queued behind the T-695 probe.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' docs/rounds/t695-2026-12-05/probe.log 2>/dev/null; do sleep 20; done
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
echo "$(date '+%F %T') start"
k=0
for RUN in mochi:24:legs-keys mochi:26:piano-legs enyo:24:legs-keys mochi:24:legs-keys mochi:26:piano-legs enyo:24:legs-keys mojo:24:legs-keys mochi:26:piano-legs enyo:26:piano-legs; do
  SH=${RUN%%:*}; S=${RUN#*:}; ID=${S#*:}; S=${S%%:*}
  k=$((k+1)); R=$D/probe77-$k-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite$S > $R.out 2>&1
  echo "== $k $(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  grep -E 'CHECK FAIL' $R/finger-$SH-$ID.txt 2>/dev/null | cut -c1-200
  printf "grep -a '\\\\[jihad-frame\\\\]\\\\|off the main thread\\\\|plugin lane closed\\\\|plugin lane open' /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  python3 -I $D/legs.py $R/avsync-$SH-$ID.json $R-frames.txt 1,2,3
  printf "L=\$(grep -a -n 'pen down on the movie' /var/palm/jihad/$SH/daemon-gpu.log | head -1 | cut -d: -f1); [ -n \"\$L\" ] && sed -n \"\$((L-60)),\$((L+140))p\" /var/palm/jihad/$SH/daemon-gpu.log | grep -a -v 'tick: loop gap'\n" > $T/first.sh
  $DS -t 60 $T/first.sh 2>&1 | grep -v '^novacom' > $R-first.txt
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
