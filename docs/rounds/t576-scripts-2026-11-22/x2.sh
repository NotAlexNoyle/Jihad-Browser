#!/bin/bash
# The six scripts' second form, from x1's pictures: a picture after every action again.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-scripts-2026-11-22
python3 -I tools/device/finger/flash/game-round.py enyo $D --games $D/x2-games.json --actshots --label x2 \
  --only motherload,happy-wheels-demo,red-ball-4-v3,wonderputt,desktop-tower-defense,alien-hominid
