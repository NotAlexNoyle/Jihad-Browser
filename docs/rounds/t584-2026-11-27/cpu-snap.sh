# on the device: one CPU reading for twoshells-ab4.sh, in clock ticks since boot: the whole machine (busy, all), the
# sound server, the players (every process whose command line names plugin-container), the daemons (jihad-
# browserserver) and the window manager (LunaSysMgr). Two readings' differences are the shares of a run.
sum() { t=0; for p in $*; do [ -r /proc/$p/stat ] && t=$((t + $(sed 's/^.*) //' /proc/$p/stat | awk '{print $12 + $13}'))); done; echo $t; }
pids() { for d in /proc/[0-9]*; do grep -q "$1" $d/cmdline 2>/dev/null && echo ${d#/proc/}; done; }
set -- $(head -1 /proc/stat)
all=$(( $2 + $3 + $4 + $5 + $6 + $7 + $8 )); busy=$(( all - $5 - $6 ))
echo "SNAP $(date +%s) busy=$busy all=$all pulse=$(sum $(pids pulseaudio)) players=$(sum $(pids plugin-container)) daemons=$(sum $(pids jihad-browserserver)) sysmgr=$(sum $(pids LunaSysMgr))"
