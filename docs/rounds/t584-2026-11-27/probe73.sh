#!/bin/bash
# T-584, probe 73 (2026-12-05): the gate's stream time by the hand-ins' floor (a start's chunks, a resume's rule, a
# seek read from the hand-ins), and a component's first pictures waiting for its sound stream (1.5 s at most): do the
# chunks of silence more still come? The clip plain, three shells four times; then the pause, resume and seek script.
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/docs/rounds/t584-2026-11-27
FORSOUND=1500 EXTRA=8 bash gate-round2.sh probe73 440 55 "mochi enyo mojo mochi enyo mojo mochi enyo mojo mochi enyo mojo" push > probe73a.log 2>&1
FORSOUND=1500 EXTRA=8 SUITE=suite30 ID=h264-gate-pause-seek bash gate-round2.sh probe73p 440 55 "mochi enyo mojo" > probe73p.log 2>&1
echo "exit 0"
