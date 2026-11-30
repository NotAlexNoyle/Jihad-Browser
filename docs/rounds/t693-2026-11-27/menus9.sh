#!/bin/bash
# T-691, round 9 (2026-11-30): Mochi's card with every Luna callback kept (the bridge does not hold its callback for
# the collector: the card went deaf to its daemon's notices about once in three starts, no failed reply). Mochi alone:
# the pair that showed it six times over (image-menu-page-hold, then mochi-paste), the daemon started again under the
# card (suite8) twice, then Mochi's whole list of round 7 and find-hold-menu.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t693-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
printf 'echo "wallpapers: $(ls /media/internal/.wallpapers | tr "\\n" " ")| pictures at the top: $(ls /media/internal | grep -i -E "\\.(jpg|jpeg|png|gif|svg|webp|bmp)$" | tr "\\n" " ")| $(luna-send -n 1 palm://com.palm.systemservice/getPreferences '"'"'{"keys":["wallpaper"]}'"'"' 2>&1 | cut -c1-70)"\n' > $T/folders.sh
folders() { $DS -t 40 $T/folders.sh 2>&1 | tail -1 | cut -c1-240; }
printf 'grep -a "jihad-browser-mochi" /var/log/messages | grep -a "\\[subscribe\\]" | tail -12 | cut -c1-33,90-230\n' > $T/cardlog.sh
echo "$(date '+%F %T') begun $(bat)"
echo "before: $(folders)"
build/webos-oe/push-card-js.sh mochi source/JihadServices.js source/JihadWebView.js source/JihadBrowser.js > $D/menus9-push-mochi.log 2>&1; echo "mochi card: exit $? $(grep -m1 -E '^(PASS|FAIL)' $D/menus9-push-mochi.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
for i in 1 2 3 4 5 6; do
  python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $D/menus9-pair$i --clock --only image-menu-page-hold,mochi-paste > $D/menus9-pair$i.out 2>&1
  echo "pair $i: $(grep -E '^\[mochi\].*: (pass|fail)' $D/menus9-pair$i.out | sed 's/ — .*//' | cut -c9-60 | tr '\n' ';')"
done
for i in 1 2; do
  python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $D/menus9-restart$i --clock --suite $D/suite8 > $D/menus9-restart$i.out 2>&1
  echo "restart $i: $(grep -E '^\[mochi\].*: (pass|fail)' $D/menus9-restart$i.out | sed 's/ — .*//' | cut -c1-110)"
done
$DS -t 40 $T/cardlog.sh > $D/menus9-cardlog.txt 2>&1; echo "card [subscribe] lines: $(grep -c 'subscribe' $D/menus9-cardlog.txt)"; sed 's/^/  /' $D/menus9-cardlog.txt | tail -4
echo "$(date '+%F %T') pairs done $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $D/menus9 --clock \
  --only image-menu-copy,image-menu-copy-frame,image-menu-address,image-menu-photos,image-menu-fail,image-menu-linked,image-menu-page-hold,image-menu-wallpaper,image-menu-wallpaper-stays,image-menu-wallpaper-gif,image-menu-kinds,image-menu-daemon,mochi-paste,frame-field-hold,long-press-text-field,flash-clipboard-out,keyboard-fields,typing-caret,find-hold-menu,long-press-menu > $D/menus9.out 2>&1
grep -E '^\[mochi\].*: (pass|fail|known|limit)' $D/menus9.out | sed 's/ — .*//' | cut -c1-110
grep -E 'DEVICE FAIL|^report:' $D/menus9.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "after: $(folders)"
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
