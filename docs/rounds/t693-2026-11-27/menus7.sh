#!/bin/bash
# T-687..T-693, the seventh round (2026-11-30): the last sweep on the last build. The daemon after the review of the
# held field (the focus given from the pump, the editor's root kept, a field made read-only not written, the drops),
# Mochi's card asking again for its subscription when it fails. Mochi's own first (mochi-paste after a script that
# started the daemon again, three times), then the twelve image scripts and the paste, field and typing scripts in the
# three interfaces.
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
build/webos-oe/make-device-bundle.sh > $D/menus7-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r $(tail -1 $D/menus7-bundle.log | cut -c1-120)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/menus7-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/menus7-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-card-js.sh mochi source/JihadServices.js source/JihadWebView.js source/JihadBrowser.js > $D/menus7-push-mochi.log 2>&1; echo "mochi card: exit $? $(grep -m1 -E '^(PASS|FAIL)' $D/menus7-push-mochi.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') pushed $(bat)"
printf 'grep -a "jihad-browser-mochi" /var/log/messages | grep -a "\\[hold\\]\\|\\[subscribe\\]" | tail -40 | cut -c1-33,90-230\n' > $T/cardlog.sh
for i in 1 2 3; do
  python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $D/menus7-mochi$i --clock --only image-menu-page-hold,mochi-paste > $D/menus7-mochi$i.out 2>&1
  echo "mochi $i: $(grep -E '^\[mochi\].*: (pass|fail)' $D/menus7-mochi$i.out | sed 's/ — .*//' | cut -c9-60 | tr '\n' ';')"
  $DS -t 40 $T/cardlog.sh > $D/menus7-mochi$i-cardlog.txt 2>&1; echo "  card lines: hold $(grep -c '\[hold\]' $D/menus7-mochi$i-cardlog.txt), subscribe $(grep -c '\[subscribe\]' $D/menus7-mochi$i-cardlog.txt)"
done
echo "$(date '+%F %T') mochi done $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/menus7 --clock \
  --only image-menu-copy,image-menu-copy-frame,image-menu-address,image-menu-photos,image-menu-fail,image-menu-linked,image-menu-page-hold,image-menu-wallpaper,image-menu-wallpaper-stays,image-menu-wallpaper-gif,image-menu-kinds,image-menu-daemon,mochi-paste,frame-field-hold,long-press-text-field,flash-clipboard-out,keyboard-fields,typing-caret > $D/menus7.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/menus7.out | sed 's/ — .*//' | cut -c1-110
grep -E 'DEVICE FAIL|^report:' $D/menus7.out | cut -c1-200
grep -h 'photos: ' $D/menus7.out | grep -c 'stuck' | sed 's/^/the watcher found stuck and started again: /'
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "after: $(folders)"
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
