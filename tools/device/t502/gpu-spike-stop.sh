# T-502 spike: kill the hand-started Enyo daemon and put the upstart job back.
APP=/media/cryptofs/apps/usr/palm/applications/net.riverstonerelay.jihad-browser
HL=$APP/deviceroot/hl
STATE=/var/palm/jihad/enyo
# T-556: with /tmp/spike-pgo-dump, a PGO gen engine first writes its profile on the inject command "pgo-dump"
# (JihadBrowserServer.cpp), while it is idle, so no SIGTERM or SIGKILL can cut the dump; then it is stopped
if [ -f /tmp/spike-pgo-dump ]; then
  L=$STATE/daemon-gpu.log; before=$(grep -ac 'pgo-dump: profile written' $L)
  (umask 077; echo pgo-dump > $STATE/inject.cmd)
  i=0; while [ $i -lt 300 ] && [ "$(grep -ac 'pgo-dump: profile written' $L)" -le "$before" ]; do sleep 1; i=$((i+1)); done
  if [ $i -lt 300 ]; then echo "pgo-dump: profile written in $i s"; else echo "!! pgo-dump: no profile written in 300 s"; fi
fi
for p in /proc/[0-9]*; do
  c=$(tr '\0' ' ' < $p/cmdline 2>/dev/null)
  case "$c" in *jihad-browserserver*"$HL"*) kill ${p#/proc/} 2>/dev/null; echo "killed ${p#/proc/}";; esac
done
# the prefs below are edited only once the daemon is GONE: an exiting daemon saves its prefs over any edit made before
# (2026-11-09: a strip 2 s after SIGTERM was undone that way, and script stayed off for six hours of rounds); as the start
# waits: 30 s, then SIGKILL
gone() { for p in /proc/[0-9]*; do case "$(tr '\0' ' ' 2>/dev/null < $p/cmdline)" in *jihad-browserserver*"$HL"*) return 1;; esac; done; return 0; }
# /tmp/spike-stop-wait (seconds) lengthens it: an instrumented engine (PGO, lowpower-uxp.md §7) writes thousands of
# profile files at exit, and a SIGKILL would lose them
W=30; [ -s /tmp/spike-stop-wait ] && W=$(cat /tmp/spike-stop-wait)
i=0; while [ $i -lt $W ] && ! gone; do sleep 1; i=$((i+1)); done
if ! gone; then
  echo "the hand daemon outlived SIGTERM by $W s: SIGKILL"
  for p in /proc/[0-9]*; do case "$(tr '\0' ' ' 2>/dev/null < $p/cmdline)" in *jihad-browserserver*"$HL"*) kill -9 ${p#/proc/} 2>/dev/null;; esac; done
  i=0; while [ $i -lt 5 ] && ! gone; do sleep 1; i=$((i+1)); done
fi
gone || echo "WARNING: a hand daemon is still running: the prefs it holds may come back"
# a daemon killed by hand leaves the clock floor at the top: put it back
# cpu0's floor only: cpu1 is hot-plugged, and a write to its cpufreq files while it goes off line deadlocks this kernel
# (2026-11-29, the closing sweep: this line's cat stuck in sysfs_addrm_finish, every luna-send in get_online_cpus, a
# restart the only way out); the daemon holds cpu0's floor alone since then
d=/sys/devices/system/cpu/cpu0/cpufreq; [ -d $d ] && cat $d/cpuinfo_min_freq > $d/scaling_min_freq 2>/dev/null
sed -i '/jihad.viewport.followOverflow/d' $APP/profile/prefs.js 2>/dev/null
# the run's PREF= lines stripped and the lines they replaced put back (gpu-spike-start.sh); GPREF= words: the bundle's
# goanna.js put back (2026-11-09: neither was done, and every lever's pref stayed for the runs after it)
if [ -s /tmp/spike-prefs.txt ]; then
  while read -r n; do [ -n "$n" ] && sed -i "/\"$n\"/d" $APP/profile/prefs.js; done < /tmp/spike-prefs.txt
  [ -s /tmp/spike-prefs-orig.txt ] && cat /tmp/spike-prefs-orig.txt >> $APP/profile/prefs.js
  echo "prefs of the run stripped: $(tr '\n' ' ' < /tmp/spike-prefs.txt)"
  while read -r n; do [ -n "$n" ] && grep -q "\"$n\"" $APP/profile/prefs.js && ! grep -qF "$(grep "\"$n\"" $APP/profile/prefs.js | head -1)" /tmp/spike-prefs-orig.txt 2>/dev/null && echo "WARNING: $n is still in the profile"; done < /tmp/spike-prefs.txt
fi
rm -f /tmp/spike-prefs.txt /tmp/spike-prefs-orig.txt
[ -f $HL/goanna.js.spike-orig ] && mv -f $HL/goanna.js.spike-orig $HL/goanna.js && echo "the bundle's goanna.js put back"
rm -f /tmp/spike-gprefs.txt
rm -f /var/palm/jihad/enyo/hand-daemon
stop jihad >/dev/null 2>&1; sleep 1; start jihad >/dev/null 2>&1; sleep 4
status jihad
n=0; for p in /proc/[0-9]*; do c=$(tr '\0' ' ' < $p/cmdline 2>/dev/null); case "$c" in *jihad-browserserver*"$HL"*) n=$((n+1));; esac; done
echo "enyo daemons running: $n"
