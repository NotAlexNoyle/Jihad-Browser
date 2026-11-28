#!/bin/sh
# top-log.sh SECONDS OUT (DEVICE side, started in the background by twoshells-ab.sh): the sound server's, the players',
# the daemons' and the window manager's CPU every 2 s (busybox top, one batch reading), headed by the epoch second.
N=$(( $1 / 2 )); O=$2; : > "$O"; i=0
while [ $i -lt $N ]; do
  echo "T $(date +%s)" >> "$O"
  top -b -n 1 2>/dev/null | grep -E 'pulseaudio|plugin-cont|ld-2.23|jihad-browserserv|LunaSysMgr|^CPU' | grep -v grep >> "$O"
  sleep 2; i=$((i+1))
done
echo "END" >> "$O"
