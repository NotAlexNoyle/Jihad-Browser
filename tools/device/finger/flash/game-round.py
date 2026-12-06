#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# game-round.py -- every game played for a minute, in a shell (cavekit-flash.md R6, T-576): its first screen against its reference, started
# by the finger as tools/host/flash-games.json says, then its input for 60 s: five-second windows, each read against the pictures before
# the game was touched, the content rate and the shown frames' spacing over the minute, whether the player and the card lived, the
# daemon's faults. HOST side, one device session a game; flash-serve.py running.
#   game-round.py stock|enyo|mochi|mojo DIR [--only id,id] [--seconds 60] [--make-refs] [--steps] [--winshots]
#     DIR/<shell>-<id>-{first,play}.jpg (s<k> after each start step, w<k> after each window), DIR/<shell>.json
# Run with python3 -I.
import argparse, json, os, re, subprocess, sys, tempfile, time
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(HERE))))
DEVSH = os.path.join(ROOT, "build", "webos-oe", "dev-sh.sh"); F = os.path.join(ROOT, "tools", "device", "finger")
MANIFEST = os.path.join(ROOT, "tools", "host", "flash-corpus.json"); GAMES = os.path.join(ROOT, "tools", "host", "flash-games.json")
SHELLS = {"stock": ("net.riverstonerelay.stockbench", 82), "enyo": ("net.riverstonerelay.jihad-browser", 82), "mochi": ("net.riverstonerelay.jihad-browser-mochi", 78), "mojo": ("net.riverstonerelay.jihad-browser-mojo", 73)}
CLOSE_ALERT = os.path.join(ROOT, "tools", "device", "close-usb-alert.sh")
HOST = "192.168.1.245:8097"; REFS = os.path.expanduser("~/.cache/jihad-flash/refs")
ARROW = {"up": "702 757 702 700", "down": "702 757 702 810", "left": "702 757 640 757", "right": "702 757 760 757",
         "upright": "702 757 750 709", "upleft": "702 757 654 709"}   # the joystick pushed to a corner: two arrows at once, if it gives them (tried 2026-11-22)


# JIHAD_KERNEL_KEYS=1 (T-576, R6: a keys game's rate is read on this minute, the owner 2026-11-19; --label <shell>-hw): a game's keys from the emulated hardware keyboard (suite/fixtures/
# kernel-kbd.sh up first, down after), not the system keyboard's: with a hardware keyboard attached the system keyboard stays
# down, as the stock browser's minute has it (it cannot raise one over a movie). The system keyboard drawn over the card cost
# LunaSysMgr, pinned to core 1, about 9 % of a core at rest and 19 ms a shown frame in play (2026-11-19)
KCODE = {"a": 30, "d": 32, "f": 33, "o": 24, "p": 25, "q": 16, "s": 31, "w": 17, "x": 45, "z": 44, "space": 57,
         "up": 103, "down": 108, "left": 105, "right": 106}
KERNEL_KEYS = bool(os.environ.get("JIHAD_KERNEL_KEYS"))


def device_ready(note=""):
    # A device that restarted in the middle of a round (2026-11-21: its kernel panicked in the USB driver, 14 hours up)
    # has an empty /tmp and only Enyo's job running: the games after it read nothing, with no fault to show for it.
    # The frame reader is put back and the three jobs started; the emulated keyboard and a hand-started daemon are the
    # round script's own and are not: a pass that needs them says so in its numbers.
    tmp = tempfile.mkdtemp(); q = os.path.join(tmp, "q.sh")
    # the jobs only where /tmp is empty: with the frame reader there, a stopped job is a round script's doing (Enyo's daemon run by hand)
    # ... and the reader on the device must be THIS source's build (2026-11-22: a new option of fbstream's was refused
    # for a whole game by the build pushed that morning): the two sources' hash stands beside it
    import hashlib
    ver = hashlib.md5(open(os.path.join(F, "fbstream.c"), "rb").read() + open(os.path.join(F, "finger.c"), "rb").read()).hexdigest()[:12]
    open(q, "w").write("if [ -x /tmp/fbstream ] && [ \"$(cat /tmp/fl-tools.ver 2>/dev/null)\" = " + ver + " ]; then echo HAVE_FB; elif [ -x /tmp/fbstream ]; then echo OLD_FB; else for j in jihad jihad-mochi jihad-mojo; do initctl status $j 2>/dev/null | grep -q running || { echo STARTED $j; initctl start $j >/dev/null 2>&1; }; done; fi\n")
    out = subprocess.run([DEVSH, "-t", "60", q], capture_output=True, text=True, errors="replace").stdout
    started = re.findall(r"^STARTED (\S+)", out, re.M)
    if "HAVE_FB" not in out:
        tc = os.path.join(ROOT, "build", "webos-oe", "toolchain", "out-toolchain", "x-tools", "arm-webos-linux-gnueabi", "bin", "arm-webos-linux-gnueabi-gcc")
        fb = os.path.join(tmp, "fbstream")
        if subprocess.run([tc, "-O2", "-march=armv7-a", "-mfpu=neon", "-mfloat-abi=softfp", "-std=gnu99", "-o", fb, os.path.join(F, "fbstream.c")]).returncode == 0:
            subprocess.run(["novacom", "put", "file:///tmp/fbstream"], stdin=open(fb, "rb")); subprocess.run(["novacom", "run", "file://bin/chmod", "--", "+x", "/tmp/fbstream"], stdin=subprocess.DEVNULL)
        # and the finger every input goes by (close-usb-alert.sh puts it back only when an alert is up: the review 2026-11-21b, F-008)
        fg = os.path.join(tmp, "finger")
        if subprocess.run([tc, "-O2", "-march=armv7-a", "-mfpu=neon", "-mfloat-abi=softfp", "-std=gnu99", "-o", fg, os.path.join(F, "finger.c")]).returncode == 0:
            subprocess.run(["novacom", "put", "file:///tmp/finger"], stdin=open(fg, "rb")); subprocess.run(["novacom", "run", "file://bin/chmod", "--", "+x", "/tmp/finger"], stdin=subprocess.DEVNULL)
        open(q, "w").write("echo " + ver + " > /tmp/fl-tools.ver\n"); subprocess.run([DEVSH, "-t", "30", q], capture_output=True)
        if "OLD_FB" in out: print(f"{note}the device's frame reader was another build: this source's pushed", flush=True); return True
        print(f"{note}the device had no frame reader (it restarted?): pushed again" + (", jobs started: " + " ".join(started) if started else ""), flush=True)
        if SOUND: push_hwinput()
        subprocess.run([CLOSE_ALERT, "300"], stdin=subprocess.DEVNULL, capture_output=True)
    if started: time.sleep(25)
    return "HAVE_FB" in out and not started


def kkey(name, ms=500):
    # a press held as long as the system keyboard's: the joystick's drag 500 ms (a game's own "arrow_ms"), a key's tap a
    # little longer than a finger's
    return f"echo 'hold {KCODE[name]} {ms if name in ARROW else 300}' > /tmp/uinput.cmd"


def keypos(c):
    # as fl_kb_key: the system keyboard's letters
    for letters, x0, y in (("qwertyuiop", 34, 813), ("asdfghjkl", 69, 873), ("zxcvbnm", 104, 933)):
        if c in letters: return f"{x0 + 70 * letters.index(c)} {y}"
    return "384 993"


ACTSHOTS = False
def body(t, g, app, top, seconds, ref, steps=False, winshots=False):
    sw, sh = t.get("width") or 640, t.get("height") or 480; k = min(1.0, 768.0 / sw); w, h = round(sw * k), round(sh * k)
    # under the lock the keyboard is up: read above it, its keys light up as they are tapped
    seq = g.get("seq"); needs_lock = g["input"] != "tap" or bool(seq and any(a[0] != "tap" for a in seq))
    # the system keyboard is a keys game's alone (2026-11-21): a drag or a hold needs the gesture lock, which the first
    # tap on the movie engages (T-289, the owner 2026-11-08), and a person playing such a game never raises a keyboard.
    # The rounds until 2026-11-20 locked every such game with the double tap that also raises it, and LunaSysMgr drawing
    # it costs about 17 ms a shown frame on the player's core (docs/rounds/t576-threads-2026-11-19)
    needs_kbd = g["input"] == "keys" or bool(seq and any(a[0] in ("key", "key2", "chain") for a in seq))
    bottom = 730 if needs_kbd or any(f[0] == "dtap" for f in g.get("start", [])) else top + min(h, 700)
    GO = " -G %dx%d" % tuple(g["grid"]) if g.get("grid") else ""   # a game's own cells for the reaction's pictures (fbstream -G): a thing smaller than a 16 x 12 cell
    R = "0,%d,%d,%d" % (top, w, min(top + h, bottom)); R0 = "0,%d,%d,%d" % (top, w, top + min(h, 700)); load = 14 + min(30, t["size"] // 400000) + g.get("extra", 0)
    pt = lambda f: "%d %d" % (round(f[0] * w), top + round(f[1] * h))
    s = [f"""
close_all() {{ for pid in $(luna-send -n 1 palm://com.palm.applicationManager/running '{{}}' 2>/dev/null | tr ',' '\\n' | grep -A1 '"{app}"' | grep processid | sed 's/.*"processid": *"\\([^"]*\\)".*/\\1/'); do luna-send -n 1 palm://com.palm.applicationManager/close '{{"processId":"'"$pid"'"}}' >/dev/null 2>&1; done; }}
# this shell's players: a plugin-container whose parent is this shell's daemon (the job's, or one started by hand); another
# shell's (one lingers 30 s after its last movie) is not this game's and is not touched (the Codex review, 2026-11-20)
# (a player whose daemon died is init's child: its own command line, which names the shell's hl directory, decides then;
# the inspector's review, 2026-11-21, F-012)
myplayers() {{ for p in $(pgrep -f plugin-container); do pp=$(sed 's/.*) //' /proc/$p/stat 2>/dev/null | cut -d' ' -f2); c=$(tr '\\0' ' ' < /proc/$pp/cmdline 2>/dev/null); [ "$pp" = 1 ] && c=$(tr '\\0' ' ' < /proc/$p/cmdline 2>/dev/null); case "$c" in *'/{app}/deviceroot/hl'*) echo $p;; esac; done; }}
shot() {{ luna-send -n 1 palm://com.palm.systemmanager/takeScreenShot '{{"file":"/tmp/fl-'$1'.png"}}' >/dev/null 2>&1; usleep 700000; }}
J=$(echo {app} | sed 's/net.riverstonerelay.jihad-browser/jihad/'); V=enyo; case {app} in *mochi) V=mochi;; *mojo) V=mojo;; esac
# the faults from this game on: the job daemon's daemon.log and a hand-started daemon's daemon-gpu.log; 'FAULT' is the plugin child's
# signal handler, SIGSEGV and FATAL the daemon's. The daemon caps its log in place (copied to daemon.log.old, then truncated: the inode
# stays), so a log shorter than the mark was capped: the rest of the old generation, then the new one whole. Counted from the END:
# this busybox's `tail -c +N` skips some 8 KB whatever N is (found 2026-11-14: a game was read with the whole log's old faults)
D=/var/palm/jihad/$V; B0=$(wc -c < $D/daemon.log 2>/dev/null); G0=$(wc -c < $D/daemon-gpu.log 2>/dev/null)
since() {{ [ -f $1 ] || return 0; E=$(wc -c < $1); if [ "$E" -lt "${{2:-0}}" ]; then if [ -n "$3" ] && [ -f $3 ]; then O=$(wc -c < $3); [ "$O" -gt "$2" ] && tail -c $((O - $2)) $3; fi; cat $1; elif [ "$E" -gt "${{2:-0}}" ]; then tail -c $((E - ${{2:-0}})) $1; fi; }}
newlog() {{ since $D/daemon.log "${{B0:-0}}" $D/daemon.log.old; since $D/daemon-gpu.log "${{G0:-0}}"; }}
close_all; usleep 500000
# a player of this shell's left from an earlier game would be read as this game's, and it takes the CPU: named and stopped;
# another shell's is named only
for p in $(myplayers); do echo "STALE $p"; kill -9 $p 2>/dev/null; done
usleep 300000; for p in $(pgrep -f plugin-container); do echo "OTHERPLAYER $p"; done
# a game's saved data (the player's shared objects for the corpus host) from an earlier minute decides this one's screens
# (2026-11-25: learn-to-fly-3's second minute met "OVERWRITE?" where its first met an empty slot; 22 titles had left such
# data on the device): removed before the game, so that every minute plays a game begun new and the round leaves none
# of it behind. Only the corpus host's folder: the stock browser keeps its own sites' data in the same place. It is the
# corpus host's for every port and shell (the player keys its folder by host alone), so a stock browser's player that
# writes its shared objects late, at its own exit after this removal, could put a save back for the next game: the
# stock rounds end with stock-bench.sh's "down", which stops that player before any shell of ours plays (H-015).
for so in /var/palm/data/.macromedia/Flash_Player/#SharedObjects/*/{HOST.split(":")[0]}; do [ -d "$so" ] && rm -rf "$so" && echo "SAVES removed"; done
luna-send -n 1 palm://com.palm.applicationManager/launch '{{"id":"{app}","params":{{"target":"http://{HOST}/title/{t['id']}{QUERY}"}}}}' >/dev/null
sleep {load}
"""]
    # a game's first screen comes when it comes (a sponsor's logos, and a tap on one leaves the page): by its signature
    if ref: s.append(f"""i=0; while [ $i -lt 75 ]; do d=$(/tmp/fbstream /tmp/fl-sig -Q {R0} -M {ref} 2>/dev/null | sed -n 's/.* griddiff \\([0-9.]*\\).*/\\1/p'); awk -v d="${{d:-99}}" 'BEGIN {{ exit !(d < 8) }}' && break; sleep 1; i=$((i+1)); done; echo "REF ${{d:-99}} $i"; sleep 2\n""")
    else: s.append(f"sleep {g.get('ref_wait', 30)}\n")
    s.append(f"""shot first\necho "SIG $(/tmp/fbstream /tmp/fl-sig -Q {R0} -S 2>/dev/null | sed -n 's/.* grid \\([0-9a-f]*\\).*/\\1/p')"\n""")
    if not ref: s.append("close_all\n"); return "".join(s), w, h
    for k, f in enumerate(g.get("start", [])):
        if f[0] == "wait": s.append(f"sleep {f[1]}\n")
        elif f[0] == "dtap": s.append(f"/tmp/finger dtap {pt(f[1:3])}; sleep {f[3]}\n")
        elif f[0] == "type": s.append("".join(f"/tmp/finger tap {keypos(c)}; usleep 200000\n" for c in f[1]) + f"sleep {f[2]}\n")
        else: s.append(f"/tmp/finger tap {pt(f)}{' ' + str(f[3]) if len(f) > 3 else ''}; sleep {f[2]}\n")
        if steps: s.append(f"shot s{k}\n")
    # the pictures before it is touched any further: what each window is read against
    # a press held and a drag are the movie's only under the gesture lock, as a person has it: a double tap, and the keyboard comes with it
    locked = any(f[0] == "dtap" for f in g.get("start", []))
    # the stock browser has no lock: a double tap zooms its page, and the round would read a zoomed page
    if needs_lock and not locked and "stockbench" not in app and not os.environ.get("JIHAD_NO_LOCK"):   # the switch: an experiment (the game with no keyboard up, as the stock browser has it)
        if needs_kbd or os.environ.get("JIHAD_LOCK_DTAP"): s.append(f"/tmp/finger dtap {pt(g.get('lock_at', [0.5, 0.5]))}; sleep 6\n")
        else: s.append(f"/tmp/finger tap {pt(g.get('lock_at', [0.5, 0.5]))}; sleep 3\n")
    s.append("""PID=$(myplayers | tail -1); echo "PLUGIN0 $PID"\n""")
    if os.environ.get("JIHAD_PLAYER_NICE"): s.append("for t in /proc/$PID/task/*; do renice %d ${t##*/} >/dev/null 2>&1 || renice %d -p ${t##*/} >/dev/null; done; echo RENICED $(cut -d' ' -f19 /proc/$PID/stat)\n" % ((int(os.environ["JIHAD_PLAYER_NICE"]),) * 2))   # an experiment
    # an experiment (T-576, 2026-11-19): the player's threads into another cpu cgroup of webOS's (cpushareholder: the stock
    # browserserver job and its in-process player are in UX/APP, our daemons and their players in REST/DAEMONS by default)
    if os.environ.get("JIHAD_PLAYER_CGROUP"): s.append("for t in /proc/$PID/task/*; do echo ${t##*/} > /dev/cpuacct/%s/tasks; done; echo \"CGROUP $(grep cpuacct /proc/$PID/cgroup) $(for t in /proc/$PID/task/*; do grep cpuacct $t/cgroup; done | sort | uniq -c | tr -s ' ' | tr '\\n' ' ')\"\n" % os.environ["JIHAD_PLAYER_CGROUP"])
    # the two pin experiments (T-576): each thread's own mask is saved first and put back on the script's exit (Palm pins
    # some of its own: WebAppMgr in cpuset cpu0, LunaSysMgr's main thread to cpu1); a thread born since takes its
    # process's main thread's mask (the Codex review, 2026-11-20: masks were set to 3, and the daemon never unpinned)
    # the masks are put back on any end of the script, a dropped session's HUP or PIPE included (busybox runs the EXIT
    # trap on none of those by itself), and a script that finds masks a lost run left puts those back before it reads
    # any: the pinned state is never taken for the original (the inspector's review, 2026-11-21, F-005)
    # What an experiment held is given both cores back at its end, whatever it was before. NOT each thread's own mask
    # read at the start: the kernel answers a thread's mask without the cores that are unplugged at that moment
    # (sched_getaffinity), so a reading taken while core 1 slept said "core 0" of all 330 threads, and putting that
    # "back" held the whole device to one core (2026-11-22, docs/rounds/t576-pin-2026-11-22: Age of War at 4 frames a
    # second in the run after). A thread a cpuset holds keeps its cores (the kernel cuts the mask to them), the
    # kernel's per-core threads refuse, and LunaSysMgr holds its own main thread to core 1 again by itself.
    if os.environ.get("JIHAD_ISOLATE") or os.environ.get("JIHAD_PIN"): s.append("""[ -x /tmp/pin ] || echo 'PIN FAIL: no /tmp/pin (run with --threads)'
masks_back() { n=0; for q in $(ls /proc | grep '^[0-9]*$'); do /tmp/pin 3 $q >/dev/null 2>&1 && n=$((n+1)); done; echo "PINS given back: $n processes on both cores"; }
trap masks_back EXIT
trap 'exit 1' HUP INT TERM PIPE
""")
    # an experiment: the player alone on core 1 for the minute, every other task's threads held to core 0 (the kernel's
    # per-core threads refuse, and stay)
    if os.environ.get("JIHAD_ISOLATE"): s.append("""if [ -n "$PID" ]; then for q in $(ls /proc | grep '^[0-9]*$'); do [ "$q" = "$PID" ] || /tmp/pin 1 $q >/dev/null 2>&1; done; echo "ISOLATE $(/tmp/pin 2 $PID)"; else echo "ISOLATE FAIL: no player"; fi
""")
    if os.environ.get("JIHAD_PIN"):   # an experiment: "P D" = the player's main thread to the cores of mask P, every thread of the daemon to mask D
        pm, dm = os.environ["JIHAD_PIN"].split(); s.append("DPID=$(sed 's/.*) //' /proc/$PID/stat | cut -d' ' -f2); echo \"PIN player $(/tmp/pin %s $PID main 2>&1) online $(cat /sys/devices/system/cpu/online)\"; /tmp/pin %s $DPID >/dev/null; echo \"PIN daemon $DPID $(tr '\\0' ' ' < /proc/$DPID/cmdline | cut -c1-60)\"\n" % (pm, dm))
    AMS = int(g.get("arrow_ms", 500))   # how long an arrow is held: a game that needs a longer push (Happy Wheels out of its first dip)
    def act(a):
        # a game's own mixed sequence (flash-games.json "seq"): ["tap",x,y], ["drag",x1,y1,x2,y2(,ms)], ["hold",x,y,ms], ["key",name(,ms)], ["wait",s],
        # ["chain",action,action...], ["key2",first,second,ms], ["click",x,y], ["rawtap",X,Y]
        if a[0] == "wait": return f"usleep {int(float(a[1]) * 1000000)}"
        if a[0] == "tap": return f"/tmp/finger tap {pt(a[1:3])}"
        if a[0] == "drag": return f"/tmp/finger drag {pt(a[1:3])} {pt(a[3:5])} {a[5] if len(a) > 5 else 500}"
        if a[0] == "hold": return f"/tmp/finger hold {pt(a[1:3])} {a[3]}"
        if a[0] == "chain": return "; ".join(act(x) for x in a[1:])   # actions with no pause between them
        # two actions for telling where an input's cost lies (T-576, 2026-11-22): ["click",x,y] is a click put to the
        # daemon itself (its inject channel: no touch, no card), ["rawtap",X,Y] a finger's tap at a point of the screen
        # (the system's bar, the shell's chrome: a touch that is not the page's)
        if a[0] == "click": return f"echo 'click {round(a[1] * w)} {round(a[2] * h)} 1' > $D/inject.cmd"
        if a[0] == "rawtap": return f"/tmp/finger tap {int(a[1])} {int(a[2])}"
        if a[0] == "key2":   # ["key2", first, second, ms]: two keys at once. A hardware keyboard holds both; the system
            # keyboard's joystick gives one at a time, so there the second is a short push and the first follows at once
            # (a jump, then the way: a game that steers in the air)
            if KERNEL_KEYS: return f"echo 'hold2 {KCODE[a[1]]} {KCODE[a[2]]} {a[3]}' > /tmp/uinput.cmd; usleep {int(a[3]) * 1000}"
            return f"/tmp/finger drag {ARROW[a[2]]} 120; /tmp/finger drag {ARROW[a[1]]} {a[3]}"
        ms = int(a[2]) if len(a) > 2 else AMS   # a key's own hold in a sequence
        if KERNEL_KEYS: return kkey(a[1], ms)
        return f"/tmp/finger drag {ARROW[a[1]]} {ms}" if a[1] in ARROW else f"/tmp/finger tap {keypos(a[1])}"
    def one(i):
        if seq: return act(seq[i % len(seq)])
        if g["input"] == "tap": return f"/tmp/finger tap {pt(g['points'][i % len(g['points'])])}"
        if g["input"] == "hold": return f"/tmp/finger hold {pt(g['at'])} {g['ms']}"
        if g["input"] == "drag":
            a, b = (g["from"], g["to"]) if i % 2 == 0 else (g["to"], g["from"])
            return f"/tmp/finger drag {pt(a)} {pt(b)} 500"
        key = g["keys"][i % len(g["keys"])]
        if KERNEL_KEYS: return kkey(key, AMS)
        if key in ARROW: return f"/tmp/finger drag {ARROW[key]} {AMS}"
        return f"/tmp/finger tap {keypos(key)}"
    win = 5; n = max(1, seconds // win)
    def block(w):
        # --actshots (a script's exploration): a picture after every action, a0.. ; it moves the timing, never a reading
        return "; ".join(f"{one(w * 4 + i)}; usleep 900000" + (f"; shot a{w * 4 + i}" if ACTSHOTS else "") for i in range(4))
    # each window under input is read against a control of the same length just before it, with nothing touched: what the game
    # does on its own in that stretch (a background drifting, a timer) is in the control, and only the input's work is new
    # a tap that reaches an ad's link takes the card off the game (2026-11-07: Learn to Fly 3's sponsor, then a YouTube page
    # that starved the device): after each window the shell's last top-level address is read, and a card that left its
    # game is closed at once and the rest skipped (the stock browser keeps no such file)
    # since 2026-11-14 a movie's tapped link to a new window opens a NEW card (a sponsor's logo): the game's own card stays,
    # the new one is named and closed, and the round goes on (the shell's last-load then names the new card's page)
    away = "" if "stockbench" in app else f"""P=$(luna-send -n 1 palm://com.palm.applicationManager/running '{{}}' 2>/dev/null | tr ',' '\\n' | grep -A1 '"{app}"' | grep processid | sed 's/.*"processid": *"\\([^"]*\\)".*/\\1/' | sort -n)
if [ $(echo $P | wc -w) -gt 1 ]; then for x in $(echo $P | tr ' ' '\\n' | tail -n +2); do luna-send -n 1 palm://com.palm.applicationManager/close '{{"processId":"'"$x"'"}}' >/dev/null 2>&1; done; LL0=$(sed -n 2p $D/last-load); echo "NEWCARD $(echo "$LL0" | cut -c1-150)"; sleep 2
elif [ -f $D/last-load ] && [ "$(sed -n 2p $D/last-load)" != "$LL0" ] && ! sed -n 2p $D/last-load | grep -q '/title/{t['id']}'; then echo "AWAY $(sed -n 2p $D/last-load | cut -c1-150)"; AWAY=1; close_all; fi\n"""
    s.append("AWAY=; LL0=\n")
    # The minute's own account, like for like (2026-11-22, T-576): what the player says it drew, what the daemon took
    # from it and what the lane carried, from the logs over exactly the stretch the windows and their controls span
    # (SPAN), beside the screen's flips and changes in every control and window (CNT: control flips changes, window
    # flips changes). The player's DRAWS line is its whole session, menus and loading with it.
    s.append("""SB=$(wc -c < $D/daemon.log 2>/dev/null); SG=$(wc -c < $D/daemon-gpu.log 2>/dev/null); ST=$(cut -d' ' -f1 /proc/uptime)
spanlog() { since $D/daemon.log "${SB:-0}" $D/daemon.log.old; since $D/daemon-gpu.log "${SG:-0}"; }
""")
    if SOUND:
        # --sound (cavekit-flash.md R14, T-584): the sink's samples over the whole minute, every finger action traced, and
        # each window's pictures with their times (fbstream -T): dropouts and clicks counted, and each tap's first changed
        # picture and first sound timed (tools/host/sound-read.py, tools/host/av-sync.py). On /media/internal: a minute
        # with its controls is some 20 MB. The recording is stopped by a file when the minute is over.
        s.append(f"""SD=/media/internal/.jihad-finger; mkdir -p $SD; rm -f $SD/game-sound.raw $SD/game-sound.raw.t $SD/game.fin $SD/game-pic.tl $SD/pic-w*.tl $SD/sink.lat $SD/game-sound.stop
pactl list sinks 2>/dev/null | grep -i 'name:\\|state:\\|latency' | sed 's/^/before /' > $SD/sink.lat
HWINPUT_STOP=$SD/game-sound.stop /tmp/hwinput record pcm_output.monitor {n * 30000 + 60000} hwinput $SD/game-sound.raw > /tmp/fl-gsnd.out 2>&1 & SRP=$!
export FINGER_TRACE=$SD/game.fin; : > $SD/game.fin; usleep 500000
""")
    TLW = (lambda w_i: f" -T /media/internal/.jihad-finger/pic-w{w_i}.tl") if SOUND else (lambda w_i: "")
    for w_i in range(n):
        s.append(f"""if [ -z "$AWAY" ]; then
EC=$(cut -d' ' -f1 /proc/uptime)
{"sleep %d" % win if NOFB else f"/tmp/fbstream /tmp/fl-ctl -C {R}{GO} -s {win} -P 2000 > /tmp/fl-ctl.out 2>&1"}
EW=$(cut -d' ' -f1 /proc/uptime)
{"FP=${PID:-$(grep -l libflashplayer /proc/[0-9]*/maps 2>/dev/null | head -1 | cut -d/ -f3)}; echo PCPU%d a $(cut -d' ' -f1 /proc/uptime) $(cut -d' ' -f14-19 /proc/$FP/task/$FP/stat) $(awk '/^cpu /{print $5, $2+$3+$4+$5+$6+$7+$8}' /proc/stat)" % w_i if THREADS else ""}
{"sleep %d &" % win if NOFB else f"{FBNICE}/tmp/fbstream /tmp/fl-win -C {R}{GO} -s {win} -P 4000 -B /tmp/fl-ctl{TLW(w_i)} > /tmp/fl-win.out 2>&1 &"}
FB=$!; {"/tmp/cputop 4 22 > /tmp/fl-tt.out 2>&1 & " + STACK + " > /tmp/fl-pc.out 2>&1 & (for k in 1 2 3 4; do echo FREQ $(cat /sys/devices/system/cpu/cpu0/cpufreq/scaling_cur_freq) $(cat /sys/devices/system/cpu/online); sleep 1; done > /tmp/fl-fq.out) &" if THREADS and w_i in (2, 4) else ""}
{block(w_i)}
wait $FB; echo "EDGE {w_i} $EC $EW $(cut -d' ' -f1 /proc/uptime)"; {"echo PCPU%d b $(cut -d' ' -f1 /proc/uptime) $(cut -d' ' -f14-19 /proc/$FP/task/$FP/stat) $(awk '/^cpu /{print $5, $2+$3+$4+$5+$6+$7+$8}' /proc/stat); " % w_i if THREADS else ""}{"wait; sed 's/^/TT%d /' /tmp/fl-tt.out; head -1500 /tmp/fl-pc.out | sed 's/^/PC%d /'; sed 's/^/PC%d /' /tmp/fl-fq.out; " % (w_i, w_i, w_i) if THREADS and w_i in (2, 4) else ""}{"shot w%d; " % w_i if winshots else ""}echo "RSSW $(grep VmRSS /proc/$PID/status 2>/dev/null | tr -s ' ' | cut -d' ' -f2)"; echo "WIN $(sed -n 's/.* new \\([0-9]*\\) of \\([0-9]*\\).*/\\1 \\2/p' /tmp/fl-win.out) $(sed -n 's/.*changes [0-9]* (\\([0-9.]*\\)\\/s).*/\\1/p' /tmp/fl-win.out) $(sed -n 's/.* p90 \\([0-9]*\\) .*/\\1/p' /tmp/fl-win.out) $(sed -n 's/.*flips [0-9]* (\\([0-9.]*\\)\\/s).*/\\1/p' /tmp/fl-win.out)"
{away}fi
""")
        if not NOFB: s.append("""[ -n "$AWAY" ] || echo "CNT $(sed -n 's/.*flips \\([0-9]*\\) (.*changes \\([0-9]*\\) (.*/\\1 \\2/p' /tmp/fl-ctl.out | head -1) $(sed -n 's/.*flips \\([0-9]*\\) (.*changes \\([0-9]*\\) (.*/\\1 \\2/p' /tmp/fl-win.out | head -1)"
""")
        # --smaps: the player's resident memory by mapping after the first minute and at the end (what grows, in a soak)
        if SMAPS and w_i in (5, n - 1):
            s.append("""echo "SMAPS %d"; awk '/^[0-9a-f]+-[0-9a-f]+ /{n=$6; if(n=="")n="[anon]"} /^Rss:/{r[n]+=$2} END{for(k in r) if(r[k]>100) print "SMAP", r[k], k}' /proc/$PID/smaps 2>/dev/null | sort -k2 -n -r | head -40\n""" % w_i)
            s.append("""awk '/^[0-9a-f]+-[0-9a-f]+ /{a=$1; n=$6} /^Rss:/{if(n=="" && $2>=256) print "SMAPA", $2, a}' /proc/$PID/smaps 2>/dev/null\n""")
            # and at the end every mapping with no file behind it, with its permissions: a region reserved and not committed
            # (---p) apart from one in use (rw-p), which the resident sizes above cannot tell
            if w_i == n - 1: s.append("""awk '$6=="" || $6 ~ /^\\[/ {print "SMAPM", $1, $2, $6}' /proc/$PID/maps 2>/dev/null\n""")
    if SOUND:
        s.append(""": > $SD/game-sound.stop; wait $SRP; unset FINGER_TRACE; cat $SD/pic-w*.tl > $SD/game-pic.tl 2>/dev/null; rm -f $SD/pic-w*.tl $SD/game-sound.stop
pactl list sinks 2>/dev/null | grep -i 'name:\\|state:\\|latency' | sed 's/^/after /' >> $SD/sink.lat
echo "GSOUND $(tr '\\n' ' ' < /tmp/fl-gsnd.out)"
""")
    s.append("""echo "SPAN $ST $(cut -d' ' -f1 /proc/uptime) draws $(spanlog | grep -a 'palm draw:' | sed 's/.*palm draw: \\([0-9]*\\) in \\([0-9]*\\)ms.*/\\1 \\2/' | awk '{d += $1; t += $2} END {print d + 0, t + 0}') taken $(spanlog | grep -a 'RecvShow:' | sed 's/.*RecvShow: \\([0-9]*\\) in.*/\\1/' | awk '{f += $1} END {print f + 0}') lane $(spanlog | grep -a 'plugin lane closed after' | sed 's/.*closed after \\([0-9]*\\) frames.*/\\1/' | awk '{f += $1} END {print f + 0}') shuts $(spanlog | grep -a -c 'plugin lane closed after')"
""")
    # the daemon's own count of the player's frames (JIHAD_PLUGIN_COUNT_MS in its environment), for the host to lay
    # over the edges of every control and window (EDGE)
    s.append("""spanlog | grep -a 'plugin count:' | sed 's/.*plugin count: /PCNT /'
""")
    s.append(f"""
shot play
echo "SHOWN $(/tmp/fbstream /tmp/fl-sig -Q {R} 2>/dev/null | sed -n 's/.* colours \\([0-9]*\\).*/\\1/p')"
echo "CARD $(luna-send -n 1 palm://com.palm.applicationManager/running '{{}}' 2>/dev/null | grep -c '"{app}"')"
PID2=$(myplayers | tail -1); echo "PLUGIN1 $PID2"; [ -n "$PID2" ] && echo "RSS $(grep VmRSS /proc/$PID2/status | tr -s ' ' | cut -d' ' -f2)"
newlog | grep -a -E 'FAULT|SIGSEGV|FATAL' | head -5 | sed 's/^/FAULTLINE /' | cut -c1-200
echo "FAULTS $(newlog | grep -a -c -E 'FAULT sig|SIGSEGV|FATAL')"
# the player's own account of the input: events given to it, and those it took (handled=1)
echo "EVENTS $(newlog | grep -a -c 'palm event') $(newlog | grep -a -c 'palm event.*handled=1')"
# the player's own draws a second, every two seconds from its start (the child's readout): the reading where no frame reader runs
echo "DRAWS $(newlog | grep -a 'palm draw:' | sed -n 's/.*(\\([0-9.]*\\) fps).*/\\1/p' | tr '\\n' ' ')"
# the plugin lane over the game (BrowserPageGoanna::pluginLaneFrame: the player's frames straight into the card's slot; shut,
# they go through the page's compositor, several times the daemon's work a frame): how often it opened, the frames it
# carried, why it shut and why it stayed shut, and how many frames the daemon took from the player in all
echo "LANE opens $(newlog | grep -a -c 'plugin lane open:') frames $(newlog | grep -a 'plugin lane closed after' | sed 's/.*closed after \\([0-9]*\\) frames.*/\\1/' | awk '{{f += $1}} END {{print f + 0}}') taken $(newlog | grep -a 'RecvShow:' | sed 's/.*RecvShow: \\([0-9]*\\) in.*/\\1/' | awk '{{f += $1}} END {{print f + 0}}') drawn $(newlog | grep -a 'palm draw:' | sed 's/.*palm draw: \\([0-9]*\\) in.*/\\1/' | awk '{{f += $1}} END {{print f + 0}}'); shut: $(newlog | grep -a 'plugin lane closed after' | sed 's/.*frames: //; s/ (damage .*//' | sort | uniq -c | sed 's/^ *//' | tr '\\n' ';') not open: $(newlog | grep -a 'plugin lane: not open' | sed 's/.*not open: //; s/ (.*//; s/[0-9-][0-9,x-]*/N/g' | sort | uniq -c | sed 's/^ *//' | tr '\\n' ';')"
close_all; rm -f /tmp/fl-ctl /tmp/fl-win /tmp/fl-win.out /tmp/fl-sig
# the player goes with its card (cavekit-flash.md R10): the engine keeps it 30 s for the next movie
# (dom.ipc.plugins.unloadTimeoutSecs), so one still there 35 s after the card closed is named
i=0; while [ $i -lt 35 ] && [ -n "$(myplayers)" ]; do sleep 1; i=$((i+1)); done; for p in $(myplayers); do echo "ORPHAN $p"; done
""")
    return "".join(s), w, h


SMAPS = False
SOUND = False
FBNICE = ""
# the player's thread sampled: its program counter alone (pcsample.c), or with JIHAD_STACK=1 its stack too (stacksample.c: the thread is stopped for each sample)
# (JIHAD_NO_PC=1: no sampler at all; at 1 kHz it is a waker of its own and counts in the preemptions cputop reads)
# JIHAD_PC_DAEMON=1: the sampler on the daemon's main thread (the player's parent), not the player's: where the daemon's
# own time goes while a movie plays
STACK = "true" if os.environ.get("JIHAD_NO_PC") else "/tmp/stacksample $FP 4 20000" if os.environ.get("JIHAD_STACK") else "/tmp/pcsample $(sed 's/.*) //' /proc/$FP/stat | cut -d' ' -f2) 4 1000" if os.environ.get("JIHAD_PC_DAEMON") else "/tmp/pcsample $FP 4 1000"
NOFB = bool(os.environ.get("JIHAD_FB_OFF"))    # an experiment: the minute played with no frame reading at all (the player's own count in the log is the reading)
QUERY = os.environ.get("JIHAD_GAME_QUERY", "")     # "?quality=low": the title page's own switches, for an experiment
THREADS = False

def push_hwinput():
    """--sound: the recorder, built from its source as the suite's runner builds it, put on the device (again after a
    device restart: device_ready calls this when /tmp was emptied; the review 2026-11-27, J-008)."""
    tc = os.path.join(ROOT, "build", "webos-oe", "toolchain", "out-toolchain", "x-tools", "arm-webos-linux-gnueabi", "bin", "arm-webos-linux-gnueabi-gcc"); hw = os.path.join(tempfile.mkdtemp(), "hwinput")
    if subprocess.run([tc, "-O2", "-march=armv7-a", "-mfloat-abi=softfp", "-std=gnu99", "-o", hw, os.path.join(F, "hwinput.c"), "-ldl"]).returncode != 0: sys.exit("hwinput did not build")
    subprocess.run(["novacom", "put", "file:///tmp/hwinput"], stdin=open(hw, "rb")); subprocess.run(["novacom", "run", "file://bin/chmod", "--", "+x", "/tmp/hwinput"], stdin=subprocess.DEVNULL)


def read_sound(d, name, id_, tmp, out):
    """--sound: the minute's recording pulled and read (dropouts, clicks, onsets), and each tap's first changed picture and
    first sound (av-sync's tap pairs). The files leave the device."""
    SD = "/media/internal/.jihad-finger/"; got = {}
    for f in ("game-sound.raw", "game-sound.raw.t", "game.fin", "game-pic.tl", "sink.lat"):
        with open(os.path.join(tmp, f), "wb") as fh: subprocess.run(["novacom", "get", "file://" + SD + f], stdout=fh)
        got[f] = os.path.getsize(os.path.join(tmp, f))
    subprocess.run(["novacom", "run", "file://bin/rm", "--", "-f"] + [SD + f for f in got], stdin=subprocess.DEVNULL, capture_output=True)
    m0 = re.search(r"pcm \S+ t0 (\d+) bytes (\d+)", out)
    if not m0 or got["game-sound.raw"] != int(m0.group(2)) or not got["game-sound.raw"]: return {"sound": {"error": "no recording pulled: %s" % ((re.search(r"^GSOUND (.*)", out, re.M) or [None, "no line"])[1][:200])}}
    hj, sj, aj = os.path.join(d, f"{name}-{id_}-sound.json"), None, None
    taps = [l.split()[0] for l in open(os.path.join(tmp, "game.fin"), errors="replace") if len(l.split()) == 5 and l.split()[4] == "1"]
    subprocess.run([sys.executable, "-I", "-B", os.path.join(ROOT, "tools", "host", "sound-read.py"), os.path.join(tmp, "game-sound.raw"), "--t0", m0.group(1), "--json", hj], capture_output=True)
    try: sj = json.load(open(hj))
    except Exception: pass
    res = {"sound": {"error": "the recording was not read"}} if sj is None else {"sound": {"seconds": sj["seconds"], "peak": sj["peak"], "dropouts": len(sj["dropouts"]), "clicks": len(sj["clicks"]), "cuts": len(sj["cuts"]), "onsets": len(sj["onsets"])}}
    if got["game-pic.tl"] and got["game-sound.raw.t"] and taps:
        ap_ = os.path.join(d, f"{name}-{id_}-avsync.json")
        subprocess.run([sys.executable, "-I", "-B", os.path.join(ROOT, "tools", "host", "av-sync.py"), "--sound", os.path.join(tmp, "game-sound.raw"), "--pic", os.path.join(tmp, "game-pic.tl"),
                        "--sink-lat", os.path.join(tmp, "sink.lat"), "--taps", ",".join(taps[:400]), "--json", ap_], capture_output=True)
        try: aj = json.load(open(ap_))
        except Exception: pass
    if aj: res["sync"] = {k: aj.get(k) for k in ("paired", "offset_median", "offset_min", "offset_max", "offset_min_mixed", "offset_max_mixed", "picture_wait_median",
                                                 "picture_wait_max", "sink_latency", "recorder_latency", "gaps")} | {"taps": len(aj["events"])}
    for f in ("game-sound.raw",): os.remove(os.path.join(tmp, f))
    s_ = res["sound"]; y = res.get("sync") or {}
    print("%-24s sound %s s, dropouts %s, clicks %s, onsets %s; taps %s, a picture after %s ms (median), sound paired %s, offset %s ms" % (id_, s_.get("seconds"), s_.get("dropouts"), s_.get("clicks"), s_.get("onsets"), y.get("taps"), y.get("picture_wait_median"), y.get("paired"), y.get("offset_median")), flush=True)
    return res


def counts(out):
    """The daemon's count of the player's frames (its "plugin count" lines, JIHAD_PLUGIN_COUNT_MS in its environment)
    laid over each control and window (EDGE): a second, the frames taken from the player, those the lane carried and
    its publishes to the card (the lane's among them), beside the screen's flips and changes (CNT). One line a window, and the means last."""
    pts = [tuple(float(x) for x in l.split()[1:8]) for l in out.splitlines() if l.startswith("PCNT ") and len(l.split()) >= 5]
    more = bool(pts) and all(len(p) >= 7 for p in pts)   # the lost frames' two counts and the put-off paints (2026-11-23)
    edges = [l.split()[1:5] for l in out.splitlines() if l.startswith("EDGE ") and len(l.split()) >= 5]
    cnt = [l.split()[1:5] for l in out.splitlines() if l.startswith("CNT ")]
    if len(pts) < 2 or not edges: return ""
    pts.sort()
    def at(ms, k):
        if ms <= pts[0][0]: return pts[0][k]
        for a, b in zip(pts, pts[1:]):
            if ms <= b[0]: return a[k] + (b[k] - a[k]) * (ms - a[0]) / max(1.0, b[0] - a[0])
        return pts[-1][k]
    rows, tot = ["window: the control's taken lane published a second (flips changes), then the window's"], [0.0] * 10
    for i, e in enumerate(edges):
        c, w, x = (float(v) * 1000 for v in e[1:4]); vals = []
        for a, b in ((c, w), (w, x)):
            vals += [(at(b, k) - at(a, k)) * 1000 / max(1.0, b - a) for k in (1, 2, 3)]
        dc, dw = max(1.0, w - c) / 1000, max(1.0, x - w) / 1000
        fc = [float(v) / d for v, d in zip(cnt[i], (dc, dc, dw, dw))] if i < len(cnt) and len(cnt[i]) == 4 else [0.0] * 4
        v10 = vals[:3] + fc[:2] + vals[3:] + fc[2:]
        tot = [t + v for t, v in zip(tot, v10)]
        rows.append("%2d: %5.1f %5.1f %5.1f (%5.1f %5.1f)   %5.1f %5.1f %5.1f (%5.1f %5.1f)" % ((int(e[0]),) + tuple(v10)))
        if more:   # a second: lost with the card holding the buffer, lost late, paints put off; the control's, the window's
            rows[-1] += "   lost held, late, put off: " + " | ".join("%4.1f %4.1f %5.1f" % tuple((at(b, k) - at(a, k)) * 1000 / max(1.0, b - a) for k in (4, 5, 6)) for a, b in ((c, w), (w, x)))
    rows.append("COUNTS control taken %.1f lane %.1f published %.1f flips %.1f changes %.1f | window taken %.1f lane %.1f published %.1f flips %.1f changes %.1f" % tuple(t / len(edges) for t in tot))
    return "\n".join(rows) + "\n"

def main():
    ap = argparse.ArgumentParser(); ap.add_argument("shell", choices=list(SHELLS)); ap.add_argument("dir"); ap.add_argument("--only", default="")
    ap.add_argument("--seconds", type=int, default=60); ap.add_argument("--make-refs", action="store_true"); ap.add_argument("--steps", action="store_true")
    ap.add_argument("--actshots", action="store_true", help="a picture after every action of the play (a<k>), larger pictures: to write a script from, not to read a rate")
    ap.add_argument("--games", default="", help="a json of game entries laid over flash-games.json's for this run (a script being tried)")
    ap.add_argument("--winshots", action="store_true"); ap.add_argument("--smaps", action="store_true")
    # --threads: where a frame's time goes while the game is played, kept in DIR/<name>-<id>-threads.txt: the player's main thread's
    # share of a core in every window (PCPU), and in the third and fifth every thread's CPU and the device's (TT, cputop.c) and the
    # player's program counter sampled, running and waiting (PC, pcsample.c)
    ap.add_argument("--threads", action="store_true")
    # --label soft: the results and pictures under another name, for the shell's daemon on its software path (R3's bar where the
    # stock browser cannot play a game: daemon-start.sh enyo URL JIHAD_GPU_COMPOSITOR=0 first, daemon-stop.sh after)
    # --soak: a game's "soak" entry of flash-games.json laid over its own (its input, keys, seq, points): an input that holds
    # the game in ONE state for 15 minutes. A game that moves on (a new level's pictures, a fuller arena, a round that ends
    # and starts again) moves its player's memory and its rate with it, which is the game and not the browser (2026-11-21:
    # Red Ball 4 sat at 71-75 MB for twelve minutes and went to 150 MB with its next level; QWOP grows with every round
    # and not at all while no round ends)
    ap.add_argument("--soak", action="store_true")
    # --sound (cavekit-flash.md R14, T-584): the sink's samples over the minute, read for dropouts and clicks, and each tap's
    # first changed picture against its first sound (DIR/<label>-<id>-sound.json, -avsync.json; the result's "sound", "sync")
    ap.add_argument("--sound", action="store_true")
    ap.add_argument("--label", default=""); o = ap.parse_args(); name = o.label or o.shell
    global ACTSHOTS; ACTSHOTS = o.actshots
    global SMAPS; SMAPS = o.smaps
    global FBNICE; FBNICE = "nice -n %s " % os.environ["JIHAD_FB_NICE"] if os.environ.get("JIHAD_FB_NICE") else ""
    global THREADS; THREADS = o.threads
    global SOUND; SOUND = o.sound
    if SOUND: push_hwinput()
    if THREADS:      # cputop.c and pcsample.c, built here: every thread's CPU over the window, and where the player's main thread is
        tc = os.path.join(ROOT, "build", "webos-oe", "toolchain", "out-toolchain", "x-tools", "arm-webos-linux-gnueabi", "bin", "arm-webos-linux-gnueabi-gcc"); td = tempfile.mkdtemp()
        for tool in ("cputop", "pcsample", "stacksample", "pin"):
            pc = os.path.join(td, tool)
            if subprocess.run([tc, "-O2", "-march=armv7-a", "-mfloat-abi=softfp", "-std=gnu99", "-static", "-o", pc, os.path.join(HERE, tool + ".c")]).returncode == 0:
                subprocess.run(["novacom", "put", "file:///tmp/" + tool], stdin=open(pc, "rb")); subprocess.run(["novacom", "run", "file://bin/chmod", "--", "+x", "/tmp/" + tool], stdin=subprocess.DEVNULL)
    app, top = SHELLS[o.shell]; os.makedirs(o.dir, exist_ok=True); os.makedirs(REFS, exist_ok=True)
    # the run writes DIR/<label>.json: a script file of that name would be its own results by the end (x1..x3, 2026-11-22)
    if o.games and os.path.realpath(o.games) == os.path.realpath(os.path.join(o.dir, name + ".json")): sys.exit(f"--games {o.games} is this run's own result file: name the script file otherwise (<label>-games.json)")
    m = {t["id"]: t for t in json.load(open(MANIFEST))["titles"]}; g = json.load(open(GAMES)); g.update(json.load(open(o.games)) if o.games else {}); only = set(x for x in o.only.split(",") if x)
    out_path = os.path.join(o.dir, name + ".json"); results = json.load(open(out_path)) if os.path.exists(out_path) else {}; tmp = tempfile.mkdtemp()
    device_ready()
    for id_ in sorted(k for k in g if k != "_"):
        if only and id_ not in only: continue
        t = m[id_]; rp = os.path.join(REFS, id_ + ".first"); ref = open(rp).read().strip() if os.path.exists(rp) and not o.make_refs else ""
        gi = g[id_]
        if o.soak and "soak" in gi:
            gi = {k: v for k, v in gi.items() if k not in ("seq", "soak")}; gi.update(g[id_]["soak"])
        if KERNEL_KEYS and "hw" in gi:   # a game's own script for a real keyboard, where a key is held and not pushed (Happy Wheels)
            gi = {k: v for k, v in gi.items() if k != "hw"}; gi.update(g[id_]["hw"])
        text, w, h = body(t, gi, app, top, o.seconds, ref, o.steps, o.winshots)
        p = os.path.join(tmp, "s.sh"); open(p, "w").write(text); t0 = time.time()
        for attempt in (1, 2):
            out = subprocess.run([DEVSH, "-t", str(300 + o.seconds * 3 + g[id_].get("extra", 0)), p], capture_output=True, text=True, errors="replace").stdout
            if THREADS: open(os.path.join(o.dir, f"{name}-{id_}-threads.txt"), "w").write("".join(l + "\n" for l in out.splitlines() if l.startswith(("TT", "WIN", "PC", "PCPU", "CGROUP", "RENICED", "PIN", "DRAWS", "ISOLATE", "CNT", "SPAN"))))
            cn = counts(out)
            if cn: open(os.path.join(o.dir, f"{name}-{id_}-counts.txt"), "w").write(cn); print(cn.splitlines()[-1], flush=True)
            # played to its end, and read: a game that ends with no window read at all was played on a device with no frame reader
            if (re.search(r"^FAULTS ", out, re.M) and (re.search(r"^WIN \d", out, re.M) or NOFB)) or ref == "": break
            # novacom now and then loses the device for a while with it up: wait for it, close what the lost run left, play it again
            open(os.path.join(o.dir, f"{name}-{id_}-incomplete{attempt}.out"), "w").write(out)
            print(id_, "incomplete (the device lost?): waiting and playing it again", flush=True)
            for _ in range(60):
                if subprocess.run(["novacom", "-l"], capture_output=True, text=True).stdout.strip(): break
                time.sleep(5)
            time.sleep(10)
            # a USB drop brings the system's "Connected / USB Drive" alert up in the upper right: closed first (the owner's rule),
            # by looking (tools/device/close-usb-alert.sh finds it on a screenshot and proves it gone)
            subprocess.run([CLOSE_ALERT, "300"], stdin=subprocess.DEVNULL, capture_output=True)
            device_ready(id_ + ": ")
        for shot in ["first", "play"] + ([f"s{k}" for k in range(len(g[id_].get("start", [])))] if o.steps else []) + ([f"w{k}" for k in range(max(1, o.seconds // 5))] if o.winshots else []) + ([f"a{k}" for k in range(4 * max(1, o.seconds // 5))] if o.actshots else []):
            raw = subprocess.run(["novacom", "get", f"file:///tmp/fl-{shot}.png"], capture_output=True).stdout
            q = os.path.join(tmp, "x.png"); open(q, "wb").write(raw); subprocess.run(["novacom", "run", "file://bin/rm", "--", "-f", f"/tmp/fl-{shot}.png"], stdin=subprocess.DEVNULL, capture_output=True)
            try:
                im = Image.open(q).convert("RGB").rotate(-90, expand=True).crop((0, top, min(768, w), top + min(h, 700))); im.thumbnail((448, 448) if o.actshots else (256, 256)); im.save(os.path.join(o.dir, f"{name}-{id_}-{shot}.jpg"), quality=60)
            except Exception: pass
        # a drop inside the game's minute can come back before the next one starts: the alert looked for after every game
        al = subprocess.run([CLOSE_ALERT, "120"], stdin=subprocess.DEVNULL, capture_output=True, text=True).stdout.strip()
        if al and "none" not in al: print(id_, "usb-alert:", al.replace("\n", " ")[:160], flush=True)
        sig = (re.search(r"^SIG (\S+)", out, re.M) or [None, ""])[1]
        if o.make_refs and sig: open(rp, "w").write(sig + "\n")
        # a window whose line holds no numbers (nothing read) keeps its place, so the picture w<i> stays its own (the review 2026-11-21b, F-009)
        wins = []
        for wl in re.findall(r"^WIN(.*)$", out, re.M):
            wm = re.match(r" (\d+) (\d+) ([\d.]+) ?(\d*)", wl)
            wins.append((int(wm.group(1)), int(wm.group(2)), float(wm.group(3)), int(wm.group(4)) if wm.group(4) else 0) if wm else (0, 0, 0.0, 0))
        # the minute's rate and spacing are the windows under input: the median window
        med = lambda v: sorted(v)[len(v) // 2] if v else 0
        p0 = (re.search(r"^PLUGIN0 (\d+)", out, re.M) or [None, ""])[1]; p1 = (re.search(r"^PLUGIN1 (\d+)", out, re.M) or [None, ""])[1]
        r = {"ref": float((re.search(r"^REF ([\d.]+)", out, re.M) or [None, -1])[1]), "windows": len(wins), "reacted": sum(1 for a, b, c, d in wins if b and a * 2 >= b), "changed": sum(1 for a, b, c, d in wins if c >= 1),
             "content": med([c for a, b, c, d in wins]), "p90": med([d for a, b, c, d in wins if d]), "rates": [c for a, b, c, d in wins],
             # each window by itself: [changed cells under input, changed cells in the control read before it]; with --winshots the picture w<i> is its last frame
             "wins": [[a, b] for a, b, c, d in wins],
             "same_player": bool(p0) and p0 == p1, "rss": int((re.search(r"^RSS (\d+)", out, re.M) or [None, 0])[1]), "faults": int((re.search(r"^FAULTS (-?\d+)", out, re.M) or [None, -1])[1]), "colours": int((re.search(r"^SHOWN (\d+)", out, re.M) or [None, 0])[1]), "card": int((re.search(r"^CARD (\d+)", out, re.M) or [None, 0])[1]) > 0,
             "stale": re.findall(r"^STALE (\d+)", out, re.M), "orphan": re.findall(r"^ORPHAN (\d+)", out, re.M), "other_player": re.findall(r"^OTHERPLAYER (\d+)", out, re.M), "fault_lines": re.findall(r"^FAULTLINE (.*)", out, re.M), "away": (re.search(r"^AWAY (.*)", out, re.M) or [None, ""])[1], "new_cards": re.findall(r"^NEWCARD (.*)", out, re.M), "events": [int(x) for x in ((re.search(r"^EVENTS (\d+) (\d+)", out, re.M) or None) and re.search(r"^EVENTS (\d+) (\d+)", out, re.M).groups() or (0, 0))], "lane": (re.search(r"^LANE (.*)", out, re.M) or [None, ""])[1], "secs": round(time.time() - t0)}
        if SMAPS: open(os.path.join(o.dir, f"{name}-{id_}-smaps.txt"), "w").write("\n".join(l for l in out.splitlines() if l.startswith("SMAP")) + "\n")
        # the soak (R6: 15 minutes, the player's resident memory and the content rate at the end within 10 % of minute 1): the first
        # minute's six windows against the last minute's, the memory read after each window
        rw = [int(x) for x in re.findall(r"^RSSW (\d+)", out, re.M)]
        if len(wins) >= 24 and len(rw) >= 24:
            r1, rn = med([c for a, b, c, d in wins[:6]]), med([c for a, b, c, d in wins[-6:]])
            r["soak"] = {"minutes": round(len(wins) * 10 / 60, 1), "rate_1": r1, "rate_end": rn, "rss_1": rw[5], "rss_end": rw[-1], "rss_max": max(rw), "rss_w": rw,
                         "ok": bool(r1) and abs(rn - r1) <= 0.1 * r1 and abs(rw[-1] - rw[5]) <= 0.1 * rw[5]}
            print("%-24s soak %.1f min: rate %.1f -> %.1f, rss %d -> %d kB (max %d): %s" % (id_, r["soak"]["minutes"], r1, rn, rw[5], rw[-1], max(rw), "ok" if r["soak"]["ok"] else "OUTSIDE 10 %"), flush=True)
        if SOUND: r.update(read_sound(o.dir, name, id_, tmp, out))
        results[id_] = r; json.dump(results, open(out_path, "w"), indent=1)
        print("%-24s ref %5.1f reacted %2d/%2d changed %2d content %5.1f p90 %4d player %-5s rss %6d faults %2d (%d s) ev %d/%d%s%s" % (id_, r["ref"], r["reacted"], r["windows"], r["changed"], r["content"], r["p90"], r["same_player"], r["rss"], r["faults"], r["secs"], r["events"][1], r["events"][0], " STALE" if r["stale"] else "", " ORPHAN" if r["orphan"] else "") + (" OTHER-SHELL-PLAYER" if r["other_player"] else ""), flush=True)


if __name__ == "__main__":
    main()
