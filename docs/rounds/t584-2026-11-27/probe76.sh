#!/bin/bash
# T-584, probe 76 (2026-12-05): the pictures' gate on the sync clip's three variants (reordered pictures with AAC
# sound; 30 pictures a second; 1280x720), each in the three shells, the traces on. Queued behind T-717's proof.
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/docs/rounds/t584-2026-11-27
until grep -q '^exit' ../t717-2026-12-05/prove.log 2>/dev/null; do sleep 15; done
for v in main 30 720; do
  EXTRA=8 SUITE=suite31-$v ID=h264-sync-$v bash gate-round2.sh probe76-$v 440 55 "mochi enyo mojo" > probe76-$v.log 2>&1
done
echo "exit 0"
