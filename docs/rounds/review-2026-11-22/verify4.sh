#!/bin/bash
# After verify3 (44 of 45: every find script but the new find-field-word's last step, in the three shells: after a
# letter too many at the field's second match the word came back at the field's first). findStepInField now looks
# from the field's caret for another word after such a miss. This run: the component pushed, the scripts that step
# in a field in the three shells.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/review-2026-11-22; V=$D/verify4
mkdir -p $V
echo "== $(date) push"
build/webos-oe/make-device-bundle.sh > $V/bundle.log 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $V/push.log 2>&1; echo "push rc $?"
echo "== $(date) the find scripts that step in a field"
python3 -I tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $V --only find-field-word,find-field-many,find-field-two,find-field-pick,find-field-done,find-field-then-frame,find-text > /dev/null 2>&1
grep -a -h 'CHECKS\|FAIL' $V/finger-*.txt | cut -c1-200
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
