# Copyright 2026 NotAlexNoyle. Apache-2.0.
# battery.sh (device side, build/webos-oe/dev-sh.sh): the battery's charge, by whichever of the kernel's power
# supplies gives one, and what is charging it. Read before a device round of more than an hour: five hours of rounds
# on a host's USB port emptied it (2026-11-24).
for d in /sys/class/power_supply/*; do
  [ -d "$d" ] || continue
  l="$(basename $d):"
  for f in capacity status online current_now voltage_now type; do [ -r $d/$f ] && l="$l $f=$(cat $d/$f 2>/dev/null)"; done
  echo "$l"
done
for f in /sys/devices/w1*/*/getpercent /sys/devices/w1_bus_master*/*/getpercent; do [ -r "$f" ] && echo "getpercent: $(cat $f)"; done 2>/dev/null
