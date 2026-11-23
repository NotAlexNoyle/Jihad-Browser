#!/bin/bash
# After verify2: the diagnosis line read "no focused element" with the finder's match standing selected in the field
# (verify2/find-diag.txt), so the count now reads the fields' own selections when it stops short of the match
# (jihadPageCommands.js findCount). This run: that component pushed, then every find script in the three shells, with the three
# new ones for the review's F-008 (find-field-word, find-field-pick, find-field-done).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/review-2026-11-22; V=$D/verify3
until grep -q '^exit' docs/rounds/t576-games-2026-11-22/stock.log 2>/dev/null; do sleep 30; done
mkdir -p $V
echo "== $(date) push"
build/webos-oe/make-device-bundle.sh > $V/bundle.log 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $V/push.log 2>&1; echo "push rc $?"
echo "== $(date) the find scripts"
python3 -I tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $V --only find-field-many,find-field-word,find-field-pick,find-field-done,find-field-two,find-field-then-frame,find-steps,find-text,find-none,find-navigate,find-reopen,find-own-pages,find-ctrl-f,find-hold-menu,appmenu-find > /dev/null 2>&1
grep -a -h 'CHECKS\|FAIL' $V/finger-*.txt | cut -c1-200
tail -3 $V/finger-report.md | cut -c1-200
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
