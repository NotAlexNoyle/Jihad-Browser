#!/bin/bash
# T-686, site-logins-frame again (2026-11-28). rewritten.sh passed eight of the nine login scripts in the three shells;
# site-logins-frame failed in all three at its first look at the :8079 frame: port 8079 held jihad-image-server.py (the
# image kit's rounds start it there), which answered the login page "not here", and the second-origin fixture took any
# answer for its own server. The image server now serves render/goanna/test's files for any other path, and the
# fixture accepts a server on 8079 only when it gives the login page a 200 (restarted 12:58 PM). Queued after
# docs/rounds/t704-2026-11-27/pvz-user.sh. frame3 (2026-11-28): frame2 failed in the three shells on "device not
# responding" (the device scripts the host had left, dev-sh 92a2d815); again, queued after beat2.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' docs/rounds/t584-2026-11-27/beat2.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
curl -s -o /dev/null -w "8079 login page: %{http_code}\n" 'http://192.168.1.245:8079/jihad-login.html?to=ok'
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/frame3 --clock --only site-logins-frame > $D/frame3.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/frame3.out | cut -c1-140
tail -1 $D/frame3.out
grep -h -E 'CHECK FAIL|DEVICE FAIL|second origin' $D/frame3/finger-*.txt $D/frame3.out 2>/dev/null | cut -c1-200 | head -12
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
