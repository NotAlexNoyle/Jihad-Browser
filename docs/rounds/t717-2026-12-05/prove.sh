#!/bin/bash
# T-717 (2026-12-05): the finger suite's device folder is the hidden /media/internal/.jihad-finger now (the system's
# file watcher ignores hidden folders, so the suite's kept frames no longer come up in Photos). Proof that everything
# kept there still comes: the library's own check (it keeps frames on purpose and pulls them), then three scripts that
# use the folder each in its way (a recording with pictures, the daemon's image saves, a failing check's kept frame is
# in the library's check), in the three shells. The old folder, the suite's own by name, is removed at the end.
# Queued behind reg1.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t717-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' docs/rounds/t584-2026-11-27/reg1.log 2>/dev/null; do sleep 15; done
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
printf 'ls -d /media/internal/jihad-finger /media/internal/.jihad-finger 2>&1 | tr "\\n" " "\n' > $T/ls.sh
echo "$(date '+%F %T') before: $($DS -t 20 $T/ls.sh 2>&1 | grep -v '^novacom' | tail -1)"
ROUND_DIR=$PWD/$D bash tools/device/finger/fingerlib-check.sh enyo > $D/fingerlib-check.out 2>&1; echo "fingerlib-check enyo: exit $? $(tail -2 $D/fingerlib-check.out | tr '\n' ' ' | cut -c1-200)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/run --clock --only flash-sync-video-spark,image-menu-daemon,flash-sound-read > $D/run.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail)' $D/run.out | sed 's/ — .*//' | cut -c1-90
tail -1 $D/run.out | cut -c1-160
printf 'ls /media/internal/.jihad-finger 2>/dev/null | head -5 | tr "\\n" " "; echo; rm -rf /media/internal/jihad-finger; ls -d /media/internal/jihad-finger /media/internal/.jihad-finger 2>&1 | tr "\\n" " "\n' > $T/end.sh
echo "after (the old folder removed by its name): $($DS -t 30 $T/end.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
