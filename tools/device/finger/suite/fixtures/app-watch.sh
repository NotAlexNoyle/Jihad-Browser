#!/bin/bash
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# app-watch.sh up|down SHELL (host side): what the system's Email, Phone and Messaging apps did while an email or phone
# links script ran (links-way-*.test; cavekit-email-phone-links.md R4, R6, R7), read OUTSIDE the browser's logs (R7:
# "judged by an instrument a script reads outside the browser's logs ... never by a log line of the browser's"), into
# files under /tmp/jihad-fl-apps that the script's `expect file` and `expect no-file` read. A watcher on the device
# (its source below) reads, once a second:
#   the system's list of running apps (palm://com.palm.applicationManager/running), for com.palm.app.email,
#   com.palm.app.phone and com.palm.app.messaging:
#     APP.shut      there while APP is not running (gone: the app was seen running)
#     APP.opened    "opened N": how many times APP went from not running to running since the watcher began
#     APP.resident  APP was running when the watcher began, and has not stopped since: it is no opening of the script's,
#                   its `opened` stays 0 (the script's check fails, the start's note says why), and it holds no read back
#   and, while the Phone app runs, the call state the system's UI itself follows (palm://com.palm.audio/phone/status,
#   its "active": LunaSysMgr's DisplayManager subscribes to the same):
#     call-active   made the first time a reading says a call is active (never removed: a call was placed)
#     calls.state   "call state read ok, ..." or "call state unreadable: ..."
#   then, once none of the three apps the script opened has run for three readings (each opened app closed, and a
#   draft it saved on its way out in the database), it reads what such an app or the card could have left:
#     the Email app's drafts: com.palm.email:1 in each mail account's drafts folder (com.palm.mail.account:1's
#       draftsFolderId), read as the Email app (luna-send -a com.palm.app.email). Its compose saves a draft when it is
#       closed with a change a person typed (compose/source/Compose.js in the SDK's copy of the app: unloadHandler,
#       draftIsDirty set only by oninput), never for what a mailto: filled in: none is expected
#     Messaging's drafts: com.palm.message:1 in the folder "drafts", read as Messaging (its ComposeView saves the text
#       field as a draft when it is left holding text: an sms: body put there is such text)
#     the card's history (Enyo and Mochi: the shell's own db8 kind, by its url index): entries whose address begins
#       mailto:, MAILTO:, tel: or sms:. Mojo keeps its history in the card's localStorage, which this does not read
#     new-email-draft-ID, new-message-draft-ID, new-history-ID   one file for each that was not there at the start
#     reads.state   "email drafts read ok: ...", "message drafts read ok: ...", "history read ok: ..." (or why not)
#     reads.owed    there from an app's opening until those reads were made after it closed
# NOTHING IS REMOVED from the Email app, Messaging or the history: a draft or an entry that appears is reported (its
# file, the down's line), never deleted; the script fails and the person's data stays theirs. A script that opens one of
# the apps closes it itself (card-away APP, then card-back: the application manager's close by the app's process
# number) and never taps inside it (the Phone app is never asked to dial).
#   up:   the watcher of an earlier run ended (by the numbers it wrote, each checked against its command line), the
#         folder made anew, the watcher started (its stdin a pipe that never ends: luna-send quits at its stdin's end
#         before an answer comes), its start's readings said (the report's note)
#   down: the watcher ended the same way, the folder removed (this fixture's own name, made by its up: nothing else on
#         the device is touched); what was reported said
# The watcher ends by itself when its folder goes, at a stop file, or after 70 minutes (a run that never came down; a script's ceiling is an hour at most).
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"; ROOT="$(cd "$HERE/../../../../.." && pwd)"
. "$ROOT/build/webos-oe/host-path.sh" 2>/dev/null
case "${2:-}" in enyo|mochi|mojo) ;; *) echo "app watch: shell?"; exit 2;; esac
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
D=/tmp/jihad-fl-apps
# ends the watcher and its pipe's holder of an earlier up, by the numbers it wrote (device side)
STOP='if [ -f '$D'/pids ]; then for p in $(cat '$D'/pids); do case "$(tr "\0" " " < /proc/$p/cmdline 2>/dev/null)" in *jihad-fl-apps*|"sleep 4300"*) kill $p 2>/dev/null;; esac; done; fi'
if [ "$1" = up ]; then
  {
    echo "D=$D"
    echo "$STOP"
    echo 'rm -rf $D; mkdir -p $D'
    echo "cat > \$D/watch.sh <<'EOW'"
    cat <<'EOW'
# the watcher (busybox sh): sh watch.sh SHELL, its stdin a pipe from the holder (a `sleep 4300` whose pid is in
# $D/holder): luna-send quits at its stdin's end before an answer comes
V=$1
D=/tmp/jihad-fl-apps
echo $$ > $D/watcher
APPS="com.palm.app.email com.palm.app.phone com.palm.app.messaging"
case $V in enyo) BID=net.riverstonerelay.jihad-browser;; mochi) BID=net.riverstonerelay.jihad-browser-mochi;; *) BID="";; esac
T0=$(cut -d. -f1 /proc/uptime)
q() { luna-send -n 1 "$@" 2>&1; }
good() { echo "$1" | grep -q '"returnValue": *true'; }
ids() { echo "$1" | tr ',{}' '   ' | tr ' ' '\012' | sed -n 's/.*"_id": *"\([^"]*\)".*/\1/p' | tr '\012' ' '; }
short() { echo "$1" | tr -d '\012' | cut -c1-140; }
count() { set -- $1; echo $#; }
# each reader leaves the ids in OUT, or the reason in WHY and returns 1
email_drafts() {
  local a f r
  OUT=""; WHY=""
  a=$(q -a com.palm.app.email palm://com.palm.db/find '{"query":{"from":"com.palm.mail.account:1"}}')
  good "$a" || { WHY="the mail accounts could not be read: $(short "$a")"; return 1; }
  for f in $(echo "$a" | tr ',{}' '   ' | tr ' ' '\012' | sed -n 's/.*"draftsFolderId": *"\([^"]*\)".*/\1/p'); do
    r=$(q -a com.palm.app.email palm://com.palm.db/find '{"query":{"from":"com.palm.email:1","where":[{"prop":"folderId","op":"=","val":"'"$f"'"}],"select":["_id"],"limit":500}}')
    good "$r" || { WHY="the drafts folder $f could not be read: $(short "$r")"; return 1; }
    OUT="$OUT $(ids "$r")"
  done
  OUT=$(echo $OUT); return 0
}
message_drafts() {
  local r
  OUT=""; WHY=""
  r=$(q -a com.palm.app.messaging palm://com.palm.db/find '{"query":{"from":"com.palm.message:1","where":[{"prop":"folder","op":"=","val":"drafts"}],"select":["_id"],"limit":500}}')
  good "$r" || { WHY="Messaging's drafts could not be read: $(short "$r")"; return 1; }
  OUT=$(echo $(ids "$r")); return 0
}
history() {
  local p r
  OUT=""; WHY=""
  [ -n "$BID" ] || { WHY="Mojo keeps its history in the card's localStorage, not read here"; return 1; }
  for p in mailto: MAILTO: tel: sms:; do
    r=$(q -a $BID palm://com.palm.db/find '{"query":{"from":"'"$BID"'.history:1","where":[{"prop":"url","op":"%","val":"'"$p"'"}],"select":["_id"],"limit":500}}')
    good "$r" || { WHY="the history could not be read: $(short "$r")"; return 1; }
    OUT="$OUT $(ids "$r")"
  done
  OUT=$(echo $OUT); return 0
}
# a file for each id of NOW ($3) that BASE ($2) does not hold
mark_new() {
  local id
  for id in $3; do case " $2 " in *" $id "*) ;; *) : > "$D/new-$1-$(echo "$id" | sed 's/[^A-Za-z0-9]/_/g')";; esac; done
}
call_read() {
  local r
  r=$(q palm://com.palm.audio/phone/status '{}')
  case "$r" in
    *'"active": true'*|*'"active":true'*) : > $D/call-active; CALLS="a call active"; CALLN=$((CALLN + 1));;
    *'"active": false'*|*'"active":false'*) CALLN=$((CALLN + 1)); [ -f $D/call-active ] || CALLS="no call";;
    *) CALLS="unreadable: $(short "$r")";;
  esac
  case "$CALLS" in unreadable*) echo "call state $CALLS" > $D/calls.state;; *) echo "call state read ok, $CALLS ($CALLN readings)" > $D/calls.state;; esac
}
# the start's readings: the bases the later ones are held against
if email_drafts; then BE=$OUT; SE="email drafts read ok: $(count "$BE") at the start"; else BE=""; SE="email drafts unreadable at the start: $WHY"; fi
if message_drafts; then BM=$OUT; SM="message drafts read ok: $(count "$BM") at the start"; else BM=""; SM="message drafts unreadable at the start: $WHY"; fi
if history; then BH=$OUT; SH="history read ok: $(count "$BH") mailto:, tel: or sms: entries at the start"; else BH=""; SH="history not read: $WHY"; fi
CALLN=0; CALLS=""; call_read
# Email, Phone and Messaging run in the background on this device (m2, 2026-12-06: all three were listed at every
# script's start, so no opening was ever counted): one running at the start is closed by its process numbers, as
# card-back closes it after each opening, and then counted shut; one that will not close stays resident (noted).
r=$(q palm://com.palm.applicationManager/running '{}'); ON=""; CL=""
for a in $APPS; do
  case "$r" in
    *"\"$a\""*)
      for pid in $(echo "$r" | tr ',' '\012' | grep -A1 "\"$a\"" | grep processid | sed 's/.*"processid": *"\([0-9]*\)".*/\1/'); do
        q palm://com.palm.applicationManager/close '{"processId":"'"$pid"'"}' > /dev/null; done
      CL="$CL $a";;
  esac
done
[ -n "$CL" ] && sleep 3 && r=$(q palm://com.palm.applicationManager/running '{}')
for a in $APPS; do
  echo "opened 0" > $D/$a.opened
  case "$r" in *"\"$a\""*) ON="$ON $a"; : > $D/$a.resident;; *) echo shut > $D/$a.shut;; esac
done
printf '%s\n%s\n%s\n' "$SE" "$SM" "$SH" > $D/reads.state
echo "app watch ($V): $SE; $SM; $SH; $(cat $D/calls.state); closed at the start:${CL:- none}; still running:${ON:- none}" > $D/start.txt
: > $D/ready
READS=0; QUIET=0
read_all() {
  local e m h
  READS=$((READS + 1))
  case "$SE" in *"read ok"*) if email_drafts; then mark_new email-draft "$BE" "$OUT"; e="email drafts read ok: $(count "$OUT") ($(count "$BE") at the start)"; else e="email drafts unreadable: $WHY"; fi;; *) e="$SE";; esac
  case "$SM" in *"read ok"*) if message_drafts; then mark_new message-draft "$BM" "$OUT"; m="message drafts read ok: $(count "$OUT") ($(count "$BM") at the start)"; else m="message drafts unreadable: $WHY"; fi;; *) m="$SM";; esac
  case "$SH" in *"read ok"*) if history; then mark_new history "$BH" "$OUT"; h="history read ok: $(count "$OUT") mailto:, tel: or sms: entries ($(count "$BH") at the start)"; else h="history unreadable: $WHY"; fi;; *) h="$SH";; esac
  printf '%s\n%s\n%s\nreadings after a close: %s\n' "$e" "$m" "$h" "$READS" > $D/reads.state
}
while [ -d $D ] && [ ! -e $D/stop ] && [ $(( $(cut -d. -f1 /proc/uptime) - T0 )) -lt 4200 ]; do
  r=$(q palm://com.palm.applicationManager/running '{}')
  case "$r" in
    *'"running"'*)
      any=0
      for a in $APPS; do
        case "$r" in
          *"\"$a\""*)
            if [ ! -f $D/$a.resident ]; then
              any=1
              # owed before the shut file goes: a script that saw the app running finds the reads owed
              : > $D/reads.owed
              if [ -f $D/$a.shut ]; then
                n=$(sed -n 's/^opened //p' $D/$a.opened); echo "opened $(( ${n:-0} + 1 ))" > $D/$a.opened; rm -f $D/$a.shut
              fi
            fi
            [ $a = com.palm.app.phone ] && call_read;;
          *) rm -f $D/$a.resident; [ -f $D/$a.shut ] || echo shut > $D/$a.shut;;
        esac
      done
      if [ $any = 0 ] && [ -f $D/reads.owed ]; then QUIET=$((QUIET + 1)); else QUIET=0; fi
      if [ $QUIET -ge 3 ]; then read_all; rm -f $D/reads.owed; QUIET=0; fi;;
  esac
  sleep 1
done
# the holder ended only if it is still the `sleep 4300` this fixture started: never a number given from outside (a
# pid of 1 here, 2026-12-06, was init: upstart re-executed itself and lost every job)
h=$(cat $D/holder 2>/dev/null)
case "$h" in ''|*[!0-9]*) ;; *) if [ "$h" -gt 1 ]; then case "$(tr '\0' ' ' < /proc/$h/cmdline 2>/dev/null)" in "sleep 4300"*) kill "$h";; esac; fi;; esac
EOW
    echo 'EOW'
    cat <<'EOS'
# the holder and the watcher joined by a pipe (m2b, 2026-12-06: the device's BusyBox has no mkfifo, the `hold` came out
# a plain file, and the watcher met its stdin's end): each writes its own pid, the down step ends both by them. A plain
# background pipeline, never a ( ) subshell: a subshell is a fork that keeps this script's /tmp/dev-sh.N command line,
# and the next dev-sh call ends such a process, and all under it, once this script's file is gone (m4, 2026-12-07: the
# watcher and its holder died right after their start). No member keeps the session's output open either.
sh -c "echo \$\$ > $D/holder; exec sleep 4300" 2> /dev/null | sh $D/watch.sh "$1" > /dev/null 2> $D/watch.err &
i=0; while { [ ! -f $D/holder ] || [ ! -f $D/watcher ]; } && [ $i -lt 20 ]; do usleep 250000; i=$((i + 1)); done
echo "$(cat $D/watcher 2>/dev/null) $(cat $D/holder 2>/dev/null)" > $D/pids
i=0; while [ ! -f $D/ready ] && [ $i -lt 60 ]; do usleep 500000; i=$((i + 1)); done
if [ -f $D/ready ]; then cat $D/start.txt; else
  echo "app watch ($1): the watcher gave no start reading in 30 s; its folder: $(ls $D | tr '\012' ' '); its errors: $(head -c 300 $D/watch.err 2>/dev/null | tr '\012' ' ')"; fi
EOS
  } > "$T/up.sh"
  bash "$ROOT/build/webos-oe/dev-sh.sh" -t 90 "$T/up.sh" "$2" 2>&1 | grep -v '^novacom' | tail -1
else
  {
    echo "D=$D"
    cat <<'EOS'
[ -d $D ] || { echo "app watch: no watcher folder (none started, or already down)"; exit 0; }
: > $D/stop
last=$(tr '\012' ';' < $D/reads.state 2>/dev/null)
new=$(ls $D 2>/dev/null | grep -c '^new-\|^call-active$')
EOS
    echo "$STOP"
    cat <<'EOS'
rm -rf $D
echo "app watch: down; $new new draft(s), history entr(ies) or call(s) were reported; the last readings: $last"
EOS
  } > "$T/down.sh"
  bash "$ROOT/build/webos-oe/dev-sh.sh" -t 60 "$T/down.sh" 2>&1 | grep -v '^novacom' | tail -1
fi
