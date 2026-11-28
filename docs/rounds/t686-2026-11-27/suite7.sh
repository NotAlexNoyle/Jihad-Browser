#!/bin/bash
# T-686, cavekit-login-autofill.md R4's look and reach (2026-11-28): suite7/site-logins-look (the key and the sheet under
# a Persona; the key beside the padlock on an https page: the test pages over TLS on :8443, tls-login.sh) and
# suite7/site-logins-reach (the sheet answered with the keyboard up, the address being edited not covered; the sheet
# in landscape pictured, the chrome's landscape places to be measured from it) and suite7/site-logins-script-filled
# (a saved login the fill put in, sent through a page's script: noted, not offered). In the three shells, every daemon log
# searched for the run's test logins after each run (as logs2.sh does). Queued after
# docs/rounds/t704-2026-11-27/pvz-mms.sh; stops below 45 % charge.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' docs/rounds/t704-2026-11-27/pvz-mms.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
pct() { bat | sed -n 's/^battery: \([0-9]*\) %.*/\1/p'; }
echo "$(date '+%F %T') begun $(bat)"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
sed -n '/^cat > \$T\/search.sh <<.EOS.$/,/^EOS$/p' $D/logs2.sh | sed '1d;$d' > $T/search.sh
sed -i 's/^W="\(.*\)"$/W="\1 looktester l00k-pass-2 tlstester t1s-pass-3 reachtester r3ach-pass filltester f1ll-pass-4"/' $T/search.sh
mkdir -p $D/suite7-runs
for s in enyo mochi mojo; do
  p=$(pct); echo "$(date '+%F %T') $s, battery ${p:-?} %"
  [ -n "$p" ] && [ "$p" -lt 45 ] && { echo "battery under 45 %: stopped before $s (the 40 % rule)"; break; }
  for id in site-logins-look site-logins-reach site-logins-script-filled; do
    python3 -I -B tools/device/finger/finger-run.py --shells $s --suite $D/suite7 --round $D/suite7-runs/$id-$s --clock --only $id > $D/suite7-runs/$id-$s.out 2>&1
    echo "[$s] $id: $(grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/suite7-runs/$id-$s.out | sed 's/^[^:]*: //' | cut -c1-60)"
    grep -h -E 'CHECK FAIL|DEVICE FAIL' $D/suite7-runs/$id-$s/finger-*.txt 2>/dev/null | cut -c1-220 | head -3 | sed 's/^/    /'
    $DS -t 120 $T/search.sh 2>&1 | grep -v '^novacom' | grep -E 'LEAK|[1-9][0-9]* browser lines' | sed 's/^/    /'
  done
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
