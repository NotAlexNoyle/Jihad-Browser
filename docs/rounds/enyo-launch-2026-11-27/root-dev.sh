# on the device: the framework's own config (setuplogging.js reads it first) and the app's, as they stand
for f in /usr/palm/frameworks/enyo/0.10/framework_config.json /usr/palm/frameworks/enyo/framework_config.json /media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser/framework_config.json; do
  echo "  $f: $(wc -c < $f 2>&1) $(head -c 120 $f 2>/dev/null | tr '\n' ' ')"
done
