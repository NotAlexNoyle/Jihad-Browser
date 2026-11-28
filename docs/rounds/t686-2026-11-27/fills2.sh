#!/bin/bash
# After fills.sh (Enyo: site-logins-late and -pwonly passed; two failures, each read in its daemon tail and fixed):
#  - site-forms-offer-close 53: the keyboard put down left no "the list closed" line: the resize took the list away to
#    draw it again, and the daemon's own "keyboard" close then found none. A view only taller (the keyboard going down)
#    now closes the list; a close while a redraw waits is logged as the list's;
#  - site-logins-several 43: the pick from the list also counted as a press on the page, started ScriptLogins' watch,
#    which read the login the pick replaced and noted its use after the pick's; a tap on the list is a pick only now.
# And T-687's image-menu-daemon 50/51 (docs/rounds/t687-2026-11-27/runs2: no paste event, no <img>): a contentEditable
# focused by a script has no caret in it (EditorBase::InitializeSelection places one only in design mode), so the paste
# went where the selection stood; the daemon now puts the caret at the focused editor's end first (built 8:00 AM).
# And image-menu-wallpaper (cavekit-image-menu.md R5): Set Wallpaper with a real photograph in the three shells (the
# owner, 2026-11-28), the wallpaper fixture putting the device's own back (19.jpg; restored by hand at 8:26 AM after a
# probe's tap set a test picture), finger-run's guard checking it at the run's end.
# The daemon (8:13: the paste caret, the ALSA shim's lead) and the bundle (8:13) pushed first.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
bat() { bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun battery: $(bat)"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/push-fills2.log 2>&1; echo "$(date '+%F %T') push: exit $? $(tail -1 $D/push-fills2.log | cut -c1-160)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/fills2 --clock \
  --only site-forms-offer-close,site-logins-several,image-menu-daemon,site-logins-late,site-logins-pwonly,image-menu-wallpaper > $D/fills2.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\]' $D/fills2.out | cut -c1-120; tail -1 $D/fills2.out
grep -h -E 'CHECK FAIL' $D/fills2/finger-*.txt 2>/dev/null | cut -c1-200
grep -h -E 'paste: ' $D/fills2/finger-*-daemon-tail.txt 2>/dev/null | cut -c1-200 | sort | uniq -c
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended battery: $(bat)"
echo "exit 0"
