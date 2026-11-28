# on the device: the hand daemon's lines about the player's hang, its timeout and its end (T-703)
L=/var/palm/jihad/enyo/daemon-gpu.log
echo "  lines: $(wc -l < $L)"
grep -a -n -i -E 'hang|timeout|timed out|KillHard|plugin.*(crash|exit|ended)|watchdog|FATAL' $L | tail -30 | cut -c1-220 | sed 's/^/  /'
