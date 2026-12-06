#!/bin/bash
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# redirect-server.sh up|down SHELL (host side): tools/host/jihad-redirect-serve.py on port 8087 of the host's address
# the device reaches (192.168.1.245), for the email and phone links' redirect scripts (links-way-redirect-*.test,
# cavekit-email-phone-links.md R4, R6): /r/mail, /r/tel and /r/sms answer 302 to a fixed mailto:, tel: or sms: address.
# 8077 is the test pages', 8078 the identity harness's, 8079 the second origin's, 8090/8091/8099 Eaglercraft's and the
# personas', 8097 the Flash corpus's, 8098 load-error-test's refused port: 8087 is this fixture's alone. The server's pid
# is kept in a file and stopped by its number, never by a pattern.
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"; ROOT="$(cd "$HERE/../../../../.." && pwd)"
PIDF="${XDG_RUNTIME_DIR:-/tmp}/jihad-redirect-server.pid"
URL=http://192.168.1.245:8087/r/mail
code() { curl -s -o /dev/null -m 2 -w '%{http_code}' "$URL"; }
serves() { [ "$(code)" = 302 ] && curl -s -o /dev/null -m 2 -D - "$URL" | grep -qi '^location: mailto:'; }
up() {
  if [ -s "$PIDF" ] && kill -0 "$(cat "$PIDF")" 2>/dev/null && serves; then echo "redirect server: already on :8087 (pid $(cat "$PIDF")) ($2)"; return 0; fi
  if serves; then rm -f "$PIDF"; echo "redirect server: :8087 already answers the redirects (another of its kind, left running) ($2)"; return 0; fi
  if [ "$(code)" != 000 ]; then echo "redirect server: :8087 is taken by another server"; return 1; fi
  setsid nohup python3 -I -B "$ROOT/tools/host/jihad-redirect-serve.py" 8087 192.168.1.245 >/dev/null 2>&1 < /dev/null &
  echo $! > "$PIDF"
  for i in 1 2 3 4 5 6 7 8 9 10; do
    serves && { echo "redirect server: up on :8087 (pid $(cat "$PIDF")) ($2)"; return 0; }
    sleep 0.5
  done
  echo "redirect server: :8087 did not answer"; return 1
}
down() {
  [ -s "$PIDF" ] && kill "$(cat "$PIDF")" 2>/dev/null
  rm -f "$PIDF"; echo "redirect server: down ($2)"
}
case "$1" in up) up "$@";; down) down "$@";; *) echo "up|down?"; exit 2;; esac
