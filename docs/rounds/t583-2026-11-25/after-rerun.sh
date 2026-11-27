#!/bin/bash
# T-583 after rerun-a (2026-11-27): the stored baseline made from this round's minutes, every game begun new, the five
# rewritten plays' minutes taken from rerun-a (their whole-round minutes were the old plays'); then every script that
# failed in the whole round once more in the three shells, merged into whole/; then the table. The baseline is made
# BEFORE the reruns, which are read against it. Detached; waits for rerun-a.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t583-2026-11-25
until grep -q '^exit' $D/rerun-a.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun: $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
rm -rf $D/base; mkdir -p $D/base/corpus
python3 -I - <<'PY'
import json, os
D = "docs/rounds/t583-2026-11-25"
CHANGED = {"papas-burgeria", "gemcraft", "achievement-unlocked", "paper-airplane"}
for f in sorted(os.listdir(D + "/whole/corpus")):
    w = json.load(open(D + "/whole/corpus/" + f)); r = D + "/rerun-a/corpus/" + f
    a = json.load(open(r)) if os.path.exists(r) else {}
    for k in CHANGED:
        if k in w: del w[k]
        if k in a: w[k] = a[k]
    json.dump(w, open(D + "/base/corpus/" + f, "w"), indent=1)
    print(f, len(w), "titles;", "from rerun-a:", sorted(k for k in CHANGED if k in a))
PY
cp tools/host/flash-baseline.json $D/base/flash-baseline.before.json
python3 -I tools/host/flash-baseline.py --from $D/base/corpus 2>&1 | tail -3
FR="python3 -I -B tools/device/finger/finger-run.py"
$FR --shells enyo,mochi,mojo --round $D/whole --merge --clock --with internet --only flash-title-papas-burgeria,flash-title-gemcraft,flash-title-achievement-unlocked,flash-title-achievement-unlocked-hw,flash-title-paper-airplane,flash-title-effing-meteors,flash-title-raft-wars,flash-title-indestructo-copter,flash-title-alien-hominid-hw,flash-title-happy-wheels-demo-hw,flash-title-red-ball-4-v3,flash-video-cartoon-end-of-the-world > $D/rerun-b.out 2>&1; tail -1 $D/rerun-b.out
python3 -I tools/host/flash-table.py $D/whole 2>&1 | tail -2
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended: $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
echo "exit 0"
