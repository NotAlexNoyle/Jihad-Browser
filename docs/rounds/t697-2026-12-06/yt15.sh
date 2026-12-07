#!/bin/bash
# T-697, yt15 (2026-12-07): the live stream's error (yt14: "Something went wrong" after a minute with the hardware
# decoder): three minutes with the hardware decoder (traced) and three in software, Enyo; the daemon's log kept whole.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t697-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
for v in hw sw; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/yt15-$v --clock --with internet --suite $D/suite12 --only yt-live-$v > $D/yt15-$v.out 2>&1
  echo "$v: $(grep -a -E '^\[enyo\].*: (pass|fail)' $D/yt15-$v.out | sed 's/ — .*//; s/^.*: //' | cut -c1-40) | $(grep -a 'probe m[012]\|probe after' $D/yt15-$v/finger-enyo-yt-live-$v.txt | cut -c3-120 | tr '\n' ' ')"
  printf "gzip -c /var/palm/jihad/enyo/daemon-gpu.log > /tmp/fl-yt15.gz\n" > $T/g.sh
  $DS -t 90 $T/g.sh > /dev/null 2>&1; novacom get file:///tmp/fl-yt15.gz > $D/yt15-$v-log.txt.gz < /dev/null 2>/dev/null
  echo "   $(zcat $D/yt15-$v-log.txt.gz 2>/dev/null | grep -a -c .) lines kept"
done
printf 'rm -f /tmp/fl-yt15.gz\n' > $T/rm.sh; $DS -t 20 $T/rm.sh > /dev/null 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
