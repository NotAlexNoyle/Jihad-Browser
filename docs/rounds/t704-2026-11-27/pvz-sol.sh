#!/bin/bash
# T-704, the player's own storage settings (2026-11-28). Read on the host: the corpus's textLayout_2.0.0.232.swz is the
# right library (its signed SWF's SHA-256 is the digest pvz's preloader asks for, 8f903698...), signed SHA-1/RSA-2048 by
# "Adobe RSL Re-signing August 2025" (2025-2035) under "Flash Player Asset Cache CA" (2007-2027) and Macromedia's root,
# so a 10.3 player should take it; and the daemon never drops root (the stock setuid is compiled out), so the player
# can write its 0700 cache folder. A signed library loads only through the player's asset cache; with the cache off in
# the player's global storage settings it fails, and pvz's preloader has no unsigned .swf to fall back to. Here: the
# player's .sol files and storage folders listed and the settings files pulled (read on the host), and the player's
# uid while pvz loads (pvz-user2 matched no process: busybox ps names ours by their loader). Queued after
# docs/rounds/review-2026-11-28/mem2.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t704-2026-11-27
until grep -q '^exit' docs/rounds/review-2026-11-28/mem2.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
echo "$(date '+%F %T') begun"
T=$(mktemp); trap 'rm -f "$T"' EXIT
cat > "$T" <<'EOS'
for d in /var/palm/data/.adobe /var/palm/data/.macromedia /home/root/.adobe /home/root/.macromedia /media/internal/.adobe /media/internal/.macromedia /var/home/root/.macromedia; do
  [ -d "$d" ] && { echo "== $d"; find "$d" 2>/dev/null | head -40; }
done
echo "== every settings.sol"
find /var /home /media/internal -name 'settings.sol' 2>/dev/null | head -10
A=net.riverstonerelay.jihad-browser
luna-send -n 1 palm://com.palm.applicationManager/launch '{"id":"'"$A"'","params":{"target":"http://192.168.1.245:8097/title/plants-vs-zombies"}}' > /dev/null 2>&1
sleep 30
for p in /proc/[0-9]*; do
  c=$(tr '\0' ' ' < $p/cmdline 2>/dev/null)
  case "$c" in *plugin-container*|*jihad-browserserver*) echo "pid ${p#/proc/}: $(grep -E '^(Uid|Gid):' $p/status | tr '\t' ' ' | tr '\n' ' ') $(echo "$c" | grep -o -E 'plugin-container|jihad-browserserver' | head -1) $(echo "$c" | grep -o -E 'jihad-browser(-mochi|-mojo)?/' | head -1)";; esac
done
ls -la --full-time /var/palm/data/.adobe/Flash_Player/AssetCache 2>&1 | head -8
find /var/palm/data/.adobe -newer /proc/1 -type f 2>/dev/null | head -10
for p in $(luna-send -n 1 palm://com.palm.applicationManager/running '{}' 2>/dev/null | tr ',' '\n' | grep -A1 '"'"$A"'"' | grep processid | sed 's/.*"processid": *"\([^"]*\)".*/\1/'); do
  luna-send -n 1 palm://com.palm.applicationManager/close '{"processId":"'"$p"'"}' > /dev/null 2>&1
done
EOS
$DS -t 150 "$T" 2>&1 | grep -v '^novacom' | cut -c1-200 | tee $D/pvz-sol.txt
mkdir -p $D/sol
for f in $(grep -E '/settings\.sol$' $D/pvz-sol.txt | head -5); do
  novacom get "file://$f" > "$D/sol/$(echo "$f" | tr '/' '_')" && echo "pulled $f ($(wc -c < "$D/sol/$(echo "$f" | tr '/' '_')") bytes)"
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended"
echo "exit 0"
