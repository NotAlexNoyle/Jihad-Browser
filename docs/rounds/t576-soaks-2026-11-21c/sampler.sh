# sampler.sh SECONDS: every 30 s the resident memory of the stock browser's server (its Flash player runs inside it),
# to /media/internal/jihad-rss.txt; detached, so the session that starts it returns at once
N=$(( ${1:-900} / 30 ))
rm -f /media/internal/jihad-rss.txt
nohup sh -c 'i=0; while [ $i -le '$N' ]; do for p in /proc/[0-9]*; do c=$(tr "\0" " " < $p/cmdline 2>/dev/null); case "$c" in /usr/bin/BrowserServer*) echo "RSS $i ${p#/proc/} $(grep VmRSS $p/status | tr -s " \t" " " | cut -d" " -f2)";; esac; done; sleep 30; i=$((i+1)); done > /media/internal/jihad-rss.txt 2>&1' > /dev/null 2>&1 &
echo "sampler started for $N samples"
