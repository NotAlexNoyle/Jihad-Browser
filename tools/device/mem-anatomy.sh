#!/bin/sh
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# mem-anatomy.sh SECONDS PERIOD OUT (DEVICE side, started in the background by a round; busybox sh): every PERIOD
# seconds, what each Jihad daemon and each plugin-container holds, from /proc/<pid>/smaps, one line per process and
# kind of mapping:
#   <epoch> <pid> <who> <kind> <rss kB> <pss kB> <private dirty kB> <swap kB>
# who: the shell of a daemon (enyo, mochi, mojo, from its command line's app id) or "player"; kind: libxul, flash (the
# player's library), lib (any other .so), heap ([heap]), stack, anon (no name: jemalloc's chunks, the JS heap), shm
# (SysV: the frame slots shared with the card), dev (/dev/: kgsl, pmem, the GPU's), file (any other file). The
# question (cavekit R10, 2026-11-28): two shells' daemons hold 120-200 MB each and swap the device out with two movies
# playing; which part of a daemon is its own heap and which is mapped code or shared buffers.
N=$1; P=$2; O=$3; : > "$O"; t=0
who() {   # "daemon-SHELL" or "player-SHELL". A daemon or a player starts through the bundled ld.so with its library path
  # before the binary (2026-11-28: the first two arguments alone named neither), so: the program is the loader or the
  # binary itself (a script that names the daemon in its arguments is neither), then the binary is read from the line
  c=$(tr '\0' ' ' < /proc/$1/cmdline 2>/dev/null)
  case "${c%% *}" in */ld-*.so*|*/plugin-container|*/jihad-browserserver*) ;; *) echo ""; return ;; esac
  case "$c" in *jihad-browser-mochi/*) s=mochi ;; *jihad-browser-mojo/*) s=mojo ;; *) s=enyo ;; esac
  case "$c" in
    *plugin-container*) echo "player-$s" ;;
    *jihad-browserserver*) echo "daemon-$s" ;;
    *) echo "" ;;
  esac
}
while [ $t -lt $N ]; do
  now=$(date +%s)
  for d in /proc/[0-9]*; do
    p=${d#/proc/}
    w=$(who $p); [ -n "$w" ] || continue
    awk -v now=$now -v pid=$p -v who=$w '
      /^[0-9a-f]+-[0-9a-f]+ / { n = $6; k = "anon";
        if (n ~ /libxul/) k = "libxul"; else if (n ~ /flashplayer/) k = "flash"; else if (n ~ /\.so/) k = "lib";
        else if (n == "[heap]") k = "heap"; else if (n ~ /^\[stack/) k = "stack"; else if (n ~ /SYSV/) k = "shm";
        else if (n ~ /^\/dev\//) k = "dev"; else if (n != "") k = "file"; next }
      /^Rss:/ { rss[k] += $2 } /^Pss:/ { pss[k] += $2 } /^Private_Dirty:/ { pd[k] += $2 } /^Swap:/ { sw[k] += $2 }
      END { for (x in rss) printf "%s %s %s %s %d %d %d %d\n", now, pid, who, x, rss[x], pss[x], pd[x], sw[x] }
    ' /proc/$p/smaps 2>/dev/null >> "$O"
  done
  sleep $P; t=$((t + P))
done
echo END >> "$O"
