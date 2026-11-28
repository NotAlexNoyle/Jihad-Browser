#!/bin/bash
# T-686's three failures of scripts2 (2026-11-28 02:43), each with its cause read in the round's daemon tails, fixed in
# jihadLogins.js; the bundle of the fixes pushed first (make-device-bundle.sh on the host at 8:05 AM):
#  - site-logins-late: a form a script adds after the load was never filled: the filler ran at DOMContentLoaded and at
#    load only. The engine's DOMFormHasPassword / DOMInputPasswordAdded (chrome-only) are now heard at the card's window
#    root and fill such a form;
#  - site-logins-pwonly: a password-only form's list closed 250 ms after it opened ("its field moved, changed or
#    left"): its watch asked eligible(), which no password field passes (no form history); a login list now asks focus;
#  - site-logins-several: the tap's list closed on "resize": the keyboard rises just after the tap and shrinks the
#    view (942 to 651 px); a resize now has the list drawn again by its field once the size holds.
# The form history's lists (T-679) share the watch and the resize: their three main scripts run after.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
bat() { bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun battery: $(bat)"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/push-fills.log 2>&1; echo "$(date '+%F %T') push: exit $? $(tail -1 $D/push-fills.log | cut -c1-160)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/fills --clock \
  --only site-logins-late,site-logins-pwonly,site-logins-several,site-forms-offer,site-forms-offer-close,site-forms-offer-geometry > $D/fills.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\]' $D/fills.out | cut -c1-120; tail -1 $D/fills.out
grep -h -E 'CHECK FAIL|log: .*form data offered: (the view|the list closed)' $D/fills/finger-*.txt 2>/dev/null | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended battery: $(bat)"
echo "exit 0"
