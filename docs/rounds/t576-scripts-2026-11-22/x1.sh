#!/bin/bash
# Exploration for the six scripts (the owner, 2026-11-22: keep scripting): a picture after every action.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
D=docs/rounds/t576-scripts-2026-11-22
python3 -I tools/device/finger/flash/game-round.py enyo $D --games $D/x1-games.json --actshots --label x1 \
  --only motherload,happy-wheels-demo,red-ball-4-v3,wonderputt,desktop-tower-defense,alien-hominid
