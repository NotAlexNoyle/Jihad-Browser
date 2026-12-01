#!/bin/bash
# T-584, probe 27 (2026-12-01): the core hold hardened at Codex's advice (the holder's record written before the rule
# is asked off and removed only after luna-send has asked it on; the record a lease renewed every 30 s; core 1 left
# alone when it is taken off line again and again with the rule off). The daemon pushed. suite18 (a still movie takes
# no hold, a closed card lets go) in the three shells; the Spark clip twice and H.264 once in Enyo with cpuwatch; the
# records on the device after each; the lane's, the sound's and the sync scripts in the three shells.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
v() { grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' "$1" | sed 's/ — .*//' | cut -c1-110; }
T=$(mktemp -d)
restore() { printf 'echo "records: $(ls /tmp/jihad-core-hold.* 2>/dev/null | tr "\\n" " ")"; luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
printf 'echo "records: [$(ls /tmp/jihad-core-hold.* 2>/dev/null | tr "\\n" " ")]"\n' > $T/rec.sh
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe27-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe27-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe27-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe27-hold --clock --suite $D/suite18 > $D/probe27-hold.out 2>&1; v $D/probe27-hold.out
echo "  $($DS -t 20 $T/rec.sh 2>&1 | grep -v '^novacom' | tail -1)"
k=0
for id in gap-spark gap-h264 gap-spark; do
  k=$((k+1)); R=$D/probe27-$k-$id
  printf 'nohup /tmp/fl-cpuwatch 130 /tmp/fl-cpuwatch-p27-%s.log > /dev/null 2>&1 < /dev/null &\necho started\n' $k > $T/cw.sh
  $DS -t 20 $T/cw.sh >/dev/null 2>&1
  python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $R --clock --suite $D/suite17 --only $id > $R.out 2>&1
  echo "$(grep -E '^\[enyo\].*: (pass|fail)' $R.out | sed 's/ — .*//' | cut -c1-80)"
  novacom get file:///tmp/fl-cpuwatch-p27-$k.log > $R-cpu.txt < /dev/null 2>/dev/null
  python3 -I - $R/avsync-enyo-$id.json $R-cpu.txt <<'PY'
import json,sys,re
j=json.load(open(sys.argv[1])); ev=j['events']
print('  offsets:', ' '.join(('-' if e.get('offset') is None else '%.0f' % e['offset']) for e in ev))
if ev:
    t0=ev[0]['picture']; t1=ev[-1]['picture']
    offs=[int(m.group(2)) for m in (re.search(r'cpu1 online (\d) at (\d+)', l) for l in open(sys.argv[2])) if m and m.group(1)=='0']
    print('  core 1 off line %d times inside the movie (%.0f s), %d in the watch' % (len([t for t in offs if t0<=t<=t1]), (t1-t0)/1000, len(offs)))
PY
  echo "  $($DS -t 20 $T/rec.sh 2>&1 | grep -v '^novacom' | tail -1)"
done
printf 'rm -f /tmp/fl-cpuwatch-p27-*.log\n' > $T/rm.sh; $DS -t 20 $T/rm.sh >/dev/null 2>&1
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe27-reg --clock \
  --only flash-lane,flash-lane-beside,flash-sound-close,flash-sound,flash-sync-app-keys,flash-sync-app-piano,flash-background-card,flash-two-cards > $D/probe27-reg.out 2>&1; v $D/probe27-reg.out
grep -E 'DEVICE FAIL|^report:' $D/probe27-reg.out | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
