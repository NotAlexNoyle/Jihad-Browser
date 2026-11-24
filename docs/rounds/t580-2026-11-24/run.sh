#!/bin/bash
# T-580, R10's first criterion: the suite's three flash-life-cycles-* scripts (twenty cycles of away, back, reload,
# card closed and a new card, on the tone movie, the instrumented movie and a game), never yet run to their end.
# Enyo first, with the clock; the other shells once Enyo's runs are read (run2.sh).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t580-2026-11-24/enyo
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D --clock --only flash-life-cycles-tone,flash-life-cycles-instr,flash-life-cycles-game > $D.out 2>&1
tail -1 $D.out
grep -a 'FAIL\|CHECKS\|rss' $D/finger-enyo-flash-life-cycles-*.txt | sed "s#$D/finger-enyo-flash-life-##" | cut -c1-220 | head -40
bash tools/device/close-usb-alert.sh 60
echo "exit $?"
