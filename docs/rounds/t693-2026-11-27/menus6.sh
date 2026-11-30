#!/bin/bash
# T-691, the sixth round (2026-11-30). Mochi's Paste from the sheet a hold on a field raises: the daemon keeps the field
# the hold was on and gives it its focus back when text arrives with no field focused (the card's click at a
# remembered point is gone: the keyboard goes down with the sheet, the page scrolls, the click landed elsewhere).
# Mochi's copy scripts first, then the field, hold and typing scripts in the three interfaces (InsertText and ClickAt
# changed for every one of them).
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
build/webos-oe/make-device-bundle.sh > $D/menus6-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r $(tail -1 $D/menus6-bundle.log | cut -c1-120)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/menus6-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/menus6-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-card-js.sh mochi source/JihadWebView.js source/JihadBrowser.js > $D/menus6-push-mochi.log 2>&1; echo "mochi card: exit $? $(grep -m1 -E '^(PASS|FAIL)' $D/menus6-push-mochi.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') pushed $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $D/menus6-mochi --clock --only image-menu-copy,image-menu-copy-frame,mochi-paste,image-menu-page-hold > $D/menus6-mochi.out 2>&1
grep -E '^\[mochi\].*: (pass|fail|known|limit)' $D/menus6-mochi.out | sed 's/ — .*//' | cut -c1-110
printf 'grep -a "jihad-browser-mochi" /var/log/messages | grep -a "\\[hold\\]" | tail -30 | cut -c1-33,90-230\n' > $T/cardlog.sh
$DS -t 40 $T/cardlog.sh > $D/menus6-mochi-cardlog.txt 2>&1; echo "mochi card [hold] lines: $(grep -c 'hold' $D/menus6-mochi-cardlog.txt), not taken: $(grep -c 'not taken\|none remembered' $D/menus6-mochi-cardlog.txt)"
echo "$(date '+%F %T') mochi done $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/menus6 --clock \
  --only image-menu-copy,image-menu-copy-frame,image-menu-daemon,long-press-text-field,long-press-menu,flash-clipboard-out,find-hold-menu,frame-field-hold,keyboard-fields,typing-caret,settings-typing > $D/menus6.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/menus6.out | sed 's/ — .*//' | cut -c1-110
grep -E 'DEVICE FAIL|^report:' $D/menus6.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "after: $(folders)"
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
