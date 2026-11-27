#!/bin/bash
# T-679's known limit: the offered form values laid out inside the card's view, not the engine's (the daemon answers
# "jihad-formfill-view"; jihadLogins.js bounds the list by it). The bundle of 2026-11-27 14:36 (engine 0136, the daemon
# with the view question, the component) pushed whole to the three shells; then the new zoomed-in script and the six
# offer scripts as they were, in the three shells. After the Enyo launch test.
# Remade 2026-11-27 15:00: the bundle also carries T-680's daemon half and component, behind jihad.logins.offer, off:
# the nine site-logins scripts are run too, to show the old question unchanged with the offer off.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t679-2026-11-27
until grep -q '^exit' docs/rounds/enyo-launch-2026-11-27/run.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') push begun"
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/push.log 2>&1; echo "$(date '+%F %T') push: exit $? $(tail -1 $D/push.log | cut -c1-160)"
bash tools/device/close-usb-alert.sh 60 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/runs --clock --only site-forms-offer-zoomed-in,site-forms-offer,site-forms-offer-close,site-forms-offer-remove,site-forms-offer-never,site-forms-offer-geometry,site-forms-offer-kept,site-logins-change,site-logins-frame,site-logins-master,site-logins-page,site-logins-persist,site-logins-refuse-update,site-logins-sandbox,site-logins-save,site-logins-switches > $D/runs.out 2>&1; tail -1 $D/runs.out
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended: $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
echo "exit 0"
