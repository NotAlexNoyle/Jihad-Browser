#!/bin/bash
# T-686: the offer's own four scripts, never run until now (they waited for their chrome names): site-logins-offer-save,
# -later, -never, -refused in the three shells. fingerlib's login-key, login-save, login-never and login-later were
# measured 2026-11-28 from probe2's frames (the key where the padlock stands on an http page; the sheet's three buttons
# under the bar). When these pass, cavekit-site-data's nine login scripts are rewritten for the offer and
# jihad.logins.offer goes on by default. Queued after docs/rounds/t704-2026-11-27/pvz2.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' docs/rounds/t704-2026-11-27/pvz2.log 2>/dev/null; do sleep 30; done
bat() { bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun battery: $(bat)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/offers --clock \
  --only site-logins-offer-save,site-logins-offer-later,site-logins-offer-never,site-logins-offer-refused > $D/offers.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail)' $D/offers.out | cut -c1-110; tail -1 $D/offers.out
grep -h -E 'CHECK FAIL|DEVICE FAIL' $D/offers/finger-*.txt $D/offers/finger-report.md 2>/dev/null | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended battery: $(bat)"
echo "exit 0"
