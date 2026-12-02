#!/bin/bash
# T-584, probe 40 (2026-12-01): a composite within 600 ms of a pen down on the movie looked into for a second (probe31 to
# probe38: every first tap shut the lane, "a composite nothing painted explains", the engine telling of the paint 200-500
# ms on). The daemon pushed. The keys once in each shell (the first press's lane closes), the keys' and the piano's sync
# scripts, the lane's scripts (a change beside the movie still shown).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t584-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
v() { grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' "$1" | sed 's/ — .*//' | cut -c1-110; }
T=$(mktemp -d)
restore() { printf 'luna-send -n 1 palm://com.palm.power/com/palm/power/mpdecision %s 2>&1 | head -1\n' "'{\"enable\":true}'" > $T/on.sh; echo "the round's end: $($DS -t 30 $T/on.sh 2>&1 | grep -v '^novacom' | tr '\n' ' ')"; rm -rf "$T"; }
trap restore EXIT
first() { for f in "$@"; do [ -f "$f" ] && python3 -I -c "
import json,sys; j=json.load(open(sys.argv[1])); ev=[e for e in j['events'] if 'tap' in e]
late=[e for e in ev if (e.get('picture_wait') or 0) > 250 or (e.get('offset') is not None and not -45 <= e['offset'] <= 125)]
print('  ', sys.argv[1].split('avsync-')[-1][:-5], 'pictures:', ' '.join(str(round(e.get('picture_wait') or -1)) for e in ev), '| late %d' % len(late))" "$f"; done; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe40-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/probe40-push.log 2>&1; r=$?; echo "$(date '+%F %T') daemon push: exit $r $(tail -1 $D/probe40-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
for SH in enyo mochi mojo; do
  R=$D/probe40-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite21 > $R.out 2>&1
  v $R.out
  first $R/avsync-$SH-first-keys.json
  printf "L=\$(grep -a -n 'a press of' /var/palm/jihad/$SH/daemon-gpu.log | head -1 | cut -d: -f1); [ -n \"\$L\" ] && sed -n \"\$((L-30)),\$((L+80))p\" /var/palm/jihad/$SH/daemon-gpu.log | grep -a 'plugin lane closed\\\\|paint rects' | cut -c1-140\n" > $T/first.sh
  $DS -t 60 $T/first.sh 2>&1 | grep -v '^novacom' | sed 's/^/     /'
done
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe40-sync --clock --only flash-sync-app-keys,flash-sync-app-piano > $D/probe40-sync.out 2>&1; v $D/probe40-sync.out
first $D/probe40-sync/avsync-*.json
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe40-reg --clock --only flash-lane,flash-lane-beside,flash-sound,flash-background-card > $D/probe40-reg.out 2>&1; v $D/probe40-reg.out
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
