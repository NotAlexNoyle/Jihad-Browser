#!/bin/bash
# T-686, suite7's two failures again (2026-11-29). suite7 (12:02-12:45 AM): script-filled passed in the three shells,
# look in Enyo and Mojo, reach in Mochi. reach (Enyo, Mojo): a tap on the address closes their sheet (Enyo's popup
# closes on a tap outside it, Mojo's address is reached through the page), so its Not now was tapped on nothing; the
# script now pictures the address being edited, then on another page of the site brings the keyboard up from a field,
# opens the sheet by the key and answers Not now there. look (Mochi): its certificate dialog is a line shorter for an IP
# host and Trust Once was tapped under its button (fingerlib's Mochi points now at y 259, inside both layouts).
# Queued after docs/rounds/t704-2026-11-27/pvz4.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' docs/rounds/t704-2026-11-27/pvz4.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
pct() { bat | sed -n 's/^battery: \([0-9]*\) %.*/\1/p'; }
echo "$(date '+%F %T') begun $(bat)"
mkdir -p $D/suite7b-runs
run() { # SHELL ID
  python3 -I -B tools/device/finger/finger-run.py --shells $1 --suite $D/suite7 --round $D/suite7b-runs/$2-$1 --clock --only $2 > $D/suite7b-runs/$2-$1.out 2>&1
  echo "[$1] $2: $(grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/suite7b-runs/$2-$1.out | sed 's/^[^:]*: //' | cut -c1-60)"
  grep -h -E 'CHECK FAIL|DEVICE FAIL' $D/suite7b-runs/$2-$1/finger-*.txt 2>/dev/null | cut -c1-220 | head -3 | sed 's/^/    /'
}
for s in enyo mochi mojo; do
  p=$(pct); echo "$(date '+%F %T') $s, battery ${p:-?} %"
  [ -n "$p" ] && [ "$p" -lt 45 ] && { echo "battery under 45 %: stopped before $s (the 40 % rule)"; break; }
  run $s site-logins-reach
  [ $s = mochi ] && run $s site-logins-look
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
