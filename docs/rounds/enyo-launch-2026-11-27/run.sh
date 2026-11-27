#!/bin/bash
# Enyo's "Unexpected end of input, index.html:0" at every launch (PICKUP's list, item 5). Read on the host 2026-11-20:
# the framework's setuplogging.js parses the app's framework_config.json, which app/ does not have. On the device: the
# launch log of Jihad Enyo, of a stock Enyo app (the calculator), then of Jihad Enyo with a framework_config.json of
# {} put beside its index.html (and taken away again after: the tree decides). After T-699's runs.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/enyo-launch-2026-11-27; AD=/media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser
until grep -q '^exit' docs/rounds/t699-2026-11-27/run.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
DS="bash build/webos-oe/dev-sh.sh -t 90"
$DS $D/launch-log.sh net.riverstonerelay.jihad-browser 20 2>&1 | tail -15
$DS $D/launch-log.sh com.palm.app.calculator 15 2>&1 | tail -15
printf '{}\n' > /tmp/claude-fc.json; novacom put file://$AD/framework_config.json < /tmp/claude-fc.json; rm -f /tmp/claude-fc.json
$DS $D/launch-log.sh net.riverstonerelay.jihad-browser 20 2>&1 | tail -15
novacom run file://bin/rm -- -f $AD/framework_config.json < /dev/null
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
