#!/bin/sh
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# dev-sh-wrap.sh (DEVICE side, busybox sh): build/webos-oe/dev-sh.sh pushes this file with the caller's script after
# the line "#__SCRIPT__" and runs it as   sh /tmp/dev-sh.N.NAME.wrap /tmp/dev-sh.N.NAME CEILING [ARGS...]
#
# WHY (2026-11-28): a script run by dev-sh.sh went on running on the device when the host's novacom connection
# dropped (the device's novacomd keeps the session's process): frame2.sh's three runs and beat2.sh's left their wait
# loops re-reading a 2 MB daemon log, the device's load rose to 10, and the next rounds' connections timed out as well
# ("device not responding", errno 110 at the host). Two rules here, both on the device's own side:
#   1. the host's abandoned scripts end first: dev-sh.sh removes a script's file once it is done with it, so a
#      dev-sh process whose script file is gone is one the host has left (that process and everything under it);
#   2. this script ends at its ceiling (the host's -t and 15 s), whatever the connection does: a watchdog process.
# The script itself runs in the foreground: its stdin and stdout are the session's, as before (luna-send watches stdin).
# a process's children, from every /proc/<pid>/stat at once ("pid (comm) state ppid ...": the greedy ".*)" keeps a
# command name with spaces whole); not ps, whose listing differs between busybox and procps
kids() { sed -n "s/^\([0-9]*\) (.*) . $1 .*/\1/p" /proc/[0-9]*/stat 2>/dev/null; }
# every descendant, level by level (no recursion: a POSIX sh function has no local variables, and a recursive one's
# loop variable is overwritten by its own inner call); names of its own, the callers' $p is theirs
tree() {
  _tl=$1; _ta=""
  while [ -n "$_tl" ]; do
    _tn=""; for _tp in $_tl; do _tn="$_tn $(kids "$_tp")"; done
    _ta="$_tn $_ta"; _tl=$(echo $_tn)
  done
  echo $_ta
}
# stopped first, then ended: a shell whose child is ended first goes on to its next line (a loop forks again, a
# script prints what follows its sleep); stopped, none of them moves until all are told
end() { kill -STOP "$@" 2>/dev/null; kill -TERM "$@" 2>/dev/null; kill -CONT "$@" 2>/dev/null; }
if [ "$1" = "--dog" ]; then   # sh WRAP --dog WRAPPER_PID SECONDS
  sleep "$3"
  [ -d "/proc/$2" ] || exit 0
  end "$2" $(for p in $(tree "$2"); do [ "$p" = "$$" ] || echo "$p"; done)
  echo "$(date '+%F %T') dev-sh: $2 ran past its ceiling of $3 s and was ended" >> /tmp/dev-sh-ended.log
  exit 0
fi
S=$1; M=$2; shift 2
for c in $(grep -l '/tmp/dev-sh\.' /proc/[0-9]*/cmdline 2>/dev/null); do   # one grep over every process
  d=${c%/cmdline}; p=${d#/proc/}
  [ "$p" = "$$" ] && continue
  f=$(tr '\0' '\n' < "$c" 2>/dev/null | grep '^/tmp/dev-sh\.' | head -1)
  [ -n "$f" ] || continue
  [ -e "$f" ] && continue
  kill -STOP "$p" 2>/dev/null || continue
  k=$(tree "$p")
  end "$p" $k && echo "$(date '+%F %T') dev-sh: ended $p and $(echo $k | wc -w) under it, the host having left $f" >> /tmp/dev-sh-ended.log
done
sed '1,/^#__SCRIPT__$/d' "$0" > "$S"
sh "$0" --dog $$ "$M" < /dev/null > /dev/null 2>&1 &
D=$!
sh "$S" "$@"
r=$?
end "$D" $(tree "$D")
exit $r
#__SCRIPT__
