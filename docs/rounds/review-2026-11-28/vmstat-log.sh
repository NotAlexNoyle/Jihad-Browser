#!/bin/sh
# vmstat-log.sh SECONDS OUT (DEVICE side, started in the background by swap-why.sh): once a second the epoch second,
# the swap-ins and swap-outs since boot (/proc/vmstat pswpin, pswpout), the CPUs' iowait and all jiffies (the first line
# of /proc/stat) and MemFree in kB. Two lines' differences are a second's swap traffic, by its direction, and the share
# of that second the CPUs waited on the disk (the eMMC stall of 2026-11-08 read 85-100 %).
N=$1; O=$2; : > "$O"; i=0
while [ $i -lt $N ]; do
  set -- $(head -1 /proc/stat)
  io=$6; all=$(( $2 + $3 + $4 + $5 + $6 + $7 + $8 ))
  si=$(grep '^pswpin ' /proc/vmstat | cut -d' ' -f2); so=$(grep '^pswpout ' /proc/vmstat | cut -d' ' -f2)
  mf=$(grep '^MemFree:' /proc/meminfo | awk '{print $2}')
  echo "$(date +%s) $si $so $io $all $mf" >> "$O"
  sleep 1; i=$((i+1))
done
echo END >> "$O"
