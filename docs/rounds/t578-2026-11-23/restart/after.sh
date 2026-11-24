# device side: the device after its restart, and the three shells' jobs started
echo "up $(cut -d' ' -f1 /proc/uptime) s; $(grep -o 'lastboot=[a-z]*' /proc/cmdline)"
for j in jihad jihad-mochi jihad-mojo; do start $j >/dev/null 2>&1; echo "$j: $(status $j 2>&1)"; done
