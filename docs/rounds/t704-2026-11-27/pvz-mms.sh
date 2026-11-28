#!/bin/bash
# T-704, the asset cache's last switches (2026-11-28). pvz-sol (5:34-5:35 PM): the player runs as root (uid 0 in every
# daemon and the plugin-container), its global settings.sol holds secureCrossDomainCacheSize -1 (unset, not 0: the
# storage panel's "store common components" is on), and its AssetCache folder exists (the player made it) and holds
# nothing. Left: the system's mms.cfg (AssetCacheSize = 0 turns the cache off for every player on the device), the
# device's clock (the library's signature is by "Adobe RSL Re-signing August 2025", valid 2025-2035), and what the
# cache folder holds after a pvz load. Queued after docs/rounds/t705-2026-11-27/samorost5.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t704-2026-11-27
until grep -q '^exit' docs/rounds/t705-2026-11-27/samorost5.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') begun"
T=$(mktemp); trap 'rm -f "$T"' EXIT
cat > "$T" <<'EOS'
echo "device clock: $(date -u '+%F %T') UTC"
for f in /etc/adobe/mms.cfg /etc/mms.cfg /usr/lib/BrowserPlugins/mms.cfg /home/root/mm.cfg /var/home/root/mm.cfg; do
  [ -f "$f" ] && { echo "== $f"; cat "$f"; }
done
echo "== any mms.cfg or mm.cfg"
find / -xdev \( -name mms.cfg -o -name mm.cfg \) 2>/dev/null | head -10
echo "== the asset cache"
ls -laR /var/palm/data/.adobe/Flash_Player/AssetCache 2>&1 | head -20
echo "== the player's version"
strings /usr/lib/BrowserPlugins/libflashplayer.so 2>/dev/null | grep -m3 -E '^(LNX|WEBOS|[A-Z]{3}) [0-9]+,[0-9]+,[0-9]+,[0-9]+'
EOS
$DS -t 120 "$T" 2>&1 | grep -v '^novacom' | cut -c1-200 | tee $D/pvz-mms.txt
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
