#!/bin/bash
# T-584, probe 71 (2026-12-05): the build with the start's silence read from the pictures' waits and the written clock
# begun anew after a gap. First the clip plain, three shells three times (the corrector's word in each run, the
# onsets beside it); then the pause, resume and seek script (suite30, the events the white flashes), three shells.
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/docs/rounds/t584-2026-11-27
EXTRA=8 bash gate-round2.sh probe71 440 55 "mochi enyo mojo mochi enyo mojo mochi enyo mojo" push > probe71a.log 2>&1
EXTRA=8 SUITE=suite30 ID=h264-gate-pause-seek bash gate-round2.sh probe71p 440 55 "mochi enyo mojo" > probe71p.log 2>&1
echo "exit 0"
