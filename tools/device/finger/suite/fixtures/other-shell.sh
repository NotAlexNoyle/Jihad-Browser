#!/bin/bash
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# other-shell.sh up|down SHELL (host side): the hand daemon of the OTHER shell and its card on the instrumented movie
# with a clip, started before the script's own (so its card stands behind) and stopped after it. Two cards with movies
# across two shells (cavekit-flash.md R10); the script speaks to it with `shell other`. The other of each shell is the
# next in the list, fingerlib.sh's fl_other_of.
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"; ROOT="$(cd "$HERE/../../../../.." && pwd)"
. "$ROOT/build/webos-oe/host-path.sh" 2>/dev/null
case $2 in enyo) O=mochi;; mochi) O=mojo;; *) O=enyo;; esac
PAGE='http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/gen-spark-240-120s.flv'
if [ "$1" = up ]; then
  R=$(bash "$ROOT/build/webos-oe/dev-sh.sh" -t 180 "$ROOT/tools/device/finger/daemon-start.sh" $O "$PAGE" 2>&1 | grep -a 'content frames\|FATAL' | tail -1 | cut -c1-120)
else
  R=$(bash "$ROOT/build/webos-oe/dev-sh.sh" -t 180 "$ROOT/tools/device/finger/daemon-stop.sh" $O 2>&1 | grep -a 'daemons running' | tail -1 | cut -c1-120)
fi
echo "the other shell ($O) $1: ${R:-no answer}"
