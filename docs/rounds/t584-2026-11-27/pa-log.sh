#!/bin/sh
# pa-log.sh SECONDS OUT (DEVICE side, started in the background by audio-probe.sh): the sound server's streams and
# sinks every 250 ms, each reading headed by the epoch second and the uptime in hundredths (the clock of fl_cs), for
# what a player's stream does across quiet spells (T-584): opened, corked, its volume, which sink, which process.
N=$(( $1 * 4 )); O=$2; : > "$O"; i=0
while [ $i -lt $N ]; do
  echo "T $(date +%s) $(sed 's/ .*//; s/\.//' /proc/uptime)" >> "$O"
  pactl list sink-inputs 2>/dev/null | grep -E 'Sink Input #|^[[:space:]]Sink:|Corked|Mute|Volume: 0|application.name|process.id|media.role|media.name' >> "$O"
  pactl list sinks short 2>/dev/null | sed 's/^/S /' >> "$O"
  usleep 250000; i=$((i+1))
done
echo "END" >> "$O"
