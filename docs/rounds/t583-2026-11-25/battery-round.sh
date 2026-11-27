#!/bin/bash
# The whole corpus in the three shells, on the battery (T-583; the owner, 2026-11-25: "keep going until it drops
# down to 40% then pause", and on again when it is back up to 90). Since the device's restart its charger gives
# 500 mA and the device uses more, so a round of fifteen hours cannot be one runner call: it is cut into pieces of
# some eight scripts (about half an hour), the battery read between two pieces, where no finger run is in
# progress. At 45 % or under (LOW, below) the round PAUSES (a line in the log says so) and reads the battery every ten minutes
# until it is at 90 % or over, then goes on with the next piece. A piece done is written to whole.done: the script
# started again goes on where it stopped. The pieces are merged into one round (whole/), one report.
#   battery-round.sh            run, or go on
#   battery-round.sh --plan     the pieces, and which are done
#   touch whole.hold            the round stops before its next piece (remove the file and run it again to go on)
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t583-2026-11-25
FR="python3 -I -B tools/device/finger/finger-run.py"
# LOW is 45, not the owner's floor of 40: the battery is read between pieces, and a piece (half an hour, some 3 % of
# the battery at this draw) started just over the line must end over the floor too
LOW=45; HIGH=90
# one copy at a time (the review 2026-11-27, H-004: a second start played the same piece beside the first, two device
# sessions, the merged report rewritten by both); --plan only reads and needs no lock
if [ "${1:-}" != "--plan" ]; then exec 9> $D/whole.lock; flock -n 9 || { echo "$(date '+%F %T') already running: not started twice"; exit 5; }; fi
# the pieces: a shell's games (a keys game's hardware-keyboard minutes apart, so that the fixture is up for a whole
# piece), then its apps and videos
# made ONCE (H-003): the done-list holds line numbers of this file, so a script added to the suite between a stop and
# a start must not shift the pieces, and --plan beside a running copy must not empty the file that copy reads
[ -s $D/whole.plan ] || python3 -I -B - > $D/whole.plan <<'EOF'
import glob, os
S = "tools/device/finger/suite/"
ids = sorted(os.path.basename(f)[:-5] for f in glob.glob(S + "flash-*.test"))
games = [i for i in ids if i.startswith("flash-title-") and not i.endswith("-hw")]; hw = [i for i in ids if i.startswith("flash-title-") and i.endswith("-hw")]
rest = [i for i in ids if i.startswith(("flash-app-", "flash-video-"))]
cut = lambda L, n: [L[k:k + n] for k in range(0, len(L), n)]
for sh in ("enyo", "mochi", "mojo"):
    for part in cut(games, 8) + cut(hw, 8) + cut(rest, 12): print(sh, ",".join(part))
EOF
touch $D/whole.done
N=$(wc -l < $D/whole.plan)
if [ "${1:-}" = "--plan" ]; then k=0; while read sh ids; do k=$((k+1)); grep -qx "$k" $D/whole.done && s=done || s=to-do; echo "$k/$N $s $sh $(echo $ids | tr ',' '\n' | wc -l) scripts: $(echo $ids | cut -c1-70)"; done < $D/whole.plan; exit 0; fi
battery1() { bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1; }
# three readings a minute apart before one counts as none (H-014: one empty answer stopped a round of days)
battery() { local b n=0; while :; do b=$(battery1); case "$b" in battery:*) echo "$b"; return;; esac; n=$((n+1)); [ $n -ge 3 ] && { echo "$b"; return; }; sleep 60; done; }
percent() { echo "$1" | sed -n 's/^battery: \([0-9]*\) %.*/\1/p'; }
bash tools/device/close-usb-alert.sh 60 | tail -1
k=0
while read sh ids <&3; do
  k=$((k+1)); grep -qx "$k" $D/whole.done && continue
  # a file whole.hold stops the round before its next piece (a tool to be changed between two pieces, never under one)
  if [ -e $D/whole.hold ]; then echo "$(date '+%F %T') HELD before piece $k of $N: $D/whole.hold is there"; exit 4; fi
  B=$(battery); P=$(percent "$B"); echo "$(date '+%F %T') before piece $k of $N ($sh): $B"
  if [ -z "$P" ]; then echo "$(date '+%F %T') STOPPED: the battery could not be read (the device gone?)"; exit 2; fi
  if [ "$P" -le $LOW ]; then
    echo "$(date '+%F %T') PAUSED at $P %: waiting for $HIGH % (the next piece is $k of $N)"
    while :; do sleep 600; B=$(battery); P=$(percent "$B"); echo "$(date '+%F %T') paused: ${B:-the device does not answer}"; [ -n "$P" ] && [ "$P" -ge $HIGH ] && break; done
    echo "$(date '+%F %T') RESUMED at $P %"; bash tools/device/close-usb-alert.sh 60 | tail -1
  fi
  $FR --shells $sh --round $D/whole --merge --clock --with internet --only "$ids" > $D/whole-$k.out 2>&1
  L=$(tail -1 $D/whole-$k.out); echo "$(date '+%F %T') piece $k of $N ($sh): $L"
  # a piece counts as done when the runner wrote its report line; a runner that died (the device lost) is run again
  # ... nor one inside which the device was lost (H-002: the runner waits 300 s a script, records each a fail and still
  # writes its report line; its scripts were not played)
  # (and one that dropped and came back inside it, a session that did not reach its end, a game's minute cut short:
  # the review 2026-11-27, J-017)
  lost=$(for i in $(echo "$ids" | tr ',' ' '); do echo $D/whole/finger-$sh-$i.txt; done | xargs grep -l 'incomplete (the device lost' 2>/dev/null | head -1)
  if grep -q 'the device did not come back\|: no device\|came back after\|did not reach its end' $D/whole-$k.out || [ -n "$lost" ]; then echo "$(date '+%F %T') STOPPED: the device was lost inside piece $k (not counted as done; its runs are in the report as fails until it is played again)"; exit 3; fi
  case "$L" in report:*) echo $k >> $D/whole.done;; *) echo "$(date '+%F %T') STOPPED: piece $k gave no report"; exit 3;; esac
done 3< $D/whole.plan
echo "$(date '+%F %T') ALL $N pieces done: $(battery)"
python3 -I -B -c "
import json, collections
r=json.load(open('$D/whole/finger-report.json')); c=collections.Counter((t['shell'], t['verdict']) for t in r['tests'])
print(sorted(c.items()))
for t in r['tests']:
    if t['verdict'] not in ('pass',): print(t['shell'], t['id'], t['verdict'], '|', ' / '.join(l[11:90] for l in t['checks'] if l.startswith('CHECK FAIL'))[:260])"
bash tools/device/close-usb-alert.sh 60 | tail -1
