#!/bin/bash
# T-578: mojo-end.sh's first Mojo run: the daemon's main thread stood 6 s in one of the engine's events (2.9 s of
# CPU) as the movie's frames stopped. What that event is: the stall sampler (JIHAD_STALL_SAMPLER=800: the program
# counter every 10 ms of an event that runs longer than 0.8 s, and its callers in libxul), four more Mojo runs, each
# run's samples kept apart (mojo-end/stall-N.txt, stacks-N.txt).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t578-2026-11-23/mojo-end
novacom run file://bin/rm -- -f /tmp/jihad-stall.txt /tmp/jihad-stall-stacks.txt < /dev/null
for n in 4 5 6 7; do
  python3 -I -B tools/device/finger/finger-run.py --shells mojo --suite $D --round $D/mojo-$n --clock --only controls-diag 2>&1 | tail -1
  novacom get file:///tmp/jihad-stall.txt > $D/stall-$n.txt 2>/dev/null
  novacom get file:///tmp/jihad-stall-stacks.txt > $D/stacks-$n.txt 2>/dev/null
  novacom run file://bin/rm -- -f /tmp/jihad-stall.txt /tmp/jihad-stall-stacks.txt < /dev/null
  grep -a 'vend \|long tick: [0-9]\{4,\}\|stall' $D/mojo-$n/finger-mojo-controls-diag.txt | cut -c1-260
  wc -l $D/stall-$n.txt $D/stacks-$n.txt | head -2
done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
