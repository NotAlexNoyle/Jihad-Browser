#!/bin/bash
# T-584, probe 83 (2026-12-06): where Mojo's card is at its first tap of its life (probe81: 58 and 66 ms with one tap on
# the page before, 125 to 179 without; probe82: the daemon's activation made ahead changes nothing, the excess is "card
# in" and "card out"). pcwatch on the cards' process (the second LunaSysMgr, "-s": every card's WebKit) beside the
# stamped keys in Mojo, three times; pcread.py names the samples around taps 1 and 2. Queued behind T-695's hw3.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
SYM=/tmp/claude-1000/-home-notalexnoyle-eclipse-workspace-Jihad/67211634-3e61-4451-986c-beaa91210895/scratchpad/devlibs
until grep -q '^exit' docs/rounds/t695-2026-12-05/hw3.log 2>/dev/null; do sleep 20; done
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
cat > $T/pid.sh <<'P'
for d in /proc/[0-9]*; do c=$(tr '\0' ' ' < $d/cmdline 2>/dev/null); case "$c" in *LunaSysMgr*" -s"*) echo "pid ${d#/proc/}";; esac; done | head -1
ls -la /tmp/fl-pcwatch 2>&1 | head -1
P
I=$($DS -t 30 $T/pid.sh 2>&1 | grep -v '^novacom'); echo "$I" | cut -c1-120
PID=$(echo "$I" | sed -n 's/^pid //p' | head -1)
[ -n "$PID" ] || { echo "no cards' process found"; echo "exit 1"; exit 1; }
if echo "$I" | grep -q 'No such file'; then
  # the sampler is gone from the device's /tmp (a restart): built again and put back
  CC=build/webos-oe/toolchain/out-toolchain/x-tools/arm-webos-linux-gnueabi/bin/arm-webos-linux-gnueabi-gcc
  $CC -O2 -static -o $T/fl-pcwatch $D/pcwatch.c && novacom put file:///tmp/fl-pcwatch < $T/fl-pcwatch && printf 'chmod 755 /tmp/fl-pcwatch; ls -la /tmp/fl-pcwatch\n' > $T/ch.sh && $DS -t 20 $T/ch.sh 2>&1 | grep -v '^novacom' | cut -c1-100
fi
for k in 1 2 3; do
  R=$D/probe83-$k-mojo
  printf 'rm -f /tmp/fl-pc-p83.txt /tmp/fl-pc-p83.txt.maps; nohup /tmp/fl-pcwatch %s %s 135 /tmp/fl-pc-p83.txt 2000 > /dev/null 2>&1 < /dev/null &\necho started\n' $PID $PID > $T/pw.sh
  $DS -t 20 $T/pw.sh >/dev/null 2>&1
  python3 -I -B tools/device/finger/finger-run.py --shells mojo --round $R --clock --suite $D/suite24 > $R.out 2>&1
  echo "== $k $(grep -E "^\[mojo\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  sleep 15
  novacom get file:///tmp/fl-pc-p83.txt > $R-pc.txt < /dev/null 2>/dev/null; novacom get file:///tmp/fl-pc-p83.txt.maps > $R-pc.txt.maps < /dev/null 2>/dev/null
  printf "grep -a '\\\\[jihad-frame\\\\]\\\\|off the main thread' /var/palm/jihad/mojo/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  python3 -I $D/legs.py $R/avsync-mojo-legs-keys.json $R-frames.txt 1,2
  echo "  $(grep -c . $R-pc.txt) samples"
  python3 -I $D/pcread.py $R/avsync-mojo-legs-keys.json $R-pc.txt 1,2 60 260 $SYM 2>&1 | cut -c1-190 | head -60
done
printf 'rm -f /tmp/fl-pc-p83.txt /tmp/fl-pc-p83.txt.maps\n' > $T/rm.sh; $DS -t 20 $T/rm.sh >/dev/null 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
