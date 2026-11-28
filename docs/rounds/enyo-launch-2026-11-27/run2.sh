#!/bin/bash
# Enyo's launch error again (PICKUP item 5): run.sh put a framework_config.json of {} beside index.html and the error
# stayed, but setuplogging.js reads it by palmGetResource(..., "const json"), a resource the web app manager keeps
# (memory webos-app-js-needs-lunasysmgr-restart): the empty answer of the first launch may have been what the third
# read. Here the file is put, LunaSysMgr restarted (sysmgr-restart.sh closes the USB alert), and the app launched twice.
# The file stays on the device when the error has gone (the tree then carries it), else it is removed.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/enyo-launch-2026-11-27; AD=/media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser
until grep -q '^exit' docs/rounds/t703-2026-11-27/measure.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
DS="bash build/webos-oe/dev-sh.sh -t 90"
printf '{}\n' | novacom put file://$AD/framework_config.json
$DS $D/root-dev.sh 2>&1 | tail -3
bash build/webos-oe/dev-sh.sh -t 150 tools/device/finger/sysmgr-restart.sh 2>&1 | tail -2
$DS $D/launch-log.sh net.riverstonerelay.jihad-browser 25 2>&1 | tail -15 > $D/run2-a.txt; cat $D/run2-a.txt
$DS $D/launch-log.sh net.riverstonerelay.jihad-browser 20 2>&1 | tail -15 > $D/run2-b.txt; cat $D/run2-b.txt
if grep -q -i 'unexpected end of input' $D/run2-a.txt $D/run2-b.txt; then
  echo "the error stayed: the file removed"; novacom run file://bin/rm -- -f $AD/framework_config.json < /dev/null
else echo "the error gone: the file kept on the device"; fi
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
