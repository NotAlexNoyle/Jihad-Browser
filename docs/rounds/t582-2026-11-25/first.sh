#!/bin/bash
# T-582 on the device, the first steps (2026-11-25 03:25): a keys game with its hardware-keyboard script through the
# runner (the fixture up once for it), the smoke subset on Enyo with its time, and what the shell's disk cache holds
# of the corpus after them.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t582-2026-11-25
FR="python3 -I -B tools/device/finger/finger-run.py"
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "battery: $(bash build/webos-oe/dev-sh.sh -t 20 tools/device/battery.sh 2>&1 | tail -1)"
t0=$(date +%s)
$FR --shells enyo --round $D/keys --clock --only flash-title-bloxorz,flash-title-bloxorz-hw > $D/keys.out 2>&1; tail -1 $D/keys.out
echo "the keys game's two scripts: $(( $(date +%s) - t0 )) s"
t0=$(date +%s)
$FR --shells enyo --round $D/smoke --clock --smoke > $D/smoke.out 2>&1; tail -1 $D/smoke.out
echo "the smoke subset on Enyo: $(( $(date +%s) - t0 )) s"
python3 -I -B -c "
import json
for d in ('keys','smoke'):
    for t in json.load(open('$D/'+d+'/finger-report.json'))['tests']:
        print(d, t['id'], t['verdict'], t['seconds'], 's', (t.get('note') or '')[:80])
        for l in t['checks']:
            if l.startswith('CHECK FAIL') or (t['id'].startswith('flash-title') and ('rate' in l or 'baseline' in l)): print('   ', l[:200])"
cat > /tmp/claude-1000/-home-notalexnoyle-eclipse-workspace-Jihad/432ebdfd-41a2-4cee-9727-e7c0fd36d262/scratchpad/cache-look.sh <<'XEOF'
P=/media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser
echo "profile: $(ls $P/profile 2>/dev/null | tr '\n' ' ' | cut -c1-300)"
for d in $P/profile/cache2 $P/profile/Cache $P/cache /var/palm/jihad/enyo/cache; do [ -d $d ] && echo "$d: $(du -sk $d | cut -f1) kB, $(find $d -type f | wc -l) files"; done
grep -rl '8097/title\|8097/game\|bloxorz\|crimson' $P/profile/cache2 2>/dev/null | head -5
find $P -newer /tmp/finger -size +200k -type f 2>/dev/null | head -12
XEOF
bash build/webos-oe/dev-sh.sh -t 60 /tmp/claude-1000/-home-notalexnoyle-eclipse-workspace-Jihad/432ebdfd-41a2-4cee-9727-e7c0fd36d262/scratchpad/cache-look.sh 2>&1 | tail -16 | cut -c1-220
echo "battery: $(bash build/webos-oe/dev-sh.sh -t 20 tools/device/battery.sh 2>&1 | tail -1)"
bash tools/device/close-usb-alert.sh 60 | tail -1
