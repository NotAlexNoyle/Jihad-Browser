#!/bin/bash
# T-705, samorost's play on its first scene (2026-11-28). explore2's 5x5 grid hit nothing (30-440 of 158000 pixels a
# tap, the scene's own motion); the play's points are now the scene's own buttons, read from lyzar1.swf with JPEXS
# (the centres of their hit areas on the 800x660 stage), and the bottle's wait 45 s so the first window begins on the
# scene. Enyo with a picture after every tap (the play as flash-games.json has it), then the title's script in the
# three shells (with internet: the corpus's own files). Queued after docs/rounds/t703-2026-11-27/handoff3.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t705-2026-11-27
until grep -q '^exit' docs/rounds/t703-2026-11-27/handoff3.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
python3 -I tools/device/finger/flash/game-round.py enyo $D/hot --actshots --label hot --only samorost-intro > $D/hot.out 2>&1; tail -1 $D/hot.out | cut -c1-200
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/whole3 --clock --with internet --only flash-title-samorost-intro > $D/whole3.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/whole3.out | cut -c1-160
grep -h -E 'CHECK FAIL|DEVICE FAIL' $D/whole3/finger-*.txt 2>/dev/null | cut -c1-200 | head -8
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
