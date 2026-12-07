#!/bin/bash
# T-714, m16 (2026-12-07): links-guard-view once in Enyo with the daemon's whole log kept: m15 passed in Mochi and Mojo,
# and in Enyo the first handoff left the page at the top (the card's scroll 0): which line, "moved since" (and what the
# card sent, "after a load's start the card scrolled to"), or none.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
R=docs/rounds/t714-2026-12-06
DS="bash build/webos-oe/dev-sh.sh"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
printf 'wc -l < /var/log/messages > /tmp/fl-m16-mark\n' > $T/m.sh; $DS -t 20 $T/m.sh > /dev/null 2>&1
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R/m16 --clock --only links-guard-view > $R/m16.out 2>&1
grep -a -E '^\[enyo\].*: (pass|fail)' $R/m16.out | sed 's/ — .*//' | cut -c1-100
grep -h 'CHECK FAIL' $R/m16/finger-*.txt 2>/dev/null | cut -c1-160 | head -5
printf "L=\$(grep -a -n 'clickAt' /var/palm/jihad/enyo/daemon-gpu.log | head -1 | cut -d: -f1); [ -n \"\$L\" ] && tail -n +\$((L-50)) /var/palm/jihad/enyo/daemon-gpu.log | grep -a -v 'compositor thread\\\\|async scroll\\\\|tick period\\\\|painted shmid\\\\|paint pipeline\\\\|gap hist\\\\|partial=' | head -n 20000 | gzip > /tmp/fl-m16d.gz\nM=\$(cat /tmp/fl-m16-mark); tail -n +\$M /var/log/messages | grep -a 'jihad-browser\\\\|LunaSysMgr.*\\\\(touch\\\\|pen\\\\|gesture\\\\|card\\\\)' | grep -a -v 'zandavel\\\\|312-555' | head -n 6000 | gzip > /tmp/fl-m16s.gz\n" > $T/g.sh
$DS -t 90 $T/g.sh > /dev/null 2>&1
novacom get file:///tmp/fl-m16d.gz > $R/m16-daemon.txt.gz < /dev/null 2>/dev/null; novacom get file:///tmp/fl-m16s.gz > $R/m16-system.txt.gz < /dev/null 2>/dev/null
echo "   daemon $(zcat $R/m16-daemon.txt.gz 2>/dev/null | grep -a -c .) lines, system $(zcat $R/m16-system.txt.gz 2>/dev/null | grep -a -c .) lines"
printf 'rm -f /tmp/fl-m16d.gz /tmp/fl-m16s.gz /tmp/fl-m16-mark\n' > $T/rm.sh; $DS -t 20 $T/rm.sh > /dev/null 2>&1
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
