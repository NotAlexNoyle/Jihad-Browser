#!/bin/bash
# T-693: image-menu-kinds in the three shells on jihad-image-server.py's kinds page (8079, started here if it is not
# up), then the server's log: the gated image asked once per shell (the page's load) and never refused, so its save
# came from what the engine had loaded. Needs the daemon of 2026-11-27 18:40 or later (pushed by t679's push).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t693-2026-11-27
until grep -q '^exit' docs/rounds/review-2026-11-27/adapter-ab.log 2>/dev/null; do sleep 30; done   # after the J-016 A/B inserted 2026-11-28 02:00
echo "$(date '+%F %T') begun"
if ! ss -ltn 2>/dev/null | grep -q ':8079 '; then
  setsid nohup python3 -I render/goanna/test/jihad-image-server.py 8079 /tmp/jihad-image-server.log >/dev/null 2>&1 < /dev/null &
  sleep 3
fi
curl -s -m 5 http://127.0.0.1:8079/clear >/dev/null; echo "server: $(ss -ltn | grep -c ':8079 ') listening"
python3 -I -B tools/device/finger/finger-run.py --round $D/kinds --clock --only image-menu-kinds > $D/kinds.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/kinds.out | cut -c1-300
curl -s -m 5 http://127.0.0.1:8079/log > $D/server.log
echo "gated: $(grep -c 'gated.png 200' $D/server.log) answered, $(grep -c 'gated.png 403' $D/server.log) refused (3 and 0 expected)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
