#!/bin/bash
# Tier 103 (T-722..T-724) and T-720 in Mojo (2026-12-07): after the T-720/T-721 round, the reference frame from the
# device's Mojo as it is (app-mojo of d17cb6e6: mojo-toolbar-icons' `icons none`, kept as reference-bar.png), then the
# bundle of bb46a5db (about:personas's data-file), the Mojo card (bb46a5db: the redrawn icons, the tint, the T-720
# hook), mojo-toolbar-icons and links-noapp in Mojo. One novacom session at a time.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t722-2026-12-07
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit ' docs/rounds/t720-2026-12-07/r1.log 2>/dev/null; do sleep 15; done
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
python3 -I -B tools/device/finger/finger-run.py --shells mojo --round $D/ref --clock --only mojo-toolbar-icons > $D/ref.out 2>&1
ref=$(find $D/ref -name 'mojo-mojo-toolbar-icons-none.png' | head -1)
if [ -n "$ref" ]; then cp "$ref" $D/reference-bar.png; echo "reference: $ref"; else echo "STOPPED: no reference frame (see $D/ref.out)"; exit 1; fi
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/push.log | cut -c1-100)"
[ $r = 0 ] || { echo "STOPPED at the engine push"; exit 1; }
APP=/media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser-mojo
for n in home bookmark share find; do
  novacom put "file://$APP/images/menu-icon-$n.png" < app-mojo/images/menu-icon-$n.png || { echo "STOPPED: put $n"; exit 1; }
done
echo "icons put"
bash build/webos-oe/push-card-js.sh mojo app/assistants/main-assistant.js app/models/jihad-icon-tint.js stylesheets/jihad-browser.css sources.json > $D/card-mojo.log 2>&1; echo "card js mojo: exit $? $(grep -a 'stamp\|FAIL' $D/card-mojo.log | tail -1 | cut -c1-120)"
python3 -I -B tools/device/finger/finger-run.py --shells mojo --round $D/round --clock --only mojo-toolbar-icons,links-noapp > $D/round.out 2>&1
grep -a -E '^\[mojo\].*: (pass|fail)|CHECK FAIL' $D/round.out | cut -c1-260
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
