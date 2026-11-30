#!/bin/bash
# T-691, a diagnostic (2026-11-30, after round 4): Mochi's sheet after a hold on a field (mochi-paste: no sheet; the
# card now logs the answer's arrival, the sheet's opening and its dismissal), and the points of the hold and of
# Paste's click with the keyboard up (image-menu-copy), read from the daemon's whole log, not its last 400 lines.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t693-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
build/webos-oe/push-card-js.sh mochi source/JihadWebView.js source/JihadBrowser.js > $D/menus5-push-mochi.log 2>&1; echo "mochi card: exit $? $(grep -m1 -E '^(PASS|FAIL)' $D/menus5-push-mochi.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
printf 'grep -a "jihad-browser-mochi" /var/log/messages | grep -a "\\[hold\\]\\|JIHAD-CLIP" | tail -40 | cut -c1-33,90-230\n' > $T/cardlog.sh
printf 'L=/var/palm/jihad/mochi/daemon-gpu.log; echo "log: $L"; grep -a -n "hitTest q=\\|the engine moved\\|hold at\\|clickAt\\|editorFocused\\|notify: page-hold\\|paste\\|setFocus\\|focus" $L | tail -90 | cut -c1-210\n' > $T/dlog.sh
for s in mochi-paste image-menu-copy; do
  python3 -I -B tools/device/finger/finger-run.py --shells mochi --round $D/menus5-$s --clock --only $s > $D/menus5-$s.out 2>&1
  echo "$(grep -E '^\[mochi\].*: (pass|fail)' $D/menus5-$s.out | sed 's/ — .*//' | cut -c1-110)"
  $DS -t 40 $T/cardlog.sh > $D/menus5-$s-cardlog.txt 2>&1
  $DS -t 40 $T/dlog.sh > $D/menus5-$s-daemonlines.txt 2>&1
  echo "$s: card lines $(grep -c . $D/menus5-$s-cardlog.txt), daemon lines $(grep -c . $D/menus5-$s-daemonlines.txt)"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
