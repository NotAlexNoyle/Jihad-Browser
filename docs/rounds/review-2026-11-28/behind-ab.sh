#!/bin/bash
# The background flush's A/B (2026-11-28). behind.sh (11:05-11:25) with the flush on: flash-two-shells 1 of 4, two-cards
# failed (its player in a disk wait), the flush freeing 6-15 MB a daemon; but the device was 3.7 h up and swapped far
# more than at 1.5 h (54028 pages out against 16710), so the round cannot judge the flush. Here the same test with
# jihad.memory.flushBehind off, then on, off, on (Enyo and Mojo), the device's state the same for both halves. The pref
# reaches the shell under test; the other shell's daemon (the other-shell fixture's) keeps the default (on).
# Queued after docs/rounds/t705-2026-11-27/explore2.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/review-2026-11-28
until grep -q '^exit' docs/rounds/t705-2026-11-27/explore2.log 2>/dev/null; do sleep 30; done
bat() { bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
n=0
for v in off on off on; do
  n=$((n + 1))
  python3 -I -B tools/device/finger/finger-run.py --shells enyo,mojo --suite $D/suite-ab --round $D/ab/$n-$v --clock --only flash-two-shells-flush-$v > $D/ab-$n-$v.out 2>&1
  echo "$n flush $v: $(grep -E '^\[(enyo|mojo)\].*: (pass|fail)' $D/ab-$n-$v.out | sed -E 's/^\[([a-z]+)\][^:]*: (pass|fail).*/\1 \2/' | tr '\n' ' ')"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
