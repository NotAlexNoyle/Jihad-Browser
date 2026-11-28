#!/bin/bash
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# tls-login.sh up|down SHELL (host side): the test pages (render/goanna/test) over https on port 8443 of the host, so a
# login page stands under a padlock (cavekit-login-autofill.md R4: the key beside the padlock). The certificate is
# made at "up" for this host's address and kept two days in the runtime dir, never in the repository; the card is
# asked once (the script answers "once": nothing is remembered in the profile). The server's pid is kept in a file and
# stopped by its number, never by a pattern.
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"; ROOT="$(cd "$HERE/../../../../.." && pwd)"
DIR="${XDG_RUNTIME_DIR:-/tmp}/jihad-tls-login"; PIDF="$DIR/server.pid"
serves() { curl -s -k -f -o /dev/null -m 2 https://192.168.1.245:8443/jihad-login.html; }
up() {
  if [ -s "$PIDF" ] && kill -0 "$(cat "$PIDF")" 2>/dev/null && serves; then echo "tls login: already on :8443 (pid $(cat "$PIDF"))"; return 0; fi
  mkdir -p "$DIR" && chmod 700 "$DIR"
  if [ ! -s "$DIR/cert.pem" ]; then
    openssl req -x509 -newkey rsa:2048 -nodes -days 2 -subj "/CN=192.168.1.245" -addext "subjectAltName=IP:192.168.1.245" \
      -keyout "$DIR/key.pem" -out "$DIR/cert.pem" >/dev/null 2>&1 || { echo "tls login: no certificate made"; return 1; }
  fi
  setsid nohup python3 -I "$ROOT/render/goanna/test/tls_server.py" 8443 "$DIR/cert.pem" "$DIR/key.pem" 192.168.1.245 \
    --root "$ROOT/render/goanna/test" >/dev/null 2>&1 < /dev/null &
  echo $! > "$PIDF"
  for i in 1 2 3 4 5 6 7 8 9 10; do
    serves && { echo "tls login: up on :8443 (pid $(cat "$PIDF")) ($2)"; return 0; }
    sleep 0.5
  done
  echo "tls login: :8443 did not answer"; return 1
}
down() {
  [ -s "$PIDF" ] && kill "$(cat "$PIDF")" 2>/dev/null
  rm -f "$PIDF"; echo "tls login: down ($2)"
}
case "$1" in up) up "$@";; down) down "$@";; *) echo "up|down?"; exit 2;; esac
