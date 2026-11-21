# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# headroom-players.sh [SECS] [GROUP] [GAME_MOCHI] [GAME_MOJO] — cavekit-device-headroom.md R1 with two busy Flash players
# in two shells (the Codex review of 2026-11-20 on engine 0126: a player now runs in webOS's UX/APP cpu group beside the
# system's own UI, and two of them contend inside it). A game in a Mochi card and another in a Mojo card (flash-serve.py on
# the host), then every 5 s: each player's share of a core and its cpu group, LunaSysMgr's (the window server's) share,
# the device's idle share, the load, the available memory, the application manager's answer time; every 30 s the window
# server's answer time to a screenshot. GROUP (e.g. REST/DAEMONS, the group before 0126) moves every thread of each
# player there once it is up, for the A/B; empty leaves them where the engine put them. Both cards are closed at the end,
# or at once if the application manager takes over 8 s or the load reaches 14 twice running, and on any exit of the
# script. The two daemons' memory guard lines are shown as they come. Run it detached (detached-run.sh: the USB probe
# beside it). Ends with DONE.
SECS=${1:-300}; GROUP=${2:-}; GA=${3:-bubble-tanks-2}; GB=${4:-bloons-td-5}
M=net.riverstonerelay.jihad-browser-mochi; J=net.riverstonerelay.jihad-browser-mojo; HOST=192.168.1.245:8097
case "$GROUP" in *..*) echo "bad group $GROUP"; echo DONE; exit 1;; esac
[ -z "$GROUP" ] || [ -d /dev/cpuacct/$GROUP ] || { echo "no group /dev/cpuacct/$GROUP"; echo DONE; exit 1; }
close_app() { for pid in $(luna-send -n 1 palm://com.palm.applicationManager/running '{}' 2>/dev/null | tr ',' '\n' | grep -A1 "\"$1\"" | grep processid | sed 's/.*"processid": *"\([^"]*\)".*/\1/'); do luna-send -n 1 palm://com.palm.applicationManager/close '{"processId":"'"$pid"'"}' >/dev/null 2>&1; done; }
avail() { awk '/^MemFree:/{f=$2} /^Buffers:/{b=$2} /^Cached:/{c=$2} /^Shmem:/{s=$2} END{print f+b+c-s}' /proc/meminfo; }
cs() { cut -d' ' -f1 /proc/uptime | tr -d '.'; }
jif() { cut -d')' -f2 /proc/$1/stat 2>/dev/null | awk '{print $12 + $13}'; }
# a shell's players: a plugin-container whose parent's command line holds the shell's /<app id>/deviceroot/hl (its own,
# when its daemon died and init took it: F-012 of the 2026-11-21 review)
players() { for p in $(pgrep -f plugin-container); do pp=$(sed 's/.*) //' /proc/$p/stat 2>/dev/null | cut -d' ' -f2); c=$(tr '\0' ' ' < /proc/$pp/cmdline 2>/dev/null); [ "$pp" = 1 ] && c=$(tr '\0' ' ' < /proc/$p/cmdline 2>/dev/null); case "$c" in *"/$1/deviceroot/hl"*) echo $p;; esac; done; }
# the window server and the web app manager: both run as `LunaSysMgr -s` on CE; only their comm tells them apart (2026-11-20)
LSM=""; WAM=""; for p in $(pidof LunaSysMgr); do case "$(cat /proc/$p/comm 2>/dev/null)" in LunaSysMgr) LSM=$p;; WebAppMgr) WAM=$p;; esac; done
echo "group=${GROUP:-as the engine puts it} mochi=$GA mojo=$GB LunaSysMgr=${LSM:-none} WebAppMgr=${WAM:-none}"
[ -n "$LSM" ] || { echo "no LunaSysMgr"; echo DONE; exit 1; }
close_app $M; close_app $J; sleep 2
# the cards go with the script, however it ends (a failed line left both games running for 15 minutes, 2026-11-20)
trap 'close_app $M; close_app $J' EXIT
# busybox runs the EXIT trap on none of a dropped session's HUP or PIPE, nor on INT or TERM, by itself (the inspector's
# review, 2026-11-21, F-011)
trap 'exit 1' HUP INT TERM PIPE
mkdir -p /media/internal/jihad-stream
LM=/var/palm/jihad/mochi/daemon.log; LJ=/var/palm/jihad/mojo/daemon.log; nm=$(wc -l < $LM 2>/dev/null); nj=$(wc -l < $LJ 2>/dev/null)
guard() { for f in $LM $LJ; do n=$(wc -l < $f 2>/dev/null); [ $f = $LM ] && o=${nm:-0} || o=${nj:-0}; [ "${n:-0}" -gt "$o" ] && tail -n +$((o + 1)) $f | grep -a -E 'memory (shed|pressure)' | sed "s|^|  ${f#/var/palm/jihad/} |"; [ $f = $LM ] && nm=${n:-0} || nj=${n:-0}; done; }
luna-send -n 1 palm://com.palm.applicationManager/launch '{"id":"'$M'","params":{"target":"http://'$HOST'/title/'$GA'"}}' >/dev/null; sleep 40
luna-send -n 1 palm://com.palm.applicationManager/launch '{"id":"'$J'","params":{"target":"http://'$HOST'/title/'$GB'"}}' >/dev/null; sleep 40
moved=""
move() { for p in "$@"; do case " $moved " in *" $p "*) continue;; esac; for t in /proc/$p/task/*; do echo ${t##*/} > /dev/cpuacct/$GROUP/tasks 2>/dev/null; done; moved="$moved $p"; done; }
grp() { grep cpuacct /proc/$1/cgroup 2>/dev/null | cut -d: -f3; }
stat0() { awk '/^cpu /{print $5, $2+$3+$4+$5+$6+$7+$8}' /proc/stat; }
bad=0; i=0; T0=$(cs); lastShot=-30
PM=$(players $M | tail -1); PJ=$(players $J | tail -1); [ -n "$GROUP" ] && move $PM $PJ
a0=$(jif ${PM:-0}); b0=$(jif ${PJ:-0}); l0=$(jif $LSM); w0=$(jif ${WAM:-0}); set -- $(stat0); i0=$1; s0=$2
while [ $i -lt $SECS ]; do
  sleep 5; i=$(( ($(cs) - T0) / 100 ))
  NM=$(players $M | tail -1); NJ=$(players $J | tail -1)
  [ "$NM" != "$PM" ] && { echo "  mochi's player now ${NM:-none} (was ${PM:-none})"; PM=$NM; a0=$(jif ${PM:-0}); }
  [ "$NJ" != "$PJ" ] && { echo "  mojo's player now ${NJ:-none} (was ${PJ:-none})"; PJ=$NJ; b0=$(jif ${PJ:-0}); }
  [ -n "$GROUP" ] && move $PM $PJ
  a1=$(jif ${PM:-0}); b1=$(jif ${PJ:-0}); l1=$(jif $LSM); w1=$(jif ${WAM:-0}); set -- $(stat0); i1=$1; s1=$2; dt=$((s1 - s0)); [ $dt -gt 0 ] || dt=1
  a=$(cs); luna-send -n 1 palm://com.palm.applicationManager/running '{}' >/dev/null 2>&1; lat=$(( ($(cs) - a) * 10 ))
  ld=$(cut -d' ' -f1 /proc/loadavg); shot=""
  if [ $((i - lastShot)) -ge 30 ]; then lastShot=$i; a=$(cs); luna-send -n 1 palm://com.palm.systemmanager/takeScreenShot '{"file":"/media/internal/jihad-stream/hp-shot.png"}' >/dev/null 2>&1; shot=" shot=$(( ($(cs) - a) * 10 ))ms"; fi
  # shares of one core: jiffies over the window's jiffies of all cores, times the cores online
  n=$(grep -c '^cpu[0-9]' /proc/stat)
  echo "t=$i mochi=$(( (${a1:-0} - ${a0:-0}) * 100 * n / dt ))%:$(grp ${PM:-0}) mojo=$(( (${b1:-0} - ${b0:-0}) * 100 * n / dt ))%:$(grp ${PJ:-0}) lsm=$(( (${l1:-0} - ${l0:-0}) * 100 * n / dt ))% wam=$(( (${w1:-0} - ${w0:-0}) * 100 * n / dt ))% idle=$(( (i1 - i0) * 100 / dt ))% cores=$n load=$ld avail=$(avail) luna=${lat}ms$shot"
  a0=$a1; b0=$b1; l0=$l1; w0=$w1; i0=$i1; s0=$s1; guard
  if [ $lat -gt 8000 ] || [ "${ld%%.*}" -ge 14 ]; then bad=$((bad + 1)); else bad=0; fi
  [ $bad -ge 2 ] && { echo "SAFETY: closing both cards"; break; }
done
luna-send -n 1 palm://com.palm.systemmanager/takeScreenShot '{"file":"/media/internal/jihad-stream/hp-end.png"}' >/dev/null 2>&1; usleep 800000
close_app $M; close_app $J; trap - EXIT; sleep 8
echo "after: avail=$(avail) load=$(cut -d' ' -f1 /proc/loadavg)"
echo DONE
