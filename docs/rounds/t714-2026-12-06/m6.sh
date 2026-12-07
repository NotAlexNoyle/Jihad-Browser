#!/bin/bash
# T-712/T-714, m6 (2026-12-07): R5 on the device. The mail bench up and its throwaway account added once (the fixture
# then keeps them), the five links-r5 scripts in Enyo, Mochi and Mojo (each keeps its picture of the Email app's new
# message), then the account removed and the bench down. Run after m5.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/t714-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/host/mail-bench/mail-bench.sh up 2>&1 | tail -2
bash tools/host/mail-bench/mail-bench.sh account add 2>&1 | tail -3
bash tools/host/mail-bench/mail-bench.sh account status 2>&1 | tail -3
for sh in enyo mochi mojo; do
  python3 -I -B tools/device/finger/finger-run.py --shells $sh --round $R/m6 --clock --match 'links-r5-*' > $R/m6-$sh.out 2>&1
  grep -E "^\[$sh\].*: (pass|fail|known|limit)" $R/m6-$sh.out | sed 's/ — .*//' | cut -c1-110
  grep -h 'CHECK FAIL' $R/m6/finger-$sh-*.txt 2>/dev/null | cut -c1-180 | head -20
done
bash tools/host/mail-bench/mail-bench.sh account remove 2>&1 | tail -2
bash tools/host/mail-bench/mail-bench.sh account status 2>&1 | tail -2
bash tools/host/mail-bench/mail-bench.sh down 2>&1 | tail -2
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
