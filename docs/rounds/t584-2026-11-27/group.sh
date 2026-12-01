#!/bin/bash
# T-584 (2026-11-30): does a CPU group of its own for the daemon's main thread end the late single pictures, and what
# does it cost in pictures shown? The long ticks are the thread standing runnable with a few ms of work (state R, cpu
# 1-20 ms of 100-240): its group (REST/DAEMONS, shared with the daemon's other threads and 270 tasks) is past its
# share. JIHAD_LANE_CGROUP moves the thread while a lane is open; run7 (T-576) tried UX/APP: no waits, fewer pictures.
# Here a group between: /dev/cpuacct/UX/JIHAD at 1000, 2500 and 5000 shares, beside the base and UX/APP. Enyo, the
# two clips each, twice over. The group is made here and removed at the end (its name only).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
SH=enyo
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
printf "grep -a -E 'long tick|plugin lane (closed|open)|lane: the next|lane cpu group|cgroup' /var/palm/jihad/$SH/daemon-gpu.log | tail -n 150\n" > $T/lines.sh
shares() { printf 'mkdir -p /dev/cpuacct/UX/JIHAD && echo %s > /dev/cpuacct/UX/JIHAD/cpu.shares; echo "UX/JIHAD shares $(cat /dev/cpuacct/UX/JIHAD/cpu.shares 2>&1), tasks $(wc -l < /dev/cpuacct/UX/JIHAD/tasks 2>&1)"\n' "$1" > $T/sh.sh; $DS -t 30 $T/sh.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
for k in 1 2; do
  for v in base j1000 j2500 j5000 app; do
    case $v in j*) echo "group: $(shares ${v#j})";; esac
    for c in spark h264; do
      id=grp-$v-$c; R=$D/group-$k-$id
      python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite10 --only $id > $R.out 2>&1
      echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-90)"
      $DS -t 40 $T/lines.sh 2>&1 | grep -v '^novacom' > $R-lines.txt
      python3 -I $D/late-read.py $R/avsync-$SH-$id.json $R-lines.txt 2>&1 | grep -v '^    ' | cut -c1-200
      echo "  $(grep -h 'pictures:' $R/finger-$SH-$id.txt | cut -c1-170)"
      echo "  group lines: $(grep -c -i 'cpu group\|cgroup' $R-lines.txt); long ticks' ms: $(grep -o 'long tick: [0-9]*' $R-lines.txt | awk '{s+=$3; if ($3>m) m=$3} END {print s+0 " in all, the longest " m+0}')"
    done
  done
done
printf 'rmdir /dev/cpuacct/UX/JIHAD 2>&1; ls -d /dev/cpuacct/UX/JIHAD 2>&1 | tail -1\n' > $T/rm.sh
echo "group removed: $($DS -t 30 $T/rm.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
