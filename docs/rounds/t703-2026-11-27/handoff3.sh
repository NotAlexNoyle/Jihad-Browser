#!/bin/bash
# The system's handoffs, again (2026-11-28). handoff2.sh: a tap on a mailto: link showed the engine's "Unknown Protocol"
# page in the three shells, nothing handed off. UXP asks the content policy of a top-level load only when its channel
# opens, and a mailto: address has no channel here: the external protocol handler finds no handler on this system and
# the load fails first (NS_ERROR_UNKNOWN_PROTOCOL). The daemon of 1:15 PM answers the docshell's own question,
# nsIWebBrowserChrome3::ShouldLoadURI, asked of every load before its channel; each such navigation is logged with its
# scheme and what the card's rules did ("navigation to a mailto: address: ..."; "url handoff: none of the card's N rules
# took ...": N 0 is the card's list never reaching the daemon). Then duck-life-4 with each window's picture: CONTINUE
# tapped at y 0.912 (the race screen's button spans 0.878-0.915; 0.93 missed it eleven windows running).
# Queued after docs/rounds/t686-2026-11-27/frame3.sh (which follows beat2.sh).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t703-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/frame3.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/bundle-handoff3.log 2>&1; echo "bundle: exit $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/push-handoff3.log 2>&1; echo "push: exit $? $(tail -1 $D/push-handoff3.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/handoff3 --clock --only site-handoff-mailto > $D/handoff3.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/handoff3.out | cut -c1-140
T=$(mktemp); trap 'rm -f "$T"' EXIT
for sh in enyo mochi mojo; do
  printf "grep -a -E 'url handoff rule|url handoff:|url handed off|navigation to a [a-z0-9.+-]+: address' /var/palm/jihad/$sh/daemon-gpu.log | tail -n 8\n" > "$T"
  $DS -t 30 "$T" 2>&1 | grep -v '^novacom' | cut -c1-200 | sed "s/^/  $sh: /"
done
python3 -I tools/device/finger/flash/game-round.py enyo $D/duck2 --winshots --label duck2 --only duck-life-4 > $D/duck2.out 2>&1; tail -1 $D/duck2.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
