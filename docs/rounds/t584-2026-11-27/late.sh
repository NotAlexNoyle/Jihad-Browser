#!/bin/bash
# T-584 (2026-11-30): the late single pictures, each against its cause. Enyo; suite8's four scripts (the Spark and the
# H.264 clip, as shipped and with the lane's beat put off), twice over; after each run the daemon's stamped lines are
# read from the device and late-read.py pairs them with the events outside the bar.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
SH=${1:-enyo}
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
printf "grep -a -E 'long tick|plugin lane (closed|open)|lane: the next|GC\\\\(|CC\\\\(|plugin lane: not open' /var/palm/jihad/$SH/daemon-gpu.log | tail -n 150\n" > $T/lines.sh
echo "$(date '+%F %T') begun ($SH) $(bat)"
build/webos-oe/make-device-bundle.sh > $D/late-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only $SH > $D/late-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push ($SH): exit $r $(tail -1 $D/late-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
for k in 1 2; do
  for id in late-spark-a late-spark-b late-h264-a late-h264-b; do
    R=$D/late-$SH-$k-$id
    python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite8 --only $id > $R.out 2>&1
    echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-90)"
    $DS -t 40 $T/lines.sh 2>&1 | grep -v '^novacom' > $R-lines.txt
    python3 -I $D/late-read.py $R/avsync-$SH-$id.json $R-lines.txt 2>&1 | cut -c1-330
    echo "  collections logged: $(grep -c 'GC(\|CC(' $R-lines.txt)"
  done
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
