#!/bin/bash
# After verify.sh (40 of 45): find-field-many failed in the three shells (the count did not know the field), the
# look at 300 ms cost the loud video a fifth of its frames, and two runs failed once (Mojo find-reopen's Next,
# Enyo flash-input-lock's last drag). This run, behind the six games' round: the daemon with the look at 800 ms
# and the count's diagnosis line pushed; find-field-many once in Enyo for that line; the lane with the look at
# 800 ms (the daemon's), at 300 ms and with none, twice each on the two loud clips; the two one-off failures
# three times each.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/review-2026-11-22; V=$D/verify2; L=docs/rounds/t578-lane-2026-11-22
until grep -q '^exit' docs/rounds/t576-games-2026-11-22/run.log 2>/dev/null; do sleep 30; done
mkdir -p $V
echo "== $(date) push"
build/webos-oe/make-device-bundle.sh > $V/bundle.log 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $V/push.log 2>&1; echo "push rc $?"
echo "== $(date) find-field-many, Enyo"
python3 -I tools/device/finger/finger-run.py --shells enyo --round $V/find1 --only find-field-many > /dev/null 2>&1
grep -a 'CHECK\|WAIT' $V/find1/finger-enyo-find-field-many.txt | cut -c1-160
bash build/webos-oe/dev-sh.sh -t 60 $D/find-diag.sh enyo > $V/find-diag.txt 2>&1; cat $V/find-diag.txt | cut -c1-260
echo "== $(date) the lane"
( cd $L && bash diag.sh enyo 2 diag-h264-360-loud diag-h264-360-look300 diag-h264-360-nolook diag-spark-360-loud diag-spark-360-look300 diag-spark-360-nolook ) 2>&1 | tee $V/lane-diag.log | cut -c1-200
echo "== $(date) the one-off failures"
for n in 1 2 3; do
  python3 -I tools/device/finger/finger-run.py --shells mojo --round $V/again-$n --only find-reopen > /dev/null 2>&1
  python3 -I tools/device/finger/finger-run.py --shells enyo --round $V/again-$n-lock --only flash-input-lock > /dev/null 2>&1
  grep -a -h 'CHECKS\|FAIL' $V/again-$n/finger-mojo-find-reopen.txt $V/again-$n-lock/finger-enyo-flash-input-lock.txt | cut -c1-200
done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
