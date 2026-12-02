# T-584 (2026-12-02): pcwatch on the NEXT player (plugin-container) of SHELL. Usage: sh pcwait-player.sh SHELL SECONDS OUT
# The players running now are noted; the first of SHELL's application directory not among them is watched (its main
# thread) for SECONDS. Gives up after 150 s of waiting.
SH=$1; SECS=$2; OUT=$3
case $SH in enyo) ID=net.riverstonerelay.jihad-browser;; *) ID=net.riverstonerelay.jihad-browser-$SH;; esac
mine() { for p in /proc/[0-9]*; do case "$(tr '\0' ' ' 2>/dev/null < $p/cmdline)" in *"applications/$ID/"*plugin-container*) echo ${p#/proc/};; esac; done; }
OLD=" $(mine | tr '\n' ' ') "
i=0
while [ $i -lt 750 ]; do
  for P in $(mine); do
    case "$OLD" in *" $P "*) ;; *) sleep 1; [ -d /proc/$P ] && exec /tmp/fl-pcwatch $P $P $SECS $OUT 2000;; esac
  done
  i=$((i+1)); sleep 0.2
done
echo "no new player of $SH" > $OUT
