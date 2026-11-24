#!/bin/bash
# T-578: update3.sh: one update seen (the movie's longest wait 2.1 s): events of 1.8 s (the compile's finish), 0.55 and
# 0.6 s (the texts of paths.kv and hosts.txt made in one loop each) were left, and two runs whose look was put off
# past the reading. Now those loops go in slices of 12 ms as well, and a test's look is not put off. Pushed to the
# three shells; Mojo three times with the stall sampler
# (events of 0.4 s and more), Enyo once.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t578-2026-11-23/update
build/webos-oe/make-device-bundle.sh > /dev/null 2>&1; echo "bundle rc $?"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/push4.log 2>&1; echo "push rc $?"
novacom run file://bin/rm -- -f /tmp/jihad-stall.txt /tmp/jihad-stall-stacks.txt < /dev/null
for r in mojo-8 mojo-9 mojo-10; do
  python3 -I -B tools/device/finger/finger-run.py --shells ${r%-*} --suite $D --round $D/$r --clock --only update-diag 2>&1 | tail -1
  novacom get file:///tmp/jihad-stall.txt > $D/stall-$r.txt 2>/dev/null
  novacom run file://bin/rm -- -f /tmp/jihad-stall.txt /tmp/jihad-stall-stacks.txt < /dev/null
  grep -a 'vreportgap\|log: .*blocker: \|log: .*stall [0-9]' $D/$r/finger-*-update-diag.txt | sed 's/.*js-console (no source):0:0 //' | cut -c1-330
  grep -a 'log: .*long tick' $D/$r/finger-*-update-diag.txt | sed -E 's/.*long tick: ([0-9]+) ms, cpu ([0-9]+).*/\1:\2/' | tr '\n' ' '; echo
done
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
