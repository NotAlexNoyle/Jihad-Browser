#!/bin/sh
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# mail-bench-account.sh ADD PASSWORD | REMOVE | STATUS (DEVICE side, BusyBox ash): the mail bench's throwaway IMAP
# account on the TouchPad, so that the Email app opens a new message for a mailto: link instead of its account setup
# (cavekit-email-phone-links.md R5, R7; the Email app's nowindow/source/Launch.js: no account, the setup card).
# Run by build/webos-oe/dev-sh.sh, normally through tools/host/mail-bench/mail-bench.sh account add|remove|status,
# with the host's mail bench up (tools/host/mail-bench/README.md).
#
# The account: IMAP template com.palm.imap (its one capability com.palm.imap.mail), the made-up user
# bench@jihad-bench.test, IMAP 192.168.1.245:1143 and SMTP 192.168.1.245:1587, no encryption, the run's password.
# It is made the way the Email app's own manual setup makes one (accounts/source/AccountWizard.js, ManualConfig.js,
# ProtocolSettings.js and the accounts library's createAccount), each call made AS the Email app (luna-send -a
# com.palm.app.email), the caller the IMAP template's writePermissions name:
#   palm://com.palm.service.accounts/listAccountTemplates {"capability":"MAIL"}     the IMAP template is there
#   palm://com.palm.imap/validateAccount   the inbound settings: the server takes the user and the password
#   palm://com.palm.smtp/validateAccount   the outbound settings (refused: said, and the account is still made, as the
#                                          Email app's "create anyway" makes it)
#   palm://com.palm.service.accounts/createAccount {templateId, capabilityProviders, username, alias, credentials,
#                                          config}: the accounts service stores it and calls the transport's onCreate
#                                          (palm://com.palm.imap/accountCreated), which makes com.palm.mail.account
# then, once the transport's com.palm.mail.account is there and its first sync has found the drafts folder, the Email
# app's own settings path (a db merge of com.palm.mail.account:1) sets Manual sync and notifications off, so that
# the account neither holds a connection to the host nor raises a notification between rounds.
#
#   ADD PASSWORD  an earlier recorded bench account removed first (its password was an earlier run's); the account made;
#                 its _id written to /media/internal/.jihad-mail-bench-account (the record). Exit 0: made, recorded
#                 and its mail account ready; 3: made and recorded, the transport's mail account not seen in time;
#                 1: not made (or made and not recorded: said, with the id to remove by hand); 2: usage.
#   REMOVE        deletes ONLY the account whose _id the record holds, and only when that account is the bench
#                 account (template com.palm.imap, the bench address), through
#                 palm://com.palm.service.accounts/deleteAccount {"accountId": ID} as the Email app; then the record.
#                 Never any other account: no record, nothing removed.
#   STATUS        each account's templateId and _id (no user names: "bench" marks the made-up bench address, nothing
#                 else is said of an account), the record, and the bench account's mail account.
# The password is an argument (the host's state/password, generated per run): it goes into the luna-send calls'
# JSON and is never printed; a validator's reply carries it back in its credentials, so no reply is printed whole,
# only its error fields.
REC=/media/internal/.jihad-mail-bench-account
HOST=192.168.1.245
IMAP_PORT=1143
SMTP_PORT=1587
BENCH=bench@jihad-bench.test
ALIAS="Jihad Bench"
TPL=com.palm.imap
CAP=com.palm.imap.mail
AS=com.palm.app.email
ACC=palm://com.palm.service.accounts

say() { echo "mail bench account: $*"; }
q() { luna-send -n 1 "$@" 2>&1; }
qa() { luna-send -n 1 -a $AS "$@" 2>&1; }
good() { echo "$1" | grep -q '"returnValue": *true'; }
# a reply's error fields and nothing else
why() {
  local f v out
  out=""
  for f in errorCode mailErrorCode errorText; do
    v=$(echo "$1" | tr -d '\012' | sed -n "s/.*\"$f\": *\"\{0,1\}\([^\",}]*\).*/\1/p" | cut -c1-120)
    [ -n "$v" ] && out="$out $f=$v"
  done
  echo "${out:- no error field}"
}
# a db8 id: letters, digits, + _ . - only (nothing else is ever put in a payload or the record)
idok() { [ -n "$1" ] && case "$1" in *[!A-Za-z0-9+_.-]*) return 1;; *) return 0;; esac; }
# the objects one level inside a reply ({"results":[{..},..]} or {"result":{..}}): "templateId _id bench|other" per
# object; "bench" when its username is the bench address. A small JSON reader (strings, escapes, nesting) in awk.
JAWK='
{ s = s $0 " " }
END {
  n = length(s); d = 0; key = ""; id = ""; tp = ""; un = ""; i = 1
  while (i <= n) {
    c = substr(s, i, 1)
    if (c == "\"") {
      j = i + 1; v = ""
      while (j <= n) {
        ch = substr(s, j, 1)
        if (ch == "\\") { v = v substr(s, j, 2); j += 2; continue }
        if (ch == "\"") break
        v = v ch; j++
      }
      i = j + 1
      while (i <= n && index(" \t\r", substr(s, i, 1)) > 0) i++
      if (i <= n && substr(s, i, 1) == ":") { key = v; i++; continue }
      if (d == 2) {
        if (key == "_id") id = v
        else if (key == "templateId") tp = v
        else if (key == "username") un = v
      }
      key = ""
      continue
    }
    if (c == "{") { d++; if (d == 2) { id = ""; tp = ""; un = "" } }
    else if (c == "}") {
      if (d == 2 && id != "") { if (tp == "") tp = "-"; print tp " " id " " (un == B ? "bench" : "other") }
      d--
    }
    else if (c == ",") key = ""
    i++
  }
}'
objs() { echo "$1" | awk -v B="$BENCH" "$JAWK"; }
# every account the accounts service lists (not those being deleted), as objs gives them; 1 when unreadable
ACCOUNTS=""
accounts() {
  local r
  r=$(q $ACC/listAccounts '{}')
  good "$r" || { say "the accounts could not be listed:$(why "$r")"; return 1; }
  ACCOUNTS=$(objs "$r")
  return 0
}
# the transport's com.palm.mail.account for account $1: MID its _id, DRAFTS its drafts folder (empty when not known)
MID=""; DRAFTS=""
mailacct() {
  local r
  MID=""; DRAFTS=""
  r=$(qa palm://com.palm.db/find "{\"query\":{\"from\":\"com.palm.mail.account:1\",\"where\":[{\"prop\":\"accountId\",\"op\":\"=\",\"val\":\"$1\"}]}}")
  good "$r" || return 1
  MID=$(objs "$r" | head -1 | cut -d' ' -f2)
  DRAFTS=$(echo "$r" | tr -d '\012' | sed -n 's/.*"draftsFolderId": *"\([^"]*\)".*/\1/p')
  return 0
}
internal_rw() {
  grep -q ' /media/internal ' /proc/mounts || { say "/media/internal is not mounted (USB drive mode?): no record can be kept, nothing done"; return 1; }
  : > /media/internal/.jihad-mail-bench-probe 2>/dev/null || { say "/media/internal is not writable: nothing done"; return 1; }
  rm -f /media/internal/.jihad-mail-bench-probe
}

remove() {
  local id t r k
  [ -f "$REC" ] || { say "nothing recorded ($REC absent): nothing removed"; return 0; }
  id=$(head -1 "$REC")
  idok "$id" || { say "the record holds no account id: kept as it is, nothing removed"; return 1; }
  accounts || return 1
  t=$(echo "$ACCOUNTS" | awk -v I="$id" '$2 == I { print $1 " " $3 }')
  if [ -z "$t" ]; then
    rm -f "$REC"; sync
    say "the recorded account $id is not listed (removed already): the record removed"
    return 0
  fi
  [ "$t" = "$TPL bench" ] || { say "the recorded account $id is not the bench account ($t): nothing removed, the record kept"; return 1; }
  r=$(qa $ACC/deleteAccount "{\"accountId\":\"$id\"}")
  good "$r" || { say "deleteAccount refused $id:$(why "$r"); the record kept"; return 1; }
  rm -f "$REC"; sync
  say "removed: $TPL $id (deleteAccount took it; the record removed)"
  # the accounts service finishes in the background: the transport's onDelete takes its mail account and folders
  k=0
  while [ $k -lt 40 ]; do
    mailacct "$id" && [ -z "$MID" ] && { say "its mail account is gone too (${k} s)"; return 0; }
    sleep 2; k=$((k + 2))
  done
  say "its mail account was still there after 40 s (the transport's onDelete is slow or failed): see STATUS later"
  return 0
}

add() {
  local pw r id t k
  pw=$1
  [ -n "$pw" ] || { say "ADD needs the run's password (tools/host/mail-bench/mail-bench.sh account add gives it)"; return 2; }
  case "$pw" in *[!A-Za-z0-9_-]*) say "the password holds characters other than A-Z a-z 0-9 _ -: refused (it goes into JSON as it is)"; return 2;; esac
  internal_rw || return 1
  if [ -f "$REC" ]; then
    say "an earlier bench account is recorded: removing it first (its password was an earlier run's)"
    remove || return 1
  fi
  accounts || return 1
  t=$(echo $(echo "$ACCOUNTS" | awk -v T="$TPL" '$1 == T && $3 == "bench" { print $2 }'))
  [ -z "$t" ] || { say "a bench account no record names is there ($t): remove it by hand (tools/host/mail-bench/README.md), then ADD again"; return 1; }
  r=$(q $ACC/listAccountTemplates '{"capability":"MAIL"}')
  good "$r" || { say "the account templates could not be listed:$(why "$r")"; return 1; }
  echo "$r" | grep -q "\"templateId\": *\"$TPL\"" && echo "$r" | grep -q "\"id\": *\"$CAP\"" \
    || { say "no $TPL template with the capability $CAP on this device: nothing done"; return 1; }
  r=$(qa palm://com.palm.imap/validateAccount "{\"username\":\"$BENCH\",\"password\":\"$pw\",\"config\":{\"username\":\"$BENCH\",\"email\":\"$BENCH\",\"server\":\"$HOST\",\"domain\":\"\",\"port\":$IMAP_PORT,\"encryption\":\"none\"}}")
  good "$r" || { say "the IMAP validator refused $HOST:$IMAP_PORT:$(why "$r") (is the host's mail bench up?): nothing made"; return 1; }
  say "IMAP $HOST:$IMAP_PORT validated"
  r=$(qa palm://com.palm.smtp/validateAccount "{\"username\":\"$BENCH\",\"password\":\"$pw\",\"config\":{\"username\":\"$BENCH\",\"server\":\"$HOST\",\"port\":$SMTP_PORT,\"encryption\":\"none\",\"useSmtpAuth\":true}}")
  if good "$r"; then say "SMTP $HOST:$SMTP_PORT validated"
  else say "the SMTP validator refused $HOST:$SMTP_PORT:$(why "$r"); the account is made with these SMTP settings anyway"; fi
  r=$(qa $ACC/createAccount "{\"templateId\":\"$TPL\",\"capabilityProviders\":[{\"id\":\"$CAP\"}],\"username\":\"$BENCH\",\"alias\":\"$ALIAS\",\"credentials\":{\"common\":{\"password\":\"$pw\"},\"smtp\":{\"password\":\"$pw\"}},\"config\":{\"username\":\"$BENCH\",\"email\":\"$BENCH\",\"server\":\"$HOST\",\"domain\":\"\",\"port\":$IMAP_PORT,\"encryption\":\"none\",\"smtpConfig\":{\"username\":\"$BENCH\",\"server\":\"$HOST\",\"port\":$SMTP_PORT,\"encryption\":\"none\",\"useSmtpAuth\":true}}}")
  good "$r" || { say "createAccount refused:$(why "$r"): nothing made"; return 1; }
  id=$(objs "$r" | awk -v T="$TPL" '$1 == T { print $2 }' | head -1)
  if ! idok "$id"; then
    accounts && id=$(echo "$ACCOUNTS" | awk -v T="$TPL" '$1 == T && $3 == "bench" { print $2 }' | head -1)
  fi
  idok "$id" || { say "createAccount answered true but no account id was read: STATUS, then remove it by hand (README.md)"; return 1; }
  if ! { echo "$id" > "$REC.new" && mv "$REC.new" "$REC"; }; then
    say "made $TPL $id but could not record it in $REC: remove it by hand (README.md)"; return 1
  fi
  sync
  say "added: $TPL $id (recorded in $REC)"
  # the transport's mail account, and its first sync's drafts folder
  k=0
  while [ $k -lt 90 ]; do
    mailacct "$id" && [ -n "$MID" ] && [ -n "$DRAFTS" ] && break
    sleep 3; k=$((k + 3))
  done
  if [ -z "$MID" ]; then
    say "its mail account (com.palm.mail.account) was not there after 90 s: the Email app may not compose from it"
    return 3
  fi
  [ -n "$DRAFTS" ] && say "its mail account is there and its first sync found the drafts folder (${k} s)" \
    || say "its mail account is there; the drafts folder is not known yet (the first sync has not finished)"
  r=$(qa palm://com.palm.db/merge "{\"objects\":[{\"_id\":\"$MID\",\"syncFrequencyMins\":0,\"notifications\":{\"enabled\":false,\"type\":\"mute\"}}]}")
  good "$r" && say "set: Manual sync, notifications off" || say "Manual sync and notifications off could not be set:$(why "$r")"
  return 0
}

status() {
  local rec r t i b m
  rec=""; [ -f "$REC" ] && rec=$(head -1 "$REC")
  r=$(q $ACC/listAccountTemplates '{"capability":"MAIL"}')
  if echo "$r" | grep -q "\"templateId\": *\"$TPL\""; then say "template $TPL: present"; else say "template $TPL: ABSENT"; fi
  accounts || return 1
  if [ -z "$ACCOUNTS" ]; then say "no accounts"; else
    say "accounts (templateId _id):"
    echo "$ACCOUNTS" | while read t i b; do
      m=""; [ "$b" = bench ] && m=" [bench address]"; [ -n "$rec" ] && [ "$i" = "$rec" ] && m="$m [recorded]"
      echo "  $t $i$m"
    done
  fi
  if [ -z "$rec" ]; then say "no record ($REC absent)"; return 0; fi
  idok "$rec" || { say "the record holds no account id"; return 1; }
  if echo "$ACCOUNTS" | awk -v I="$rec" '$2 == I { f = 1 } END { exit !f }'; then
    if mailacct "$rec" && [ -n "$MID" ]; then
      [ -n "$DRAFTS" ] && say "recorded $rec: listed; its mail account is there, drafts folder known" \
        || say "recorded $rec: listed; its mail account is there, drafts folder not known yet"
    else say "recorded $rec: listed; no mail account for it"; fi
  else
    say "recorded $rec: NOT listed (removed or being removed); REMOVE clears the record"
  fi
}

case "$1" in
  ADD) add "$2";;
  REMOVE) remove;;
  STATUS) status;;
  *) echo "usage: mail-bench-account.sh ADD PASSWORD | REMOVE | STATUS"; exit 2;;
esac
