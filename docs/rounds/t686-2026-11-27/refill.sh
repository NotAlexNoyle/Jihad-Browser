#!/bin/bash
# T-686, a password a person emptied came back at their tap (2026-11-29). The verifier read the sweep's pwonly frame
# (line 26, before the pick at 28): ten characters in the field and "pass=set" in the three shells, after the probe
# emptied it, although Offer.onFocus fills only a form the fill never saw. Only fillForm writes a saved password; its
# log line now names the pass that called it (the load, a password field added, a tap). Here: the component pushed to
# Enyo, pwonly run there, the fill's lines read from the daemon's log. Queued after docs/rounds/t584-2026-11-27/first.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' docs/rounds/t584-2026-11-27/first.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') begun $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
build/webos-oe/push-engine-update.sh --daemon-only enyo > $D/refill-push.log 2>&1; echo "push: exit $? $(tail -1 $D/refill-push.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/refill-runs --clock --only site-logins-pwonly > $D/refill.out 2>&1
echo "[enyo] site-logins-pwonly: $(grep -E '^\[enyo\].*: (pass|fail|known|limit)' $D/refill.out | sed 's/^[^:]*: //' | cut -c1-60)"
T=$(mktemp); trap 'rm -f "$T"' EXIT
printf 'grep -a -E "logins: filled for|form data offered|compat: probe .*emptied|DOMFormHasPassword|fill: " /var/palm/jihad/enyo/daemon-gpu.log | tail -n 14\n' > $T
$DS -t 40 $T 2>&1 | grep -v '^novacom' | cut -c1-200 | sed 's/^/    /'
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
