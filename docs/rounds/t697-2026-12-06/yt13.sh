#!/bin/bash
# T-697, yt13 (2026-12-07): cavekit-youtube-acceleration.md R2's round: youtube-480 (landscape, full screen, 480p, the
# hardware decoder, 60 s of frames with the daemon's CPU and memory) three times in each of Enyo, Mochi and Mojo,
# interleaved. The device's battery read between shells.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t697-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
for rep in 1 2 3; do
  for sh in enyo mochi mojo; do
    R=$D/yt13-$rep
    python3 -I -B tools/device/finger/finger-run.py --shells $sh --round $R --clock --with internet --only youtube-480 > $R-$sh.out 2>&1
    f=$R/finger-$sh-youtube-480.txt
    echo "$sh $rep: $(grep -a -E "^\[$sh\].*: (pass|fail)" $R-$sh.out | sed 's/ — .*//; s/^.*: //' | cut -c1-40) | $(grep -a -o 'probe levels2: .*' $f | grep -o 'now=[a-z]* video=[0-9x]*') | $(grep -a -o 'probe frames0: .*' $f | cut -c16-90) | $(grep -a -o 'probe frames60: .*' $f | cut -c17-90) | $(grep -a -o 'cpu youtube-480: .*' $f | cut -c18-200)"
  done
  echo "$(date '+%F %T') rep $rep done $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
