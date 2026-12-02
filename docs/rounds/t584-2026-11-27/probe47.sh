#!/bin/bash
# T-584, probe 47 (2026-12-01): the piano's first press in its legs (probe45/46: Mochi's 451-511 ms, Enyo's and Mojo's
# 90-200, every later press 55-80). The piano with every stage stamped, once in each shell, Mochi twice; legs.py; the
# daemon's lines around the first press kept.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
k=0
for SH in mochi enyo mochi mojo; do
  k=$((k+1)); R=$D/probe47-$k-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite26 > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  printf "grep -a '\\\\[jihad-frame\\\\]\\\\|off the main thread' /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  python3 -I $D/legs.py $R/avsync-$SH-piano-legs.json $R-frames.txt 1,2,3
  printf "L=\$(grep -a -n 'a press of' /var/palm/jihad/$SH/daemon-gpu.log | head -1 | cut -d: -f1); [ -n \"\$L\" ] && sed -n \"\$((L-40)),\$((L+80))p\" /var/palm/jihad/$SH/daemon-gpu.log | grep -a -v 'jihad-frame\\\\|tick: loop gap'\n" > $T/first.sh
  $DS -t 60 $T/first.sh 2>&1 | grep -v '^novacom' > $R-first.txt
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
