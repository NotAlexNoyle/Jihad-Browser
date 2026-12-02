#!/bin/bash
# T-584, probe 49 (2026-12-01): where the Mochi card's leg out goes at the piano's first press (probe48: the frame on the
# card 3-8 ms after the player's show, on the screen 91-426 ms later). pcwatch on the card's process's main thread
# (WebAppMgr, pid 18867: every card's) beside the stamped piano in Mochi, twice; pcread.py names the samples (the
# device's own libraries by the nearest exported symbol, copies in the scratchpad).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
SYM=/tmp/claude-1000/-home-notalexnoyle-eclipse-workspace-Jihad/67211634-3e61-4451-986c-beaa91210895/scratchpad/devlibs
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
for k in 1 2; do
  R=$D/probe49-$k-mochi
  printf 'rm -f /tmp/fl-pc-p49.txt /tmp/fl-pc-p49.txt.maps; nohup /tmp/fl-pcwatch 18867 18867 135 /tmp/fl-pc-p49.txt 2000 > /dev/null 2>&1 < /dev/null &\necho started\n' > $T/pw.sh
  $DS -t 20 $T/pw.sh >/dev/null 2>&1
  python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $R --clock --suite $D/suite26 > $R.out 2>&1
  echo "$(grep -E "^\[mochi\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  sleep 15
  novacom get file:///tmp/fl-pc-p49.txt > $R-pc.txt < /dev/null 2>/dev/null; novacom get file:///tmp/fl-pc-p49.txt.maps > $R-pc.txt.maps < /dev/null 2>/dev/null
  printf "grep -a '\\\\[jihad-frame\\\\]\\\\|off the main thread' /var/palm/jihad/mochi/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  python3 -I $D/legs.py $R/avsync-mochi-piano-legs.json $R-frames.txt 1,2
  python3 -I $D/pcread.py $R/avsync-mochi-piano-legs.json $R-pc.txt 1,2 0 600 $SYM 2>&1 | cut -c1-170 | head -40
done
printf 'rm -f /tmp/fl-pc-p49.txt /tmp/fl-pc-p49.txt.maps\n' > $T/rm.sh; $DS -t 20 $T/rm.sh >/dev/null 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
