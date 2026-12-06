#!/bin/bash
# T-584, probe 86 (2026-12-06): probe84's key after thirty quiet seconds came cold once (210 ms) and warm once (75).
# The engine's garbage collection is the candidate (probe36: a GC's unmarking, the JIT and first restyles in a cold
# tap's samples). The same script with every collection told (MOZ_GCTIMER=stderr), Mojo four times: each run's
# collections and its pen downs in the daemon log's own order, beside the first key's legs.
# Queued behind T-695's hw8.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
until grep -q '^exit' docs/rounds/t695-2026-12-05/hw8.log 2>/dev/null; do sleep 20; done
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
for k in 1 2 3 4; do
  R=$D/probe86-$k-mojo
  python3 -I -B tools/device/finger/finger-run.py --shells mojo --round $R --clock --suite $D/suite37 > $R.out 2>&1
  echo "== $k $(grep -E "^\[mojo\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  printf "grep -a '\\\\[jihad-frame\\\\]\\\\|off the main thread' /var/palm/jihad/mojo/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  python3 -I $D/legs.py $R/avsync-mojo-legs-keys-gc.json $R-frames.txt 1,2
  printf "grep -a -n 'GC(T+\\\\|^  Reason:\\\\|Total Time:\\\\|Max Pause:\\\\|a pen down on the movie\\\\|clickAt\\\\|CC(T+\\\\|plugin lane closed' /var/palm/jihad/mojo/daemon-gpu.log | cut -c1-150\n" > $T/gc.sh
  $DS -t 60 $T/gc.sh 2>&1 | grep -v '^novacom' > $R-gc.txt
  echo "   the collections and the pen downs, in the log's order:"
  grep -a 'GC(T+\|CC(T+\|Total Time\|a pen down on the movie\|clickAt' $R-gc.txt | sed 's/=====*//' | cut -c1-110 | head -30 | sed 's/^/     /'
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
