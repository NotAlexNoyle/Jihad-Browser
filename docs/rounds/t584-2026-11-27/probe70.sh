#!/bin/bash
# T-584, probe 70 (2026-12-05): queued behind probe69. The gate across a pause, a resume and a seek (suite30), the
# sound recorded: Mochi, Enyo, Mojo. The build with the resume's rule and the seek's stand-aside pushed first.
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/docs/rounds/t584-2026-11-27
until grep -q '^exit' probe69.log 2>/dev/null; do sleep 15; done
HOLD=${HOLD70:-0} EXTRA=8 SUITE=suite30 ID=h264-gate-pause-seek exec bash gate-round2.sh probe70 440 55 "mochi enyo mojo" push
