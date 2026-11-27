#!/bin/bash
# T-706: learn-to-fly-3 runs at 3 to 4 pictures a second, the player's thread never waiting. The levers within the
# browser, one minute each on Enyo with the windows' pictures and the threads' CPU: as it is; the movie's quality low;
# the stage at half its size; both. What moves the rate is the fix; what does not is the limit's evidence.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t706-2026-11-27
until grep -q '^exit' docs/rounds/t705-2026-11-27/samorost.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
for v in "as-is|" "low|?quality=low" "half|?w=360&h=270" "both|?quality=low&w=360&h=270"; do
  l=${v%%|*}; q=${v#*|}
  JIHAD_GAME_QUERY="$q" python3 -I tools/device/finger/flash/game-round.py enyo $D/m --winshots --threads --label $l --only learn-to-fly-3 > $D/$l.out 2>&1
  echo "$l ($q): $(grep -E '^learn-to-fly-3 ' $D/$l.out | tail -1 | cut -c1-200)"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bash build/webos-oe/dev-sh.sh -t 30 tools/device/battery.sh 2>&1 | tail -1)"
echo "exit 0"
