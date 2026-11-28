#!/bin/bash
# T-682..T-684 on the device for the first time: the three shells' card JS with the key and the sheet pushed, then the
# probe (the offer with jihad.logins.offer on, the sheet and the key pictured on the whole screen) in the three shells.
# After the T-679 run (which pushes the bundle with T-680's daemon half and component).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' docs/rounds/t584-2026-11-27/round2.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') pushes begun"
build/webos-oe/push-card-js.sh enyo source/AddressInput.js source/URLSearch.js source/ActionBar.js source/JihadWebView.js source/BrowserApp.js css/browser.css images/chrome/login-key.png source/Browser.js source/BrowserContextMenu.js > $D/push-enyo.log 2>&1; echo "enyo: exit $? $(tail -1 $D/push-enyo.log | cut -c1-120)"
build/webos-oe/push-card-js.sh mochi source/JihadWebView.js source/JihadBrowser.css source/JihadBrowser.js > $D/push-mochi.log 2>&1; echo "mochi: exit $? $(tail -1 $D/push-mochi.log | cut -c1-120)"
build/webos-oe/push-card-js.sh mojo app/views/main/main-scene.html stylesheets/jihad-browser.css images/login-key.png app/assistants/main-assistant.js > $D/push-mojo.log 2>&1; echo "mojo: exit $? $(tail -1 $D/push-mojo.log | cut -c1-120)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --suite $D/suite --round $D/probe --clock --only login-offer-probe > $D/probe.out 2>&1; tail -1 $D/probe.out
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
