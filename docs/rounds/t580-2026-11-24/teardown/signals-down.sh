# device side: what the kernel reported since signals-up.sh, and its core_pattern put back
echo "signals: $(wc -l < /tmp/core-signals.log) line(s)"; cat /tmp/core-signals.log
cat /tmp/core-pattern.was > /proc/sys/kernel/core_pattern
echo "core_pattern back to [$(cat /proc/sys/kernel/core_pattern)]"
rm -f /tmp/corelog.sh /tmp/core-pattern.was
