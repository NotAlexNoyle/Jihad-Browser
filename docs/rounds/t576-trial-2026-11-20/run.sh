#!/bin/bash
# T-576 trials after the headroom round: Motherload's splash stall (kernel keyboard up against down, Mochi), the start
# steps and windows of Age of War, Alien Hominid, Wonderputt (Enyo), and where Mojo's 13 % goes (Bubble Tanks 2, --threads,
# Enyo against Mojo).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
T=docs/rounds/t576-trial-2026-11-20; mkdir -p $T
F=tools/device/finger/suite/fixtures/kernel-kbd.sh
GR="python3 -I tools/device/finger/flash/game-round.py"
echo "== $(date) motherload, no kernel keyboard"
for k in 1 2 3; do $GR mochi $T --only motherload --seconds 20 --label ml-plain-$k; done
echo "== $(date) kernel keyboard up"; bash $F up enyo
for k in 1 2 3; do JIHAD_KERNEL_KEYS=1 $GR mochi $T --only motherload --seconds 20 --label ml-kbd-$k; done
echo "== $(date) kernel keyboard down"; bash $F down enyo
echo "== $(date) steps"
$GR enyo $T --only age-of-war,alien-hominid,wonderputt --steps --winshots --label steps
echo "== $(date) threads"
for sh in enyo mojo; do $GR $sh $T --only bubble-tanks-2 --threads --label thr-$sh; done
echo "== $(date) done"
bash tools/device/close-usb-alert.sh 60
