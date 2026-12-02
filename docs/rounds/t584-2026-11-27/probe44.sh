#!/bin/bash
# T-584, probe 44 (2026-12-01): THE LANE'S FRAMES OFF THE MAIN THREAD (engine 0144: the link thread notes each JihadShow,
# the surface table, the pairing by seqno; the daemon's laneOffMainStep on the express thread). After probe43 (waited
# for). The engine and daemon pushed; the keys with JIHAD_PLUGIN_LANE_OFFMAIN_MS=15 and every stage stamped, once in each
# shell (legs.py: the first taps against the later ones; the off-main lines), and once in Mochi without it (A/B).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
until grep -q "the round's end" $D/probe43.log 2>/dev/null; do sleep 10; done
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
build/webos-oe/make-device-bundle.sh > $D/probe44-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/probe44-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/probe44-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
run() {   # SHELL SUITE ID TAG
  local R=$D/probe44-$4
  python3 -I -B tools/device/finger/finger-run.py --shells $1 --round $R --clock --suite $D/$2 > $R.out 2>&1
  echo "$(grep -E "^\[$1\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  printf "grep -a '\\\\[jihad-frame\\\\]\\\\|off the main thread\\\\|FATAL\\\\|plugin lane closed' /var/palm/jihad/$1/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  echo "  $(grep -c 'pen down' $R-frames.txt) pen downs; $(grep -c 'publish (off the main thread)' $R-frames.txt) publishes off the main thread; $(grep -c FATAL $R-frames.txt) FATAL"
  grep 'plugin lane: a frame off the main thread' $R-frames.txt | tail -1 | cut -c1-200
  python3 -I $D/legs.py $R/avsync-$1-$3.json $R-frames.txt 1,2,3,6
}
run mochi suite25 off-keys mochi-on
run mojo suite25 off-keys mojo-on
run enyo suite25 off-keys enyo-on
run mochi suite24 legs-keys mochi-off
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
