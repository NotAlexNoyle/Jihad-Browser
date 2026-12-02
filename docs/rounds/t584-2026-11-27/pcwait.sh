# T-584 (2026-12-01): pcwatch on the NEXT daemon the round starts. Usage: sh pcwait.sh SHELL SECONDS OUT [any]
# The daemons running now are noted; the first jihad-browserserver of SHELL's library dir not among them, once seen, is
# watched (its main thread) for SECONDS. "any" takes one running now (a dry run). Gives up after 120 s of waiting.
SH=$1; SECS=$2; OUT=$3; ANY=${4:-}
case $SH in enyo) ID=net.riverstonerelay.jihad-browser;; *) ID=net.riverstonerelay.jihad-browser-$SH;; esac
mine() { for p in /proc/[0-9]*; do case "$(tr '\0' ' ' 2>/dev/null < $p/cmdline)" in *"$ID/deviceroot/hl ./jihad-browserserver"*) echo ${p#/proc/};; esac; done; }
OLD=" $( [ -z "$ANY" ] && mine | tr '\n' ' ') "
i=0
while [ $i -lt 600 ]; do
  for P in $(mine); do
    case "$OLD" in *" $P "*) ;; *) sleep 2; [ -d /proc/$P ] && exec /tmp/fl-pcwatch $P $P $SECS $OUT 2000;; esac
  done
  i=$((i+1)); sleep 0.2
done
echo "no new daemon of $SH" > $OUT
