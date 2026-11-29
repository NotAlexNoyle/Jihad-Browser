#!/bin/bash
# T-704, Adobe's signed runtime library on the device's Flash (2026-11-29). pvz-mms (12:02 AM): no mms.cfg anywhere, the
# device's clock right (2026-11-29 05:02 UTC), the asset cache empty. Read on the host: the library (Adobe's copy, its
# inner SWF's SHA-256 the 8f9036...4c74 the title names) is signed by "Adobe RSL Re-signing August 2025" under "Flash
# Player Asset Cache CA" (2007-2027), SHA-1/RSA-2048, under the root the player carries, "Macromedia Flash Certificate
# Authority" (libflashplayer.so's own DER: valid 2005-06-15 to 2015-06-13). The player verifies with OpenSSL 0.9.8,
# which holds the expired root against every signed library: white since 2015, the stock browser alike. Engine patch
# 0139 (plugin-container): a store the player makes lets an expired or not-yet-valid certificate pass, nothing else.
# Pushed by suite6b.sh. Here: plants-vs-zombies on Enyo, the player's [jihad-rsl] lines read from the daemon's log, the
# asset cache listed; if the title plays, Mochi and Mojo too. Queued after docs/rounds/t686-2026-11-27/suite6b.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t704-2026-11-27
until grep -q '^exit' docs/rounds/t686-2026-11-27/suite6b.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
pct() { bat | sed -n 's/^battery: \([0-9]*\) %.*/\1/p'; }
echo "$(date '+%F %T') begun $(bat)"
p=$(pct); [ -n "$p" ] && [ "$p" -lt 45 ] && { echo "battery ${p} %: not begun (the 40 % rule)"; echo "exit 0"; exit 0; }
grep -q 'engine push: exit 0' docs/rounds/t686-2026-11-27/suite6b.log || { echo "suite6b's engine push did not pass: not begun"; echo "exit 1"; exit 1; }
T=$(mktemp); trap 'rm -f "$T"' EXIT
mkdir -p $D/pvz4
for s in enyo mochi mojo; do
  python3 -I -B tools/device/finger/finger-run.py --shells $s --round $D/pvz4 --clock --with internet --only flash-title-plants-vs-zombies > $D/pvz4-$s.out 2>&1
  grep -E "^\[$s\].*: (pass|fail|known|limit)" $D/pvz4-$s.out | cut -c1-200
  grep -h -E 'content|reacted' $D/pvz4/finger-$s-*.txt 2>/dev/null | head -3 | cut -c1-200
  printf 'grep -a -h "jihad-rsl" /var/palm/jihad/%s/daemon-gpu.log | tail -n 6\nls -laR /var/palm/data/.adobe/Flash_Player/AssetCache 2>/dev/null | head -12\n' "$s" > "$T"
  $DS -t 40 "$T" 2>&1 | grep -v '^novacom' | cut -c1-200 | sed 's/^/    /'
  grep -q -E "^\[$s\].*: (pass|known)" $D/pvz4-$s.out || { echo "  not played in $s: the other shells not run"; break; }
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
