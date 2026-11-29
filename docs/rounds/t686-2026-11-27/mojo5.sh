#!/bin/bash
# T-686, Mojo's badges after fix3 (2026-11-29), the two scripts mojo4 could not run (they need the internet): the
# padlock's tap and the certificate confirmation in Mojo. Queued after mojo4.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' $D/mojo4.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
for id in chrome-padlock ssl-confirm; do
  python3 -I -B tools/device/finger/finger-run.py --shells mojo --with internet --round $D/mojo4-runs/$id --clock --only $id > $D/mojo4-runs/$id.out 2>&1
  echo "[mojo] $id: $(grep -E '^\[mojo\].*: (pass|fail|known|limit|not run)' $D/mojo4-runs/$id.out | sed 's/^[^:]*: //' | cut -c1-60)"
  grep -h -E 'CHECK FAIL|DEVICE FAIL' $D/mojo4-runs/$id/finger-*.txt 2>/dev/null | cut -c1-220 | head -3 | sed 's/^/    /'
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
