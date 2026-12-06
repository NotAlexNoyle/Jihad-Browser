# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# daemon-stop.sh VARIANT [log]: the hand daemon of daemon-start.sh stopped, the profile's prefs put back as found,
# the clock floor put back, the round's dumps and scratch removed, a leftover device script killed, the upstart job
# started again; with "log" the daemon log between "=== LOG BEGIN/END" marks first.
V=${1:?variant}
case $V in
  enyo)  ID=net.riverstonerelay.jihad-browser;       JOB=jihad;;
  mochi) ID=net.riverstonerelay.jihad-browser-mochi; JOB=jihad-mochi;;
  mojo)  ID=net.riverstonerelay.jihad-browser-mojo;  JOB=jihad-mojo;;
  *) echo "daemon-stop: unknown variant $V"; exit 2;;
esac
APP=/media/cryptofs/apps/usr/palm/applications/$ID; HL=$APP/deviceroot/hl; STATE=/var/palm/jihad/$V; LOG=$STATE/daemon-gpu.log
[ "${2:-}" = log ] && { echo "=== LOG BEGIN"; cat $LOG; echo "=== LOG END"; }
# a round's device script left behind when its session was cut short (2026-11-04: a walk's script looped and its
# session was killed from the host) — every /tmp/dev-sh.* script but this one and its own dev-sh wrapper and watchdog
# (2026-11-28, build/webos-oe/dev-sh-wrap.sh: their command lines hold this script's path, and killing them ended this
# very session from the inside)
for p in /proc/[0-9]*; do [ "${p#/proc/}" = "$$" ] && continue; c=$(cat $p/cmdline 2>/dev/null | tr '\0' ' '); case "$c" in *"$0"*) continue;; esac; case "$c" in *"/tmp/dev-sh."*) kill ${p#/proc/} 2>/dev/null && echo "killed a leftover device script: $(echo "$c" | cut -c1-60)";; esac; done
for f in /tmp/dev-sh.*; do [ -e "$f" ] && [ "$f" != "$0" ] && [ "$f" != "$0.wrap" ] && rm -f "$f"; done
for pid in $(luna-send -n 1 palm://com.palm.applicationManager/running '{}' 2>/dev/null | tr ',' '\n' | grep -A1 "\"$ID\"" | grep processid | sed 's/.*"processid": *"\([0-9]*\)".*/\1/'); do
  luna-send -n 1 palm://com.palm.applicationManager/close '{"processId":"'"$pid"'"}' >/dev/null 2>&1
done
gone() { for p in /proc/[0-9]*; do case "$(tr '\0' ' ' 2>/dev/null < $p/cmdline)" in *jihad-browserserver*"$HL"*) return 1;; esac; done; return 0; }
for p in /proc/[0-9]*; do case "$(tr '\0' ' ' 2>/dev/null < $p/cmdline)" in *jihad-browserserver*"$HL"*) kill ${p#/proc/} 2>/dev/null;; esac; done
i=0; while [ $i -lt 30 ] && ! gone; do sleep 1; i=$((i+1)); done
if ! gone; then for p in /proc/[0-9]*; do case "$(tr '\0' ' ' 2>/dev/null < $p/cmdline)" in *jihad-browserserver*"$HL"*) kill -9 ${p#/proc/} 2>/dev/null;; esac; done; sleep 2; fi
gone || { echo "ERROR: the $V hand daemon is still running; the profile and the job are left as they are"; exit 1; }
# cpu0's floor only: cpu1 is hot-plugged, and a write to its cpufreq files while it goes off line deadlocks this kernel
# (2026-11-29, the closing sweep: this line's cat stuck in sysfs_addrm_finish, every luna-send in get_online_cpus, a
# restart the only way out); the daemon holds cpu0's floor alone since then
d=/sys/devices/system/cpu/cpu0/cpufreq; [ -d $d ] && cat $d/cpuinfo_min_freq > $d/scaling_min_freq 2>/dev/null
PREFS=$APP/profile/prefs.js
# the profile's prefs as daemon-start.sh found them, whole (the daemon is gone: nothing writes them back)
if [ -s /tmp/fl-prefs-before-$V ]; then cp /tmp/fl-prefs-before-$V "$PREFS" && echo "prefs.js put back as found" && rm -f /tmp/fl-prefs-before-$V
elif [ -s /tmp/fl-prefs-$V.txt ]; then while read n; do [ -n "$n" ] && sed -i "/\"$n\"/d" "$PREFS" && echo "pref stripped: $n"; done < /tmp/fl-prefs-$V.txt; : > /tmp/fl-prefs-$V.txt; fi
# the round's dumps and scratch, and the reply pipe of a dialog the daemon was killed under
rm -f "$STATE"/dialog-*.fifo
rm -f /tmp/fl-region.last.raw /tmp/x.last.raw /tmp/frame.raw /tmp/frames.raw /tmp/st-gpu.png /tmp/st-pan.png /tmp/walk-trace.txt /tmp/fl-stream.out
for f in /tmp/kb-*.png /tmp/cutcopy-*.png /tmp/hold-*.png /tmp/menu-*.png /tmp/dlg-*.png /tmp/chrome-*.png; do [ -e "$f" ] && rm -f "$f"; done
rm -rf /media/internal/.jihad-finger /media/internal/jihad-stream
stop $JOB >/dev/null 2>&1; sleep 1; start $JOB >/dev/null 2>&1; sleep 4
n=0; for p in /proc/[0-9]*; do case "$(tr '\0' ' ' 2>/dev/null < $p/cmdline)" in *jihad-browserserver*"$HL"*) n=$((n+1));; esac; done
echo "$V: $(status $JOB 2>&1); daemons running: $n"
