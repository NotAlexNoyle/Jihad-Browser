#!/bin/bash
# T-686, cavekit-login-autofill.md R5's last criterion again (2026-11-28). The sweep (3:17-5:02 PM, 72 runs, 0 failed)
# found its test passwords in every shell's daemon log, 12 lines a shell: site-logins-switches' three logins are sent by
# GET, and the daemon wrote the whole address (linkClicked, the content nav's re-drive, load done, titleAndUrl). The
# daemon now writes an address without its query, fragment or user part (render/goanna/JihadLogUri.h). And the sweep's
# search saw little: a daemon log is capped at 2 MB with one copy kept, about one login script's worth, so the search
# after 24 scripts read the last one or two. Here, with the new daemon: each login script in Enyo, then every daemon log
# searched for every test login's username and password before the next script; site-logins-switches (the GET logins)
# in Mochi and Mojo the same; the system log at the end. A line of the inject channel (the instrument asking the page
# for its text, and the page's answer) is counted apart from the browser's own lines. Queued after
# docs/rounds/t703-2026-11-27/duck-whole.sh.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
until grep -q '^exit' docs/rounds/t703-2026-11-27/duck-whole.log 2>/dev/null; do sleep 30; done
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
echo "$(date '+%F %T') begun $(bat)"
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/push-logs2.log 2>&1; echo "$(date '+%F %T') push: exit $? $(tail -1 $D/push-logs2.log | cut -c1-160)"
curl -s -o /dev/null -w "8079 login page: %{http_code}\n" 'http://192.168.1.245:8079/jihad-login.html?to=ok'
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
# the device's search: every daemon log and its kept copy; the browser's lines and the inject channel's apart
cat > $T/search.sh <<'EOS'
W="alpha-pass-5 beta-pass-6 edited-pass-7 lock-pass-3 new-pass-2 old-pass-1 alpha1pass beta2pass frame-pass-2 keep-pass-9 off-1 other-4 nope-1 fill-me-3 s3cret-41 sandbox-pass-1 top-pass-1 l4tepass s3cret-77 pw0nlypass jihad-master-1 wrong-one-2 ag4inpass d3lete99 alphauser betauser jihad-alpha jihad-beta jihad-frame jihad-keep jihad-lock jihad-off jihad-other jihad-refused jihad-tester jihad-top lateuser offer-tester pwuser jihad-beta-two againtester deletetester h1story55 historytester l3ftpass lefttester n0page11 nopagetester r3move77 refusetester removetester s3cret88 scripttester wr0ngpass"
for f in /var/palm/jihad/enyo/daemon-gpu.log* /var/palm/jihad/mochi/daemon-gpu.log* /var/palm/jihad/mojo/daemon-gpu.log* $EXTRA; do
  [ -f "$f" ] || continue
  b=0; i=0
  for w in $W; do
    grep -a -F -e "$w" "$f" > /tmp/fl-logs2.hit 2>/dev/null || continue
    c=$(grep -a -c -v -e '\[jihad-bs\] inject ' /tmp/fl-logs2.hit); ci=$(grep -a -c -e '\[jihad-bs\] inject ' /tmp/fl-logs2.hit)
    b=$((b + c)); i=$((i + ci))
    [ "$c" -gt 0 ] && grep -a -v -e '\[jihad-bs\] inject ' /tmp/fl-logs2.hit | head -3 | cut -c1-220 | sed "s|^|  LEAK $f [$w]: |"
    [ "$ci" -gt 0 ] && grep -a -e '\[jihad-bs\] inject ' /tmp/fl-logs2.hit | head -1 | cut -c1-160 | sed "s|^|  inject $f [$w]: |"
  done
  echo "$f ($(wc -c < "$f") bytes): $b browser lines, $i inject-channel lines with a test login"
done
rm -f /tmp/fl-logs2.hit
EOS
IDS=$(ls tools/device/finger/suite/site-logins-*.test | xargs -n1 basename | sed 's/\.test$//')
echo "scripts: $(echo $IDS | wc -w)"
run() { # SHELL ID
  python3 -I -B tools/device/finger/finger-run.py --shells $1 --round $D/logs2/$2-$1 --clock --only $2 > $D/logs2-$2-$1.out 2>&1
  echo "[$1] $2: $(grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/logs2-$2-$1.out | sed 's/^[^:]*: //' | cut -c1-60)"
  $DS -t 120 $T/search.sh 2>&1 | grep -v '^novacom' | sed 's/^/    /'
}
mkdir -p $D/logs2
for id in $IDS; do run enyo $id; done
run mochi site-logins-switches
run mojo site-logins-switches
echo "$(date '+%F %T') the system log $(bat)"
sed 's|/var/palm/jihad/enyo/daemon-gpu.log\* /var/palm/jihad/mochi/daemon-gpu.log\* /var/palm/jihad/mojo/daemon-gpu.log\* $EXTRA|/var/log/messages|' $T/search.sh > $T/syslog.sh
$DS -t 120 $T/syslog.sh 2>&1 | grep -v '^novacom'
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
