#!/bin/bash
# T-584, probe 18 (2026-12-01): the shim with its cap's default at 80 ms pushed; then flash-sound-close (failed in the
# three shells in cap80v: the movie's stream still "open running" after a navigation away and a reload; it passed on
# 2026-11-17, before the shim) in Enyo twice as shipped and twice with the stream opened ahead switched off (its
# file), to tell which part of the shim keeps a stream.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
echo 'echo 0 > /media/internal/.jihad-flash-alsa-preopen; cat /media/internal/.jihad-flash-alsa-preopen' > $T/off.sh
echo 'rm -f /media/internal/.jihad-flash-alsa-preopen; ls /media/internal/.jihad-flash-alsa-preopen 2>&1 | tail -1' > $T/on.sh
printf "pactl list sink-inputs 2>/dev/null | grep -E 'Sink Input #|Corked|application.name|application.process.id|media.name' | tail -n 24\n" > $T/pa.sh
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe18-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe18-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe18-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
for v in shipped shipped preopen-off preopen-off; do
  [ $v = preopen-off ] && echo "  preopen file: $($DS -t 30 $T/off.sh 2>&1 | tail -1)"
  k=$((${k:-0}+1)); R=$D/probe18-$k-$v
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R --clock --only flash-sound-close > $R.out 2>&1
  echo "$v: $(grep -E '^\[enyo\].*: (pass|fail)' $R.out | sed 's/ — .*//' | cut -c1-80)"
  grep -h 'CHECK\|given\|opened ahead' $R/finger-enyo-flash-sound-close.txt | cut -c1-150 | sed 's/^/    /'
  grep -h 'jihad-alsa' $R/finger-enyo-flash-sound-close-daemon-tail.txt | tail -8 | cut -c1-150 | sed 's/^/    shim: /'
done
echo "  preopen file removed: $($DS -t 30 $T/on.sh 2>&1 | tail -1)"
echo "  sink inputs now:"; $DS -t 30 $T/pa.sh 2>&1 | grep -v '^novacom' | sed 's/^/    /'
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
