#!/bin/bash
# After verify5 (17 of 21: find-field-word's last step a third time; and Mochi's find-field-done read another log's
# line for its probe once). The place kept for the missed match was never used: the count's handler forgot the field
# whenever a word was not found. It keeps it now while findMiss stands. This run: the component pushed, the scripts
# that step in a field in the three shells.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/review-2026-11-22; V=$D/verify6
until grep -q '^exit' docs/rounds/t576-count-2026-11-22/run4.log 2>/dev/null; do sleep 30; done
mkdir -p $V
echo "== $(date) push"
build/webos-oe/make-device-bundle.sh > $V/bundle.log 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $V/push.log 2>&1; echo "push rc $?"
echo "== $(date) the find scripts that step in a field"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $V --only find-field-word,find-field-many,find-field-two,find-field-pick,find-field-done,find-field-then-frame,find-text > /dev/null 2>&1
grep -a -h 'CHECKS\|FAIL' $V/finger-*.txt | cut -c1-200
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
