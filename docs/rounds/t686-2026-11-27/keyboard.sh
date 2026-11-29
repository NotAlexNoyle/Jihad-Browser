#!/bin/bash
# T-686, R4.2's keyboard up and R4.4's first opening (2026-11-29): site-logins-offer-keyboard in the three shells (a
# login sent by Enter to a no-page address; the sheet opens by itself over the keyboard; the page's events watched from
# the Enter on), then the daemon logs searched. Queued after docs/rounds/t705-2026-11-27/samorost6.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' docs/rounds/t705-2026-11-27/samorost6.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') begun $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
curl -s -o /dev/null -w "8079 empty: %{http_code}\n" http://192.168.1.245:8079/empty
T=$(mktemp); trap 'rm -f "$T"' EXIT
printf 'for f in /var/palm/jihad/*/daemon-gpu.log; do echo "$f: $(grep -a -c -F -e keyboardtester -e k3yb0ard-pass "$f") lines, $(grep -a -F -e keyboardtester -e k3yb0ard-pass "$f" | grep -a -c -v -e "inject " -e "compat: probe") outside the test channel"; done\n' > $T
for s in enyo mochi mojo; do
  python3 -I -B tools/device/finger/finger-run.py --shells $s --round $D/keyboard-runs/$s --clock --only site-logins-offer-keyboard > $D/keyboard-$s.out 2>&1
  echo "[$s] site-logins-offer-keyboard: $(grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit|not run)' $D/keyboard-$s.out | sed 's/^[^:]*: //' | cut -c1-70)"
  grep -h -E 'CHECK FAIL|probe (watch|open|closed):' $D/keyboard-runs/$s/finger-*.txt 2>/dev/null | cut -c1-200 | head -5 | sed 's/^/    /'
  $DS -t 60 $T 2>&1 | grep -v '^novacom' | grep "/$s/" | sed 's/^/    /'
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
