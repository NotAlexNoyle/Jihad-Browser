#!/bin/bash
# T-686, the closing sweep's last two (2026-11-29). close.sh and close2.sh: Enyo 39 of 39, Mochi 39 of 39, Mojo 37 of
# 39. Mojo's script-refused: its page never asked of the server (the error page "the server took too long"; the server's
# log has no request from the device then; every run after it loaded): a network drop, run again. Mojo's two-cards:
# `inject target first` overwritten in the inject file by the next wait's gettext before the daemon took it (no "commands
# go to the oldest card" line): fl_inject now waits for the file to be taken and writes it whole. two-cards in the three
# shells (the fix proven where the first sweep passed by luck) and script-refused in Mojo. Queued after
# docs/rounds/t705-2026-11-27/buttons.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' docs/rounds/t705-2026-11-27/buttons.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') begun $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
for sr in enyo:site-logins-two-cards mochi:site-logins-two-cards mojo:site-logins-two-cards mojo:site-logins-script-refused; do
  s=${sr%%:*}; id=${sr#*:}
  python3 -I -B tools/device/finger/finger-run.py --shells $s --round $D/rerun3-runs/$id-$s --clock --only $id > $D/rerun3-runs-$id-$s.out 2>&1
  echo "[$s] $id: $(grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit|not run)' $D/rerun3-runs-$id-$s.out | sed 's/^[^:]*: //' | cut -c1-70)"
  grep -h -E 'CHECK FAIL|DEVICE FAIL' $D/rerun3-runs/$id-$s/finger-*.txt 2>/dev/null | cut -c1-200 | head -3 | sed 's/^/    /'
  grep -h -a 'inject: commands go' $D/rerun3-runs/$id-$s/finger-*-daemon-tail.txt 2>/dev/null | head -1 | sed 's/^/    /'
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
