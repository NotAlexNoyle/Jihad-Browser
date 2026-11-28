#!/bin/bash
# T-686, the login sweep (2026-11-28): with the offer on by default (593492f8), every login script in the three shells:
# cavekit-site-data.md's nine and cavekit-login-autofill.md's fifteen (R1-R3's criteria, each script's item). Then
# R5's last criterion: every daemon log and the system log searched for the passwords the scripts typed or set (each
# matching line printed whole, so a page's own text is told from a leak of ours). Queued after
# docs/rounds/t703-2026-11-27/handoff4.sh (after pvz-user2.sh).
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' docs/rounds/t703-2026-11-27/handoff4.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
curl -s -o /dev/null -w "8079 login page: %{http_code}\n" 'http://192.168.1.245:8079/jihad-login.html?to=ok'
IDS=$(ls tools/device/finger/suite/site-logins-*.test | xargs -n1 basename | sed 's/\.test$//' | tr '\n' ',' | sed 's/,$//')
echo "scripts: $(echo $IDS | tr ',' ' ' | wc -w)"
python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round $D/sweep --clock --only "$IDS" > $D/sweep.out 2>&1
grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/sweep.out | cut -c1-120
tail -1 $D/sweep.out
grep -h -E 'CHECK FAIL|DEVICE FAIL' $D/sweep/finger-*.txt 2>/dev/null | cut -c1-200 | sort | uniq -c | sort -rn | head -12
echo "$(date '+%F %T') the logs searched $(bat)"
T=$(mktemp); trap 'rm -f "$T"' EXIT
cat > "$T" <<'EOS'
P="alpha-pass-5 beta-pass-6 edited-pass-7 lock-pass-3 new-pass-2 old-pass-1 alpha1pass beta2pass frame-pass-2 keep-pass-9 off-1 other-4 nope-1 fill-me-3 s3cret-41 sandbox-pass-1 top-pass-1 l4tepass s3cret-77 pw0nlypass jihad-master-1 wrong-one-2 ag4inpass d3lete99"
for f in /var/palm/jihad/enyo/daemon-gpu.log* /var/palm/jihad/mochi/daemon-gpu.log* /var/palm/jihad/mojo/daemon-gpu.log* /var/log/messages*; do
  [ -f "$f" ] || continue
  n=0
  for p in $P; do
    c=$(grep -a -c -F -e "$p" "$f" 2>/dev/null)
    [ "${c:-0}" -gt 0 ] && { n=$((n + c)); grep -a -F -e "$p" "$f" | head -3 | cut -c1-200 | sed "s|^|  $f [$p]: |"; }
  done
  echo "$f: $n lines with a test password"
done
EOS
$DS -t 300 "$T" 2>&1 | grep -v '^novacom'
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
