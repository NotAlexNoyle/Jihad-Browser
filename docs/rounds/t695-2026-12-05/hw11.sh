#!/bin/bash
# T-695 / T-697, hw11 (2026-12-06): the engine with a page's full screen in the card's view (0149) and the CPU band
# compositor's video leaf (0150, behind JIHAD_GPU_CPU_VIDEO), each after its review's fixes; the shells that hide their
# bars for a page's full screen. Pushed whole: the engine and daemon, then each shell's card JS (push-card-js.sh). Then:
# full screen in the three shells, hardware and software (suite7); on Enyo the straight plays at 360, 480 and 720 rows
# with the video leaf and without it, interleaved, the daemon's "cpu bands" lines kept; the paused pictures on the
# screen by the GPU and by the CPU, compared (suite8). Waits for hw10 and for the go file (the reviews' fixes built).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' $D/hw10.log 2>/dev/null && [ -f /tmp/claude-1000/s/261093294550/scratchpad/hw11.go ]; do sleep 20; done
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
build/webos-oe/make-device-bundle.sh > $D/hw11-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/hw11-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/hw11-push.log | cut -c1-120)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
for V in "enyo source/Browser.js source/BrowserApp.js css/browser.css" "mochi source/JihadBrowser.js source/JihadBrowser.css" "mojo app/assistants/main-assistant.js stylesheets/jihad-browser.css"; do
  build/webos-oe/push-card-js.sh $V > $D/hw11-card-${V%% *}.log 2>&1; r=$?
  echo "$(date '+%F %T') card JS ${V%% *}: exit $r $(grep -a 'PASS\|FAIL' $D/hw11-card-${V%% *}.log | tail -1 | cut -c1-100)"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
run() {  # SHELL SUITE ID
  R=$D/hw11-$1-$3
  python3 -I -B tools/device/finger/finger-run.py --shells $1 --round $D/hw11 --clock --merge --suite $D/$2 --only $3 > $R.out 2>&1
  echo "== $(grep -E "^\[$1\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  grep -hE 'CHECK FAIL' $D/hw11/finger-$1-$3.txt 2>/dev/null | cut -c1-200
  echo "   $(grep -a -o 'frames=[0-9/]* first=[0-9]*ms' $D/hw11/finger-$1-$3.txt 2>/dev/null | tail -1) $(grep -a -o 'stall=[0-9]* [a-z]*' $D/hw11/finger-$1-$3.txt 2>/dev/null | tail -1)"
  printf "grep -a 'cpu bands:\\\\|cpu video leaf\\\\|full screen\\\\|page-fullscreen\\\\|band frame' /var/palm/jihad/$1/daemon-gpu.log | tail -n 6\n" > $T/l.sh
  $DS -t 60 $T/l.sh 2>&1 | grep -v '^novacom' | cut -c1-230 | sed 's/^/   /'
}
for SH in enyo mochi mojo; do
  run $SH suite7 hw-fullscreen; run $SH suite7 sw-fullscreen; run $SH suite7 hw-fullscreen-pinched
  printf "grep -a 'T-695' /var/log/messages | tail -n 8\n" > $T/s.sh
  $DS -t 30 $T/s.sh 2>&1 | grep -v '^novacom' | sed 's/.*\[T-695\]/   [T-695]/' | cut -c1-170
done
python3 -I $D/hw-page-compare.py $D/hw11 '*' -hw-fullscreen- -sw-fullscreen-
for c in 480-high 360-main 720-high; do run enyo suite2 hw-play-$c; run enyo suite8 hw-play-$c-cpu; done
run enyo suite2 sw-play-480-high; run enyo suite8 sw-play-480-high-cpu
run enyo suite8 hw-shot-gpu; run enyo suite8 hw-shot-cpu
python3 -I $D/hw-page-compare.py $D/hw11 enyo -hw-shot-cpu- -hw-shot-gpu-
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
