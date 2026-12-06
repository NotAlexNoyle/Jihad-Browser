#!/bin/bash
# T-584, probe 88 (2026-12-06): is a cold first tap the system paging back in? The system's major faults, faults and
# swap-ins (/proc/vmstat) every 100 ms through Mojo's keys with no tap before (suite24, three runs) and with the page
# tapped four seconds before (suite34, one run); faults.py sets them against each pen down. Queued behind T-695's hw11.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' docs/rounds/t695-2026-12-05/hw11.log 2>/dev/null; do sleep 20; done
T=$(mktemp -d)
restore() { printf 'rm -f /tmp/fl-p88-watch.txt /tmp/fl-p88-watch.sh\nluna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
cat > $T/watch.sh <<'W'
n=0
while [ $n -lt 1500 ]; do
  u=$(cut -d' ' -f1 /proc/uptime); e=$(date +%s)
  mj=0; fa=0; si=0
  while read k v; do case $k in pgmajfault) mj=$v;; pgfault) fa=$v;; pswpin) si=$v;; esac; done < /proc/vmstat
  echo "W $u $e $mj $fa $si"
  usleep 100000; n=$((n+1))
done > /tmp/fl-p88-watch.txt 2>/dev/null
W
novacom put file:///tmp/fl-p88-watch.sh < $T/watch.sh
k=0
for RUN in 24:legs-keys 24:legs-keys 34:legs-keys-pretap 24:legs-keys; do
  S=${RUN%%:*}; ID=${RUN#*:}; k=$((k+1)); R=$D/probe88-$k-mojo
  printf 'rm -f /tmp/fl-p88-watch.txt; nohup sh /tmp/fl-p88-watch.sh > /dev/null 2>&1 < /dev/null &\necho started\n' > $T/st.sh
  $DS -t 20 $T/st.sh > /dev/null 2>&1
  python3 -I -B tools/device/finger/finger-run.py --shells mojo --round $R --clock --suite $D/suite$S > $R.out 2>&1
  echo "== $k $ID $(grep -E "^\[mojo\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-70)"
  printf "grep -a '\\\\[jihad-frame\\\\]\\\\|off the main thread' /var/palm/jihad/mojo/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  python3 -I $D/legs.py $R/avsync-mojo-$ID.json $R-frames.txt 1,2 | head -3
  novacom get file:///tmp/fl-p88-watch.txt > $R-watch.txt < /dev/null 2>/dev/null
  python3 -I $D/faults.py $R-watch.txt $R-frames.txt 500 300
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
