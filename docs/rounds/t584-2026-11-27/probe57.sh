#!/bin/bash
# T-584, probe 57 (2026-12-02): the element's gain-focus through the pen's queue, without a wait (Codex's advice: a
# page's first tap focuses the movie and that call waited for the player). The engine pushed. The keys stamped (Mochi
# three times, Enyo and Mojo once; legs.py and the first press's input times); the Flash key, text and focus scripts;
# the sync and lane scripts in the three shells.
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
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/make-device-bundle.sh > $D/probe57-bundle.log 2>&1; r=$?; echo "$(date '+%F %T') bundle: exit $r"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
build/webos-oe/push-engine-update.sh enyo mochi mojo > $D/probe57-push.log 2>&1; r=$?; echo "$(date '+%F %T') engine push: exit $r $(tail -1 $D/probe57-push.log | cut -c1-160)"
[ $r -eq 0 ] || { echo "exit 1"; exit 1; }
k=0
for SH in mochi enyo mochi mojo mochi; do
  k=$((k+1)); R=$D/probe57-$k-$SH
  python3 -I -B tools/device/finger/finger-run.py --shells $SH --round $R --clock --suite $D/suite28 > $R.out 2>&1
  echo "$(grep -E "^\[$SH\].*: (pass|fail)" $R.out | sed 's/ — .*//' | cut -c1-80)"
  printf "grep -a '\\\\[jihad-frame\\\\]\\\\|off the main thread\\\\|long input\\\\|palm event 0x100' /var/palm/jihad/$SH/daemon-gpu.log\n" > $T/fr.sh
  $DS -t 60 $T/fr.sh 2>&1 | grep -v '^novacom' > $R-frames.txt
  python3 -I $D/legs.py $R/avsync-$SH-focus-keys.json $R-frames.txt 1,2,3
  echo "   first inputs: $(grep -m2 'long input' $R-frames.txt | sed 's/.*long input: //' | tr '\n' ';')"
done
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/probe57-reg --clock \
  --only flash-focus-field,flash-input-keys,flash-text,flash-input-keyhold,flash-sync-app-keys,flash-sync-app-piano,flash-lane > $D/probe57-reg.out 2>&1; v $D/probe57-reg.out
grep -E 'DEVICE FAIL|^report:' $D/probe57-reg.out | cut -c1-200
for f in $D/probe57-reg/avsync-*.json; do python3 -I -c "
import json,sys; ev=[e for e in json.load(open(sys.argv[1]))['events'] if 'tap' in e]
print('  ', sys.argv[1].split('avsync-')[-1][:-5], 'pictures:', ' '.join(str(round(e.get('picture_wait') or -1)) for e in ev))" $f; done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
