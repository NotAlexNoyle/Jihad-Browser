#!/bin/bash
# T-584, probe 78 (2026-12-05, 11:30 PM): the daemon pushed with (1) the gate's stream time at a start taken from the
# first picture's timestamp (JihadOmxShim.c: the reordered clip's sound begins at 60 ms and its pictures came 60 ms
# late in probe76) and (2) a measurement's switch, JIHAD_CORE_HOLD_LIVE=1: core 1 held while a movie is on a card in
# front, drawing or not (probe77: a still movie's first tap finds core 1 off line). Played:
#   the plain clip (the rule leaves it at 0), the reordered clip as FLV and as MP4, each in the three shells;
#   the pause, resume and seek by the movie's own clock (suite32; the instrument movie regenerated);
#   the keys and the piano with every stage stamped and core 1 held from the load (suite33), against probe77's.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/docs/rounds/t584-2026-11-27
echo "$(date '+%F %T') start"
EXTRA=8 bash gate-round2.sh probe78-base 440 55 "mochi enyo mojo" push > probe78-base.log 2>&1
grep -q '^exit 0' probe78-base.log || { echo "the first round did not end well"; tail -3 probe78-base.log; echo "exit 1"; exit 1; }
EXTRA=8 SUITE=suite31-main ID=h264-sync-main bash gate-round2.sh probe78-main 440 55 "mochi enyo mojo" > probe78-main.log 2>&1
EXTRA=8 SUITE=suite31-mp4 ID=h264-sync-mp4 bash gate-round2.sh probe78-mp4 440 55 "mochi enyo mojo" > probe78-mp4.log 2>&1
EXTRA=8 SUITE=suite32 ID=h264-auto-pause-seek bash gate-round2.sh probe78-auto 440 55 "mochi enyo mojo" > probe78-auto.log 2>&1
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
k=0
for RUN in mochi:legs-keys-held mochi:piano-legs-held enyo:legs-keys-held mojo:piano-legs-held mochi:legs-keys-held mochi:piano-legs-held enyo:piano-legs-held mojo:legs-keys-held enyo:legs-keys-held; do
  SH=${RUN%%:*}; ID=${RUN#*:}
  k=$((k+1)); R=$D/probe78-held-$k-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite33 --only $ID > $R.out 2>&1
  echo "== $k $(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  grep -E 'CHECK FAIL' $R/finger-$SH-$ID.txt 2>/dev/null | cut -c1-200
  printf "grep -a '\\\\[jihad-frame\\\\]\\\\|off the main thread\\\\|plugin lane closed\\\\|plugin lane open' /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  python3 -I $D/legs.py $R/avsync-$SH-$ID.json $R-frames.txt 1,2,3
  printf "grep -a 'core hold\\\\|core 1' /var/palm/jihad/$SH/daemon-gpu.log | head -8\n" > $T/co.sh
  $DS -t 60 $T/co.sh 2>&1 | grep -v '^novacom' | cut -c1-160 | sed 's/^/   /'
done
printf 'grep -E "percent|current" /sys/class/power_supply/battery/uevent 2>/dev/null | head -3 | tr "\\n" " "; cat /sys/devices/w1_bus_master1/32-*/getpercent 2>/dev/null\n' > $T/b.sh; echo "battery: $($DS -t 20 $T/b.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
