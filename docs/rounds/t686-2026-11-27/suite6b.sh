#!/bin/bash
# T-686, suite6's failures read and fixed (2026-11-29). suite6 (7:56-11:41 PM, 48 runs): 33 pass, 15 fail; read:
#   - the download handoff's log line held the whole address (a GET login's password): LogUri on it and on the download
#     error and cancel lines; the web-compat error line cut too;
#   - script-enter: Enter in a one-line field reached no key handler of the page (only change and the implicit submit):
#     the keydown, keypress and keyup go to the page now, a cancel honoured, the engine's own implicit submission
#     watched (no second); engine patch 0138: a synthesized key carries its name (e.key "Enter", e.code "KeyW");
#   - page-blind (Mojo): a tap on the key focused the address field, the keyboard came up and the page saw two resizes:
#     a press on the key or the padlock no longer starts an edit;
#   - script-left2 (Mojo): the address keyboard had no "/" (a space typed there, the address searched for): the field
#     asks for the address layout;
#   - offer-locked: the test hook could not take off a master password while the store was locked (unlocked first);
#   - two-cards: `inject target first` read the newest card (the oldest connection with a page now);
#   - autocomplete-off, list-more: the scripts answered Not now by the inject channel and left the card's sheet open
#     (a later tap landed on its Never), and expected the form history on a tap (a tap lists the saved usernames; the
#     form history follows as letters are typed): answered on the sheet, the counts and a typed letter fixed; list-more's
#     height read once the keyboard is up.
# The engine, daemon and components pushed to the three shells, the Mojo card, then the seven scripts and
# offer-download (the handoff's line) in the three shells, every log searched after each, and the suite's Enter in a
# form with a submit button (site-forms-offer-close). Queued after
# docs/rounds/t584-2026-11-27/beat8.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
S=/tmp/claude-1000/-home-notalexnoyle-eclipse-workspace-Jihad/54edbb70-d4b2-4b5a-8c1c-2a16671c9a26/scratchpad
until grep -q '^exit' docs/rounds/t584-2026-11-27/beat8.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
pct() { bat | sed -n 's/^battery: \([0-9]*\) %.*/\1/p'; }
echo "$(date '+%F %T') begun $(bat)"
grep -q '^bundle exit 0' $S/bundle2.log 2>/dev/null || { echo "the engine 0138 bundle is not built ($(tail -1 $S/bundle2.log 2>/dev/null)): not begun"; echo "exit 1"; exit 1; }
p=$(pct); [ -n "$p" ] && [ "$p" -lt 45 ] && { echo "battery ${p} %: not begun (the 40 % rule)"; echo "exit 0"; exit 0; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/suite6b-push.log 2>&1; echo "$(date '+%F %T') engine push: exit $? $(tail -1 $D/suite6b-push.log | cut -c1-160)"
build/webos-oe/push-card-js.sh mojo app/assistants/main-assistant.js > $D/suite6b-push-mojo.log 2>&1; echo "mojo card: exit $? $(tail -1 $D/suite6b-push-mojo.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
curl -s -o /dev/null -w "8079 login page: %{http_code}\n" 'http://192.168.1.245:8079/jihad-login-ok.html'
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
sed -n '/^cat > \$T\/search.sh <<.EOS.$/,/^EOS$/p' $D/logs2.sh | sed '1d;$d' > $T/search.sh
sed -i 's/^W="\(.*\)"$/W="\1 open-tester 0pen-pass-8 twicetester tw1cepass lockedtester l0cked-pass-4 sandtester s4ndpass zeta-visitor zeta-pass-1 alpha-visitor endstester 3nds-pass-5 entertester 3nterpass actiontester act10n-pass cardtester c4rd-pass-6 blindtester bl1nd-pass selftester s3lfpass9 backtester b4ckpass bartester b4rpass dltester d0wnl0ad7"/' $T/search.sh
grep -c 'alpha-visitor' $T/search.sh | sed 's/^/search words in place: /'
IDS="site-logins-script-enter site-logins-page-blind site-logins-script-left2 site-logins-offer-locked site-logins-two-cards site-logins-autocomplete-off site-logins-list-more site-logins-offer-download"
mkdir -p $D/suite6b-runs
for s in enyo mochi mojo; do
  p=$(pct); echo "$(date '+%F %T') $s, battery ${p:-?} %"
  [ -n "$p" ] && [ "$p" -lt 45 ] && { echo "battery under 45 %: stopped before $s (the 40 % rule)"; break; }
  for id in $IDS; do
    python3 -I -B tools/device/finger/finger-run.py --shells $s --suite $D/suite6 --round $D/suite6b-runs/$id-$s --clock --only $id > $D/suite6b-runs/$id-$s.out 2>&1
    echo "[$s] $id: $(grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/suite6b-runs/$id-$s.out | sed 's/^[^:]*: //' | cut -c1-60)"
    grep -h -E 'CHECK FAIL|DEVICE FAIL' $D/suite6b-runs/$id-$s/finger-*.txt 2>/dev/null | cut -c1-220 | head -3 | sed 's/^/    /'
    grep -h -a -E 'enter: |inject: commands go' $D/suite6b-runs/$id-$s/finger-*-daemon-tail.txt 2>/dev/null | cut -c1-160 | head -3 | sed 's/^/    /'
    $DS -t 120 $T/search.sh 2>&1 | grep -v '^novacom' | grep -E 'LEAK|[1-9][0-9]* browser lines' | grep -v 'compat: probe' | sed 's/^/    /'
  done
  # Enter's change touches every form: the suite's own Enter in a form with a submit button (the engine's implicit
  # submission clicks it) must still send the form
  id=site-forms-offer-close
  python3 -I -B tools/device/finger/finger-run.py --shells $s --round $D/suite6b-runs/$id-$s --clock --only $id > $D/suite6b-runs/$id-$s.out 2>&1
  echo "[$s] $id: $(grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/suite6b-runs/$id-$s.out | sed 's/^[^:]*: //' | cut -c1-60)"
  grep -h -E 'CHECK FAIL|DEVICE FAIL' $D/suite6b-runs/$id-$s/finger-*.txt 2>/dev/null | cut -c1-220 | head -3 | sed 's/^/    /'
  grep -h -a -E 'enter: ' $D/suite6b-runs/$id-$s/finger-*-daemon-tail.txt 2>/dev/null | cut -c1-160 | head -3 | sed 's/^/    /'
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
