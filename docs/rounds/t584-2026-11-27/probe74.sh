#!/bin/bash
# T-584, probe 74 (2026-12-05): the gate with the stream time as it is now built (a start's usual chunks, a resume's
# rule, the hand-ins' floor read slowly; no wait at the start, no pictures kept for the sound). The clip plain, three
# shells three times; then the pause, resume and seek script in the three shells.
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/docs/rounds/t584-2026-11-27
EXTRA=8 bash gate-round2.sh probe74 440 55 "mochi enyo mojo mochi enyo mojo mochi enyo mojo" push > probe74a.log 2>&1
EXTRA=8 SUITE=suite30 ID=h264-gate-pause-seek bash gate-round2.sh probe74p 440 55 "mochi enyo mojo" > probe74p.log 2>&1
echo "exit 0"
