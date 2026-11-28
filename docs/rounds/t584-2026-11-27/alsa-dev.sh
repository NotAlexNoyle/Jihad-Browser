# on the device: put the ALSA shim in Enyo's library directory as libasound.so ($1 = in|out), the job restarted
HL=/media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser/deviceroot/hl
if [ "$1" = in ]; then
  mv /media/internal/.jihad-libasound.tmp $HL/libasound.so && chmod 755 $HL/libasound.so
else
  rm -f $HL/libasound.so /media/internal/.jihad-libasound.tmp
fi
/sbin/stop jihad >/dev/null 2>&1; sleep 2; /sbin/start jihad >/dev/null 2>&1
ls -la $HL/libasound.so 2>&1 | sed 's/^/  /'
echo "the shim's lines in the logs: $(grep -a -h 'jihad-alsa' /var/palm/jihad/*/*.log /media/internal/jihad/*.log /tmp/*.log 2>/dev/null | sort | uniq -c | head -5 | tr '\n' ' ')"
