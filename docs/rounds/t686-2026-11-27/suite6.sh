#!/bin/bash
# T-686, the login criteria the sweep left open (2026-11-28). A verifier read the 24 login scripts against
# cavekit-login-autofill.md R1-R4 (criteria.md): 8 proven, 18 partly, 6 not. suite6/ holds twelve scripts for the gaps
# that need no new instrument: the page under the open sheet (R1.3) and the sheet once (R1.2); a login sent as saved
# (R1.9), the last used by a sent form (R2.1), nothing offered twice (R3.6); the master password locked and a document
# with no origin (R1.13); the list with the fill off, in an empty field, mixed with the form history, unseen by the page
# and narrowed by a letter (R2.2, R2.4, R2.6, R2.9); the offer's end with its daemon and its card (R1.7); the card's own
# offer (R1.11); the action origin (R1.4); Enter (R3.1); a download and no page (R1.12); autocomplete=off (R2.8);
# the page blind to the sheet and a script's send of a typed password (R4.4); Back and the address bar (R3.5); and four
# of the suite's scripts changed (the 5 s bound, the late form listed, several's settled picture, the update's sheet). With the cards' fix of 8975811d (the key
# goes at the view's disconnect) pushed first. After each run every daemon log is searched for the round's test logins
# (the browser's lines apart from the inject channel's), as logs2.sh does. Queued after
# docs/rounds/t584-2026-11-27/beat7.sh (the device restarted there: it charges at 500 mA until the cable is replugged;
# the battery is read between the shells).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' docs/rounds/t584-2026-11-27/beat7.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
pct() { bat | sed -n 's/^battery: \([0-9]*\) %.*/\1/p'; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/push-card-js.sh enyo source/Browser.js > $D/suite6-push-enyo.log 2>&1; echo "enyo card: exit $? $(tail -1 $D/suite6-push-enyo.log | cut -c1-120)"
build/webos-oe/push-card-js.sh mochi source/JihadBrowser.js > $D/suite6-push-mochi.log 2>&1; echo "mochi card: exit $? $(tail -1 $D/suite6-push-mochi.log | cut -c1-120)"
build/webos-oe/push-card-js.sh mojo app/assistants/main-assistant.js > $D/suite6-push-mojo.log 2>&1; echo "mojo card: exit $? $(tail -1 $D/suite6-push-mojo.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
curl -s -o /dev/null -w "8079 login page: %{http_code}\n" 'http://192.168.1.245:8079/jihad-login-ok.html'
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
sed -n '/^cat > \$T\/search.sh <<.EOS.$/,/^EOS$/p' $D/logs2.sh | sed '1d;$d' > $T/search.sh
sed -i 's/^W="\(.*\)"$/W="\1 open-tester 0pen-pass-8 twicetester tw1cepass lockedtester l0cked-pass-4 sandtester s4ndpass zeta-visitor zeta-pass-1 endstester 3nds-pass-5 entertester 3nterpass actiontester act10n-pass cardtester c4rd-pass-6 dltester d0wnl0ad7 blindtester bl1nd-pass selftester s3lfpass9 backtester b4ckpass bartester b4rpass"/' $T/search.sh
grep -c 'cardtester' $T/search.sh | sed 's/^/search words in place: /'
IDS=$(ls $D/suite6/*.test | xargs -n1 basename | sed 's/\.test$//')
echo "scripts: $(echo $IDS | wc -w)"
mkdir -p $D/suite6-runs
for s in enyo mochi mojo; do
  p=$(pct); echo "$(date '+%F %T') $s, battery ${p:-?} %"
  [ -n "$p" ] && [ "$p" -lt 45 ] && { echo "battery under 45 %: stopped before $s (the 40 % rule)"; break; }
  for id in $IDS; do
    python3 -I -B tools/device/finger/finger-run.py --shells $s --suite $D/suite6 --round $D/suite6-runs/$id-$s --clock --only $id > $D/suite6-runs/$id-$s.out 2>&1
    echo "[$s] $id: $(grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/suite6-runs/$id-$s.out | sed 's/^[^:]*: //' | cut -c1-60)"
    grep -h -E 'CHECK FAIL|DEVICE FAIL' $D/suite6-runs/$id-$s/finger-*.txt 2>/dev/null | cut -c1-220 | head -3 | sed 's/^/    /'
    $DS -t 120 $T/search.sh 2>&1 | grep -v '^novacom' | grep -E 'LEAK|[1-9][0-9]* browser lines' | sed 's/^/    /'
  done
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
