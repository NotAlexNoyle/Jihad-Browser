#!/bin/bash
# T-686, the closing sweep (2026-11-29). The second reading of R1-R4 (criteria.md: 21 proven, 11 partly, 0 not
# proven) found no one build holding all the passes (eight scripts passed before the 12:53 AM push, reach and look
# before fix3's) and the round scripts printing only a log search's non-zero counts (Mojo's clean searches showed no
# line). The login scripts are in the finger suite now (39: the sweep's 24, suite6's and suite7's, four of the sweep's
# replaced by their suite6 versions), six of them changed for the verifier's gaps (offer-open: the link with the sheet
# open; sent-as-saved: offered once, Not now first; list-more: the body's height and the page's press at a row;
# page-blind: the page's presses at the sheet; script-filled: sent by Enter too; reach: the landscape sheet answered by
# finger). Here: the bundle made from the working tree (jihadLogins.js's fill line names its pass) and the engine,
# daemon, shim and components pushed to the three shells; then every login script in each shell, every daemon log's
# count printed after each run. Queued after docs/rounds/t584-2026-11-27/ahead.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' docs/rounds/t584-2026-11-27/ahead.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
pct() { bat | sed -n 's/^battery: \([0-9]*\) %.*/\1/p'; }
echo "$(date '+%F %T') begun $(bat)"
if [ "${CLOSE_PUSHED:-0}" = 1 ]; then
  # restarted (8:25 AM) for a faster log search while the first start's push ran: that push waited for and read
  while pgrep -f 'push-engine-update.sh enyo mochi mojo' >/dev/null; do sleep 10; done
  grep -q 'DONE' <(tail -1 $D/close-push.log) || { echo "the engine push did not end DONE: $(tail -1 $D/close-push.log | cut -c1-160)"; echo "exit 1"; exit 1; }
  echo "$(date '+%F %T') engine push (the first start's): $(tail -1 $D/close-push.log | cut -c1-160)"
else
  build/webos-oe/make-device-bundle.sh > $D/close-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r $(tail -1 $D/close-bundle.log | cut -c1-120)"
  [ $r -eq 0 ] || { echo "exit 1"; exit 1; }
  p=$(pct); [ -n "$p" ] && [ "$p" -lt 45 ] && { echo "battery ${p} %: not begun (the 40 % rule)"; echo "exit 0"; exit 0; }
  build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/close-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/close-push.log | cut -c1-160)"
  [ $r -eq 0 ] || { echo "exit 1"; exit 1; }
fi
bash tools/device/close-usb-alert.sh 60 | tail -1
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
# the search: the words logs2's search.sh holds and every login script's, ONE grep a file (logs2's took 95 greps a file
# over every rotated log: about two and a half minutes a run, which made this sweep eight hours)
W=$(sed -n '/^cat > \$T\/search.sh <<.EOS.$/,/^EOS$/p' $D/logs2.sh | sed -n 's/^W="\(.*\)"$/\1/p')
cat > $T/search.sh <<EOS
cat > /tmp/fl-close.words <<'EOW'
$(echo $W 0pen-pass-8 3nds-pass-5 3nterpass act10n-pass actiontester ag4inpass againtester alpha-visitor b4ckpass b4rpass backtester bartester bl1nd-pass blindtester c4rd-pass-6 cardtester d0wnl0ad7 data-pass-8 dltester endstester entertester f1ll-pass-4 filltester jihad-data jihad-shown l00k-pass-2 l0cked-pass-4 lockedtester looktester open-tester r3ach-pass r3ach-pass-2 reachtester s3lfpass9 s4ndpass sandtester selftester shown-pass-9 t1s-pass-3 tlstester tw1cepass twicetester zeta-pass-1 zeta-visitor | tr ' ' '\n' | sort -u)
EOW
for f in /var/palm/jihad/enyo/daemon-gpu.log* /var/palm/jihad/mochi/daemon-gpu.log* /var/palm/jihad/mojo/daemon-gpu.log*; do
  [ -f "\$f" ] || continue
  grep -a -F -f /tmp/fl-close.words "\$f" > /tmp/fl-close.hit 2>/dev/null
  # the test's own lines apart: the inject channel's commands and the compat probe's echoes of what the script sent
  b=\$(grep -a -v -e '\[jihad-bs\] inject ' -e 'compat: probe' /tmp/fl-close.hit | grep -a -c .)
  i=\$(grep -a -c -e '\[jihad-bs\] inject ' /tmp/fl-close.hit); q=\$(grep -a -c -e 'compat: probe' /tmp/fl-close.hit)
  grep -a -v -e '\[jihad-bs\] inject ' -e 'compat: probe' /tmp/fl-close.hit | head -3 | cut -c1-220 | sed "s|^|  LEAK \$f: |"
  echo "\$f (\$(wc -c < "\$f") bytes): \$b browser lines, \$i inject-channel lines, \$q probe echoes with a test login"
done
rm -f /tmp/fl-close.hit
EOS
grep -c 'zeta-visitor' $T/search.sh | sed 's/^/search words in place: /'
IDS=$(cd tools/device/finger/suite && ls site-logins-*.test | sed 's/\.test$//' | tr '\n' ' ')
echo "scripts: $(echo $IDS | wc -w)"
mkdir -p $D/close-runs
for s in enyo mochi mojo; do
  for id in $IDS; do
    p=$(pct); [ -n "$p" ] && [ "$p" -lt 45 ] && { echo "battery ${p} %: stopped before [$s] $id (the 40 % rule)"; break 2; }
    w=""; case $id in site-logins-reach|site-logins-look|site-logins-tls*) w="--with internet";; esac
    python3 -I -B tools/device/finger/finger-run.py --shells $s $w --round $D/close-runs/$id-$s --clock --only $id > $D/close-runs/$id-$s.out 2>&1
    echo "[$s] $id: $(grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit|not run)' $D/close-runs/$id-$s.out | sed 's/^[^:]*: //' | cut -c1-70)"
    grep -h -E 'CHECK FAIL|DEVICE FAIL' $D/close-runs/$id-$s/finger-*.txt 2>/dev/null | cut -c1-220 | head -3 | sed 's/^/    /'
    $DS -t 120 $T/search.sh 2>&1 | grep -v '^novacom' | grep -E 'LEAK|browser lines' | sed 's/^/    /'
  done
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
