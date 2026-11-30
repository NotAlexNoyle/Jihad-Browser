#!/bin/bash
# T-689..T-693, the second round (2026-11-30). The first (menus.sh, 11 of 18) showed: the page-hold notice carrying the
# held link's or image's addresses was cut on its way and belongs on no public notice (now a flag: the card keeps the
# hit test's addresses); Enyo's and Mojo's Paste after Copy Image tapped a menu the rising keyboard had moved (the
# scripts now tap the editor first, as flash-clipboard-out does; Mojo's Paste measured with the keyboard up); the
# handled page's sample taken before the photograph had settled. New in the daemon: the wallpaper's scratch file under
# a name the system's folder has not seen, a GIF or WebP handed to the system as a PNG, the media volume read from the
# kernel's mounts. The bundle made, daemon and components pushed, each card's files pushed; then the image scripts in
# each shell: the six of the first round, image-menu-wallpaper, -wallpaper-stays (the system's UI restarted),
# -wallpaper-gif, and the daemon's two (image-menu-daemon, image-menu-kinds) again on this daemon.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t693-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/menus2-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r $(tail -1 $D/menus2-bundle.log | cut -c1-120)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/menus2-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/menus2-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-card-js.sh enyo source/Browser.js > $D/menus2-push-enyo.log 2>&1; echo "enyo card: exit $? $(grep -m1 -E '^(PASS|FAIL)' $D/menus2-push-enyo.log | cut -c1-120)"
build/webos-oe/push-card-js.sh mochi source/JihadWebView.js source/JihadBrowser.js > $D/menus2-push-mochi.log 2>&1; echo "mochi card: exit $? $(grep -m1 -E '^(PASS|FAIL)' $D/menus2-push-mochi.log | cut -c1-120)"
build/webos-oe/push-card-js.sh mojo app/assistants/main-assistant.js > $D/menus2-push-mojo.log 2>&1; echo "mojo card: exit $? $(grep -m1 -E '^(PASS|FAIL)' $D/menus2-push-mojo.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
if ! ss -ltn 2>/dev/null | grep -q ':8079 '; then
  setsid nohup python3 -I render/goanna/test/jihad-image-server.py 8079 /tmp/jihad-image-server.log >/dev/null 2>&1 < /dev/null &
  sleep 3
fi
echo "$(date '+%F %T') pushed $(bat); 8079: $(ss -ltn | grep -c ':8079 ') listening"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/menus2 --clock \
  --only image-menu-copy,image-menu-address,image-menu-photos,image-menu-fail,image-menu-linked,image-menu-page-hold,image-menu-wallpaper,image-menu-wallpaper-stays,image-menu-wallpaper-gif,image-menu-daemon,image-menu-kinds > $D/menus2.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/menus2.out | cut -c1-120
grep -E 'DEVICE FAIL|^report:' $D/menus2.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
