#!/bin/bash
# T-686, the closing sweep's rest (2026-11-29). close.sh (8:24-11:30 AM) ran Enyo's 39 and Mochi's 39 on one build
# (8:24 AM): 76 pass; Enyo's switches failed on a web-compat bug (a dead weak reference failed the page's shim install
# and its probe: 5401b230); Mochi's two-cards never started: the device had deadlocked (every luna-send in
# get_online_cpus; the finger tool's restore of cpu1's cpufreq files stuck in sysfs_addrm_finish: nothing touches cpu1's
# cpufreq files since, 6f491f2e). The device restarted at 11:36 AM. Here: the bundle made again (the compat fix, the
# daemon's cpu0-only clock hold, the reviewed shim) and pushed to the three shells; Enyo's switches, Mochi's two-cards,
# and Mojo's 39; every log's count after each. At its end close.log gets its exit line, for sync4.sh and buttons.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
# the restart's own script (the scratchpad's restart.sh) ends with its charger reading
until grep -q '^exit' /tmp/claude-1000/-home-notalexnoyle-eclipse-workspace-Jihad/54edbb70-d4b2-4b5a-8c1c-2a16671c9a26/scratchpad/restart.log 2>/dev/null; do sleep 10; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
pct() { bat | sed -n 's/^battery: \([0-9]*\) %.*/\1/p'; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/close2-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r $(tail -1 $D/close2-bundle.log | cut -c1-120)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/close2-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/close2-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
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
ALL=$(cd tools/device/finger/suite && ls site-logins-*.test | sed 's/\.test$//' | tr '\n' ' ')
RUNS="enyo:site-logins-switches mochi:site-logins-two-cards $(for id in $ALL; do printf 'mojo:%s ' $id; done)"
echo "runs: $(echo $RUNS | wc -w)"
mkdir -p $D/close-runs
for sr in $RUNS; do
  s=${sr%%:*}; id=${sr#*:}
  p=$(pct); [ -n "$p" ] && [ "$p" -lt 45 ] && { echo "battery ${p} %: stopped before [$s] $id (the 40 % rule)"; break; }
  w=""; case $id in site-logins-reach|site-logins-look|site-logins-tls*) w="--with internet";; esac
  python3 -I -B tools/device/finger/finger-run.py --shells $s $w --round $D/close-runs/$id-$s --clock --only $id > $D/close-runs/$id-$s.out 2>&1
  echo "[$s] $id: $(grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit|not run)' $D/close-runs/$id-$s.out | sed 's/^[^:]*: //' | cut -c1-70)"
  grep -h -E 'CHECK FAIL|DEVICE FAIL' $D/close-runs/$id-$s/finger-*.txt 2>/dev/null | cut -c1-220 | head -3 | sed 's/^/    /'
  $DS -t 120 $T/search.sh 2>&1 | grep -v '^novacom' | grep -E 'LEAK|browser lines' | sed 's/^/    /'
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0" >> $D/close.log   # for sync4.sh and buttons.sh, which wait on close.log
echo "exit 0"
