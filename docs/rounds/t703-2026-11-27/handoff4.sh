#!/bin/bash
# The system's handoffs in Mojo (2026-11-28). handoff3.sh (1:47-2:01 PM): site-handoff-mailto passes in Enyo and Mochi
# (16 rules from the daemon's systemRedirects, "url handed off: mailto to com.palm.app.email", "handed off, not
# loaded"); Mojo failed with "none of the card's 0 rules": its assistant registered the rules on
# Mojo.Event.webViewServerConnect, which the widget sends only from its reconnect timer, never at the first connection.
# The assistant asks from setup now, again every 2 s while the service or the adapter is not up. Mojo's card JS pushed
# (push-card-js.sh restarts LunaSysMgr), then site-handoff-mailto in Mojo and the daemon's handoff lines. Then
# duck-life-4 on Enyo with each window's picture: its play is a sequence now (CONTINUE, the food dragged to the duck,
# a tap in the middle): duck2 reached the tutorial's 'Drag it to your duck' and stood there.
# Queued after docs/rounds/t704-2026-11-27/pvz-user2.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t703-2026-11-27
until grep -q '^exit' docs/rounds/t704-2026-11-27/pvz-user2.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/push-card-js.sh mojo app/assistants/main-assistant.js > $D/push-card-handoff4-mojo.log 2>&1; echo "Mojo card JS: exit $? $(tail -1 $D/push-card-handoff4-mojo.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells mojo --round $D/handoff4 --clock --only site-handoff-mailto > $D/handoff4.out 2>&1
grep -E '^\[mojo\].*: (pass|fail|known|limit)' $D/handoff4.out | cut -c1-140
T=$(mktemp); trap 'rm -f "$T"' EXIT
printf "grep -a -E 'url handoff rule|url handoff:|url handed off|navigation to a [a-z0-9.+-]+: address' /var/palm/jihad/mojo/daemon-gpu.log | tail -n 6\n" > "$T"
$DS -t 30 "$T" 2>&1 | grep -v '^novacom' | cut -c1-200 | sed "s/^/  mojo: /"
python3 -I tools/device/finger/flash/game-round.py enyo $D/duck3 --winshots --label duck3 --only duck-life-4 > $D/duck3.out 2>&1; tail -1 $D/duck3.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
