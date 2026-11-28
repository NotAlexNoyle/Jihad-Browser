#!/bin/bash
# T-704's last cheap lead (2026-11-28): the player fetches Adobe's signed library and keeps none, its asset cache
# (/var/palm/data/.adobe/Flash_Player/AssetCache, root 0700) untouched. Which user the player runs as while
# plants-vs-zombies loads, and the cache folder's state then. pvz-user.sh (13:18) found the device not answering after
# behind-ab's two-shells run dropped USB, and read nothing; again here, queued after docs/rounds/review-2026-11-28/mem.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t704-2026-11-27
until grep -q '^exit' docs/rounds/review-2026-11-28/mem.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
T=$(mktemp); trap 'rm -f "$T"' EXIT
cat > "$T" <<'EOS'
A=net.riverstonerelay.jihad-browser
luna-send -n 1 palm://com.palm.applicationManager/launch '{"id":"'"$A"'","params":{"target":"http://192.168.1.245:8097/title/plants-vs-zombies"}}' > /dev/null 2>&1
sleep 30
ps | grep -E 'plugin-container|jihad-browserserver|ld-2.23' | grep -v grep | head -6
for p in $(ps | grep plugin-container | grep -v grep | awk '{print $1}'); do echo "pid $p: $(grep -E '^(Uid|Gid):' /proc/$p/status | tr '\t' ' ' | tr '\n' ' ')"; done
ls -la --full-time /var/palm/data/.adobe/Flash_Player/AssetCache /var/palm/data/.adobe/Flash_Player/AssetCache/* 2>/dev/null | head -10
for p in $(luna-send -n 1 palm://com.palm.applicationManager/running '{}' 2>/dev/null | tr ',' '\n' | grep -A1 '"'"$A"'"' | grep processid | sed 's/.*"processid": *"\([^"]*\)".*/\1/'); do
  luna-send -n 1 palm://com.palm.applicationManager/close '{"processId":"'"$p"'"}' > /dev/null 2>&1
done
EOS
bash build/webos-oe/dev-sh.sh -t 90 "$T" 2>&1 | grep -v '^novacom' | tail -20 | cut -c1-200
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
