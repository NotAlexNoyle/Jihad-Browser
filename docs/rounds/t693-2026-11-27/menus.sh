#!/bin/bash
# T-689..T-693 (2026-11-29): the image menu's entries by touch in the three shells, on the working tree's daemon
# (a failed save says why; Set Wallpaper's scratch file ended by "jihad:done:"; a link or image whose page listens for
# contextmenu withheld from the hit test, the page's turn first), its page component (the page-hold notice's hit) and
# the three cards (the words with their reasons, the album named, the withheld hold's menu). The bundle made, the
# daemon and components pushed (--daemon-only: the engine is 0139 still), each card's file pushed; then the six new
# scripts in each shell: image-menu-copy, -address, -photos, -fail, -linked, -page-hold. A first run: the entries'
# places for a rich editor's Paste and the words' frames are read from it.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t693-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/menus-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r $(tail -1 $D/menus-bundle.log | cut -c1-120)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/menus-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/menus-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-card-js.sh enyo source/Browser.js > $D/menus-push-enyo.log 2>&1; echo "enyo card: exit $? $(tail -1 $D/menus-push-enyo.log | cut -c1-120)"
build/webos-oe/push-card-js.sh mochi source/JihadBrowser.js > $D/menus-push-mochi.log 2>&1; echo "mochi card: exit $? $(tail -1 $D/menus-push-mochi.log | cut -c1-120)"
build/webos-oe/push-card-js.sh mojo app/assistants/main-assistant.js > $D/menus-push-mojo.log 2>&1; echo "mojo card: exit $? $(tail -1 $D/menus-push-mojo.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') pushed $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/menus --clock \
  --only image-menu-copy,image-menu-address,image-menu-photos,image-menu-fail,image-menu-linked,image-menu-page-hold > $D/menus.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/menus.out | cut -c1-220
grep -E 'DEVICE FAIL|^report:' $D/menus.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
