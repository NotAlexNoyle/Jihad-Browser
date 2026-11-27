#!/bin/bash
# cavekit-login-autofill.md R4 (T-686): after scripts2.sh's eleven login scripts, the typed passwords searched for in the
# device's logs (secrets-dev.sh). Waits for the last job in the queue so nothing writes meanwhile.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' docs/rounds/review-2026-11-27/turned.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
bash build/webos-oe/dev-sh.sh -t 120 $D/secrets-dev.sh > $D/secrets.txt 2>&1; echo "search: exit $?"
grep -c "^HIT" $D/secrets.txt | sed 's/^/hits: /'; head -12 $D/secrets.txt | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
