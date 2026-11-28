#!/bin/bash
# T-703 and Enyo's launch error, on the device. Queued after docs/rounds/t686-2026-11-27/offers.sh.
#  - T-703: the engine (built on the existing profile, no training: the owner, 2026-11-28) waits on a player that
#    computes: PluginModuleChromeParent::ShouldContinueFromReplyTimeout samples the player's CPU over a second, 30 % of
#    a core or more is waited on, up to 180 s past the 45 s timeout; the daemon's hang watchdog does not count a futex
#    wait while its players work. duck-life-4's play gives SLOW 90 s, then CONTINUE (flash-games.json). Then flash-crash
#    in Enyo: a player that dies is still handled.
#  - Enyo's launch: the daemon's systemRedirects and JihadWebView's addSystemRedirects (9e77ac00): the launch log read
#    for "Unexpected end of input", the handoff rules in the daemon's log, a mailto: link handed to the Email app;
#    Mochi's own registration and urlRedirected handler too (its card JS pushed). flash-crash in Enyo and Mochi.
# The full engine push (libxul), the daemon and the bundle, then Enyo's card JS (push-card-js.sh restarts LunaSysMgr).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t703-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/offers.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun battery: $(bat)"
build/webos-oe/make-device-bundle.sh > $D/bundle-busy.log 2>&1; echo "$(date '+%F %T') bundle: exit $?"
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/push-busy.log 2>&1; echo "$(date '+%F %T') engine push: exit $? $(tail -1 $D/push-busy.log | cut -c1-160)"
build/webos-oe/push-card-js.sh enyo source/JihadWebView.js > $D/push-card-busy.log 2>&1; echo "$(date '+%F %T') card JS: exit $? $(tail -1 $D/push-card-busy.log | cut -c1-160)"
build/webos-oe/push-card-js.sh mochi source/JihadWebView.js > $D/push-card-busy-mochi.log 2>&1; echo "$(date '+%F %T') Mochi card JS: exit $? $(tail -1 $D/push-card-busy-mochi.log | cut -c1-160)"
bash tools/device/close-usb-alert.sh 60 | tail -1
# Enyo's launch, its log read whole around the error's place
$DS -t 90 docs/rounds/enyo-launch-2026-11-27/launch-log.sh net.riverstonerelay.jihad-browser 25 2>&1 | tail -8 > $D/launch3.txt; cat $D/launch3.txt | cut -c1-220
grep -q -i 'unexpected end of input' $D/launch3.txt && echo "launch: the error stayed" || echo "launch: no parse error"
# duck-life-4 alone first in the three shells, each shell's daemon log read for the engine's and the watchdog's lines
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/busy --clock --only flash-title-duck-life-4 > $D/busy.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/busy.out | cut -c1-140
T=$(mktemp); trap 'rm -f "$T"' EXIT
for sh in enyo mochi mojo; do
  printf "grep -a -E 'gave no answer within the timeout|hang watchdog|plugin.*(crash|hang)' /var/palm/jihad/$sh/daemon-gpu.log | tail -n 6\n" > "$T"
  $DS -t 30 "$T" 2>&1 | grep -v '^novacom' | cut -c1-220 | sed "s/^/  $sh: /"
done
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi --round $D/busy2 --clock --only site-handoff-mailto,flash-crash > $D/busy2.out 2>&1
grep -E '^\[(enyo|mochi)\].*: (pass|fail|known|limit)' $D/busy2.out | cut -c1-140
grep -h -E 'CHECK FAIL|DEVICE FAIL|url hand' $D/busy2/finger-*.txt $D/busy2/finger-report.md 2>/dev/null | cut -c1-200 | head -8
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended battery: $(bat)"
echo "exit 0"
