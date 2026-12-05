#!/bin/bash
# T-584, probe 75 (2026-12-05): the gate after the review's fixes (a queue a component, a picture held as without the
# gate where there is no stream time, too few buffers not gated, the far run, the resume's count checked against its
# stream, the stream's last buffer in its place). The clip plain, three shells twice; the pause, resume and seek script.
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/docs/rounds/t584-2026-11-27
EXTRA=8 bash gate-round2.sh probe75 440 55 "mochi enyo mojo mochi enyo mojo" push > probe75a.log 2>&1
EXTRA=8 SUITE=suite30 ID=h264-gate-pause-seek bash gate-round2.sh probe75p 440 55 "mochi enyo mojo" > probe75p.log 2>&1
echo "exit 0"
