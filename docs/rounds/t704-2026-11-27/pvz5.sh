#!/bin/bash
# T-704, plants-vs-zombies draws (2026-11-29). pvz4 (2:49 AM, Enyo): with engine patch 0139 the signed Text Layout
# library verified and was cached (AssetCache/ZJVEMN4R/8F903698...swz, 186 KB, written 2:49 AM) and the game's menu
# drew for the first time on the device (its first and last pictures: the Adventure stone); no window reacted, because
# the play's points were placeholders (the middle, 0.3, 0.7) where the menu has nothing. Here: a minute with each
# window's picture on Enyo, the start a tap on the stone's Adventure sign (0.72, 0.2), then a seed packet and a lawn
# cell, twice (flash-games.json): what Adventure opens, and where the play's points must go. Queued after
# docs/rounds/t686-2026-11-27/fix3.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t704-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/fix3.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
pct() { bat | sed -n 's/^battery: \([0-9]*\) %.*/\1/p'; }
echo "$(date '+%F %T') begun $(bat)"
p=$(pct); [ -n "$p" ] && [ "$p" -lt 45 ] && { echo "battery ${p} %: not begun (the 40 % rule)"; echo "exit 0"; exit 0; }
python3 -I tools/device/finger/flash/game-round.py enyo $D/pvz5 --winshots --label pvz5 --only plants-vs-zombies > $D/pvz5.out 2>&1; tail -1 $D/pvz5.out | cut -c1-200
ls $D/pvz5 | head -20
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
