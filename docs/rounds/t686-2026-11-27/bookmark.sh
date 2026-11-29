#!/bin/bash
# T-686 R3.5's bookmark (2026-11-29): Mojo's list scenes given palm-header's spacer (bookmark-look2: the newest bookmark
# hidden under the fixed header in Bookmarks; History, Downloads and Print alike), pushed; then
# site-logins-script-bookmark in the three shells. Queued after bookmark-look2.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' $D/bookmark-look2.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
build/webos-oe/push-card-js.sh mojo app/views/bookmarks/bookmarks-scene.html app/views/history/history-scene.html app/views/downloads/downloads-scene.html app/views/print/print-scene.html > $D/bookmark-push.log 2>&1; echo "mojo views: exit $? $(tail -1 $D/bookmark-push.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
for s in enyo mochi mojo; do
  python3 -I -B tools/device/finger/finger-run.py --shells $s --round $D/bookmark-runs/$s --clock --only site-logins-script-bookmark > $D/bookmark-$s.out 2>&1
  echo "[$s] site-logins-script-bookmark: $(grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit|not run)' $D/bookmark-$s.out | sed 's/^[^:]*: //' | cut -c1-70)"
  grep -h -E 'CHECK FAIL' $D/bookmark-runs/$s/finger-*.txt 2>/dev/null | cut -c1-200 | head -3 | sed 's/^/    /'
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
