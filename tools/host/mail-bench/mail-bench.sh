#!/bin/bash
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# mail-bench.sh up|down|status|check|account add|remove|status (host side): a throwaway mail server on the host for the
# email links' scripts (cavekit-email-phone-links.md R5, R7: the Email app's new message, which the Email app shows only
# when the device has a mail account; with none its relaunch opens the account setup instead, nowindow/source/Launch.js).
# Two rootless podman containers, stopped and removed by name (never `podman rm -a`, never a pattern):
#   jihad-mail-bench-imap   dovecot 2.4.5, plain IMAP (no TLS) on 192.168.1.245:1143, the one user bench@jihad-bench.test
#                           (made up: no person, no real domain; .test is reserved by RFC 2606), mail in a tmpfs
#   jihad-mail-bench-smtp   mailpit 1.34.1, an SMTP sink on 192.168.1.245:1587 that takes any login and relays nothing
#                           (its web view and API stay inside the container: `check` reads the API by podman exec)
# Both are published on the host's LAN address only (the one the TouchPad reaches), not on 0.0.0.0 or loopback. Ports
# beside the others' (8077 test pages, 8078 identity harness, 8079 second origin, 8087 redirect server, 8097 Flash):
# 1143 and 1587 are this bench's alone.
#   up       a new password for the run (state/password, 0600; never printed), its salted hash for dovecot
#            (state/bench-users), both containers started, then `check`. Already up: said, nothing changed.
#   down     both containers stopped and removed by name, state/password and state/bench-users deleted.
#   status   each container's state and published address, whether a password exists, and an IMAP login check.
#   check    from the host: an IMAP login with the run's password works (and a wrong one is refused), the folders the
#            Email app wants are there, SMTP accepts a message (counted in mailpit's API before and after).
#   account add|remove|status   the device side, tools/device/mail-bench-account.sh ADD|REMOVE|STATUS through
#            build/webos-oe/dev-sh.sh (add hands it the run's password as an argument, read from state/password).
# Needs: /usr/sbin/podman (rootless), python3, the host's 192.168.1.245 on a local interface.
set -u
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"; ROOT="$(cd "$HERE/../../.." && pwd)"
P=/usr/sbin/podman
ADDR=192.168.1.245
IMAP_PORT=1143
SMTP_PORT=1587
BENCH=bench@jihad-bench.test
IMAP_C=jihad-mail-bench-imap
SMTP_C=jihad-mail-bench-smtp
IMAP_IMG=docker.io/dovecot/dovecot:2.4.5@sha256:5c0ae1f24ba2a8ec8b4864b6e97e6ad85bd56c7ada317c856be3a55c7c1cc1ba
SMTP_IMG=docker.io/axllent/mailpit:v1.34.1@sha256:4aaafd88383e0f85a3d7658d41288f790c63bcf69e6aeb3436b5063ba97e8611
STATE="$HERE/state"
PWF="$STATE/password"
USERS="$STATE/bench-users"
ADDED="$STATE/device-account-added"   # made by `account add` when it succeeded, removed by `account remove`

say() { echo "mail bench: $*"; }
exists() { "$P" container exists "$1" 2>/dev/null; }
running() { [ "$("$P" container inspect -f '{{.State.Running}}' "$1" 2>/dev/null)" = true ]; }
# each published port of a container, as "addr:port"; empty when none
published() { "$P" port "$1" 2>/dev/null | sed -n 's/^[0-9]*\/tcp -> //p'; }
# the port is taken on the host by anything (ours or not)
port_taken() { ss -ltnH 2>/dev/null | awk '{print $4}' | grep -q -E "(^|[:\]])$1\$"; }
mailpit_total() {
  "$P" exec "$SMTP_C" wget -qO- 'http://127.0.0.1:8025/api/v1/messages?limit=1' 2>/dev/null \
    | sed -n 's/.*"total": *\([0-9][0-9]*\).*/\1/p'
}
imap_greets() { timeout 2 bash -c "exec 3<>/dev/tcp/$ADDR/$IMAP_PORT && head -c 4 <&3" 2>/dev/null | grep -q '^\* OK'; }
smtp_greets() { timeout 2 bash -c "exec 3<>/dev/tcp/$ADDR/$SMTP_PORT && head -c 3 <&3" 2>/dev/null | grep -q '^220'; }

stop_one() {
  if exists "$1"; then
    "$P" stop -t 5 "$1" >/dev/null 2>&1
    "$P" rm -f --ignore "$1" >/dev/null 2>&1
    exists "$1" && { say "$1 would not go"; return 1; }
    say "$1 stopped and removed"
  fi
  return 0
}

check() {
  local ok=0 b a p
  [ -s "$PWF" ] || { say "no password (state/password): not up"; return 1; }
  for c in "$IMAP_C" "$SMTP_C"; do
    running "$c" || { say "$c is not running"; ok=1; continue; }
    for p in $(published "$c"); do
      case "$p" in "$ADDR":*) ;; *) say "$c is published on $p, not on $ADDR only"; ok=1;; esac
    done
  done
  [ $ok = 0 ] || return 1
  python3 -I -B "$HERE/bench-check.py" imap "$ADDR" "$IMAP_PORT" "$BENCH" "$PWF" || ok=1
  b=$(mailpit_total)
  python3 -I -B "$HERE/bench-check.py" smtp "$ADDR" "$SMTP_PORT" "$BENCH" "$PWF" || ok=1
  a=$(mailpit_total)
  if [ -n "$b" ] && [ -n "$a" ] && [ "$a" -gt "$b" ]; then
    say "mailpit holds the message ($b before, $a after)"
  else
    say "mailpit's count did not rise (before '${b}', after '${a}')"; ok=1
  fi
  [ $ok = 0 ] && say "check ok" || say "check FAILED"
  return $ok
}

up() {
  if running "$IMAP_C" && running "$SMTP_C" && [ -s "$PWF" ] && [ -s "$USERS" ]; then
    say "already up (imap $ADDR:$IMAP_PORT, smtp $ADDR:$SMTP_PORT); nothing changed"
    return 0
  fi
  ip -4 -o addr show 2>/dev/null | grep -q " $ADDR/" || { say "$ADDR is not an address of this host"; return 1; }
  # a half-up bench (one container, or one without its password) is taken down first: a new run, a new password
  stop_one "$IMAP_C" || return 1
  stop_one "$SMTP_C" || return 1
  port_taken "$IMAP_PORT" && { say "port $IMAP_PORT is taken by another server"; return 1; }
  port_taken "$SMTP_PORT" && { say "port $SMTP_PORT is taken by another server"; return 1; }
  umask 077
  mkdir -p "$STATE" && chmod 700 "$STATE" || return 1
  rm -f "$PWF" "$USERS"
  # url-safe characters only: the device script puts it in JSON and a shell word without escaping
  python3 -I -c 'import secrets; print(secrets.token_urlsafe(18))' > "$PWF" || return 1
  chmod 600 "$PWF"
  # dovecot's passwd-file: the address and a salted SHA-512 of the password ({SSHA512}); readable by the container's
  # vmail user (the file is mounted; the state folder itself stays 0700)
  python3 -I - "$PWF" "$BENCH" > "$USERS" <<'EOPY' || return 1
import base64, hashlib, os, sys
pw = open(sys.argv[1], encoding="ascii").read().strip().encode()
salt = os.urandom(16)
print(sys.argv[2] + ":{SSHA512}" + base64.b64encode(hashlib.sha512(pw + salt).digest() + salt).decode())
EOPY
  chmod 644 "$USERS"
  # the image's imap-login carries the file capability cap_sys_chroot: with it dropped too, its exec fails (EPERM)
  if ! "$P" run -d --rm --name "$IMAP_C" \
        -p "$ADDR:$IMAP_PORT:31143" \
        -v "$HERE/dovecot.conf:/etc/dovecot/dovecot.conf:ro" \
        -v "$USERS:/etc/dovecot/bench-users:ro" \
        --tmpfs /srv/vmail:rw,size=16m,mode=1777 \
        --cap-drop=all --cap-add=SYS_CHROOT --security-opt no-new-privileges \
        "$IMAP_IMG" >/dev/null; then
    say "$IMAP_C did not start"; return 1
  fi
  if ! "$P" run -d --rm --name "$SMTP_C" \
        -p "$ADDR:$SMTP_PORT:1025" \
        --cap-drop=all --security-opt no-new-privileges \
        "$SMTP_IMG" --listen 127.0.0.1:8025 --smtp-auth-accept-any --smtp-auth-allow-insecure --smtp-disable-rdns --max 100 >/dev/null; then
    say "$SMTP_C did not start"; stop_one "$IMAP_C"; return 1
  fi
  local i
  for i in $(seq 1 40); do
    imap_greets && smtp_greets && break
    sleep 0.5
  done
  if ! imap_greets || ! smtp_greets; then
    say "the servers did not answer on $ADDR:$IMAP_PORT and $ADDR:$SMTP_PORT; their last lines:"
    "$P" logs --tail 15 "$IMAP_C" 2>&1 | sed 's/^/  imap: /'
    "$P" logs --tail 15 "$SMTP_C" 2>&1 | sed 's/^/  smtp: /'
    down; return 1
  fi
  say "up (imap $ADDR:$IMAP_PORT, smtp $ADDR:$SMTP_PORT, user $BENCH, the password in state/password)"
  check
}

down() {
  local r=0
  stop_one "$IMAP_C" || r=1
  stop_one "$SMTP_C" || r=1
  rm -f "$PWF" "$USERS"
  [ -e "$ADDED" ] && say "NOTE: the device still holds the bench account (account add ran, account remove did not):" \
    "run \`$0 account remove\` (needs no password), or see README.md, removing by hand"
  [ $r = 0 ] && say "down"
  return $r
}

status() {
  local c p
  for c in "$IMAP_C" "$SMTP_C"; do
    if running "$c"; then say "$c running on $(echo $(published "$c"))"
    elif exists "$c"; then say "$c exists, not running"
    else say "$c absent"; fi
  done
  [ -s "$PWF" ] && say "a run's password exists (state/password)" || say "no password (not up)"
  [ -e "$ADDED" ] && say "the device was given the bench account (account add) and it has not been removed since"
  if running "$IMAP_C" && [ -s "$PWF" ]; then
    python3 -I -B "$HERE/bench-check.py" imap "$ADDR" "$IMAP_PORT" "$BENCH" "$PWF"
  fi
}

account() {
  local DEV="$ROOT/build/webos-oe/dev-sh.sh" S="$ROOT/tools/device/mail-bench-account.sh" r
  case "${1:-}" in
    add)
      [ -s "$PWF" ] || { say "not up: no password to give the device"; return 1; }
      running "$IMAP_C" && running "$SMTP_C" || { say "not up: the device's validators need both servers"; return 1; }
      "$DEV" -t 300 "$S" ADD "$(cat "$PWF")"; r=$?
      [ $r = 0 ] && : > "$ADDED"
      return $r;;
    remove)
      "$DEV" -t 180 "$S" REMOVE; r=$?
      [ $r = 0 ] && rm -f "$ADDED"
      return $r;;
    status)
      "$DEV" -t 90 "$S" STATUS;;
    *) echo "usage: $0 account add|remove|status"; return 2;;
  esac
}

case "${1:-}" in
  up) up;;
  down) down;;
  status) status;;
  check) check;;
  account) shift; account "$@";;
  *) echo "usage: $0 up|down|status|check|account add|remove|status"; exit 2;;
esac
