#!/bin/sh
# pa-lat.sh SECONDS OUT (DEVICE side, started in the background by beat8.sh): the sound server's latencies every
# 500 ms (T-584): each stream's buffer and sink latency, each sink's state, current latency and its configured latency
# with the range PulseAudio allows it (the range's low end is what it raises after an underrun). Each reading headed
# by the epoch second and the uptime in hundredths.
N=$(( $1 * 2 )); O=$2; : > "$O"; i=0
while [ $i -lt $N ]; do
  echo "T $(date +%s) $(sed 's/ .*//; s/\.//' /proc/uptime)" >> "$O"
  pactl list sink-inputs 2>/dev/null | grep -E 'Sink Input #|Buffer Latency|Sink Latency|Corked|application.name|application.process.binary' >> "$O"
  pacmd list-sinks 2>/dev/null | grep -E 'index:|state:|current latency|configured latency|fixed latency|max request|max rewind' | sed 's/^/S /' >> "$O"
  pactl list sinks 2>/dev/null | grep -E 'Sink #|State:|Latency:' | sed 's/^/P /' >> "$O"
  usleep 500000; i=$((i+1))
done
echo "END" >> "$O"
