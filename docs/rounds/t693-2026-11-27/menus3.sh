#!/bin/bash
# T-689..T-693, the third round (2026-11-30). Round 2: 27 of 33; what failed was Mochi's Paste with the keyboard up
# and its menu after a page that only listens (no cause read yet: a diagnostic run first here), a wrong expectation
# of mine (a later text paste takes the selected picture's place), and a frame region that held the photograph. In
# between, the adversarial review (Codex, read by the inspector; a Fable read beside it) and its fixes: a file cut
# short by a full storage is not a saved one, Copy Image takes the frame shown, the withheld hold matched by its point
# and not while the page holds the touch, late answers end their scratch files, one answer a question. AND the two
# fixtures that deleted the owner's wallpapers and two pictures (grep -x, which the device's grep lacks) rewritten to
# remove only the scripts' own names, each run by hand first; the wallpaper folder is listed at this round's end.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t693-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
folders() { printf 'echo "wallpapers: $(ls /media/internal/.wallpapers | tr "\\n" " ")| pictures at the top: $(ls /media/internal | grep -i -E "\\.(jpg|jpeg|png|gif|svg|webp|bmp)$" | tr "\\n" " ")| $(luna-send -n 1 palm://com.palm.systemservice/getPreferences \x27{"keys":["wallpaper"]}\x27 2>&1 | cut -c1-60)"\n' > $T/folders.sh; $DS -t 40 $T/folders.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
echo "before: $(folders)"
# the image server again, for its new picture (slow.gif)
old=$(ss -ltnp 2>/dev/null | grep ':8079 ' | sed -n 's/.*pid=\([0-9]*\).*/\1/p' | head -1)
[ -n "$old" ] && kill "$old" && sleep 1
setsid nohup python3 -I render/goanna/test/jihad-image-server.py 8079 /tmp/jihad-image-server.log >/dev/null 2>&1 < /dev/null &
sleep 3; echo "8079: was ${old:-none}, $(ss -ltn | grep -c ':8079 ') listening; slow.gif $(curl -s -o /dev/null -w '%{http_code} %{size_download}' http://127.0.0.1:8079/img/slow.gif)"
build/webos-oe/make-device-bundle.sh > $D/menus3-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r $(tail -1 $D/menus3-bundle.log | cut -c1-120)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/menus3-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/menus3-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-card-js.sh enyo source/Browser.js > $D/menus3-push-enyo.log 2>&1; echo "enyo card: exit $? $(grep -m1 -E '^(PASS|FAIL)' $D/menus3-push-enyo.log | cut -c1-120)"
build/webos-oe/push-card-js.sh mochi source/JihadWebView.js source/JihadBrowser.js > $D/menus3-push-mochi.log 2>&1; echo "mochi card: exit $? $(grep -m1 -E '^(PASS|FAIL)' $D/menus3-push-mochi.log | cut -c1-120)"
build/webos-oe/push-card-js.sh mojo app/assistants/main-assistant.js > $D/menus3-push-mojo.log 2>&1; echo "mojo card: exit $? $(grep -m1 -E '^(PASS|FAIL)' $D/menus3-push-mojo.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') pushed $(bat)"
# the diagnostic: Mochi's two failing scripts alone, then what its card logged
python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $D/menus3-diag --clock --only image-menu-copy,image-menu-page-hold > $D/menus3-diag.out 2>&1
grep -E '^\[mochi\].*: (pass|fail)' $D/menus3-diag.out | sed 's/ — .*//' | cut -c1-110
printf 'grep -a "jihad-browser-mochi" /var/log/messages | grep -a -i "JIHAD-CLIP\\|error\\|exception\\|undefined\\|hold" | tail -40 | cut -c1-260\n' > $T/mochilog.sh
$DS -t 40 $T/mochilog.sh > $D/menus3-diag-cardlog.txt 2>&1; echo "mochi card log: $(grep -c . $D/menus3-diag-cardlog.txt) lines kept"
echo "after the diagnostic: $(folders)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/menus3 --clock \
  --only image-menu-copy,image-menu-copy-frame,image-menu-address,image-menu-photos,image-menu-fail,image-menu-linked,image-menu-page-hold,image-menu-wallpaper,image-menu-wallpaper-stays,image-menu-wallpaper-gif,image-menu-daemon,image-menu-kinds > $D/menus3.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/menus3.out | sed 's/ — .*//' | cut -c1-110
grep -E 'DEVICE FAIL|^report:' $D/menus3.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "after: $(folders)"
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
