# device side (T-580, "leaving a page with a movie ends plugin-container without an abort"): plugin-container reports
# its own SIGSEGV, SIGBUS, SIGILL and SIGFPE to the daemon's log, not SIGABRT, so an abort at teardown leaves no
# line. The kernel is asked instead: its core_pattern names a program that is run for every process a signal kills
# with a core (abort among them), given the pid, the signal and the name; it writes one line and throws the core away.
# Not kept: signals-down.sh puts the pattern back, and a restart of the device does too.
cat > /tmp/corelog.sh <<'EOS'
#!/bin/sh
echo "$(cut -d' ' -f1 /proc/uptime) pid=$1 sig=$2 exe=$3" >> /tmp/core-signals.log
cat > /dev/null
EOS
chmod 755 /tmp/corelog.sh
cat /proc/sys/kernel/core_pattern > /tmp/core-pattern.was
: > /tmp/core-signals.log
echo '|/tmp/corelog.sh %p %s %e' > /proc/sys/kernel/core_pattern
echo "core_pattern: was [$(cat /tmp/core-pattern.was)], now [$(cat /proc/sys/kernel/core_pattern)]"
# the proof that the kernel calls it for a process whose core limit is 0, as plugin-container's is: a shell that aborts
sh -c 'ulimit -c 0; kill -ABRT $$' >/dev/null 2>&1
usleep 500000
echo "the proof: $(cat /tmp/core-signals.log)"
