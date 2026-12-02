#!/bin/bash
# T-584, probe 37 (2026-12-01; probe36 again, its maps read at once: the daemon was gone at the end): what the daemon's main thread does at a first tap (probe34: 16-17 ms of its own CPU and
# 40-90 ms of wall time later taps do not take; not waits on the player). pcwatch (the thread's state and program counter
# every 2 ms, pcwait.sh attaching it to the daemon the run starts) beside the keys, once in each shell; pcread.py names
# the samples of the first two taps.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
for SH in mochi mojo enyo; do
  R=$D/probe37-$SH
  printf 'rm -f /tmp/fl-pc-p37.txt /tmp/fl-pc-p37.txt.maps; nohup sh /tmp/fl-pcwait.sh %s 150 /tmp/fl-pc-p37.txt > /dev/null 2>&1 < /dev/null &\necho started\n' $SH > $T/pw.sh
  $DS -t 20 $T/pw.sh >/dev/null 2>&1
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite21 > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  sleep 20   # pcwatch's 150 s end, its maps written
  novacom get file:///tmp/fl-pc-p37.txt > $R-pc.txt < /dev/null 2>/dev/null; novacom get file:///tmp/fl-pc-p37.txt.maps > $R-pc.txt.maps < /dev/null 2>/dev/null
  echo "  $(grep -c . $R-pc.txt) lines; $(head -1 $R-pc.txt | cut -c1-60)"
  python3 -I $D/pcread.py $R/avsync-$SH-first-keys.json $R-pc.txt 1,2,3 2>&1 | cut -c1-170
done
printf 'rm -f /tmp/fl-pc-p37.txt\n' > $T/rm.sh; $DS -t 20 $T/rm.sh >/dev/null 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
