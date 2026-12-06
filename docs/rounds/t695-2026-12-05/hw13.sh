#!/bin/bash
# T-695/T-697/T-707..T-710, hw13 (2026-12-06): the morning's work on the device. The adapter built with the PDK's gcc
# (T-707's hold fields; it ships with the daemon from here), the engine and daemon, the adapter, and every shell's
# changed card JS pushed. Then: full screen again in the three shells (the clip looped); the 480-row play at the page's
# zoom 0.78 and at zoom 1 (?vp=1), each by the GPU's way and the CPU's, the frame pipeline's own lines kept whole
# (hw7's lines) for the analysis of what paces the band frames; the image hold menu's scripts in the three shells
# (the hold menus changed for T-708..T-710 and kept out of a Persona's colours). Queued behind hw12.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t695-2026-12-05
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' $D/hw12.log 2>/dev/null; do sleep 20; done
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
build/webos-oe/build-adapter-pdk.sh enyo mochi mojo > $D/hw13-adapter-build.log 2>&1; r=$?; echo "$(date '+%F %T') adapter build: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/make-device-bundle.sh > $D/hw13-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/hw13-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/hw13-push.log | cut -c1-120)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-adapter.sh enyo mochi mojo > $D/hw13-adapter-push.log 2>&1; r=$?; echo "$(date '+%F %T') adapter push: exit $r $(grep -a 'impl\|FAILED' $D/hw13-adapter-push.log | tr '\n' ' ' | cut -c1-200)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
for V in "enyo source/Browser.js source/BrowserApp.js source/BrowserContextMenu.js source/JihadToast.js source/JihadWebView.js css/browser.css" "mochi source/JihadBrowser.js source/JihadBrowser.css source/JihadToast.js source/JihadWebView.js" "mojo app/assistants/main-assistant.js app/models/jihad-toast.js stylesheets/jihad-browser.css"; do
  build/webos-oe/push-card-js.sh $V > $D/hw13-card-${V%% *}.log 2>&1; r=$?
  echo "$(date '+%F %T') card JS ${V%% *}: exit $r $(grep -a 'PASS\|FAIL' $D/hw13-card-${V%% *}.log | tail -1 | cut -c1-100)"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
run() {  # SHELL SUITE ID
  R=$D/hw13-$1-$3
  python3 -I -B tools/device/finger/finger-run.py --shells $1 --round $D/hw13 --clock --merge --suite $2 --only $3 > $R.out 2>&1
  echo "== $(grep -E "^\[$1\].*: (pass|fail|known|limit)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  grep -hE 'CHECK FAIL' $D/hw13/finger-$1-$3.txt 2>/dev/null | cut -c1-200
  grep -a -o 'frames=[0-9/]* first=[0-9]*ms' $D/hw13/finger-$1-$3.txt 2>/dev/null | tail -1 | sed 's/^/   /'
}
for SH in enyo mochi mojo; do run $SH $D/suite7 hw-fullscreen; done
for id in hw-play-480-high-cpu hw-play-480-vp-cpu hw-play-480-vp; do
  run enyo $D/suite8 $id
  printf "grep -a 'jihad-gpu\\\\]\\\\|jihad-tl\\\\]\\\\|jihad-bs\\\\] plugin\\\\|publish' /var/palm/jihad/enyo/daemon-gpu.log | tail -n 30000 | gzip -c > /tmp/fl-hw13.gz\n" > $T/g.sh
  $DS -t 90 $T/g.sh > /dev/null 2>&1; novacom get file:///tmp/fl-hw13.gz > $D/hw13-$id-gpu.txt.gz < /dev/null 2>/dev/null
  echo "   $(zcat $D/hw13-$id-gpu.txt.gz 2>/dev/null | grep -c .) pipeline lines kept"
done
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/hw13-menus --clock --only image-menu-linked,image-menu-page-hold,image-menu-persona,image-menu-copy > $D/hw13-menus.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/hw13-menus.out | sed 's/ — .*//' | cut -c1-110
grep -h 'CHECK FAIL' $D/hw13-menus/finger-*.txt 2>/dev/null | cut -c1-200
printf 'rm -f /tmp/fl-hw13.gz\n' > $T/rm.sh; $DS -t 20 $T/rm.sh > /dev/null 2>&1
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
