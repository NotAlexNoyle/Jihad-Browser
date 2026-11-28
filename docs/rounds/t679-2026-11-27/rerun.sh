#!/bin/bash
# T-679 / T-664 re-run: the six failures of this round's run (docs/rounds/t679-2026-11-27/runs) after the tool's fixes:
#  - site-forms-offer-zoomed-in: the zoom bound 1.5 (a 150-to-300 px spread gives 1.57 in each shell) and Mojo's bar
#    noted hidden after a pinch (FL_PB, fl_pinch_moved): Mojo's tap had landed the bar's 45 px low, between two fields;
#  - site-logins-master: no question asked after the submission in all three shells (passed 2026-11-21); the script now
#    shows the logins component's lines after the tap, and finger-run keeps a failed script's daemon log tail. The cause,
#    read in the code: a new key store (the fixture's, as a new profile's) read as locked until the login manager's
#    first use gives it its empty password, and since T-680 locked() is asked first; locked() now passes a store with
#    needsUserInit (jihadLogins.js, and about:logins / about:data, which would ask a new profile for a master password).
#    The bundle of that fix is pushed first (make-device-bundle.sh was run on the host at 11:10 PM).
# Queued after the enyo-launch retest, the chain's last job.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t679-2026-11-27
until grep -q '^exit' docs/rounds/enyo-launch-2026-11-27/run2.log 2>/dev/null; do sleep 30; done
bat() { bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun battery: $(bat)"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/push-rerun.log 2>&1; echo "$(date '+%F %T') push: exit $? $(tail -1 $D/push-rerun.log | cut -c1-160)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/rerun --clock --only site-forms-offer-zoomed-in,site-logins-master,site-logins-save > $D/rerun.out 2>&1; tail -1 $D/rerun.out
grep -h -E 'log: .*logins:' $D/rerun/finger-*-site-logins-master.txt 2>/dev/null | cut -c1-220
grep -h -E 'zoom-min|32-keyboard|34-' $D/rerun/finger-*-site-forms-offer-zoomed-in.txt 2>/dev/null | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended battery: $(bat)"
echo "exit 0"
