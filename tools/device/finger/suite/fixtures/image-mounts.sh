#!/bin/bash
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# image-mounts.sh up|down SHELL (host side): three small volumes under the media storage for the image menu's failures
# (cavekit-image-menu.md R4: "when it cannot be saved (the storage full, the device in USB drive mode, the image gone)
# the person is told why and no partial file is left"), each a tmpfs of the device's own memory:
#   /media/internal/jihad-fl-mounts/full    64 KB, empty: a save of the 172847-byte photograph runs out of room mid-file
#   /media/internal/jihad-fl-mounts/tail    168 KB (172032 bytes): the photograph's first 163840 bytes go in, its last
#                                           9007 do not: they are written when the file is closed, where a failure
#                                           tells nobody (the review of 2026-11-30: a cut file was reported saved)
#   /media/internal/jihad-fl-mounts/full0   64 KB, filled to the last byte: no room before the first
#   /media/internal/jihad-fl-mounts/ro      mounted read-only: the storage there and not to be written, as the media
#                                           volume's mount point is while the device is a USB drive
# down unmounts them and removes the folders.
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"; ROOT="$(cd "$HERE/../../../../.." && pwd)"
. "$ROOT/build/webos-oe/host-path.sh" 2>/dev/null
T=$(mktemp); trap 'rm -f "$T"' EXIT
M=/media/internal/jihad-fl-mounts
if [ "$1" = up ]; then
  cat > "$T" <<EOS
for d in full tail full0 ro; do grep -q " $M/\$d " /proc/mounts && umount $M/\$d; mkdir -p $M/\$d; done
mount -t tmpfs -o size=64k tmpfs $M/full
mount -t tmpfs -o size=168k tmpfs $M/tail
mount -t tmpfs -o size=64k tmpfs $M/full0 && dd if=/dev/zero of=$M/full0/fill bs=4096 count=64 2>/dev/null
mount -t tmpfs -o size=64k,ro tmpfs $M/ro
echo "image mounts: \$(grep -c " $M/" /proc/mounts) of 4 mounted, full0 has \$(df -k $M/full0 | tail -1 | awk '{print \$4}') KB free"
EOS
else
  cat > "$T" <<EOS
for d in full tail full0 ro; do grep -q " $M/\$d " /proc/mounts && umount $M/\$d; rmdir $M/\$d 2>/dev/null; done
rmdir $M 2>/dev/null
[ -e $M ] && echo "image mounts: $M NOT removed" || echo "image mounts: removed"
EOS
fi
bash "$ROOT/build/webos-oe/dev-sh.sh" -t 40 "$T" 2>&1 | tail -1
