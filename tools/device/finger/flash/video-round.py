#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# video-round.py -- each clip of the codec and size table on the instrumented player, in a browser (cavekit-flash.md R8 and R3, T-578):
# the picture drawn, the content rate over ten seconds of play, the shown frames' spacing, and a kept picture in which the page's own
# report lines (the stream's time, its dropped frames, the player's rate) stand beside the movie. It is the one reading the stock
# browser can give too (its page cannot be asked), so it is what R3's bar for a clip is made of; the finger suite's flash-video-*
# scripts read the reports themselves in the three shells. HOST side, one device session a clip; flash-serve.py on 8097 and the test
# pages on 8077 running; flash-video-clips.sh run once (the clips are made into the cache).
#   video-round.py stock|enyo|mochi|mojo DIR [--only id,id] [--label L]      DIR/<L>-video.json, DIR/<L>-<clip>.jpg (L: the browser)
#   video-round.py stock|enyo|mochi|mojo DIR --sync [--label L]   the two sync clips' sound against their pictures (cavekit-flash.md
#                             R14, T-584): the sink and the movie's region recorded over the whole clip, tools/host/av-sync.py on
#                             the host; DIR/<L>-sync.json, DIR/<L>-sync-<clip>.json. The stock browser's reading is R14's
#                             comparison for a video (the finger suite's flash-sync-video-* scripts read the shells).
# JIHAD_PLAYER_CGROUP=<group> moves the player's threads into /dev/cpuacct/<group> once the picture is up (an A/B of engine
# patch 0126, which puts the player in UX/APP at its start: REST/DAEMONS is where it was before).
# Run with python3 -I.
import argparse, json, os, re, subprocess, tempfile, time
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(HERE))))
DEVSH = os.path.join(ROOT, "build", "webos-oe", "dev-sh.sh")
APPS = {"stock": ("net.riverstonerelay.stockbench", 82), "enyo": ("net.riverstonerelay.jihad-browser", 82),
        "mochi": ("net.riverstonerelay.jihad-browser-mochi", 78), "mojo": ("net.riverstonerelay.jihad-browser-mojo", 73)}
PAGE = "http://192.168.1.245:8077/jihad-flash-instr.html?movie=avm2&vars=video=http://192.168.1.245:8097/video/"
# the clip, its codec, its rows, its authored rate
# the sync clips (tools/host/flash-video-clips.sh): black, with a white frame and a beep at the same instant 14 times; the page
# stands still while they play (quiet=1)
SYNC_PAGE = "http://192.168.1.245:8077/jihad-flash-instr.html?v=2&quiet=1&movie=avm2&vars=video=http://192.168.1.245:8097/video/"
SYNC = [("gen-sync-spark.flv", "spark", 240, 24), ("gen-sync-h264.flv", "h264", 240, 24)]
CLIPS = [("gen-spark-240.flv", "spark", 240, 24), ("gen-spark-360.flv", "spark", 360, 24), ("gen-spark-480.flv", "spark", 480, 24),
         ("gen-h264-240.flv", "h264", 240, 24), ("gen-h264-360.flv", "h264", 360, 24), ("gen-h264-480.flv", "h264", 480, 24),
         ("mrandmrs-vp6.flv", "vp6", 176, 24), ("harrypotter-vp6.flv", "vp6", 272, 24), ("i004-vp6a.flv", "vp6a", 430, 15),
         ("zelda-spark.flv", "spark", 120, 12), ("sheep-spark.flv", "spark", 480, 25), ("bbb-h264-360.mp4", "h264 (mp4)", 360, 30)]


CG = os.environ.get("JIHAD_PLAYER_CGROUP", "")


def script(clip, app, top, secs):
    R = "40,%d,440,%d" % (top + 40, top + 340)
    g = os.environ.get("JIHAD_PLAYER_CGROUP", "")
    # this shell's player: the plugin-container whose parent is this app's daemon (another shell's lingers 30 s after its
    # last movie, and `pgrep -n` took Mojo's in an Enyo run, 2026-11-19)
    cg = ("PID=; for p in $(pgrep -f plugin-container); do pp=$(sed 's/.*) //' /proc/$p/stat | cut -d' ' -f2); "
          "case \"$(tr '\\0' ' ' < /proc/$pp/cmdline 2>/dev/null)\" in *'/%s/deviceroot/hl'*) PID=$p;; esac; done; " % app +
          "for t in /proc/$PID/task/*; do echo ${{t##*/}} > /dev/cpuacct/%s/tasks; done; "
          "echo \"CGROUP $PID $(for t in /proc/$PID/task/*; do grep cpuacct $t/cgroup; done | sort | uniq -c | tr -s ' ' | tr '\\n' ' ')\"\n" % g) if g else ""
    cg = cg.replace("{{", "{").replace("}}", "}")
    return f"""
close_all() {{ for pid in $(luna-send -n 1 palm://com.palm.applicationManager/running '{{}}' 2>/dev/null | tr ',' '\\n' | grep -A1 '"{app}"' | grep processid | sed 's/.*"processid": *"\\([^"]*\\)".*/\\1/'); do luna-send -n 1 palm://com.palm.applicationManager/close '{{"processId":"'"$pid"'"}}' >/dev/null 2>&1; done; }}
close_all; usleep 500000
luna-send -n 1 palm://com.palm.applicationManager/launch '{{"id":"{app}","params":{{"target":"{PAGE}{clip}"}}}}' | grep -q true || echo "LAUNCH FAIL"
i=0; while [ $i -lt 30 ]; do c=$(/tmp/fbstream /tmp/fl-x -Q {R} 2>/dev/null | sed -n 's/.*colours \\([0-9]*\\).*/\\1/p'); [ "${{c:-0}}" -ge 8 ] && break; sleep 1; i=$((i+1)); done; echo "FIRST $i"
{cg}sleep 1
echo "RATE $(/tmp/fbstream /tmp/fl-rate -C {R} -s {secs} -P 2000 2>/dev/null)"
echo "DRAWN $(/tmp/fbstream /tmp/fl-x -Q {R} 2>/dev/null)"
luna-send -n 1 palm://com.palm.systemmanager/takeScreenShot '{{"file":"/tmp/fl-video.png"}}' >/dev/null 2>&1; usleep 700000
close_all; rm -f /tmp/fl-x /tmp/fl-rate
"""


def sync_script(clip, app, top):
    # The recorders start before the launch and run over the load and the whole 30 s clip: a flash and its beep are paired
    # wherever they fall. The sink's latency is read before, twice while the clip plays (it is RUNNING only then) and after.
    R = "40,%d,440,%d" % (top + 40, top + 340)
    lat = "pactl list sinks 2>/dev/null | grep -i 'name:\\|state:\\|latency'"
    return f"""
close_all() {{ for pid in $(luna-send -n 1 palm://com.palm.applicationManager/running '{{}}' 2>/dev/null | tr ',' '\\n' | grep -A1 '"{app}"' | grep processid | sed 's/.*"processid": *"\\([^"]*\\)".*/\\1/'); do luna-send -n 1 palm://com.palm.applicationManager/close '{{"processId":"'"$pid"'"}}' >/dev/null 2>&1; done; }}
close_all; usleep 500000
K=/media/internal/fl-vsync; rm -f $K.raw $K.raw.t $K.tl $K.lat $K.rec $K.pic /tmp/fl-vs.grids
{lat} | sed 's/^/before /' > $K.lat
/tmp/hwinput record pcm_output.monitor 38000 hwinput $K.raw > $K.rec 2>&1 & RP=$!
/tmp/fbstream /tmp/fl-vs.grids -C {R} -s 39 -P 1000 -T $K.tl > $K.pic 2>&1 & PP=$!
usleep 900000
luna-send -n 1 palm://com.palm.applicationManager/launch '{{"id":"{app}","params":{{"target":"{SYNC_PAGE}{clip}"}}}}' | grep -q true || echo "LAUNCH FAIL"
sleep 14; {lat} | sed 's/^/during /' >> $K.lat
sleep 10; {lat} | sed 's/^/during /' >> $K.lat
wait $RP; wait $PP
{lat} | sed 's/^/after /' >> $K.lat
luna-send -n 1 palm://com.palm.systemmanager/takeScreenShot '{{"file":"/tmp/fl-video.png"}}' >/dev/null 2>&1; usleep 700000
close_all; rm -f /tmp/fl-vs.grids
sed 's/^/REC /' $K.rec | tail -3; sed 's/^/PIC /' $K.pic | tail -2
"""


def sync_round(o, app, top, tmp):
    label = o.label or o.browser; out_json = os.path.join(o.dir, label + "-sync.json"); res = json.load(open(out_json)) if os.path.exists(out_json) else {}
    avs = os.path.join(ROOT, "tools", "host", "av-sync.py"); K = "/media/internal/fl-vsync"
    for clip, codec, rows, fps in SYNC:
        cid = os.path.splitext(clip)[0]
        p = os.path.join(tmp, "s.sh"); open(p, "w").write(sync_script(clip, app, top))
        r0 = subprocess.run([DEVSH, "-t", "120", p], capture_output=True, text=True, errors="replace"); out = r0.stdout + r0.stderr
        for line in out.splitlines():
            if line.startswith(("REC ", "PIC ", "LAUNCH")): print("  " + line[:200], flush=True)
        got = {}
        for ext in ("raw", "raw.t", "tl", "lat"):
            f = os.path.join(tmp, "v." + ext); got[ext] = f
            subprocess.run("novacom get file://%s.%s > %s" % (K, ext, f), shell=True, capture_output=True)
        subprocess.run(["novacom", "run", "file://bin/rm", "--", "-f", K + ".raw", K + ".raw.t", K + ".tl", K + ".lat", K + ".rec", K + ".pic"], stdin=subprocess.DEVNULL, capture_output=True)
        png = os.path.join(tmp, "v.png")
        subprocess.run("novacom get file:///tmp/fl-video.png > %s" % png, shell=True, capture_output=True)
        subprocess.run(["novacom", "run", "file://bin/rm", "--", "-f", "/tmp/fl-video.png"], stdin=subprocess.DEVNULL, capture_output=True)
        try: Image.open(png).convert("RGB").rotate(-90, expand=True).save(os.path.join(o.dir, "%s-sync-%s.jpg" % (label, cid)), quality=80)
        except Exception: pass
        aj = os.path.join(o.dir, "%s-sync-%s.json" % (label, cid))
        a = subprocess.run(["python3", "-I", avs, "--sound", got["raw"], "--pic", got["tl"], "--sink-lat", got["lat"], "--json", aj], capture_output=True, text=True, errors="replace")
        print("  " + (a.stdout + a.stderr).strip().replace("\n", "\n  ")[:1500], flush=True)
        r = {"codec": codec, "date": time.strftime("%Y-%m-%d")}
        try:
            j = json.load(open(aj))
            for k in ("paired", "onsets", "offset_median", "offset_min", "offset_max", "sink_latency", "sink_line"): r[k] = j.get(k)
        except Exception as e: r["error"] = str(e)[:200]
        res[cid] = r; json.dump(res, open(out_json, "w"), indent=1); open(out_json, "a").write("\n")
        print("%-18s %-6s paired %s of %s onsets, offset median %s (min %s, max %s) ms, %s" % (cid, codec, r.get("paired"), r.get("onsets"), r.get("offset_median"), r.get("offset_min"), r.get("offset_max"), r.get("sink_line")), flush=True)


def main():
    ap = argparse.ArgumentParser(); ap.add_argument("browser", choices=list(APPS)); ap.add_argument("dir"); ap.add_argument("--only", default=""); ap.add_argument("--label", default=""); ap.add_argument("--sync", action="store_true"); o = ap.parse_args()
    if CG and o.browser == "stock": ap.error("JIHAD_PLAYER_CGROUP is for a shell's player (the stock browser's runs in its own process)")
    if CG and (CG in ("0", "none") or ".." in CG): ap.error("JIHAD_PLAYER_CGROUP here names a group under /dev/cpuacct (e.g. UX/APP, REST/DAEMONS)")
    app, top = APPS[o.browser]; os.makedirs(o.dir, exist_ok=True); only = set(x for x in o.only.split(",") if x); tmp = tempfile.mkdtemp()
    if o.sync: return sync_round(o, app, top, tmp)
    label = o.label or o.browser; out_json = os.path.join(o.dir, label + "-video.json"); res = json.load(open(out_json)) if os.path.exists(out_json) else {}
    for clip, codec, rows, fps in CLIPS:
        cid = os.path.splitext(clip)[0]
        if only and cid not in only: continue
        secs = 6 if cid in ("sheep-spark", "bbb-h264-360") else 10          # the short clips: measured while they play
        p = os.path.join(tmp, "s.sh"); open(p, "w").write(script(clip, app, top, secs))
        r0 = subprocess.run([DEVSH, "-t", "90", p], capture_output=True, text=True, errors="replace"); out = r0.stdout + r0.stderr
        r = {"codec": codec, "rows": rows, "fps": fps, "date": time.strftime("%Y-%m-%d")}
        m = re.search(r"FIRST (\d+)", out); r["first_s"] = int(m.group(1)) if m else -1
        m = re.search(r"CGROUP (.*)", out)
        if m: r["cgroup"] = m.group(1).strip()
        if CG:
            # the trial counts only if this shell's player was found and every thread of it reads the group asked for
            # (the review of 2026-11-20: a missing group or a partial move still measured)
            g = re.findall(r"\d+ 1:cpuacct,cpu:/(\S+)", r.get("cgroup", "")); pid = (r.get("cgroup", "").split() or [""])[0]
            r["cgroup_asked"] = CG; r["cgroup_ok"] = bool(pid.isdigit() and g and all(x == CG for x in g))
            if not r["cgroup_ok"]: print("CGROUP FAIL: asked %s, read [%s]: this trial does not count" % (CG, r.get("cgroup", "")), flush=True)
        m = re.search(r"DRAWN .*colours (\d+)", out); r["colours"] = int(m.group(1)) if m else 0
        m = re.search(r"RATE .*changes \d+ \(([\d.]+)/s\), reads \d+, distinct (\d+)(?:, spacing median (\d+) p90 (\d+) max (\d+) ms)?", out)
        r["content"] = float(m.group(1)) if m else 0.0
        if m and m.group(3): r["spacing"] = [int(m.group(3)), int(m.group(4)), int(m.group(5))]
        png = os.path.join(tmp, "v.png")
        g = subprocess.run("novacom get file:///tmp/fl-video.png > %s" % png, shell=True, capture_output=True)
        subprocess.run(["novacom", "run", "file://bin/rm", "--", "-f", "/tmp/fl-video.png"], stdin=subprocess.DEVNULL, capture_output=True)
        try: Image.open(png).convert("RGB").rotate(-90, expand=True).save(os.path.join(o.dir, "%s-%s.jpg" % (label, cid)), quality=80)
        except Exception as e: r["shot"] = "none: %s" % e
        res[cid] = r; json.dump(res, open(out_json, "w"), indent=1); open(out_json, "a").write("\n")
        print("%-18s %-10s %3d rows  first %2d s  colours %4d  content %5.1f/s of %d  spacing %s" % (cid, codec, rows, r["first_s"], r["colours"], r["content"], fps, r.get("spacing")), flush=True)


if __name__ == "__main__":
    main()
