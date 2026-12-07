#!/bin/bash
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# mail-account.sh up|down SHELL (host side): the mail bench's throwaway account on the device while a script keeps the
# picture of the Email app's new message (links-r5-*.test; cavekit-email-phone-links.md R5, R7). The Email app writes
# a new message for a mailto: only when the device has a mail account; with none its launch opens the account setup.
# Everything goes through tools/host/mail-bench/mail-bench.sh (its README.md: the bench, the account, the risks):
#   up    REFUSED when 192.168.1.245:1143 or :1587 is held by anything but the bench's own running container (a server
#         of someone else's is never stopped or shared). KEPT when the bench is up and its account was added since the
#         bench's password was made (state/device-account-added newer than state/password): by an earlier up of this
#         fixture, or by hand before the run. Else `mail-bench.sh up` when the bench is down (a new password), then
#         `mail-bench.sh account add` (the device's account, recorded on the device). What this fixture itself brought
#         up is written in state/fixture-made, one word a line: "bench", "account".
#   down  `mail-bench.sh account remove`, then `mail-bench.sh down`, for what state/fixture-made names and for nothing
#         else: a bench or an account that was up before the run is left as it was found.
# finger-run.py calls up before each script and down after it and keeps no fixture up for a later script (only a corpus
# title's), so each links-r5 script pays a whole add and remove: up 15 to 50 s (two containers started and checked, the
# device's IMAP and SMTP validation, createAccount, its first sync up to 90 s at most) and down 10 to 50 s (deleteAccount
# and its mail account gone, up to 40 s at most; the containers stopped), and the device shows "Removing account" for a
# few seconds after each script. To pay it once a run: `mail-bench.sh up` and `mail-bench.sh account add` by hand
# before the run (every up then says "kept", every down leaves them), `account remove` and `down` by hand after it.
# One line on stdout (finger-run keeps a fixture's last line in the report's note), "mail account (SHELL): ...". The
# commands' own output goes to a private temporary folder, removed at the end; the password is never printed (it is
# never in their output, and the line is scrubbed of it all the same). Exit 1 when refused or failed: the script then
# fails its first check, the device's record of the bench account (/media/internal/.jihad-mail-bench-account).
set -u
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"; ROOT="$(cd "$HERE/../../../../.." && pwd)"
MB="$ROOT/tools/host/mail-bench/mail-bench.sh"
STATE="$ROOT/tools/host/mail-bench/state"
PWF="$STATE/password"
USERS="$STATE/bench-users"
ADDED="$STATE/device-account-added"
MADE="$STATE/fixture-made"
P=/usr/sbin/podman
ADDR=192.168.1.245
IMAP_C=jihad-mail-bench-imap
SMTP_C=jihad-mail-bench-smtp
case "${2:-}" in enyo|mochi|mojo) ;; *) echo "mail account: shell?"; exit 2;; esac
V=$2
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT

# the one line: the run's password, should it ever be in a command's words, replaced
say() {
  local l="mail account ($V): $*" pw=""
  [ -s "$PWF" ] && pw=$(head -1 "$PWF")
  [ -n "$pw" ] && l=${l//"$pw"/<password>}
  printf '%s\n' "$(printf '%s' "$l" | tr -d '\r\n' | cut -c1-400)"
}
# what a command said, as one clause: its "mail bench" lines (the host's and the device's), joined
said() { grep -a '^mail bench' "$1" | sed 's/^mail bench\( account\)\{0,1\}: //' | tr '\n' ';' | sed 's/;$//; s/;/; /g' | cut -c1-260; }
running() { [ "$("$P" container inspect -f '{{.State.Running}}' "$1" 2>/dev/null)" = true ]; }
# each listener on the host's TCP port $1, as ss writes its local address
listeners() { ss -ltnH 2>/dev/null | awk -v p=":$1" '{ a = $4; if (length(a) > length(p) && substr(a, length(a) - length(p) + 1) == p) print a }'; }
# the listeners on port $1 that are not container $2's own publishing on the bench's address
foreign() {
  local l own=""
  running "$2" && "$P" port "$2" 2>/dev/null | grep -q -- "-> $ADDR:$1\$" && own="$ADDR:$1"
  for l in $(listeners "$1"); do [ "$l" = "$own" ] || echo "$l"; done
}
made() { grep -qx "$1" "$MADE" 2>/dev/null; }
mark() { made "$1" || { mkdir -p "$STATE" && chmod 700 "$STATE" && echo "$1" >> "$MADE"; }; }

up() {
  local f p c r bench note
  for p in 1143:$IMAP_C 1587:$SMTP_C; do
    f=$(foreign "${p%%:*}" "${p#*:}" | tr '\n' ' ')
    [ -z "$f" ] || { say "REFUSED: port ${p%%:*} is held by something not the bench's own (${f% }); nothing started, nothing stopped"; return 1; }
  done
  bench=0; running "$IMAP_C" && running "$SMTP_C" && [ -s "$PWF" ] && [ -s "$USERS" ] && bench=1
  if [ $bench = 1 ] && [ -e "$ADDED" ] && [ "$ADDED" -nt "$PWF" ]; then
    if made account; then say "kept: the bench up and its account on the device since this bench's password (both of an earlier up of this fixture; taken down at its down)"
    else say "kept: the bench up and its account on the device since this bench's password (up before the run: left as found at down)"; fi
    return 0
  fi
  if [ $bench = 0 ]; then
    mark bench
    "$MB" up > "$T/up" 2>&1 || { say "the bench did not come up: $(said "$T/up")"; return 1; }
    note="the bench up (a new password, host check ok)"
  else
    note="the bench up before the run (left as found at down)"
  fi
  mark account
  "$MB" account add > "$T/add" 2>&1; r=$?
  case $r in
    0) say "$note; account added: $(said "$T/add")";;
    3) say "$note; account added, but its mail account was not seen in 90 s (the Email app may not compose): $(said "$T/add")"; return 1;;
    *) say "$note; account NOT added (exit $r): $(said "$T/add")"; return 1;;
  esac
}

down() {
  local out="" keep=""
  if ! [ -s "$MADE" ]; then say "down: nothing of this fixture's (a bench or account up before the run is left as found)"; return 0; fi
  if made account; then
    if "$MB" account remove > "$T/rm" 2>&1; then out="account removed: $(said "$T/rm")"
    else out="the account NOT removed (run mail-bench.sh account remove): $(said "$T/rm")"; keep=account; fi
  fi
  if made bench; then
    if "$MB" down > "$T/down" 2>&1; then out="${out:+$out; }the bench down"
    else out="${out:+$out; }the bench NOT down: $(said "$T/down")"; keep="$keep bench"; fi
  fi
  if [ -n "$keep" ]; then printf '%s\n' $keep > "$MADE"; else rm -f "$MADE"; fi
  say "down: $out"
  [ -z "$keep" ]
}

case "${1:-}" in
  up) up;;
  down) down;;
  *) echo "mail account: up|down?"; exit 2;;
esac
