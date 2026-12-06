#!/bin/bash
# T-695 / T-696, hw8 (2026-12-06): the daemon without the activation ahead, the platform's prefs with the sink's lead
# (125 ms), pushed whole. Then: the video as a part of its page (suite4, hardware against software, kept pages
# compared), the fallback scripts as rewritten and the sync clip on the default lead, on Enyo; and Mochi and Mojo for
# the first time: pictures (360 main against software), Media Source with a change of size, the timed steps, the
# sound, the give-back at a pause and behind a card, two videos, a failed open, the page.
# Queued behind hw7.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' $D/hw7.log 2>/dev/null; do sleep 20; done
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
build/webos-oe/make-device-bundle.sh > $D/hw8-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/hw8-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/hw8-push.log | cut -c1-120)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
run() {  # SHELL SUITE ID
  R=$D/hw8-$1-$3
  python3 -I -B tools/device/finger/finger-run.py --shells $1 --round $D/hw8 --clock --merge --suite $D/$2 --only $3 > $R.out 2>&1
  echo "== $(grep -E "^\[$1\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  grep -hE 'CHECK FAIL' $D/hw8/finger-$1-$3.txt 2>/dev/null | cut -c1-220
  echo "   $(grep -a -o 'frames=[0-9/]* first=[0-9]*ms' $D/hw8/finger-$1-$3.txt 2>/dev/null | tail -1) $(grep -a -o 'stall=[0-9]* [a-z]*' $D/hw8/finger-$1-$3.txt 2>/dev/null | tail -1) $(grep -a -o 'tm [a-z]*=[0-9a-z]* [a-z]*' $D/hw8/finger-$1-$3.txt 2>/dev/null | sort -u | tr '\n' ';')"
  printf "grep -a 'jihad-omx\\\\]' /var/palm/jihad/$1/daemon-gpu.log | grep -v 'the gate' | head -90\n" > $T/l.sh
  $DS -t 60 $T/l.sh 2>&1 | grep -v '^novacom' > $R-omx.txt
  grep -a 'fallback:\|give back\|close:\|not taken\|FAILED\|GIVEN\|left behind\|open: executing' $R-omx.txt | sed 's/.*jihad-omx\] //' | cut -c1-150 | head -8 | sed 's/^/   /'
}
sync() { grep -h -o "| $1 | $2[^|]*| \*\*[a-z]*\*\* |[^|]*| CHECK [^|]*" $D/hw8/finger-report.md | tail -1 | cut -c1-230; }
run enyo suite4 hw-page; run enyo suite4 sw-page; python3 -I $D/hw-page-compare.py $D/hw8 enyo
for id in fb-open-fail fb-open-hang fb-error fb-no-picture; do run enyo suite3 $id; done
run enyo suite2 hw-sync; sync enyo hw-sync
for SH in mochi mojo; do
  run $SH suite hw-360-main; run $SH suite sw-360-main
  run $SH suite2 hw-mse-switch; run $SH suite2 hw-steps; run $SH suite2 hw-sync; sync $SH hw-sync
  for id in gb-pause gb-behind two-videos fb-open-fail; do run $SH suite3 $id; done
  run $SH suite4 hw-page; run $SH suite4 sw-page; python3 -I $D/hw-page-compare.py $D/hw8 $SH
done
python3 -I $D/hw-compare.py $D/hw8
printf 'dmesg | grep -i "vid_dec_release\\|STOP_DONE" | tail -4; echo "arena lost: $(dmesg | grep -c "arena is not initialized")"\n' > $T/k.sh
$DS -t 30 $T/k.sh 2>&1 | grep -v '^novacom' | cut -c1-200
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
