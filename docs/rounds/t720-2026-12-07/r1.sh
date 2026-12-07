#!/bin/bash
# T-720 and T-721 (2026-12-07): the bundle of b1d99928 (the daemon's cardhook verb, the page console trace) to the three
# shells, the T-720 card JS to Enyo and Mochi (Mojo's waits on Tier 103's commit: its main-assistant.js carries the icon
# classes), then links-noapp in Enyo and Mochi, and youtube-live-diag (trace on) and -plain (trace off) in Enyo with the
# daemon's log kept whole. Runs after yt17 (one novacom session at a time).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t720-2026-12-07
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
until grep -q '^exit ' docs/rounds/t697-2026-12-06/yt17.log 2>/dev/null; do sleep 15; done
echo "$(date '+%F %T') yt17 ended; $(bash tools/device/battery.sh 2>/dev/null | tail -1)"
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/push.log | cut -c1-100)"
[ $r = 0 ] || { echo "STOPPED at the engine push"; exit 1; }
bash build/webos-oe/push-card-js.sh enyo source/BrowserApp.js > $D/card-enyo.log 2>&1; echo "card js enyo: exit $? $(tail -1 $D/card-enyo.log | cut -c1-100)"
bash build/webos-oe/push-card-js.sh mochi source/JihadBrowser.js source/JihadWebView.js > $D/card-mochi.log 2>&1; echo "card js mochi: exit $? $(tail -1 $D/card-mochi.log | cut -c1-100)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi --round $D/noapp --clock --only links-noapp > $D/noapp.out 2>&1
grep -a -E '^\[(enyo|mochi)\].*: (pass|fail)|CHECK FAIL' $D/noapp.out | cut -c1-240
for s in youtube-live-diag youtube-live-diag-plain; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/$s --clock --with internet --only $s > $D/$s.out 2>&1
  echo "$s: $(grep -a -E '^\[enyo\].*: (pass|fail)' $D/$s.out | sed 's/^.*: //' | cut -c1-40)"
  printf "gzip -c /var/palm/jihad/enyo/daemon-gpu.log > /tmp/fl-t721.gz\n" > $T/g.sh
  $DS -t 90 $T/g.sh > /dev/null 2>&1; novacom get file:///tmp/fl-t721.gz > $D/$s-log.txt.gz < /dev/null 2>/dev/null
  echo "   $(zcat $D/$s-log.txt.gz 2>/dev/null | grep -a -c 'compat: page') page lines of $(zcat $D/$s-log.txt.gz 2>/dev/null | grep -a -c .)"
done
printf 'rm -f /tmp/fl-t721.gz\n' > $T/rm.sh; $DS -t 20 $T/rm.sh > /dev/null 2>&1
echo "$(date '+%F %T') ended; $(bash tools/device/battery.sh 2>/dev/null | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
