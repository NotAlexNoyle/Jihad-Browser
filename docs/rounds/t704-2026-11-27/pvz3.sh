#!/bin/bash
# T-704: the device's Flash 10.3 keeps Adobe's signed libraries in a fixed asset cache: its strings name
# /var/palm/data/.adobe/Flash_Player/AssetCache (beside /var/palm/data/.macromedia/Flash_Player, its #SharedObjects).
# pvz2.sh's search did not look there, and found no cache anywhere it looked. A cache folder that is missing, or that
# the player's process may not write, leaves a signed library nowhere to be kept: the library refused, the game white,
# the stock browser alike. Here: the folders and their owners read with the player's user; the cache folder made (mkdir
# -p, the player's own data path) only if missing, said so; pvz played on Enyo; the cache listed after.
# Queued after docs/rounds/t584-2026-11-27/beat.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t704-2026-11-27
until grep -q '^exit' docs/rounds/t584-2026-11-27/beat.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
T=$(mktemp); trap 'rm -f "$T"' EXIT
cat > "$T" <<'EOS'
ls -la /var/palm/data/ 2>&1 | grep -E 'adobe|macromedia'
ls -la /var/palm/data/.adobe /var/palm/data/.adobe/Flash_Player /var/palm/data/.macromedia/Flash_Player 2>&1 | head -20
ps | grep -E 'plugin-container|jihad-browserserver' | grep -v grep | head -4
if [ ! -d /var/palm/data/.adobe/Flash_Player/AssetCache ]; then
  mkdir -p /var/palm/data/.adobe/Flash_Player/AssetCache && echo "made /var/palm/data/.adobe/Flash_Player/AssetCache"
fi
ls -la /var/palm/data/.adobe/Flash_Player 2>&1 | head -5
EOS
echo "== before:"; bash build/webos-oe/dev-sh.sh -t 40 "$T" 2>&1 | grep -v '^novacom' | tail -30 | cut -c1-200
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/pvz3 --clock --with internet --only flash-title-plants-vs-zombies > $D/pvz3.out 2>&1
grep -E '^\[enyo\].*: (pass|fail|known|limit)' $D/pvz3.out | cut -c1-200
grep -h -E 'content|reacted' $D/pvz3/finger-enyo-*.txt 2>/dev/null | head -4 | cut -c1-200
printf 'find /var/palm/data/.adobe -type f 2>/dev/null | head -10\nls -laR /var/palm/data/.adobe/Flash_Player/AssetCache 2>/dev/null | head -20\n' > "$T"
echo "== after:"; bash build/webos-oe/dev-sh.sh -t 40 "$T" 2>&1 | grep -v '^novacom' | tail -25 | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
