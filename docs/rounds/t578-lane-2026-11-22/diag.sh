#!/bin/bash
# diag.sh SHELL N TEST...: N runs of each diagnosis script of suite/ in a shell, each with the lane's reading of the
# daemon's log: diag-<shell>-<test>-<n>.txt (the checks' lines with the second each step began, then lane.sh's)
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t578-lane-2026-11-22; sh=$1; N=$2; shift 2
for n in $(seq 1 $N); do for t in "$@"; do
  python3 -I tools/device/finger/finger-run.py --clock --no-end-check --suite $D/suite --shells $sh --only $t --round $D/diag-$sh-$t-$n > /dev/null 2>&1
  { grep -a "^CLOCK\|^CHECK\|^WAIT" $D/diag-$sh-$t-$n/finger-$sh-$t.txt | sed 's/content [0-9,-]*: //; s/, reads.*//'; bash build/webos-oe/dev-sh.sh -t 60 $D/lane.sh $sh; } > $D/diag-$sh-$t-$n.txt 2>&1
  echo "$t $n: $(grep -a -o 'changes [0-9]* ([0-9.]*/s)' $D/diag-$sh-$t-$n.txt | head -1) $(grep -a -o 'venddropped = [0-9]*' $D/diag-$sh-$t-$n.txt) $(grep -a '^LANE' $D/diag-$sh-$t-$n.txt | cut -c1-150)"
done; done
bash tools/device/close-usb-alert.sh 60
