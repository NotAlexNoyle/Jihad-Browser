# device side: the uptime as it is, then a restart of the device three seconds after this session ends
echo "up $(cut -d' ' -f1 /proc/uptime) s; $(grep -o 'lastboot=[a-z]*' /proc/cmdline)"
nohup sh -c "sleep 3; reboot" >/dev/null 2>&1 &
