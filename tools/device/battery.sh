# Copyright 2026 NotAlexNoyle. Apache-2.0.
# battery.sh (device side, build/webos-oe/dev-sh.sh): the battery's charge and what flows into it, one line:
#   battery: 57 % 3912 mV 701 mA (in), full 6370 mAh, up 132 min
# The TouchPad's gauge is the A6 on the i2c bus (/sys/devices/i2c-3/3-0031: getpercent, getvoltage in uV, getcurrent
# in uA, positive while charging, getfull in the gauge's 0.3125 mAh steps); the kernel has no power_supply class
# entry for it. Read before a device round of more than an hour: five hours of rounds on a host's USB port emptied
# it (2026-11-24), and from 2 % it took in 0.7 A, some nine hours to full.
d=$(dirname "$(find /sys/devices -name getpercent 2>/dev/null | head -1)" 2>/dev/null)
[ -r "$d/getpercent" ] || { echo "battery: no gauge found"; exit 1; }
p=$(cat $d/getpercent | tr -d ' '); v=$(cat $d/getvoltage 2>/dev/null | tr -d ' '); c=$(cat $d/getcurrent 2>/dev/null | tr -d ' ')
f=$(cat $d/getfull 2>/dev/null | cut -d. -f1)
dir=in; [ "${c:-0}" -lt 0 ] 2>/dev/null && dir=out
echo "battery: $p % $(( ${v:-0} / 1000 )) mV $(( ${c#-} / 1000 )) mA ($dir), full $(( ${f:-0} * 3125 / 10000 )) mAh, up $(( $(cut -d. -f1 /proc/uptime) / 60 )) min"
