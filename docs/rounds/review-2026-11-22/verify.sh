#!/bin/bash
# The review's fixes on the device (the daemon and components of the working tree, engine 0129 as committed): the
# lane's look after a change of the page's against the video it must not cost (the loud and the quiet page, twice),
# then every find script and the new find-field-many in the three shells, then the two video scripts and the drag test.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/review-2026-11-22/verify
( cd docs/rounds/t578-lane-2026-11-22 && bash diag.sh enyo 2 diag-h264-360-loud diag-h264-360-quiet diag-spark-360-loud ) > $D/lane-diag.log 2>&1
python3 -I tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D \
  --only find-ctrl-f,find-field-then-frame,find-field-two,find-field-many,find-hold-menu,find-navigate,find-none,find-own-pages,find-reopen,find-steps,find-text,flash-input-drag-page,flash-input-lock,flash-video-h264-360,flash-video-spark-360 2>&1 | tail -3
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
