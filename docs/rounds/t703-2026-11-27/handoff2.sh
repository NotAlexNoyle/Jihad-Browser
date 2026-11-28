#!/bin/bash
# After busy.sh (10:18-10:56): Enyo's launch error gone; flash-crash passes in Enyo and Mochi; duck-life-4's player
# survives the speed test in the three shells and the game reaches its tutorial ("That's a strong duck you've got!"),
# where the play stood (reacted 3 of 12); the mailto: tap handed off nothing: a page's own navigation to mailto: never
# reaches openUrl, where the rules were applied (Gecko gives it to its external protocols). The content policy now asks
# the daemon first (jihad-handoff-ask, the daemon of 10:59 and the bundle's jihadContentBlocker.js).
# Here: the daemon and bundle pushed; site-handoff-mailto in Enyo and Mochi; every shell's daemon log (and .old) read
# for the engine's busy-player line; duck-life-4 on Enyo with each window's picture, to see the tutorial's way on.
# Queued after docs/rounds/t686-2026-11-27/rewritten.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t703-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/rewritten.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
T=$(mktemp); trap 'rm -f "$T"' EXIT
printf "for s in enyo mochi mojo; do grep -a -h 'gave no answer within the timeout' /var/palm/jihad/\$s/daemon-gpu.log.old /var/palm/jihad/\$s/daemon-gpu.log 2>/dev/null | tail -n 4 | sed \"s/^/\$s: /\"; done\n" > "$T"
echo "== the engine's busy-player lines:"; bash build/webos-oe/dev-sh.sh -t 40 "$T" 2>&1 | grep -v '^novacom' | cut -c1-200
build/webos-oe/make-device-bundle.sh > $D/bundle-handoff2.log 2>&1; echo "bundle: exit $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/push-handoff2.log 2>&1; echo "push: exit $? $(tail -1 $D/push-handoff2.log | cut -c1-120)"
# Mojo: the widget's redirect event named in its framework (the app listens to Mojo.Event.webViewUrlRedirect if defined)
printf "grep -n -o 'webViewUrlRedirect[^,;]*' /usr/palm/frameworks/mojo/builtins/palmInitFramework506.js | head -5\nsed -n '26336,26346p' /usr/palm/frameworks/mojo/builtins/palmInitFramework506.js | cut -c1-160\n" > "$T"
echo "== Mojo's redirect event:"; bash build/webos-oe/dev-sh.sh -t 40 "$T" 2>&1 | grep -v '^novacom' | cut -c1-170
build/webos-oe/push-card-js.sh mojo app/assistants/main-assistant.js > $D/push-card-handoff2-mojo.log 2>&1; echo "Mojo card JS: exit $? $(tail -1 $D/push-card-handoff2-mojo.log | cut -c1-120)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/handoff2 --clock --only site-handoff-mailto > $D/handoff2.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail)' $D/handoff2.out | cut -c1-120
grep -h -E 'CHECK FAIL|url hand' $D/handoff2/finger-*.txt 2>/dev/null | cut -c1-200 | head -6
python3 -I tools/device/finger/flash/game-round.py enyo $D/duck --winshots --label duck --only duck-life-4 > $D/duck.out 2>&1; tail -1 $D/duck.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
