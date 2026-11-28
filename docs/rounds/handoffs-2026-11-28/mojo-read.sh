#!/bin/bash
# The system's URL handoffs in Mojo (2026-11-28): Enyo's framework reads command-resource-handlers.json and is refused,
# Mochi registers them itself now; Mojo's app has no code of its own for them. Here, on the device: where the Mojo
# framework reads or registers handoffs (its WebView widget), and Mojo's launch log for the same refusal. Queued last.
set -u
cd /home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser
. build/webos-oe/host-path.sh
D=docs/rounds/handoffs-2026-11-28
until grep -q '^exit' docs/rounds/t705-2026-11-27/explore.log 2>/dev/null; do sleep 30; done
echo "$(date '+%F %T') begun"
T=$(mktemp); trap 'rm -f "$T"' EXIT
cat > "$T" <<'EOS'
F=/usr/palm/frameworks/mojo
grep -rl -E 'command-resource-handlers|addUrlRedirect|urlRedirected|addSystemRedirects' $F 2>/dev/null | head -8
for f in $(grep -rl -E 'command-resource-handlers|addSystemRedirects' $F 2>/dev/null | head -3); do echo "== $f"; grep -n -E 'command-resource-handlers|addUrlRedirect|urlRedirected|addSystemRedirects' "$f" | cut -c1-200 | head -8; done
EOS
bash build/webos-oe/dev-sh.sh -t 60 "$T" 2>&1 | grep -v '^novacom' | tail -25
cat > "$T" <<'EOS'
A=net.riverstonerelay.jihad-browser-mojo; L=/var/log/messages; B=$(wc -c < $L)
luna-send -n 1 palm://com.palm.applicationManager/launch '{"id":"'"$A"'"}' > /dev/null 2>&1
sleep 20
tail -c +$((B + 1)) $L | grep -a -i -E 'NOT ALLOWING FILE ACCESS|command-resource|Unexpected end|SyntaxError|url handoff' | cut -c1-260 | head -10
for p in $(luna-send -n 1 palm://com.palm.applicationManager/running '{}' 2>/dev/null | tr ',' '\n' | grep -A1 '"'"$A"'"' | grep processid | sed 's/.*"processid": *"\([^"]*\)".*/\1/'); do
  luna-send -n 1 palm://com.palm.applicationManager/close '{"processId":"'"$p"'"}' > /dev/null 2>&1
done
EOS
echo "== Mojo's launch:"; bash build/webos-oe/dev-sh.sh -t 90 "$T" 2>&1 | grep -v '^novacom' | tail -12 | cut -c1-260
bash tools/device/close-usb-alert.sh 60 | tail -1
echo "exit 0"
