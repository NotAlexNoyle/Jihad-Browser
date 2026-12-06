#!/bin/bash
# T-696, hw5 (2026-12-06): hw4's card behind another took 9.19 s inside the vendor's OMX_FreeHandle (the kernel: STOP_DONE,
# then nothing for 9.17 s, then the driver's release), where a paused video's close took 21 ms. What every thread of
# the daemon waits on during it: a watcher on the device reads each task's name, state, kernel wait channel and user
# pc twice a second through suite3's gb-behind, three times; and gb-pause once beside it. Queued behind T-584's probe 84.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' docs/rounds/t584-2026-11-27/probe84.log 2>/dev/null; do sleep 20; done
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
cat > $T/watch.sh <<'W'
# every half second for 100 s: the tasks of each jihad-browserserver, "T <uptime> <pid> <tid> <comm> <state> <wchan> <pc>"
n=0
while [ $n -lt 200 ]; do
  up=$(cut -d' ' -f1 /proc/uptime)
  for d in /proc/[0-9]*; do
    case "$(tr '\0' ' ' < $d/cmdline 2>/dev/null)" in *jihad-browserserver*) ;; *) continue;; esac
    for t in $d/task/*; do
      s=$(cat $t/stat 2>/dev/null) || continue
      c=${s#*(}; c=${c%%)*}; r=${s##*) }; set -- $r
      echo "T $up ${d#/proc/} ${t##*/} [$c] $1 $(cat $t/wchan 2>/dev/null) ${28}"
    done
  done
  usleep 500000; n=$((n+1))
done > /tmp/fl-hw5-watch.txt 2>/dev/null
W
novacom put file:///tmp/fl-hw5-watch.sh < $T/watch.sh
k=0
for id in gb-behind gb-behind gb-pause gb-behind; do
  k=$((k+1)); R=$D/hw5-$k-$id
  printf 'rm -f /tmp/fl-hw5-watch.txt; nohup sh /tmp/fl-hw5-watch.sh > /dev/null 2>&1 < /dev/null &\necho started\n' > $T/st.sh
  $DS -t 20 $T/st.sh > /dev/null 2>&1
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/hw5 --clock --merge --suite $D/suite3 --only $id > $R.out 2>&1
  echo "== $k $(grep -E '^\[enyo\].*: (pass|fail)' $R.out | sed 's/ — .*//' | cut -c1-80)"
  printf "grep -a 'jihad-omx\\\\]' /var/palm/jihad/enyo/daemon-gpu.log | grep -a 'give back\\\\|close:\\\\|shutdown\\\\|not taken\\\\|open: executing\\\\|create' | head -30; cut -d' ' -f1 /proc/uptime; dmesg | grep 'vid_dec_release\\\\|STOP_DONE' | tail -6\n" > $T/l.sh
  $DS -t 60 $T/l.sh 2>&1 | grep -v '^novacom' | cut -c1-200 | tee $R-omx.txt
  sleep 12
  novacom get file:///tmp/fl-hw5-watch.txt > $R-watch.txt < /dev/null 2>/dev/null
  echo "  $(grep -c '^T ' $R-watch.txt) task lines"
done
printf 'rm -f /tmp/fl-hw5-watch.txt /tmp/fl-hw5-watch.sh\n' > $T/rm.sh; $DS -t 20 $T/rm.sh > /dev/null 2>&1
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
