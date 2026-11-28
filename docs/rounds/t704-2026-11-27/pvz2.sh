#!/bin/bash
# T-704: plants-vs-zombies stays white with its runtime library served (pvz.sh, 2026-11-28 01:04: no MISS). Read with
# JPEXS (2026-11-28): frame 1 is Adobe's RSL preloader (fl.rsl.RSLPreloader): a SWZInfo with the digest 8f9036...4c74
# and two entries, fpdownload.adobe.com's textLayout_2.0.0.232.swz (it still answers: 200, 186384 bytes, the corpus's
# copy's size) and the same name beside the page; each fetched by URLLoader, then Loader.loadBytes with the request's
# digest, which the player checks against the signed library's SWF and keeps in its own asset cache. The game is a
# ByteArray (pvz__Content__) loaded after. White means the library never counted as loaded. Here: the corpus server
# restarted logging every request (JIHAD_FLASH_SERVE_ALL), the title on Enyo, then the device searched for the player's
# asset cache and any .swz it wrote: no cache dir and no .swz with both fetches made is a player that cannot keep a
# signed library (where it writes, and whether it may). Queued after lead.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t704-2026-11-27
until grep -q '^exit' docs/rounds/t584-2026-11-27/lead.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
old=$(ss -ltnp 2>/dev/null | grep ':8097 ' | sed -n 's/.*pid=\([0-9]*\).*/\1/p' | head -1)
[ -n "$old" ] && kill "$old" && sleep 1
(cd tools/host && JIHAD_FLASH_SERVE_ALL=1 setsid nohup python3 -I ./flash-serve.py >> /tmp/jihad-flash-serve.log 2>&1 < /dev/null &)
sleep 2; echo "server: was $old, now $(ss -ltnp 2>/dev/null | grep ':8097 ' | sed -n 's/.*pid=\([0-9]*\).*/\1/p')"
echo "--- $(date '+%F %T') pvz2" >> /tmp/jihad-flash-serve.log
python3 -I -B tools/device/finger/finger-run.py --shells enyo --round $D/pvz2 --clock --with internet --only flash-title-plants-vs-zombies > $D/pvz2.out 2>&1
grep -E '^\[enyo\].*: (pass|fail|known|limit)' $D/pvz2.out | cut -c1-200
sed -n '/--- .* pvz2/,$p' /tmp/jihad-flash-serve.log | grep -E '^(GET|MISS)' | head -40
T=$(mktemp); trap 'rm -f "$T"' EXIT
cat > "$T" <<'EOF'
for d in /var/palm/jihad /media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser /home/root /var/home; do
  [ -d "$d" ] && find "$d" \( -iname '*.swz' -o -iname '*.heu' -o -ipath '*AssetCache*' \) 2>/dev/null | head -10
done
ls -la /media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser/profile/.macromedia 2>/dev/null | head -5
EOF
echo "== the device's swz and asset cache:"; bash build/webos-oe/dev-sh.sh -t 60 "$T" 2>&1 | tail -15
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
