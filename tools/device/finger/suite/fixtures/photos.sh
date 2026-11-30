#!/bin/bash
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# photos.sh up|down SHELL (host side): a script that copies an image to Photos leaves the device's Photos as it found
# them (cavekit-image-menu.md R7: "the round leaves the device's wallpaper and its Photos as it found them").
#   up:   no file is changed; the pictures of the scripts' own names already at the top of the media storage are said,
#         and the system's file watcher, when it is stuck (T-716), has its job started again (said too)
#   down: the pictures the scripts save, BY THEIR OWN NAMES, are removed from the top of the media storage
#         (jihad-wallpaper-earth.jpg and its -2, -3 ...: the photograph image-menu-photos copies), then the media index
#         is read under the Photos app's name until it lists none of them (the indexer follows the folder by itself).
# NOTHING ELSE IS EVER REMOVED. The first form of this fixture (2026-11-29) removed "every picture a kept list does
# not name" and tested the list with grep -x, which this device's BusyBox grep does not have: the test failed for
# every file and two pictures that were at the top of the media storage (hud1.png, hud2.png) were deleted. A cleanup
# on the device names what it removes; an error must never be the branch that deletes.
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"; ROOT="$(cd "$HERE/../../../../.." && pwd)"
. "$ROOT/build/webos-oe/host-path.sh" 2>/dev/null
T=$(mktemp); trap 'rm -f "$T"' EXIT
if [ "$1" = up ]; then
  cat > "$T" <<'EOS'
n=0; for f in /media/internal/jihad-wallpaper-earth.jpg /media/internal/jihad-wallpaper-earth-[0-9].jpg; do [ -f "$f" ] && n=$((n + 1)); done
# T-716: the system's file watcher (filenotifyd) hands each change to a helper of its own (com.palm.filenotifyd.js) under
# an activity; about one time in twenty-five that helper adopts the activity and ends without finishing it, and the
# watcher then refuses every later file ("We already are running an activity") until its job is started again. The
# state read here: the watcher's activity is there, nobody has adopted it, and it is the same one three seconds on.
wedged() {
  local id=$(luna-send -n 1 palm://com.palm.activitymanager/list '{"details":false}' 2>/dev/null | sed 's/},{"activityId"/}\n{"activityId"/g' | grep 'filenotifyd-metadata assemble' | sed 's/.*"activityId":\([0-9]*\).*/\1/' | head -1)
  # the answer for that id must be the watcher's own activity and name no adopter (a list this sed did not split
  # would give another activity's id: the name is asked for again here)
  [ -n "$id" ] && luna-send -n 1 palm://com.palm.activitymanager/getDetails '{"activityId":'"$id"'}' 2>/dev/null | grep 'filenotifyd-metadata assemble' | grep -q '"adopters":\[\]' && echo "$id"
}
w="the system's file watcher is working"
# the same activity, adopted by nobody, at three reads over eight seconds (its helper adopts a new one within a second
# or two, also when it has to start)
a=$(wedged)
if [ -n "$a" ]; then
  sleep 4; b=$(wedged)
  if [ "$a" = "$b" ]; then
    sleep 4
    [ "$a" = "$(wedged)" ] && { initctl stop filenotifyd >/dev/null 2>&1; initctl start filenotifyd >/dev/null 2>&1; sleep 4; w="the system's file watcher was stuck on its activity $a (T-716), its job asked to start again: $(initctl status filenotifyd 2>&1 | head -1)"; }
  fi
fi
echo "photos: $n of the scripts' own pictures at the top of the media storage before the run; $w"
EOS
else
  cat > "$T" <<'EOS'
n=0; gone=""
for f in /media/internal/jihad-wallpaper-earth.jpg /media/internal/jihad-wallpaper-earth-[0-9].jpg; do
  [ -f "$f" ] || continue
  rm -f "$f"; n=$((n + 1)); gone="$gone ${f##*/}"
done
left=1; i=0
while [ $left -gt 0 ] && [ $i -lt 45 ]; do
  left=0
  for b in $gone; do
    luna-send -n 1 -a com.palm.app.photos palm://com.palm.db/find '{"query":{"from":"com.palm.media.image.file:1","where":[{"prop":"path","op":"=","val":"/media/internal/'"$b"'"}]}}' 2>&1 | grep -q '"_id"' && left=$((left + 1))
  done
  [ $left -gt 0 ] && sleep 2; i=$((i + 1))
done
echo "photos: $n of the scripts' own picture(s) removed ($gone ), $left still in the media index after $((i * 2)) s"
EOS
fi
bash "$ROOT/build/webos-oe/dev-sh.sh" -t 150 "$T" 2>&1 | tail -1
