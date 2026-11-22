# the device side of run.sh's battery line
echo "battery $(cat /sys/devices/i2c-3/3-0031/getpercent) % $(cat /sys/devices/i2c-3/3-0031/getcurrent) uA, up $(cut -d" " -f1 /proc/uptime) s, load $(cut -d" " -f1-3 /proc/loadavg)"
