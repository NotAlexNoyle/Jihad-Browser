#!/bin/bash
# T-686: cavekit-site-data's nine login scripts rewritten for the offer (the old question's dialog steps turned into the
# key's: the page's "sent" first, then the offer told "save" or "update", the sheet's Save or Not now; each submission
# sent to ?to=ok, a page with no login form, since a page holding the same form again is a refused password and offers
# nothing; jihad-login-change.html takes ?to=ok too). The offer's own four passed in the three shells (offers.sh
# 10:03-10:18); when these pass, jihad.logins.offer goes on by default. Queued after docs/rounds/t704-2026-11-27/pvz3.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' docs/rounds/t704-2026-11-27/pvz3.log 2>/dev/null; do sleep 30; done
bat() { bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun battery: $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/rewritten --clock \
  --only site-logins-save,site-logins-change,site-logins-frame,site-logins-master,site-logins-page,site-logins-persist,site-logins-refuse-update,site-logins-sandbox,site-logins-switches > $D/rewritten.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail)' $D/rewritten.out | cut -c1-110; tail -1 $D/rewritten.out
grep -h -E 'CHECK FAIL|DEVICE FAIL' $D/rewritten/finger-*.txt $D/rewritten/finger-report.md 2>/dev/null | cut -c1-200 | head -20
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended battery: $(bat)"
echo "exit 0"
