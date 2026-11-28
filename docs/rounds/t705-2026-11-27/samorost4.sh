#!/bin/bash
# T-705, samorost on the scene's buttons, in the right stage (2026-11-28). samorost3 (2:06-2:28 PM): the scene from the
# first window on (the bottle's 45 s), but 1 of 12 windows reacted: the scene is loaded into level 0 of the intro, whose
# stage (950x750) a movie loaded there keeps, the scene's own 800x660 at its top left; the points were fractions of
# 800x660 and fell right and below every button. They are the intro's stage's fractions now (swf-buttons.py --stage).
# Enyo with a picture after every tap, then the title's script in the three shells.
# Queued after docs/rounds/t584-2026-11-27/beat6.sh (after the login sweep).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t705-2026-11-27
until grep -q '^exit' docs/rounds/t584-2026-11-27/beat6.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
python3 -I tools/device/finger/flash/game-round.py enyo $D/hot2 --actshots --label hot2 --only samorost-intro > $D/hot2.out 2>&1; tail -1 $D/hot2.out | cut -c1-200
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/whole4 --clock --with internet --only flash-title-samorost-intro > $D/whole4.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/whole4.out | cut -c1-160
grep -h -E 'CHECK FAIL|DEVICE FAIL' $D/whole4/finger-*.txt 2>/dev/null | cut -c1-200 | head -8
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
