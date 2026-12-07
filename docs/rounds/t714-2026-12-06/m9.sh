#!/bin/bash
# T-714, m9 (2026-12-07): links-guard-view once in Enyo with the daemon's whole log kept (m8: the redirect's handoff left
# the page at the top and neither "view put back" nor "moved since" was logged: the restore never ran), then
# links-guard-rate once with its log (m8: no "a tel: address dropped" line at its line 68 in the three shells).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/t714-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
echo "$(date '+%F %T') start $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
for id in links-guard-view links-guard-rate; do
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R/m9 --clock --only $id > $R/m9-$id.out 2>&1
  grep -a -E '^\[enyo\].*: (pass|fail)' $R/m9-$id.out | sed 's/ — .*//' | cut -c1-100
  printf "L=\$(grep -a -n 'clickAt' /var/palm/jihad/enyo/daemon-gpu.log | head -1 | cut -d: -f1); [ -n \"\$L\" ] && tail -n +\$((L-50)) /var/palm/jihad/enyo/daemon-gpu.log | grep -a -v 'compositor thread\\\\|async scroll\\\\|tick period' | head -n 20000 | gzip > /tmp/fl-m9.gz\n" > $T/g.sh
  $DS -t 90 $T/g.sh > /dev/null 2>&1; novacom get file:///tmp/fl-m9.gz > $R/m9-$id-log.txt.gz < /dev/null 2>/dev/null
  echo "   $(zcat $R/m9-$id-log.txt.gz 2>/dev/null | grep -a -c .) lines kept"
done
printf 'rm -f /tmp/fl-m9.gz\n' > $T/rm.sh; $DS -t 20 $T/rm.sh > /dev/null 2>&1
echo "$(date '+%F %T') ended $($DS -t 30 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
