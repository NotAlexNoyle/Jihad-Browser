#!/bin/bash
# T-686, Mojo's badges after fix3 (2026-11-29). The key's and the padlock's listeners moved from the address field to
# its parent (commit 90a604ed): every Mojo script that taps the key or the padlock, and an address typed by finger (a
# tap on the field's text must still start an edit). Queued after docs/rounds/t704-2026-11-27/pvz5.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' docs/rounds/t704-2026-11-27/pvz5.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
pct() { bat | sed -n 's/^battery: \([0-9]*\) %.*/\1/p'; }
echo "$(date '+%F %T') begun $(bat)"
p=$(pct); [ -n "$p" ] && [ "$p" -lt 45 ] && { echo "battery ${p} %: not begun (the 40 % rule)"; echo "exit 0"; exit 0; }
mkdir -p $D/mojo4-runs
run() { # ID SUITE-ARGS
  local id=$1; shift
  python3 -I -B tools/device/finger/finger-run.py --shells mojo "$@" --round $D/mojo4-runs/$id --clock --only $id > $D/mojo4-runs/$id.out 2>&1
  echo "[mojo] $id: $(grep -E '^\[mojo\].*: (pass|fail|known|limit)' $D/mojo4-runs/$id.out | sed 's/^[^:]*: //' | cut -c1-60)"
  grep -h -E 'CHECK FAIL|DEVICE FAIL' $D/mojo4-runs/$id/finger-*.txt 2>/dev/null | cut -c1-220 | head -3 | sed 's/^/    /'
}
for id in chrome-padlock ssl-confirm site-logins-offer-later mojo-address-typing; do run $id; done
for id in site-logins-look site-logins-reach; do run $id --suite $D/suite7; done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
