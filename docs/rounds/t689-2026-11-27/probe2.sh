#!/bin/bash
# T-689 again: does a file the daemon saves into /media/internal reach the media index (the Photos app lists db8's
# com.palm.media.image.file:1), and under which album. The first probe's save killed the daemon (a listener freed in
# its own call, fixed ca8faff6). Queued after docs/rounds/t687-2026-11-27/run2.sh. The file is removed after.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t689-2026-11-27
until grep -q '^exit' docs/rounds/t687-2026-11-27/run2.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
# the Photos app's screen before the save and 30 s after it (db8's media kinds refuse an anonymous reader)
mkdir -p $D/probe2
bash build/webos-oe/dev-sh.sh -t 60 $D/photos-shot.sh before 2>&1 | tail -2
python3 -I -B tools/device/finger/finger-run.py --shells enyo --suite $D/suite --round $D/probe2 --clock --only photos-probe > $D/probe2.out 2>&1; tail -1 $D/probe2.out
grep -h -E 'saveImage|FAIL' $D/probe2/finger-enyo-photos-probe.txt 2>/dev/null | cut -c1-200
sleep 30
bash build/webos-oe/dev-sh.sh -t 60 $D/photos-shot.sh after 2>&1 | tail -2
for n in before after; do novacom get file:///media/internal/fl-photos-$n.png > $D/probe2/photos-$n.png; done
printf 'ls -la /media/internal/jihad-im-bee*.svg 2>&1 | head -3\nrm -f /media/internal/jihad-im-bee*.svg /media/internal/fl-photos-before.png /media/internal/fl-photos-after.png\necho removed\n' > $D/probe2/rm.sh
bash build/webos-oe/dev-sh.sh -t 30 $D/probe2/rm.sh 2>&1 | tail -4
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
