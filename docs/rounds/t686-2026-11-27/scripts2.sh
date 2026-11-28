#!/bin/bash
# T-686: the login kit's R1-R3 scripts that need no sheet position (answered through the inject channel): the
# script-sent logins (nav, history, remove, refused, again, deleted, left), the submission with no page, and R2's
# several logins, the late form and the password-only form; three shells. After t693's kinds (8079 is up then; started
# here if not).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' docs/rounds/t693-2026-11-27/kinds.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
# the daemon and bundle of c66cf108 first (built 23:52): the offer reaches its card (the first probe found every offer
# untold, docs/rounds/t686-2026-11-27/probe), and a new profile's key store is no longer read as locked (9f642045)
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/push-scripts2.log 2>&1; echo "$(date '+%F %T') push: exit $? $(tail -1 $D/push-scripts2.log | cut -c1-160)"
if ! ss -ltn 2>/dev/null | grep -q ':8079 '; then
  setsid nohup python3 -I render/goanna/test/jihad-image-server.py 8079 /tmp/jihad-image-server.log >/dev/null 2>&1 < /dev/null &
  sleep 3
fi
python3 -I -B tools/device/finger/finger-run.py --round $D/scripts2 --clock --only site-logins-script-nav,site-logins-script-history,site-logins-script-remove,site-logins-script-refused,site-logins-script-again,site-logins-script-deleted,site-logins-script-left,site-logins-offer-nopage,site-logins-several,site-logins-late,site-logins-pwonly > $D/scripts2.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/scripts2.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
echo "exit 0"
