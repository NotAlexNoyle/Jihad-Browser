#!/bin/bash
# T-689..T-693, the fourth round (2026-11-30). Round 3: 30 of 36. What failed: Mochi's Paste with the keyboard up (the
# hit test answered the viewport's point, Mochi's Paste clicks it as the document's: fixed in the daemon, pushed here),
# Mochi's menu after a page that only listens (once of two runs: the card now logs why an answer raised no menu), and
# Copy To Photos' index check in the three interfaces (the system's file watcher stuck on an activity its own helper
# never finished, T-716: the photos fixture now reads that state and starts the watcher's job again).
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
build/webos-oe/make-device-bundle.sh > $D/menus4-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r $(tail -1 $D/menus4-bundle.log | cut -c1-120)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/menus4-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/menus4-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-card-js.sh mochi source/JihadWebView.js source/JihadBrowser.js > $D/menus4-push-mochi.log 2>&1; echo "mochi card: exit $? $(grep -m1 -E '^(PASS|FAIL)' $D/menus4-push-mochi.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') pushed $(bat)"
printf 'grep -a "jihad-browser-mochi" /var/log/messages | grep -a "\\[hold\\]" | tail -20 | cut -c1-260\n' > $T/mochilog.sh
# Mochi's three, the page-hold one three times over (it failed once of two)
python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $D/menus4-mochi --clock --only image-menu-copy,image-menu-copy-frame,image-menu-page-hold,mochi-paste > $D/menus4-mochi.out 2>&1
grep -E '^\[mochi\].*: (pass|fail|known|limit)' $D/menus4-mochi.out | sed 's/ — .*//' | cut -c1-110
$DS -t 40 $T/mochilog.sh > $D/menus4-mochi-cardlog.txt 2>&1; echo "mochi card [hold] lines: $(grep -c 'hold' $D/menus4-mochi-cardlog.txt)"
for i in 2 3; do
  python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $D/menus4-hold$i --clock --only image-menu-page-hold > $D/menus4-hold$i.out 2>&1
  echo "again $i: $(grep -E '^\[mochi\].*: (pass|fail)' $D/menus4-hold$i.out | sed 's/ — .*//' | cut -c1-110)"
  $DS -t 40 $T/mochilog.sh > $D/menus4-hold$i-cardlog.txt 2>&1; echo "mochi card [hold] lines: $(grep -c 'hold' $D/menus4-hold$i-cardlog.txt)"
done
# Copy To Photos, the three interfaces
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/menus4-photos --clock --only image-menu-photos > $D/menus4-photos.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/menus4-photos.out | sed 's/ — .*//' | cut -c1-110
grep -h 'photos: ' $D/menus4-photos.out | cut -c1-200 | head -8
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "after: $(folders)"
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
