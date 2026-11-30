#!/bin/bash
# T-687..T-693, round 11 (2026-11-30): after the verifier's findings. The daemon: the hit test finds the image as the
# image commands do (a frame entered; an SVG image, an image button, a srcset alone), the addresses it answers are
# bounded (a data: image of 24000 characters). The cards: no keyboard raised by a copy (Enyo, Mochi), an image entry's
# word logged for the scripts' `wait word`. The two new scripts first in the three interfaces, then the whole list.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t693-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
printf 'echo "wallpapers: $(ls /media/internal/.wallpapers | tr "\\n" " ")| pictures at the top: $(ls /media/internal | grep -i -E "\\.(jpg|jpeg|png|gif|svg|webp|bmp)$" | tr "\\n" " ")| $(luna-send -n 1 palm://com.palm.systemservice/getPreferences '"'"'{"keys":["wallpaper"]}'"'"' 2>&1 | cut -c1-70)"\n' > $T/folders.sh
folders() { $DS -t 40 $T/folders.sh 2>&1 | tail -1 | cut -c1-240; }
echo "$(date '+%F %T') begun $(bat)"
echo "before: $(folders)"
build/webos-oe/make-device-bundle.sh > $D/menus11-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r $(tail -1 $D/menus11-bundle.log | cut -c1-120)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/menus11-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/menus11-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-card-js.sh enyo source/Browser.js source/clipboard.js source/JihadToast.js > $D/menus11-push-enyo.log 2>&1; echo "enyo card: exit $? $(grep -m1 -E '^(PASS|FAIL)' $D/menus11-push-enyo.log | cut -c1-120)"
build/webos-oe/push-card-js.sh mochi source/JihadBrowser.js source/JihadServices.js source/JihadWebView.js source/JihadToast.js > $D/menus11-push-mochi.log 2>&1; echo "mochi card: exit $? $(grep -m1 -E '^(PASS|FAIL)' $D/menus11-push-mochi.log | cut -c1-120)"
build/webos-oe/push-card-js.sh mojo app/assistants/main-assistant.js app/models/jihad-toast.js > $D/menus11-push-mojo.log 2>&1; echo "mojo card: exit $? $(grep -m1 -E '^(PASS|FAIL)' $D/menus11-push-mojo.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') pushed $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/menus11-new --clock --only image-menu-touch-kinds,image-menu-data-long > $D/menus11-new.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/menus11-new.out | sed 's/ — .*//' | cut -c1-110
echo "$(date '+%F %T') the new scripts done $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/menus11 --clock \
  --only image-menu-copy,image-menu-copy-frame,image-menu-address,image-menu-photos,image-menu-fail,image-menu-linked,image-menu-page-hold,image-menu-wallpaper,image-menu-wallpaper-stays,image-menu-wallpaper-gif,image-menu-kinds,image-menu-daemon,image-menu-touch-kinds,image-menu-data-long,mochi-paste,frame-field-hold,long-press-text-field,flash-clipboard-out,keyboard-fields,typing-caret,find-hold-menu,long-press-menu > $D/menus11.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/menus11.out | sed 's/ — .*//' | cut -c1-110
grep -E 'DEVICE FAIL|^report:' $D/menus11.out | cut -c1-200
echo "the watcher found stuck and started again: $(grep -c 'started again' $D/menus11/finger-*.txt 2>/dev/null | awk -F: '{s+=$2} END {print s+0}')"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "after: $(folders)"
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
