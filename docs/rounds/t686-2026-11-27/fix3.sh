#!/bin/bash
# T-686, suite6b's three failures read and fixed (2026-11-29). suite6b (12:53-2:48 AM, 27 runs): 21 pass, 6 fail:
#   - two-cards (3 shells): `inject target first` chose the first card, but gettext, rect and the chrome probes read the
#     engine's last-created page (the second card's "page 2" for the first's text): the readers take the inject target;
#   - site-forms-offer-close (3 shells): `expect url r=6` read the daemon's load-done line, whose query the log has cut
#     since T-686's log fix (5:08 PM, 11-28): the page's own location.search is read instead;
#   - page-blind (Mojo): the key's tap still started an edit (the picture: the address selected, the keyboard up, the
#     page resized twice): the TextField's own capture tap listener on the field was set up first and focused it before
#     ours ran; ours listens on the field's parent now.
# The daemon (07:12) and Mojo's card pushed, then two-cards and offer-close in the three shells, page-blind in Mojo,
# every log searched after each.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/t686-2026-11-27
DS="bash build/webos-oe/dev-sh.sh"
bat() { $DS -t 30 tools/device/battery.sh 2>&1 | tail -1; }
pct() { bat | sed -n 's/^battery: \([0-9]*\) %.*/\1/p'; }
echo "$(date '+%F %T') begun $(bat)"
p=$(pct); [ -n "$p" ] && [ "$p" -lt 45 ] && { echo "battery ${p} %: not begun (the 40 % rule)"; echo "exit 0"; exit 0; }
build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo > $D/fix3-push.log 2>&1; echo "$(date '+%F %T') daemon push: exit $? $(tail -1 $D/fix3-push.log | cut -c1-160)"
build/webos-oe/push-card-js.sh mojo app/assistants/main-assistant.js > $D/fix3-push-mojo.log 2>&1; echo "mojo card: exit $? $(tail -1 $D/fix3-push-mojo.log | cut -c1-120)"
bash tools/device/close-usb-alert.sh 60 | tail -1
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
sed -n '/^cat > \$T\/search.sh <<.EOS.$/,/^EOS$/p' $D/logs2.sh | sed '1d;$d' > $T/search.sh
sed -i 's/^W="\(.*\)"$/W="\1 blindtester bl1nd-pass selftester s3lfpass9 cardtester c4rd-pass-6"/' $T/search.sh
mkdir -p $D/fix3-runs
run() { # SHELL ID SUITE-ARGS
  local s=$1 id=$2; shift 2
  python3 -I -B tools/device/finger/finger-run.py --shells $s "$@" --round $D/fix3-runs/$id-$s --clock --only $id > $D/fix3-runs/$id-$s.out 2>&1
  echo "[$s] $id: $(grep -E '^\[(enyo|mochi|mojo)\].*: (pass|fail|known|limit)' $D/fix3-runs/$id-$s.out | sed 's/^[^:]*: //' | cut -c1-60)"
  grep -h -E 'CHECK FAIL|DEVICE FAIL' $D/fix3-runs/$id-$s/finger-*.txt 2>/dev/null | cut -c1-220 | head -3 | sed 's/^/    /'
  $DS -t 120 $T/search.sh 2>&1 | grep -v '^novacom' | grep -E 'LEAK|[1-9][0-9]* browser lines' | grep -v 'compat: probe' | sed 's/^/    /'
}
for s in enyo mochi mojo; do
  p=$(pct); echo "$(date '+%F %T') $s, battery ${p:-?} %"
  [ -n "$p" ] && [ "$p" -lt 45 ] && { echo "battery under 45 %: stopped before $s (the 40 % rule)"; break; }
  run $s site-logins-two-cards --suite $D/suite6
  run $s site-forms-offer-close
  [ $s = mojo ] && run $s site-logins-page-blind --suite $D/suite6
done
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "$(date '+%F %T') ended $(bat)"
echo "exit 0"
