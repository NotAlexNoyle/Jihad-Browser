# on the device: what the count said of the field in the last find-field-many run (flags and lengths, never a text)
grep -a 'find diag\|page: find: \|find (' /var/palm/jihad/$1/daemon-gpu.log 2>/dev/null | tail -n 40
