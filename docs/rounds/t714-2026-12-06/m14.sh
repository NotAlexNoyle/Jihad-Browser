#!/bin/bash
# T-714, m14 (2026-12-07): links-guard-view once in Enyo with the daemon's whole log and the card's own lines of the
# system log kept: m12 and m13's tap on the Phone link, after the Email app's return and a drag, reached no clickAt in
# the three shells, the link under the tap (m11, with a slower start to the drag, it did).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/t714-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
printf 'wc -l < /var/log/messages > /tmp/fl-m14-mark\n' > $T/m.sh; $DS -t 20 $T/m.sh > /dev/null 2>&1
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R/m14 --clock --only links-guard-view > $R/m14.out 2>&1
grep -a -E '^\[enyo\].*: (pass|fail)' $R/m14.out | sed 's/ — .*//' | cut -c1-100
grep -h 'CHECK FAIL' $R/m14/finger-*.txt 2>/dev/null | cut -c1-160 | head -5
printf "L=\$(grep -a -n 'clickAt' /var/palm/jihad/enyo/daemon-gpu.log | head -1 | cut -d: -f1); [ -n \"\$L\" ] && tail -n +\$((L-50)) /var/palm/jihad/enyo/daemon-gpu.log | grep -a -v 'compositor thread\\\\|async scroll\\\\|tick period\\\\|painted shmid\\\\|paint pipeline\\\\|gap hist\\\\|partial=' | head -n 20000 | gzip > /tmp/fl-m14d.gz\nM=\$(cat /tmp/fl-m14-mark); tail -n +\$M /var/log/messages | grep -a 'jihad-browser\\\\|LunaSysMgr.*\\\\(touch\\\\|pen\\\\|gesture\\\\|card\\\\)' | grep -a -v 'zandavel\\\\|312-555' | head -n 6000 | gzip > /tmp/fl-m14s.gz\n" > $T/g.sh
$DS -t 90 $T/g.sh > /dev/null 2>&1
novacom get file:///tmp/fl-m14d.gz > $R/m14-daemon.txt.gz < /dev/null 2>/dev/null; novacom get file:///tmp/fl-m14s.gz > $R/m14-system.txt.gz < /dev/null 2>/dev/null
echo "   daemon $(zcat $R/m14-daemon.txt.gz 2>/dev/null | grep -a -c .) lines, system $(zcat $R/m14-system.txt.gz 2>/dev/null | grep -a -c .) lines"
printf 'rm -f /tmp/fl-m14d.gz /tmp/fl-m14s.gz /tmp/fl-m14-mark\n' > $T/rm.sh; $DS -t 20 $T/rm.sh > /dev/null 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
