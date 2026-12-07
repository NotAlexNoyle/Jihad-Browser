#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# finger-run.py — the runner of the finger suite (cavekit-finger-testing.md R4, R5; T-564). A test is a short script
# in one declarative form (tools/device/finger/suite/*.test); the runner lints the suite, refuses while the owner is
# testing (/tmp/jihad-owner-testing on the device), then for each shell runs each script in ONE device session (the
# shell's hand daemon of daemon-start.sh on the script's page, the script's steps compiled onto fingerlib.sh, one
# dev-sh.sh call), pulls the frames of the failed checks as JPEGs, restores the device after every script whether it
# passed or failed (daemon-stop.sh: the hand daemon gone, the profile's prefs as before, the job back, the dumps
# removed), checks the device at the end (device-check.sh) and writes one report under docs/rounds/finger-<date>/.
#
#   tools/device/finger/finger-run.py [--shells enyo,mochi,mojo] [--only id,id] [--suite DIR] [--self] [--lint]
#                                     [--round DIR]
#
# THE SCRIPT FORM (one step a line; `#` comments; blank lines ignored):
#   header lines    id: NAME            shells: enyo mochi mojo (default all three)
#                   page: URL           the page the card opens on (default about:blank)
#                   prefs: n=v n=v      prefs for this run (stripped after)
#                   kit: FILE Rn        what the test is evidence for (the report cites it)
#                   person: REASON      a person's item: no device session, listed as such
#   launch URL                          a page through the inject channel, its load done and a frame painted
#   card-open URL [SECS]                a new card of the shell on URL (after card-close), its load done and a frame painted
#   card-second URL [SECS]              a second card of the shell beside the one there (the inject channel then speaks to it)
#   card-away APP | card-back           another app asked to the front, the card behind it | that app closed (waited off the
#                                       running list), the card tapped in the card view only if it has not come back by itself
#   card-view | card-pick X Y           the card view (card-away's other app closed) | a tap on a card there (screen px)
#   shell other|own                     the verbs turned to the other shell's daemon (fixture: other-shell) and back
#   wait load|painted|zoom|settled [BOUND]      a mark with a bound (a wait that times out is a FAILED check)
#   wait word TEXT [BOUND]              the card's own word since the last gesture: an image entry's toast, which each card
#                                       logs as "[word] TEXT" (the system's log, this interface's card's lines only)
#   wait card TEXT [BOUND]              a line of this interface's card with TEXT in the system log since the last mark (a
#                                       card's own say that it heard something, e.g. T-720's "[test-hook] armed")
#   wait quiet-word TEXT SECS           no card of the browser (any shell's) says TEXT since the last mark, for SECS from
#   cpu-mark | cpu-say NAME             the daemon's CPU from a mark: its threads together and its main thread, in % of a core
#                                       over the window, its resident memory and the load, said (T-697: YouTube's R2)
#   rss-mark | expect rss-within KB     the daemon's resident memory marked; within KB of the mark later (a failure keeps its
#                                       mappings at both and its whole log, T-699)
#                                       now: a word a page's script must not bring (the system's log); its coming FAILS
#   wait rect SEL [BOUND] | wait line PATTERN [BOUND] | wait still REGION [BOUND] | wait changed REGION [BOUND] |
#   wait text SEL TEXT [BOUND]
#   calibrate SEL [TOL]                 the page-top calibration tap (the round stops on a disagreement)
#   tap SEL | tap-at X Y | chrome NAME | drag X0 Y0 X1 Y1 [MS] | flick X0 Y0 X1 Y1 [MS] | pinch CX CY D0 D1 [MS]
#   stage-tap SEL SW SH SX SY | stage-drag SEL SW SH X0 Y0 X1 Y1 [MS]   a raw tap / drag at a point of a movie's stage (showAll);
#                                       a REGION may be SEL@SW,SH:X0,Y0,X1,Y1, a rectangle of that stage
#   hold X Y [MS] | hold-on SEL [MS] | hold-off SEL DX DY [MS] | dtap X Y | pick SEL INDEX [ROWS]
#   header-away                         Mojo's bar went with a scroll the page made itself: the tools' model says so
#   kernel-key CODE                     a key of the emulated kernel keyboard (fixture: kernel-kbd), a raw Linux code
#   kernel-chord MOD CODE               that key with a modifier held (Ctrl+V: 29 47)
#   clipboard-set TEXT                  the system clipboard's text (the card WebKit's shared file); expect clipboard TEXT reads it
#   type-keys TEXT | key-hold kb-backspace [MS]     the system keyboard by finger (type TEXT is the inject channel's) | card-to Y | pull-header | key CODE | type TEXT | inject CMD...
#   expect CHECK ARGS...                fl_check_CHECK: scroll EY KY TOL | card-scroll KY TOL | zoom Z TOL | hit SEL |
#                                       element-at SEL X Y | text SEL TEXT | text-has SEL TEXT | decoder ok | text-lacks SEL TEXT | url PART |
#                                       dialog present|answered [BOUND] | keyboard up|down [BOUND] |
#                                       wallpaper NAME [BOUND] (the system's wallpaper preference names NAME) |
#                                       wallpaper-kept now|file (the fixture's kept wallpaper is the system's still | its file is there) |
#                                       photos FILE ALBUM|absent [BOUND] (the media index lists /media/internal/FILE in ALBUM, or no longer) |
#                                       file-sum PATH MD5 | no-file GLOB [BOUND] |
#                                       content REGION SEL [TEXT] | region-equal REGION [SAMPLE] |
#                                       region-changed REGION [SAMPLE] | top SEL [TOL] |
#                                       file GLOB TEXT | file-lacks GLOB TEXT (a device file; APP/... is the shell's app directory) |
#                                       min-height SEL PX
#   drag-slow X0 Y0 X1 Y1 | drag-jitter X0 Y0 X1 Y1 [MS] | drag-paused X0 Y0 X1 Y1 [PAUSE] [MS]   the slow human's drags
#   pause MS                            the human's own delay before the NEXT GESTURE (a dialog answered late); never
#                                       a guard before a check — the lint refuses that
#   daemon-restart URL                  the daemon stopped as upstart stops it and started again on URL (persistence)
#   stream-start [S] [fbstream opts] … stream-stop   the frame sampler over the gestures between; the runner reads the
#                                       stream with `stream:` header options (finger-stream.py) into the report; `stream-mojo:`
#                                       replaces them on Mojo (its circles stand over the foot of the page, its bar moves the header)
#   sample NAME REGION                  a region's hash remembered for region-equal / region-changed
#   shoot NAME                          the shown page kept whatever the verdict (for a picture a kit note cites)
#   shoot-screen NAME                   the screen by the system's screenshot service, kept (the card view is in it)
#   sysmgr-restart                      the system's UI (LunaSysMgr) restarted: every card closed, the daemon left running; the USB alert closed
#   item: TEXT / section: NAME          the docs/FINGER-TESTS.md entry this script is (finger-list.py regenerates the list)
#   fixture: NAME ...                   suite/fixtures/NAME.sh up SHELL before the daemon starts, down SHELL after it stops
#   tap-off SEL DX DY                   a tap at an offset inside an element (a field in a frame); dwell MS between a check
#                                       and the same check: does it still hold?
#   corpus: game ID [hw]                a corpus title, no steps: its minute by flash/game-round.py on the job's daemon,
#                                       read into CHECK lines by flash/corpus.py against tools/host/flash-baseline.json
#   smoke: REASON                       one of the smoke subset (--smoke)
#   known: T-NNN WORD [; T-NNN WORD]    failures each holding a WORD are those open defects': the verdict reads `known`
#   dismiss X Y                         a tap that closes a menu (it reaches no page, so no clickAt is awaited)
#   wait gone SEL | url PART | pref T NAME TEXT | differs REGION SAMPLE   more marks, each with an optional last BOUND
#   wait rect-ok SEL BOUND              an element with a size, OK tapped on every card dialog that comes meanwhile (a slow
#                                       script continued, as a person does: Eaglercraft's extraction asks once or twice)
#   wait dialogs-ok SECS                SECS seconds of OK tapped on every card dialog that comes (a heavy page's start)
#   wait quiet PATTERN SECS            the ABSENCE of a line for SECS since the last mark (what must not happen: a video
#                                       starting by itself); the line coming is a FAILED check
#   tool: TEXT / skip: TEXT / needs: x y  an item covered by another tool (the settings walk), not run with a reason, or
#                                       needing what the host provides (proxy, webone, internet: `--with proxy,internet`)
#   expect stream stale|uniform|still|lag-max|error-max VALUE   checked on the host from the stream tool's reading
#   sound-record MS … sound-record-end   the output sink's samples over the gestures between (hwinput, raw, with the first
#                                       sample's time); the runner pulls them and reads them with tools/host/sound-read.py
#   sound-record MS REGION …            and the region's pictures over the same time (fbstream -C -T), for av-sync
#   expect av-sync events-min N | early-max MS | late-max MS | picture-wait-max MS | flashes-min N (as events-min, and the
#                                       events are the white flashes though the recording holds taps)
#                                       a sound against the picture of its event (tools/host/av-sync.py: a white flash's
#                                       light, or with taps in the recording each tap's first changed picture); the offset
#                                       is the sound heard (the sink's latency added) less the picture shown; R14's bar is
#                                       early-max 45, late-max 125
#   expect sound-read dropouts|clicks|cuts N   at most N in the recording (cuts: on a steady sound only); seconds-min S, peak-min P, onsets-min N at least;
#                                       tap-sound-max MS: every tap of the recording is followed by a sound within MS
#   expect verify-outside SEL            the verify mode's lines since the mark (env: JIHAD_GPU_VERIFY=1): no structurally
#                                       wrong rows outside SEL's rows (a playing movie's own rows differ, as its picture does)
#   icons NAME | press X Y NAME        Mojo's bottom bar kept for the host's reader (T-724), as shown, or with the button at
#                                       X,Y held (the finger slid off it before it lifts: no tap); the runner keeps the
#                                       bar's rows of the frame without loss under the round's icons/; a `stream-start S
#                                       -X RECT` keeps RECT at every sample there too (crops-K, the script's K-th stream)
#   expect icons KIND ARGS...           read on the host from those frames by tools/host/mojo-icons/bar-read.py
#                                       (cavekit-mojo-toolbar-icons.md R1-R3): r1 FRAME | same FRAME REF | equal FRAME BASE |
#                                       tint FRAME PERSONA BASE | disabled ENABLED DISABLED PERSONA BASE |
#                                       pressed NORMAL PREFIX PERSONA BASE | change K BASE FROM TO (bar-read.py's header)
#   probe NAME 'JS'                    a script run inside the page (the compat component's on-demand probe: the header
#                                       needs prefs: jihad.compat.trace=true); what it returns is printed and kept for
#                                       `expect probe-has TEXT`. A page's Content-Security-Policy cannot refuse it.
#   A gesture with no mark of its own (chrome, hold, dtap, pinch) needs a `wait` before the next `expect`; `sleep`
#   is not a verb of the form. The lint says so.
import sys, os, re, subprocess, json, time, datetime, shutil, tempfile, argparse, base64, fnmatch, importlib.util

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
DEVSH = os.path.join(ROOT, "build", "webos-oe", "dev-sh.sh")
REFS = os.path.join(os.environ.get("JIHAD_FLASH_CACHE", os.path.expanduser("~/.cache/jihad-flash")), "refs")   # a movie's screens (cavekit-flash R2)
SHELLS = ["enyo", "mochi", "mojo"]
GESTURES = {"sysmgr-restart", "card-close", "card-second", "card-view", "card-pick", "card-away", "card-back", "turn", "volume-key", "launch-from", "kernel-key", "kernel-chord", "flash-tap", "plugin-signal", "tap", "tap-off", "touch", "dismiss", "tap-at", "chrome", "drag", "drag-off", "drag-slow", "drag-jitter", "drag-paused", "flick", "pinch", "hold", "hold-on", "hold-off", "stage-tap", "stage-drag", "stage-tap", "stage-drag", "dtap", "pick", "card-to", "pull-header", "key", "type", "type-keys", "key-hold", "inject", "launch", "card-open", "calibrate", "daemon-restart", "press"}
UNMARKED = {"kernel-key", "kernel-chord", "chrome", "dismiss", "touch", "hold", "hold-on", "hold-off", "stage-tap", "stage-drag", "stage-tap", "stage-drag", "dtap", "pinch", "type-keys", "key-hold", "press"}       # no mark of their own: a wait must follow before an expect
WAITING_EXPECTS = {"photos", "no-file", "clipboard", "sound", "nav-paint", "volume-hud", "sound-watched", "sound-read", "av-sync", "audio-watched", "audio-renewed", "volume", "lock", "keyboard", "dialog", "flash-at", "flash-rate", "flash-rate-report", "flash-reacted", "plugin", "audio", "icons"}            # these expects wait with a bound themselves (icons: read on the host from kept frames)
_cs = importlib.util.spec_from_file_location("corpus", os.path.join(os.path.dirname(os.path.abspath(__file__)), "flash", "corpus.py")); CORPUS = importlib.util.module_from_spec(_cs); _cs.loader.exec_module(CORPUS)
CHECKS = {"scroll": "fl_check_scroll", "card-scroll": "fl_check_card_scroll", "card-scroll-min": "fl_check_card_scroll_min", "zoom": "fl_check_zoom",
          "zoom-min": "fl_check_zoom_min", "zoom-max": "fl_check_zoom_max", "visible": "fl_check_visible", "stream": None, "hit": "fl_check_hit", "file": "fl_check_file", "file-lacks": "fl_check_file_lacks", "gpu-calm": "fl_check_gpu_calm", "min-height": "fl_check_min_height",
          "element-at": "fl_check_element_at", "text": "fl_check_text", "text-has": "fl_check_text_has", "text-lacks": "fl_check_text_lacks", "clipboard": "fl_check_clipboard", "url": "fl_check_url", "probe-has": "fl_check_probe_has", "probe-lacks": "fl_check_probe_lacks",
          "dialog": "fl_check_dialog", "keyboard": "fl_check_keyboard", "content": "fl_check_content", "wallpaper": "fl_check_wallpaper", "photos": "fl_check_photos", "file-sum": "fl_check_file_sum", "no-file": "fl_check_no_file", "wallpaper-kept": "fl_check_wallpaper_kept",
          "region-equal": "fl_check_region_equal", "region-near": "fl_check_region_near", "region-changed": "fl_check_region_changed", "top": "fl_check_top",
          "flash-at": "fl_check_flash_at", "flash-drawn": "fl_check_flash_drawn", "flash-rate": "fl_check_flash_rate", "flash-rate-report": "fl_check_flash_rate_report", "flash-reacted": "fl_check_flash_reacted",
          "plugin": "fl_check_plugin", "memory-left": "fl_check_memory_left", "verify-outside": "fl_check_verify_outside", "sound-read": None, "av-sync": None, "audio": "fl_check_audio", "sound": "fl_check_sound", "nav-paint": "fl_check_nav_paint", "volume-hud": "fl_check_volume_hud", "sound-watched": "fl_check_sound_watched", "audio-watched": "fl_check_audio_watched", "audio-renewed": "fl_check_audio_renewed", "plugins": "fl_check_plugins", "rss-within": "fl_check_rss_within", "volume": "fl_check_volume", "screen": "fl_check_screen", "flash-behind": "fl_check_flash_behind", "above-keyboard": "fl_check_above_keyboard", "press-rate": "fl_check_press_rate", "number": "fl_check_number", "decoder": "fl_check_decoder", "flash-el": "fl_check_flash_el", "lock": "fl_check_lock", "icons": None}

def sh_quote(s):
    return "'" + s.replace("'", "'\\''") + "'"

def split_args(rest):
    # arguments separated by spaces; a selector with spaces is quoted "…" or '…'. A backslash is kept (a grep pattern's
    # \| and \[ need it) unless it escapes the quote in use
    out, cur, q, i = [], "", None, 0
    for c, nxt in zip(rest, rest[1:] + " "):
        i += 1
        if q:
            if c == "\\" and nxt == q: continue
            if c == q and not (i >= 2 and rest[i - 2] == "\\"): q = None
            else: cur += c
        elif c in "\"'": q = c
        elif c == " ":
            if cur: out.append(cur); cur = ""
        else: cur += c
    if cur: out.append(cur)
    return out
ARITY = {"sysmgr-restart": (0, 0), "turn": (1, 1), "volume-key": (1, 2), "volume-mark": (0, 0), "volume-set": (1, 1), "clipboard-set": (1, 1), "sound-watch": (0, 1), "sound-record": (1, 2), "sound-record-end": (0, 0), "audio-watch": (0, 0), "card-close": (0, 0), "card-away": (1, 1), "card-back": (0, 0), "audio-mark": (0, 0), "rss-mark": (0, 0), "cpu-mark": (0, 0), "cpu-say": (1, 1), "mark": (0, 0), "setpref": (3, 3), "launch-from": (2, 2), "show-log": (0, 1), "calibrate": (1, 2), "tap": (1, 1), "dismiss": (2, 2), "tap-off": (3, 3), "dwell": (1, 1), "tap-at": (2, 2), "chrome": (1, 1), "pick": (2, 3), "card-to": (1, 1), "sample": (2, 2), "shoot": (1, 1), "shoot-screen": (1, 1), "measure": (1, 1),
         "hold-on": (1, 2), "hold-off": (3, 4), "stage-tap": (5, 5), "stage-drag": (7, 8), "touch": (1, 1), "key-hold": (1, 2), "drag": (4, 5), "drag-off": (5, 6), "drag-slow": (4, 4), "drag-jitter": (4, 5), "drag-paused": (4, 6), "flick": (4, 5), "pinch": (4, 5), "hold": (2, 3), "dtap": (2, 4),
         "key": (1, 1), "launch": (1, 2), "card-open": (1, 2), "card-second": (1, 2), "shell": (1, 1), "card-view": (0, 0), "card-pick": (2, 2), "pause": (1, 1), "daemon-restart": (1, 1), "stream-start": (0, 9), "stream-stop": (0, 0),
         "header-away": (0, 0), "kernel-key": (1, 1), "kernel-chord": (2, 2), "flash-tap": (6, 6), "flash-control": (2, 2), "plugin-signal": (1, 1), "sig-save": (2, 2), "probe": (2, 2), "icons": (1, 1), "press": (3, 3)}
EXPECT_ARITY = {"photos": (2, 3), "file-sum": (2, 2), "no-file": (1, 2), "wallpaper-kept": (1, 1), "above-keyboard": (1, 1), "press-rate": (1, 1), "number": (3, 3), "decoder": (1, 1), "flash-el": (4, 4), "lock": (1, 2), "flash-behind": (3, 3), "flash-rate-report": (2, 2), "flash-at": (2, 3), "flash-drawn": (2, 2), "flash-rate": (4, 4), "flash-reacted": (3, 3), "plugin": (0, 2), "audio": (1, 2), "screen": (3, 4), "scroll": (3, 3), "card-scroll": (2, 2), "card-scroll-min": (1, 1), "zoom": (2, 2), "zoom-min": (1, 1), "zoom-max": (1, 1), "visible": (1, 1), "stream": (2, 2),
                "hit": (1, 1), "file": (2, 2), "file-lacks": (2, 2), "gpu-calm": (0, 0), "min-height": (2, 2), "element-at": (3, 3), "text": (2, 2), "text-has": (2, 2), "text-lacks": (2, 2), "clipboard": (1, 1),
                "url": (1, 1), "dialog": (1, 2), "keyboard": (1, 2), "content": (2, 3), "region-equal": (1, 2), "region-near": (2, 3), "region-changed": (1, 2), "top": (1, 2), "probe-has": (1, 1), "memory-left": (1, 1), "verify-outside": (1, 1), "sound-read": (2, 2), "av-sync": (2, 2), "probe-lacks": (1, 1), "sound": (1, 4), "volume": (1, 1), "nav-paint": (1, 2), "volume-hud": (0, 1), "sound-watched": (1, 2), "audio-watched": (1, 1), "audio-renewed": (0, 1), "plugins": (1, 1), "rss-within": (1, 1), "icons": (2, 5)}

def parse(path):
    t = {"id": os.path.basename(path)[:-5], "shells": SHELLS[:], "page": "about:blank", "prefs": [], "env": [], "kit": "", "person": "", "steps": [], "path": path,
         "item": "", "section": "", "stream": "", "stream-mojo": "", "tool": "", "needs": [], "skip": "", "fixture": [], "known": "", "corpus": [], "smoke": ""}
    for n, raw in enumerate(open(path), 1):
        line = raw.strip()
        if not line or line.startswith("#"): continue
        m = re.match(r"^(id|shells|page|prefs|env|kit|person|item|section|stream|stream-mojo|tool|needs|skip|fixture|known|corpus|smoke):\s*(.*)$", line)
        if m:
            k, v = m.group(1), m.group(2).strip()
            if k == "shells": t[k] = v.split()
            elif k in ("prefs", "needs", "fixture", "env", "corpus"): t[k] = v.split()   # env: NAME=VALUE for the daemon of this script (a measurement's switch)
            else: t[k] = v
            continue
        # `mojo: wait content 10,90,400,300 5`: a step for ONE shell (a panel that lies elsewhere there)
        m = re.match(r"^(enyo|mochi|mojo):\s+(.+)$", line)
        sh = None
        if m: sh, line = m.group(1), m.group(2).strip()
        verb, rest = (line.split(None, 1) + [""])[:2]
        t["steps"].append((n, verb, rest, sh))
    return t

def lint(tests):
    errs = []
    for t in tests:
        pending = None       # an unmarked gesture waiting for a wait
        for n, verb, rest, _sh in t["steps"]:
            a = split_args(rest)
            if verb in ("sleep", "usleep"):
                errs.append(f"{t['id']}:{n}: `{verb}` is not a verb of the form (wait on a mark)")
            elif verb == "wait":
                if not a or a[0] not in ("load", "painted", "zoom", "settled", "rect", "rect-ok", "dialogs-ok", "gone", "line", "still", "changed", "content", "differs", "text", "url", "pref", "log", "quiet", "word", "quiet-word", "card"):
                    errs.append(f"{t['id']}:{n}: wait needs a mark: load|painted|zoom|settled|rect SEL|gone SEL|line PATTERN|still REGION|changed REGION|differs REGION SAMPLE|text SEL TEXT|url PART|pref T NAME TEXT|quiet PATTERN SECS")
                pending = None
            elif verb in GESTURES:
                if verb in UNMARKED: pending = (n, verb)
                else: pending = None
            elif verb == "pause":
                # the slow human's own delay (a dialog answered late, a hand resting): never a guard — what follows must
                # be a gesture, not a check
                nxt = [v for m2, v, _, _ in t["steps"] if m2 > n]
                if not a or not a[0].isdigit() or int(a[0]) > 30000: errs.append(f"{t['id']}:{n}: pause takes milliseconds up to 30000")
                if nxt and nxt[0] not in GESTURES and nxt[0] not in ("stream-stop", "shoot", "shoot-screen", "sound-watch", "sound-record", "sound-record-end"): errs.append(f"{t['id']}:{n}: a pause is the human's delay before a gesture, never a guard before `{nxt[0]}`")
            elif verb == "dwell":
                # a persistence check: what held just before still holds after MS — a check on each side, so it guards nothing
                steps = t["steps"]; i = [m2 for m2, _, _, _ in steps].index(n)
                prev = steps[i - 1][1] if i > 0 else ""; nxt = steps[i + 1][1] if i + 1 < len(steps) else ""
                if prev not in ("expect", "wait") or nxt != "expect": errs.append(f"{t['id']}:{n}: dwell stands between a check and the same check (does it still hold?), not `{prev}` and `{nxt}`")
            elif verb in ("stream-start", "stream-stop"):
                pass
            elif verb == "probe":
                pending = None     # it waits for the page's answer
                if "jihad.compat.trace=true" not in t["prefs"]: errs.append(f"{t['id']}:{n}: a probe needs `prefs: jihad.compat.trace=true` in the header")
            elif verb == "expect":
                if a and a[0] == "av-sync" and not any(v == "sound-record" and len(split_args(r)) == 2 for _, v, r, _ in t["steps"]):
                    errs.append(f"{t['id']}:{n}: `expect av-sync` reads the pictures of a `sound-record MS REGION`: give the recording a region")
                if a and a[0] == "av-sync" and ([v for _, v, _, _ in t["steps"]].count("sound-record-end") != 1 or [v for _, v, _, _ in t["steps"]].count("sound-record") != 1):
                    errs.append(f"{t['id']}:{n}: `expect av-sync` reads the one recording of the script: one `sound-record MS REGION` … `sound-record-end` before it")
                if a and a[0] == "sound-read" and [v for _, v, _, _ in t["steps"]].count("sound-record-end") != 1:
                    errs.append(f"{t['id']}:{n}: `expect sound-read` reads the one recording of the script: one `sound-record` … `sound-record-end` before it")
                if not a or a[0] not in CHECKS:
                    errs.append(f"{t['id']}:{n}: expect needs a check: {', '.join(sorted(CHECKS))}")
                elif pending and a[0] not in WAITING_EXPECTS:
                    errs.append(f"{t['id']}:{n}: `expect {a[0]}` after `{pending[1]}` (line {pending[0]}) with no wait between: name the mark")
            elif verb in ("sample", "shoot", "shoot-screen", "icons", "shell", "show-log", "measure", "cpu-mark", "cpu-say", "flash-control", "sig-save", "header-away", "volume-mark", "volume-set", "clipboard-set", "sound-watch", "sound-record", "sound-record-end", "audio-watch", "audio-mark", "rss-mark", "mark", "setpref"):
                pass
            else:
                errs.append(f"{t['id']}:{n}: unknown verb `{verb}`")
            if verb in ("tap", "chrome") and a and a[0].lstrip("-").isdigit():
                errs.append(f"{t['id']}:{n}: `{verb}` takes an element or a chrome name, not a coordinate")
            lo_hi = ARITY.get(verb) or (EXPECT_ARITY.get(a[0]) if verb == "expect" and a else None)
            if lo_hi:
                na = len(a) - (1 if verb == "expect" else 0)
                if na < lo_hi[0] or na > lo_hi[1]:
                    errs.append(f"{t['id']}:{n}: `{verb}{' ' + a[0] if verb == 'expect' else ''}` takes {lo_hi[0]}{'-' + str(lo_hi[1]) if lo_hi[1] != lo_hi[0] else ''} argument(s), got {na} — quote a selector with spaces")
        if t["corpus"]:
            # a corpus title (flash/corpus.py): no steps of its own, the game by its id in tools/host/flash-games.json
            if t["corpus"][0] != "game" or len(t["corpus"]) < 2 or t["corpus"][1] not in CORPUS.GR.G or t["steps"]:
                errs.append(f"{t['id']}: `corpus: game ID [hw]` names a game of tools/host/flash-games.json and has no steps")
            elif "hw" in t["corpus"][2:] and "kernel-kbd" not in t["fixture"]:
                errs.append(f"{t['id']}: a corpus game played from the hardware keyboard needs `fixture: kernel-kbd`")
            continue
        if not (t["person"] or t["tool"] or t["skip"]) and not any(v == "expect" or (v == "wait") for _, v, _, _ in t["steps"]):
            errs.append(f"{t['id']}: no expect and no wait: nothing is checked")
    return errs

CLOCK = False
def compile_steps(t, shell=None):
    out = []
    for n, verb, rest, sh in t["steps"]:
        if sh and sh != shell: continue
        a = split_args(rest); q = [sh_quote(x) for x in a]; name = f"{n}-{verb}"
        m = [x.replace('"', "'").replace('$', '').replace('`', '') for x in a]   # a's words safe inside a "…" message
        if CLOCK: out.append(f'echo "CLOCK $(( $(date +%s) - ${{FL_CLOCK0:=$(date +%s)}} )) s: line {n} {verb}"')   # --clock: when each step began
        if verb == "launch":
            out.append(f'fl_load {q[0]} {a[1] if len(a) > 1 else 40} && echo "WAIT ok {n}-launch: load done" || fl_check FAIL "{n}-launch" "no load done for {m[0]}"')
        elif verb == "card-open":
            out.append(f'fl_card_open {q[0]} {a[1] if len(a) > 1 else 40} && echo "WAIT ok {n}-card-open: load done" || fl_check FAIL "{n}-card-open" "no load done in a new card for {m[0]}"')
        elif verb == "wait":
            mark = a[0]; b = a[-1] if len(a) > 1 and a[-1].isdigit() else ""
            if mark in ("load", "painted", "zoom"):
                out.append(f'fl_wait_{mark} {b or ""} >/dev/null && echo "WAIT ok {n}-{mark}" || fl_check FAIL "{n}-wait-{mark}" "no {mark} mark within the bound"')
                if mark == "zoom": out.append("fl_pinch_moved")
            elif mark == "settled":
                out.append(f'fl_wait_settled {b or 5} && echo "WAIT ok {n}-settled: the card\'s scroll $(fl_card_scroll)" || fl_check FAIL "{n}-wait-settled" "the card\'s scroll did not settle"')
                out.append("fl_pinch_moved")
            elif mark == "rect":
                out.append(f'fl_wait_rect {q[1]} {b or 5} && echo "WAIT ok {n}-rect {m[1]}" || fl_check FAIL "{n}-wait-rect" "no element {m[1]} with a size within the bound"')
            elif mark == "dialogs-ok":
                out.append(f'fl_dialogs_ok {b or 60} && echo "WAIT ok {n}-dialogs-ok" || fl_check FAIL "{n}-wait-dialogs-ok" "the dialogs could not be answered"')
            elif mark == "rect-ok":
                out.append(f'fl_wait_rect_ok {q[1]} {b or 60} && echo "WAIT ok {n}-rect-ok {m[1]}" || fl_check FAIL "{n}-wait-rect-ok" "no element {m[1]} with a size within the bound"')
            elif mark == "gone":
                out.append(f'fl_wait_gone {q[1]} {b or 5} && echo "WAIT ok {n}-gone {m[1]}" || fl_check FAIL "{n}-wait-gone" "{m[1]} still there after the bound"')
            elif mark == "url":
                out.append(f'l=$(fl_wait_url {q[1]} {b or 10}) && echo "WAIT ok {n}-url: $l" || fl_check FAIL "{n}-wait-url" "the URL [$(fl_url)] never held {m[1]}"')
            elif mark == "pref":
                out.append(f'l=$(fl_wait_pref_has {q[1]} {q[2]} {q[3]} {a[4] if len(a) > 4 else 5}) && echo "WAIT ok {n}-pref {m[2]} = [$l]" || fl_check FAIL "{n}-wait-pref" "{m[2]} = [$l], never held {m[3]}"')
            elif mark == "differs":
                out.append(f'fl_wait_differs {q[1]} {q[2]} {a[3] if len(a) > 3 else 5} && echo "WAIT ok {n}-differs {m[1]}" || fl_check FAIL "{n}-wait-differs" "{m[1]} still shows the sample {m[2]} after the bound"')
            elif mark == "line":
                out.append(f'l=$(fl_wait {q[1]} {b or 5}) && echo "WAIT ok {n}-line: $l" || fl_check FAIL "{n}-wait-line" "no line {m[1]} within the bound"')
            elif mark == "card":
                out.append(f'fl_wait_card {q[1]} {b or 5} >/dev/null && echo "WAIT ok {n}-card: the card said [{m[1]}]" || fl_check FAIL "{n}-wait-card" "the card never logged {m[1]} within the bound"')
            elif mark == "word":
                out.append(f'fl_wait_word {q[1]} {b or 5} >/dev/null && echo "WAIT ok {n}-word: the card said [{m[1]}]" || fl_check FAIL "{n}-wait-word" "the card never said {m[1]} within the bound"')
            elif mark == "quiet":
                out.append(f'fl_mark; l=$(fl_wait_quiet {q[1]} {b or 10}) && fl_check ok "{n}-quiet" "no line {m[1]} for {b or 10} s" || fl_check FAIL "{n}-wait-quiet" "the line came: $l"')
            elif mark == "quiet-word":     # since the last mark, not a new one: a word said before this step counts
                out.append(f'l=$(fl_wait_quiet_word {q[1]} {b or 5}) && fl_check ok "{n}-quiet-word" "no card said {m[1]} (since the mark, {b or 5} s more)" || fl_check FAIL "{n}-wait-quiet-word" "a card said it: $l"')
            elif mark == "still":
                out.append(f'fl_wait_still {q[1]} {b or 4} && echo "WAIT ok {n}-still {m[1]}" || fl_check FAIL "{n}-wait-still" "the region {m[1]} never held still"')
            elif mark == "log":
                out.append(f'l=$(fl_wait_log {q[1]} {b or 5}) && echo "WAIT ok {n}-log: $l" || fl_check FAIL "{n}-wait-log" "no line {m[1]} in the daemon log within the bound"')
            elif mark == "content":
                out.append(f'fl_wait_content {q[1]} {b or 10} && echo "WAIT ok {n}-content {m[1]}" || fl_check FAIL "{n}-wait-content" "no content in {m[1]} within the bound"')
            elif mark == "changed":
                out.append(f'fl_wait_changed {q[1]} {b or 5} && echo "WAIT ok {n}-changed {m[1]}" || fl_check FAIL "{n}-wait-changed" "the region {m[1]} did not change within the bound"')
            elif mark == "text":
                out.append(f'l=$(fl_wait_text {q[1]} {q[2]} {b if len(a) > 3 else 5}) && echo "WAIT ok {n}-text {m[1]} = [$l]" || fl_check FAIL "{n}-wait-text" "{m[1]} never read {m[2]} within the bound"')
        elif verb == "calibrate": out.append(f"fl_calibrate {' '.join(q)}")
        elif verb == "tap": out.append(f"fl_tap {q[0]} || fl_check FAIL \"{name}\" \"the tap on {m[0]} reached no clickAt\"")
        elif verb == "dismiss": out.append(f"fl_mark; /tmp/finger tap {q[0]} {q[1]}; echo \"  a tap to dismiss at {a[0]},{a[1]}\"")
        elif verb == "tap-off": out.append(f"fl_tap_off {' '.join(q)} || fl_check FAIL \"{name}\" \"the tap in {m[0]} reached no clickAt\"")
        elif verb == "touch": out.append(f"fl_touch {q[0]} || fl_check FAIL \"{name}\" \"no element {m[0]} to touch\"")
        elif verb == "dwell": out.append(f"usleep {int(a[0]) * 1000}; echo \"  dwell {a[0]} ms (does it still hold?)\"")
        elif verb == "tap-at": out.append(f"fl_tap_at {q[0]} {q[1]} || fl_check FAIL \"{name}\" \"the tap at {a[0]},{a[1]} reached no clickAt\"")
        elif verb == "chrome": out.append(f"fl_chrome_tap {q[0]} || fl_check FAIL \"{name}\" \"no chrome entry {a[0]}\"")
        elif verb == "drag": out.append(f"fl_drag {' '.join(q)}")
        elif verb == "drag-off": out.append(f"fl_drag_off {' '.join(q)} || fl_check FAIL \"{name}\" \"no element {m[0]} to drag on\"")
        elif verb == "drag-slow": out.append(f"fl_drag_slow {' '.join(q)}")
        elif verb == "drag-jitter": out.append(f"fl_drag_jitter {' '.join(q)}")
        elif verb == "drag-paused": out.append(f"fl_drag_paused {' '.join(q)}")
        elif verb == "pause": out.append(f"usleep {int(a[0]) * 1000}; echo \"  pause {a[0]} ms (the slow human)\"")
        elif verb == "daemon-restart": out.append(f"fl_daemon_restart {q[0]} || fl_check FAIL \"{name}\" \"the daemon did not come back on {m[0]}\"")
        elif verb == "stream-start": out.append(f"fl_stream_start {' '.join(q)}")
        elif verb == "stream-stop": out.append("fl_stream_stop")
        elif verb == "flick": out.append(f"fl_flick {' '.join(q)}")
        # a pinch that moves the card hides Mojo's bar as a drag does: the card's scroll before it kept (Mojo only: the other
        # two have no bar to hide, and a burst of gestures keeps its pace) and compared once the zoom has settled
        # (fl_pinch_moved), or the next tap lands the bar's 45 px low (Mojo's city field missed for the one under it,
        # docs/rounds/t679-2026-11-27, site-forms-offer-zoomed-in)
        elif verb == "pinch": out.append(f"fl_mark; [ $FL_HEADER -gt 0 ] && [ -z \"$FL_PB\" ] && FL_PB=$(fl_card_scroll); /tmp/finger pinch {' '.join(q)}; echo \"  pinch {rest}\"")
        elif verb == "hold": out.append(f"fl_mark; /tmp/finger hold {' '.join(q)}; echo \"  hold {rest}\"")
        elif verb == "hold-on": out.append(f"fl_hold {' '.join(q)} || fl_check FAIL \"{name}\" \"no element {m[0]}\"")
        elif verb == "show-log":       # a diagnostic: the daemon's log since the mark (the lines with PATTERN), into the run's text
            pat = q[0] if q else "''"
            out.append("fl_since | grep -a -- " + pat + " | tail -n 40 | cut -c1-230 | sed 's/^/  log: /'")
        elif verb == "stage-tap": out.append(f"fl_stage_tap {' '.join(q)} || fl_check FAIL \"{name}\" \"no element {m[0]}\"")
        elif verb == "stage-drag": out.append(f"fl_stage_drag {' '.join(q)} || fl_check FAIL \"{name}\" \"no element {m[0]}\"")
        elif verb == "hold-off": out.append(f"fl_hold_off {' '.join(q)} || fl_check FAIL \"{name}\" \"no element {m[0]}\"")
        elif verb == "dtap": out.append(f"fl_mark; /tmp/finger dtap {' '.join(q)}; echo \"  double tap {rest}\"")
        elif verb == "pick": out.append(f"fl_pick {' '.join(q)} || fl_check FAIL \"{name}\" \"the pick on {m[0]} did not open or close\"")
        elif verb == "card-to": out.append(f"fl_card_to {q[0]}")
        elif verb == "pull-header": out.append("fl_pull_header")
        elif verb == "header-away": out.append("FL_HDR=1")
        elif verb == "turn": out.append(f"fl_turn {q[0]} || fl_check FAIL \"{name}\" \"the turn {a[0]} was not sent\"")
        elif verb == "volume-key": out.append(f"fl_volume_key {' '.join(q)} || fl_check FAIL \"{name}\" \"the volume key {a[0]} was not sent\"")
        elif verb == "volume-mark": out.append("fl_volume_mark")
        elif verb == "sound-watch": out.append(f"fl_sound_watch {q[0] if q else 3000}")
        elif verb == "sound-record": out.append(f"fl_sound_record {' '.join(q)}")
        elif verb == "sound-record-end": out.append("fl_sound_record_end")
        elif verb == "audio-watch": out.append("fl_audio_watch")
        elif verb == "card-close": out.append("fl_card_close")
        elif verb == "card-away": out.append(f"fl_card_away {q[0]}")
        elif verb == "card-back": out.append("fl_card_back")
        elif verb == "card-view": out.append("fl_card_view")
        elif verb == "sysmgr-restart": out.append("fl_sysmgr_restart")
        elif verb == "shell": out.append(f"fl_shell {q[0]} || fl_check FAIL \"{name}\" \"no daemon of the {a[0]} shell to speak to\"")
        elif verb == "card-pick": out.append(f"fl_card_pick {q[0]} {q[1]}")
        elif verb == "card-second":
            out.append(f'fl_card_second {q[0]} {a[1] if len(a) > 1 else 40} && echo "WAIT ok {n}-card-second: load done" || fl_check FAIL "{n}-card-second" "no second card loaded for {m[0]}"')
        elif verb == "audio-mark": out.append("fl_audio_mark")
        elif verb == "rss-mark": out.append("fl_rss_mark")
        elif verb == "cpu-mark": out.append("fl_cpu_mark")
        elif verb == "cpu-say": out.append(f"fl_cpu_say {q[0]}")
        elif verb == "mark": out.append("fl_mark; echo '  the log marked'")
        elif verb == "setpref": out.append(f"fl_ask {sh_quote('setpref ' + ' '.join(a))} 'inject setpref' 5 >/dev/null; echo '  the pref {a[1]} set to {a[2]}'")
        elif verb == "volume-set": out.append(f"fl_volume_set {q[0]}")
        elif verb == "clipboard-set": out.append(f"fl_clipboard_set {q[0]}")
        elif verb == "launch-from": out.append(f"fl_launch_from {q[0]} {q[1]} || fl_check FAIL \"{name}\" \"the other app {a[0]} did not start\"")
        elif verb == "kernel-chord": out.append(f"echo 'chord {a[0]} {a[1]}' > /tmp/uinput.cmd; usleep 600000; echo '  kernel chord {a[0]}+{a[1]}'")
        elif verb == "kernel-key": out.append(f"echo 'key {a[0]} 1' > /tmp/uinput.cmd; usleep 500000; echo '  kernel key {a[0]}'")
        elif verb == "key": out.append(f"fl_ask \"key {a[0]}\" 'inject key ' 3 >/dev/null || fl_check FAIL \"{name}\" \"the key {a[0]} was not echoed\"")
        elif verb == "type": out.append(f"fl_ask \"text {rest}\" 'inject text ' 3 >/dev/null || fl_check FAIL \"{name}\" \"the text was not echoed\"")
        elif verb == "type-keys": out.append(f"fl_type {sh_quote(rest.strip().strip(chr(39)).strip(chr(34)))} || fl_check FAIL \"{name}\" \"a character has no key\"")
        elif verb == "key-hold": out.append(f"fl_kb_hold {' '.join(q)} || fl_check FAIL \"{name}\" \"no key {a[0]}\"")
        elif verb == "inject": out.append(f"fl_mark; fl_inject {sh_quote(rest)}; echo \"  inject {rest}\"")
        elif verb == "flash-tap": out.append(f"fl_flash_tap {' '.join(q)} || fl_check FAIL \"{name}\" \"the movie reported nothing after the tap\"")
        elif verb == "flash-control": out.append(f"fl_flash_control {' '.join(q)}")
        elif verb == "plugin-signal": out.append(f"kill -{a[0]} $(fl_plugin_pid); echo \"  plugin-container sent {a[0]}\"")
        elif verb == "sig-save": out.append(f"echo \"SIG {a[0]} $(fl_screen_sig {q[1]})\"")
        elif verb == "expect":
            if a[0] == "stream": out.append(f"echo \"  (the stream's {a[1]} checked on the host)\"")
            elif a[0] == "sound-read": out.append(f"echo \"  (the recording's {a[1]} checked on the host)\"")
            elif a[0] == "av-sync": out.append(f"echo \"  (the sound against its picture, {a[1]}, checked on the host)\"")
            elif a[0] == "icons": out.append(f"echo \"  (the bar's icons, {a[1]}, read on the host)\"")
            elif a[0] == "screen":      # expect screen REGION REF same|other [TOL]: the reference by id, from the corpus's cache
                ref = os.path.join(REFS, a[2] + ".sig")
                if os.path.exists(ref): out.append(f"fl_check_screen \"{n}-screen\" {q[1]} {open(ref).read().strip()} {' '.join(q[3:])}")
                else: out.append(f"fl_check FAIL \"{n}-screen\" \"no reference {a[2]} (sig-save, --make-refs)\"")
            else: out.append(f"{CHECKS[a[0]]} \"{n}-{a[0]}\" {' '.join(q[1:])}")
        elif verb == "sample": out.append(f"fl_sample {' '.join(q)}")
        elif verb == "shoot": out.append(f"fl_keep {q[0]}")
        elif verb == "icons": out.append(f"fl_icons {q[0]}")
        elif verb == "press": out.append(f"fl_mark; fl_press {q[0]} {q[1]} {q[2]}")
        elif verb == "shoot-screen": out.append(f"fl_keep_screen {q[0]}")
        elif verb == "measure": out.append(f"echo \"  measure {m[0]}: $(fl_rect {q[0]} 2>/dev/null || echo none) (x y w h card-x card-y scroll-x scroll-y center-x center-y, document px)\"")
        elif verb == "probe":        # a different text each time (a comment with the line): an unchanged pref fires nothing
            b = base64.b64encode((a[1] + "\n//" + str(n)).encode()).decode()
            out.append(f'fl_probe {q[0]} {b} || fl_check FAIL "{name}" "no answer to the probe {m[0]} within 30 s"')
    return "\n".join(out) + "\n"

def device_ready(bound=300):
    """The device on novacom, and the system's "Connected" alert closed by LOOKING at the screen
    (tools/device/close-usb-alert.sh), the owner's standing rule: a drop inside a command can come back before any
    poll sees it gone, so a blind tap on "was away" missed alerts (2026-11-09). Returns the seconds the device was away
    (-1: it did not come back)."""
    r = subprocess.run([os.path.join(ROOT, "tools", "device", "close-usb-alert.sh"), str(bound)],
                       capture_output=True, text=True, errors="replace")
    out = r.stdout.strip()
    if r.returncode != 0 and "no device" in out:
        return -1
    if "came back" in out or "was up" in out or "STILL UP" in out:
        print("  " + out.replace("\n", "; "))
    m = re.search(r"came back after (\d+) s", out)
    return int(m.group(1)) if m else 0

def script_bound(t):
    # the device script's own limit: 25 s a step, or a step's own bound and 10 s more where it names one longer (a
    # wait or an expect's last number, a probe's 30 s answer); an Eaglercraft load's waits of 170 and 120 s went past
    # the flat 25 s a step (round t666-2026-11-18)
    total = 90
    for _n, verb, rest, _sh in t["steps"]:
        a = split_args(rest)
        own = 30 if verb == "probe" else (int(a[-1]) if verb in ("wait", "expect", "launch", "card-open", "card-second") and a and a[-1].isdigit() else 0)
        if verb == "expect" and a and a[0] in ("flash-rate", "flash-rate-report"): own = 0   # their numbers are rates
        total += max(25, own + 10)
    return min(3600, total)

def devsh(script_text, args, bound, tmp):
    p = os.path.join(tmp, "s.sh")
    open(p, "w").write(script_text)
    r = subprocess.run([DEVSH, "-t", str(bound), p] + args, capture_output=True, text=True, errors="replace")
    return r.returncode, r.stdout + r.stderr

def raw_to_jpg(raw, jpg):
    try:
        import numpy as np
        from PIL import Image
        b = np.fromfile(raw, dtype=np.uint8)
        fb = b[:1024 * 768 * 4].reshape(768, 1024, 4)[:, :, [2, 1, 0]]
        im = Image.fromarray(np.ascontiguousarray(np.transpose(fb[::-1], (1, 0, 2))))
        im.save(jpg, quality=80)
        # FINGER_KEEP_PNG=1: the frame without loss beside it (a picture for the README, docs/screenshots/toolbar-shots.sh)
        if os.environ.get("FINGER_KEEP_PNG"): im.save(jpg[:-4] + ".png")
        return True
    except Exception as e:
        print(f"  (the frame {raw} could not be converted: {e})"); return False

def raw_to_bar_png(raw, png, y0=940):
    # a kept frame's rows y0..1023 (Mojo's bottom bar) as a PNG, without loss (T-724: bar-read.py measures it)
    try:
        import numpy as np
        from PIL import Image
        b = np.fromfile(raw, dtype=np.uint8)
        fb = b[:1024 * 768 * 4].reshape(768, 1024, 4)[:, :, [2, 1, 0]]
        im = np.ascontiguousarray(np.transpose(fb[::-1], (1, 0, 2)))
        os.makedirs(os.path.dirname(png), exist_ok=True)
        Image.fromarray(im[y0:]).save(png)
        return True
    except Exception as e:
        print(f"  (the frame {raw} could not be kept as the bar: {e})"); return False

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--shells", default=",".join(SHELLS)); ap.add_argument("--only", default="")
    ap.add_argument("--match", default="", help="scripts whose id matches one of these patterns (flash-title-*: the corpus's games)")
    ap.add_argument("--smoke", action="store_true", help="the scripts with a `smoke:` header only (cavekit-flash.md R13: one of each kind, for any change to a Flash path)")
    ap.add_argument("--suite", default=os.path.join(HERE, "suite")); ap.add_argument("--self", action="store_true", help="the suite's own scripts under suite/self too")
    ap.add_argument("--lint", action="store_true", help="lint the suite and stop"); ap.add_argument("--round", default="")
    ap.add_argument("--clock", action="store_true", help="each step prints the second it began at (a check that falls after the thing it reads: which step ran long)")
    ap.add_argument("--make-refs", action="store_true", help="a sig-save line stores its reference in the corpus's cache where there is none")
    ap.add_argument("--merge", action="store_true", help="keep the round's last report and replace only the runs made now (marked rerun), the kept frames of the replaced runs removed")
    ap.add_argument("--no-end-check", action="store_true"); ap.add_argument("--with", dest="with_", default="", help="what the host provides this run: proxy, webone, internet (scripts with `needs:` beyond it are skipped)")
    o = ap.parse_args()
    global CLOCK; CLOCK = o.clock
    files = sorted(f for f in os.listdir(o.suite) if f.endswith(".test"))
    paths = [os.path.join(o.suite, f) for f in files]
    if o.self and os.path.isdir(os.path.join(o.suite, "self")):
        paths += sorted(os.path.join(o.suite, "self", f) for f in os.listdir(os.path.join(o.suite, "self")) if f.endswith(".test"))
    tests = [parse(p) for p in paths]
    if o.only: tests = [t for t in tests if t["id"] in o.only.split(",")]
    if o.match: tests = [t for t in tests if any(fnmatch.fnmatch(t["id"], g) for g in o.match.split(","))]
    if o.smoke: tests = [t for t in tests if t["smoke"]]
    # A shell's corpus titles first: each plays on the shell's own job daemon, which every other script's end restarts
    # (the blocker's list load and its first look fall into a minute held to a long-running daemon's). The titles
    # played from the hardware keyboard stand together: its fixture restarts the window server going up and coming
    # down, twice a script was 96 restarts for the corpus (the review of 2026-11-24b, G-010, G-019).
    tests.sort(key=lambda t: (0 if t["corpus"] and "hw" not in t["corpus"][2:] else 1 if t["corpus"] else 2))
    errs = lint(tests)
    print(f"lint: {len(tests)} scripts, {len(errs)} finding(s)")
    for e in errs: print("  " + e)
    if o.lint or errs: sys.exit(2 if errs else 0)
    shells = [s for s in o.shells.split(",") if s in SHELLS]
    round_dir = o.round or os.path.join(ROOT, "docs", "rounds", "finger-" + datetime.date.today().isoformat())
    os.makedirs(os.path.join(round_dir, "kept"), exist_ok=True)
    tmp = tempfile.mkdtemp()
    # the owner's lock
    rc, out = devsh("[ -e /tmp/jihad-owner-testing ] && echo LOCKED || echo free\n", [], 30, tmp)
    if "LOCKED" in out:
        print("REFUSED: /tmp/jihad-owner-testing exists on the device — the owner is testing; remove it when done"); sys.exit(3)
    if "free" not in out:
        print("the device did not answer the lock check:\n" + out); sys.exit(3)
    lib = open(os.path.join(HERE, "fingerlib.sh")).read()
    # the sampler from its source, pushed once
    tc = os.path.join(ROOT, "build", "webos-oe", "toolchain", "out-toolchain", "x-tools", "arm-webos-linux-gnueabi", "bin", "arm-webos-linux-gnueabi-gcc")
    fb = os.path.join(tmp, "fbstream")
    if subprocess.run([tc, "-O2", "-march=armv7-a", "-mfpu=neon", "-mfloat-abi=softfp", "-std=gnu99", "-o", fb, os.path.join(HERE, "fbstream.c")]).returncode == 0:
        subprocess.run(["novacom", "put", "file:///tmp/fbstream"], stdin=open(fb, "rb"))
    fg = os.path.join(tmp, "finger")
    if subprocess.run([tc, "-O2", "-march=armv7-a", "-mfpu=neon", "-mfloat-abi=softfp", "-std=gnu99", "-o", fg, os.path.join(HERE, "finger.c")]).returncode == 0:
        subprocess.run(["novacom", "put", "file:///tmp/finger"], stdin=open(fg, "rb"))
    hw = os.path.join(tmp, "hwinput")     # the turn, the volume keys, the sink's level (T-653)
    if subprocess.run([tc, "-O2", "-march=armv7-a", "-mfloat-abi=softfp", "-std=gnu99", "-o", hw, os.path.join(HERE, "hwinput.c"), "-ldl"]).returncode == 0:
        subprocess.run(["novacom", "put", "file:///tmp/hwinput"], stdin=open(hw, "rb"))
    subprocess.run(["novacom", "put", "file:///tmp/fl-daemon-start.sh"], stdin=open(os.path.join(HERE, "daemon-start.sh"), "rb"))   # fl_daemon_restart
    report = {"date": datetime.datetime.now().isoformat(timespec="seconds"), "shells": shells, "tests": [], "end_check": ""}
    t_start = time.time()
    # The wallpaper as the run found it (cavekit-image-menu.md R7): a script that sets it declares fixture wallpaper and
    # puts it back; any other change (2026-11-28: a probe's tap meant to close Mojo's image menu landed on Set Wallpaper
    # and left the owner a 73-byte grey test picture) is put back at the run's end and fails the device check.
    WP_READ = "luna-send -n 1 palm://com.palm.systemservice/getPreferences '{\"keys\":[\"wallpaper\"]}' 2>/dev/null | sed -n 's/^{ *\"wallpaper\": *\\({[^}]*}\\).*/\\1/p'\n"
    wp_of = lambda out: next((l.strip() for l in reversed(out.splitlines()) if l.strip().startswith("{")), "")   # novacom may add a line of its own
    wp0 = wp_of(devsh(WP_READ, [], 30, tmp)[1])
    fx_held = set()
    def fixtures_down(t, shell):
        # a corpus title's fixture stays up for the next corpus title of this shell that needs it too
        todo = [x for x in tests if shell in x["shells"]]; i = todo.index(t); nxt = todo[i + 1] if i + 1 < len(todo) else None
        for fx in t["fixture"]:
            if t["corpus"] and nxt is not None and nxt["corpus"] and fx in nxt["fixture"] and not (nxt["person"] or nxt["tool"] or nxt["skip"]):
                fx_held.add(fx); continue
            fx_held.discard(fx)
            subprocess.run([os.path.join(HERE, "suite", "fixtures", fx + ".sh"), "down", shell], capture_output=True, text=True, errors="replace")
    for shell in shells:
        for t in tests:
            if shell not in t["shells"]: continue
            rec = {"shell": shell, "id": t["id"], "kit": t["kit"], "item": t["item"], "section": t["section"], "verdict": "", "checks": [], "kept": [], "seconds": 0, "note": ""}
            report["tests"].append(rec)
            if t["person"]:
                rec["verdict"] = "a person's"; rec["note"] = t["person"]; print(f"[{shell}] {t['id']}: a person's — {t['person']}"); continue
            if t["tool"]:
                rec["verdict"] = "by a tool"; rec["note"] = t["tool"]; print(f"[{shell}] {t['id']}: by a tool — {t['tool']}"); continue
            if t["skip"]:
                rec["verdict"] = "not run"; rec["note"] = t["skip"]; print(f"[{shell}] {t['id']}: not run — {t['skip']}"); continue
            lacking = [x for x in t["needs"] if x not in o.with_.split(",")]
            if lacking:
                rec["verdict"] = "not run"; rec["note"] = "needs " + ", ".join(lacking) + " (run with --with " + ",".join(t["needs"]) + ")"; print(f"[{shell}] {t['id']}: not run — {rec['note']}"); continue
            t0 = time.time()
            for fx in t["fixture"]:
                if fx in fx_held: continue     # left up by the corpus title before this one
                r3 = subprocess.run([os.path.join(HERE, "suite", "fixtures", fx + ".sh"), "up", shell], capture_output=True, text=True, errors="replace")
                rec["note"] = (rec["note"] + " " + r3.stdout.strip().splitlines()[-1] if r3.stdout.strip() else rec["note"]).strip()
            if device_ready() < 0:
                rec["verdict"] = "fail"; rec["note"] = "the device did not come back in 300 s"; print(f"[{shell}] {t['id']}: no device"); continue
            if t["corpus"]:
                # a corpus title: its minute by game-round.py on the shell's own job daemon, read into CHECK lines by
                # flash/corpus.py (cavekit-flash.md R13). No hand daemon: the suite's daemon-stop is not needed, the
                # jobs run throughout, and game-round.py closes the card and the USB alert itself.
                tid, hw = t["corpus"][1], "hw" in t["corpus"][2:]; label = shell + ("-hw" if hw else "")
                cdir = os.path.join(round_dir, "corpus"); os.makedirs(cdir, exist_ok=True); cj = os.path.join(cdir, label + ".json")
                if os.path.exists(cj):      # an earlier run's minute of this game is not this run's
                    old = json.load(open(cj))
                    if old.pop(tid, None) is not None: json.dump(old, open(cj, "w"), indent=1)
                print(f"[{shell}] {t['id']}: the game's minute ({'the hardware keyboard' if hw else 'as flash-games.json plays it'})")
                env = dict(os.environ)
                if hw: env["JIHAD_KERNEL_KEYS"] = "1"
                r4 = subprocess.run([sys.executable, "-I", "-B", os.path.join(HERE, "flash", "game-round.py"), shell, cdir, "--only", tid, "--label", label], env=env, capture_output=True, text=True, errors="replace")
                open(os.path.join(round_dir, f"finger-{shell}-{t['id']}.txt"), "w").write(r4.stdout + r4.stderr)
                try: res = json.load(open(cj)).get(tid)
                except Exception: res = None
                rec["checks"] = CORPUS.game_checks(tid, res, label, CORPUS.mode_of(tid, hw), CORPUS.baseline().get(tid, {}))
                rec["verdict"], lim = CORPUS.verdict_of(tid, rec["checks"])
                if lim: rec["note"] = (rec["note"] + " limit: " + lim).strip()
                if rec["verdict"] == "fail" and t["known"]:
                    fails = [l for l in rec["checks"] if l.startswith("CHECK FAIL")]; pairs = [k.strip().partition(" ") for k in t["known"].split(";")]
                    if all(any(w and w in l for _, _, w in pairs) for l in fails):
                        rec["verdict"] = "known"; rec["note"] = "the open defect " + ", ".join(k for k, _, w in pairs if any(w and w in l for l in fails)) + ": " + " / ".join(x[:90] for x in fails)
                # the pictures: kept for a title that did not pass (R13: "pictures are kept for failures") and for a
                # control, a title newer than the player (R12: "recorded as drawn or not drawn, with its frame kept"),
                # removed otherwise
                for shot in ("first", "play"):
                    jp = os.path.join(cdir, f"{label}-{tid}-{shot}.jpg")
                    if not os.path.exists(jp): continue
                    if rec["verdict"] == "pass" and not CORPUS.is_control(tid): os.unlink(jp)
                    else:
                        kp = os.path.join(round_dir, "kept", f"{shell}-{t['id']}-{shot}.jpg"); shutil.move(jp, kp); rec["kept"].append("kept/" + os.path.basename(kp))
                fixtures_down(t, shell)
                rec["restore"] = "the job's daemon throughout"; rec["seconds"] = round(time.time() - t0)
                print(f"[{shell}] {t['id']}: {rec['verdict']} ({len(rec['checks'])} lines, {len(rec['kept'])} kept, {rec['seconds']} s)")
                continue
            print(f"[{shell}] {t['id']}: the daemon on {t['page']}")
            rc, out = devsh(open(os.path.join(HERE, "daemon-start.sh")).read(), [shell, t["page"]] + ["PREF=" + p for p in t["prefs"]] + t["env"], 150, tmp)
            start_line = [l for l in out.splitlines() if "content frames" in l or "FATAL" in l]
            rec["start"] = start_line[-1][:200] if start_line else out.strip()[-200:]
            if "CRASH-BEGIN" in out:       # the daemon's fatal report, kept whole beside the round's texts
                open(os.path.join(round_dir, f"crash-{shell}-{t['id']}-{int(time.time())}.txt"), "w").write(out[out.index("CRASH-BEGIN"):].split("CRASH-END")[0])
            if "FATAL" in out or not start_line:
                rec["verdict"] = "fail"; rec["note"] = "the daemon did not start: " + (out.strip().splitlines()[-1][:160] if out.strip() else "no answer from the device within the bound")
            else:
                body = "chmod +x /tmp/fbstream /tmp/finger /tmp/hwinput 2>/dev/null\n" + lib + f"fl_init {shell}\n" + compile_steps(t, shell) + "fl_summary\n"
                bound = script_bound(t)
                rc, out = devsh(body, [shell], bound, tmp)
                icons_pulled = []     # the bar's frames and streams pulled for bar-read.py: removed from the device after, by name
                for l in out.splitlines():
                    if l.startswith("CHECK ") or l.startswith("WAIT ") or l.startswith("CALIBRATION FAIL") or l.startswith("calibrated"):
                        rec["checks"].append(l)
                    m = re.search(r"frame kept: (/media/internal/.jihad-finger/(icons-\S+)\.last\.raw)", l)
                    if m:   # `icons NAME` / `press X Y NAME`: the bar's rows without loss for bar-read.py (T-724)
                        raw = os.path.join(tmp, os.path.basename(m.group(1)))
                        with open(raw, "wb") as fh: subprocess.run(["novacom", "get", "file://" + m.group(1)], stdout=fh)
                        png = os.path.join(round_dir, "icons", f"{shell}-{t['id']}-{m.group(2)[6:]}.png")
                        if raw_to_bar_png(raw, png): rec["kept"].append(os.path.relpath(png, round_dir))
                        os.unlink(raw); icons_pulled.append(m.group(1))
                        continue
                    m = re.search(r"crops kept: (/media/internal/.jihad-finger/crops-(\d+))\.crops", l)
                    if m:   # a stream of the bar (fbstream -X) and the finger's trace beside it
                        os.makedirs(os.path.join(round_dir, "icons"), exist_ok=True)
                        for ext in ("crops", "fin"):
                            with open(os.path.join(round_dir, "icons", f"{shell}-{t['id']}-crops-{m.group(2)}.{ext}"), "wb") as fh:
                                subprocess.run(["novacom", "get", f"file://{m.group(1)}.{ext}"], stdout=fh)
                            icons_pulled.append(f"{m.group(1)}.{ext}")
                        continue
                    m = re.search(r"frame kept: (/media/internal/.jihad-finger/\S+)", l)
                    if m:
                        raw = os.path.join(tmp, os.path.basename(m.group(1)))
                        with open(raw, "wb") as fh: subprocess.run(["novacom", "get", "file://" + m.group(1)], stdout=fh)
                        jpg = os.path.join(round_dir, "kept", f"{shell}-{t['id']}-{os.path.basename(m.group(1)).replace('.last.raw', '')}.jpg")
                        if raw_to_jpg(raw, jpg): rec["kept"].append(os.path.relpath(jpg, round_dir))
                        os.unlink(raw)
                    m = re.search(r"memory kept: (.+)", l)
                    if m:   # T-699: the daemon's mappings at the mark and now, and its whole log, of a failed rss-within
                        for dev_path in m.group(1).split():
                            if not dev_path.startswith("/media/internal/.jihad-finger/"): continue
                            with open(os.path.join(round_dir, f"rss-{shell}-{t['id']}-{os.path.basename(dev_path)[4:]}"), "wb") as fh:
                                subprocess.run(["novacom", "get", "file://" + dev_path], stdout=fh)
                    m = re.search(r"screen kept: (/media/internal/.jihad-finger/\S+)", l)
                    if m:   # the system's screenshot: 1024x768, on its side for a card in portrait
                        png = os.path.join(tmp, os.path.basename(m.group(1)))
                        with open(png, "wb") as fh: subprocess.run(["novacom", "get", "file://" + m.group(1)], stdout=fh)
                        jpg = os.path.join(round_dir, "kept", f"{shell}-{t['id']}-{os.path.basename(m.group(1)).replace('.screen.png', '')}-screen.jpg")
                        try:
                            from PIL import Image
                            im = Image.open(png).convert("RGB")
                            if im.size == (1024, 768): im = im.rotate(-90, expand=True)
                            os.makedirs(os.path.dirname(jpg), exist_ok=True); im.save(jpg, quality=80); rec["kept"].append(os.path.relpath(jpg, round_dir))
                        except Exception as e: print(f"  (the screenshot {png} could not be converted: {e})")
                        os.unlink(png)
                if any(v == "stream-stop" for _, v, _, _ in t["steps"]):   # the stream pulled and read (R6: the numbers in the report)
                    for ext in ("fbs", "fin"):
                        with open(os.path.join(tmp, "stream." + ext), "wb") as fh: subprocess.run(["novacom", "get", "file:///media/internal/.jihad-finger/stream." + ext], stdout=fh)
                    if os.path.getsize(os.path.join(tmp, "stream.fbs")) > 100:
                        keep = os.path.join(round_dir, f"fs-{shell}-{t['id']}.fbs"); shutil.copy(os.path.join(tmp, "stream.fbs"), keep)
                        shutil.copy(os.path.join(tmp, "stream.fin"), keep[:-4] + ".fin")
                        r2 = subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools", "host", "finger-stream.py"), keep, "--trace", keep[:-4] + ".fin"] + ((t["stream-mojo"] if shell == "mojo" and t["stream-mojo"] else t["stream"]).split()), capture_output=True, text=True, errors="replace")
                        rec["stream"] = [l for l in r2.stdout.splitlines() if re.search(r"stale|uniform|tracking|spacing|samples|still|backwards|shown frames", l)][:12]
                        rec["checks"].append("STREAM " + " | ".join(rec["stream"])[:600])
                        # `expect stream KEY VALUE` lines are checked here from the stream tool's reading: stale / uniform (bands, at
                        # most VALUE), still (rows moved, at most VALUE), lag-max / error-max (ms / px, at most VALUE), gap-median / gap-p90
                        # (ms between shown frames while moving, at most VALUE)
                        text = r2.stdout
                        for n2, v2, rest2, _sh in t["steps"]:
                            a2 = split_args(rest2)
                            if v2 != "expect" or not a2 or a2[0] != "stream" or len(a2) < 3: continue
                            key, want = a2[1], a2[2]
                            pat = {"stale": r"stale bands (\d+)", "uniform": r"uniform bands (\d+)", "still": r"still rows moved (\d+)",
                                   "lag-max": r"lag median \S+ ms, max (\d+)", "error-max": r"error median \S+ px, max (\d+)",
                                   # smoothness (cavekit-gpu-rendering.md R12): the gaps between shown frames while the page moves
                                   "gap-median": r"shown frames while moving: \d+ gaps, median ([\d.]+)", "gap-p90": r"shown frames while moving: \d+ gaps, median \S+ ms, p90 ([\d.]+)"}.get(key)
                            m2 = re.search(pat, text) if pat else None
                            if not m2: rec["checks"].append(f"CHECK FAIL {n2}-stream-{key}: the stream's reading has no {key}")
                            elif key.startswith("gap-") and int((re.search(r"shown frames while moving: (\d+) gaps", text) or [0, "0"])[1]) < 40:
                                rec["checks"].append(f"CHECK FAIL {n2}-stream-{key}: fewer than 40 gaps between shown frames: no reading")
                            elif float(m2.group(1)) <= float(want): rec["checks"].append(f"CHECK ok {n2}-stream-{key}: {key} {m2.group(1)} (at most {want})")
                            else: rec["checks"].append(f"CHECK FAIL {n2}-stream-{key}: {key} {m2.group(1)} (want at most {want})")
                    else: rec["checks"].append("STREAM none pulled")
                if any(v == "sound-record-end" for _, v, _, _ in t["steps"]):   # the sink's recording pulled and read (cavekit-flash.md R14)
                    for ext in ("raw", "fin", "raw.t"):
                        with open(os.path.join(tmp, "sound." + ext), "wb") as fh: subprocess.run(["novacom", "get", "file:///media/internal/.jihad-finger/sound." + ext], stdout=fh)
                    want_sync = any(v == "expect" and split_args(r) and split_args(r)[0] == "av-sync" for _, v, r, _ in t["steps"])
                    if want_sync:
                        for f in ("pic.tl", "sink.lat"):
                            with open(os.path.join(tmp, f), "wb") as fh: subprocess.run(["novacom", "get", "file:///media/internal/.jihad-finger/" + f], stdout=fh)
                    m0 = re.search(r"pcm \S+ t0 (\d+) bytes (\d+)", out)
                    if m0 and os.path.getsize(os.path.join(tmp, "sound.raw")) == int(m0.group(2)) > 0:
                        # the taps: the trace's scans whose phase is 1 (a finger put down), in the recording's clock
                        # (with the frame sampler on over the same gestures the trace is the stream's)
                        fin = os.path.join(tmp, "sound.fin")
                        if os.path.getsize(fin) == 0 and any(v == "stream-stop" for _, v, _, _ in t["steps"]) and os.path.exists(os.path.join(tmp, "stream.fin")): fin = os.path.join(tmp, "stream.fin")
                        taps = [l.split()[0] for l in open(fin, errors="replace") if len(l.split()) == 5 and l.split()[4] == "1"]
                        js = os.path.join(round_dir, f"sound-{shell}-{t['id']}.json")
                        r2 = subprocess.run([sys.executable, "-I", "-B", os.path.join(ROOT, "tools", "host", "sound-read.py"), os.path.join(tmp, "sound.raw"), "--t0", m0.group(1), "--json", js] + (["--taps", ",".join(taps[:200])] if taps else []), capture_output=True, text=True, errors="replace")
                        lines = r2.stdout.splitlines(); rec["checks"].append("SOUND " + " | ".join(l.strip() for l in lines[:14])[:900])
                        try: sj = json.load(open(js))
                        except Exception: sj = None
                        waits = [int(x) for x in re.findall(r"the first sound (\d+) ms after it", r2.stdout)]; silent = len(re.findall(r"no sound begins after it", r2.stdout))
                        for n2, v2, rest2, _sh in t["steps"]:
                            a2 = split_args(rest2)
                            if v2 != "expect" or not a2 or a2[0] != "sound-read" or len(a2) < 3: continue
                            key, want = a2[1], float(a2[2])
                            if sj is None: rec["checks"].append(f"CHECK FAIL {n2}-sound-{key}: the recording was not read ({r2.stderr.strip()[-160:]})"); continue
                            if key in ("dropouts", "clicks", "cuts"):
                                got = len(sj[key]); ok = got <= want
                                rec["checks"].append(f"CHECK {'ok' if ok else 'FAIL'} {n2}-sound-{key}: {key} {got} in {sj['seconds']} s (at most {int(want)})")
                            elif key == "seconds-min":
                                rec["checks"].append(f"CHECK {'ok' if sj['seconds'] >= want else 'FAIL'} {n2}-sound-{key}: {sj['seconds']} s recorded, peak {sj['peak']} (at least {want})")
                            elif key == "peak-min":
                                rec["checks"].append(f"CHECK {'ok' if sj['peak'] >= want else 'FAIL'} {n2}-sound-{key}: peak {sj['peak']} (at least {int(want)})")
                            elif key == "onsets-min":
                                rec["checks"].append(f"CHECK {'ok' if len(sj['onsets']) >= want else 'FAIL'} {n2}-sound-{key}: {len(sj['onsets'])} sounds begin (at least {int(want)})")
                            elif key == "tap-sound-max":   # every tap's sound begins within VALUE ms of the finger
                                ok = bool(waits) and not silent and max(waits) <= want
                                rec["checks"].append(f"CHECK {'ok' if ok else 'FAIL'} {n2}-sound-{key}: {len(waits)} taps with a sound after them, the latest {max(waits) if waits else '-'} ms after its tap, {silent} with none (at most {int(want)} ms)")
                            else: rec["checks"].append(f"CHECK FAIL {n2}-sound-{key}: sound-read takes dropouts, clicks, cuts, seconds-min, peak-min, onsets-min or tap-sound-max")
                        if want_sync:   # a sound against the picture of its event (cavekit-flash.md R14, T-584)
                            ok_files = all(os.path.exists(os.path.join(tmp, f)) and os.path.getsize(os.path.join(tmp, f)) > 0 for f in ("sound.raw.t", "pic.tl"))
                            aj = os.path.join(round_dir, f"avsync-{shell}-{t['id']}.json"); aj_res = None
                            if os.path.exists(aj): os.remove(aj)   # a merged round's earlier answer is never read as this one's (J-007)
                            if ok_files:
                                # `expect av-sync flashes-min N`: the events are the clip's white flashes though fingers touch the
                                # movie in the recording (a pause, a seek: T-584, 2026-12-05); without it taps in the recording are the events
                                as_flashes = any(v == "expect" and split_args(r)[:2] == ["av-sync", "flashes-min"] for _, v, r, _ in t["steps"])
                                r3 = subprocess.run([sys.executable, "-I", "-B", os.path.join(ROOT, "tools", "host", "av-sync.py"), "--sound", os.path.join(tmp, "sound.raw"), "--pic", os.path.join(tmp, "pic.tl"),
                                                     "--sink-lat", os.path.join(tmp, "sink.lat"), "--json", aj] + (["--taps", ",".join(taps[:200])] if taps and not as_flashes else []), capture_output=True, text=True)
                                rec["checks"].append("AVSYNC " + " | ".join(l.strip() for l in r3.stdout.splitlines()[:8])[:900])
                                try: aj_res = json.load(open(aj))
                                except Exception: aj_res = None
                            for n2, v2, rest2, _sh in t["steps"]:
                                a2 = split_args(rest2)
                                if v2 != "expect" or not a2 or a2[0] != "av-sync" or len(a2) < 3: continue
                                key, want = a2[1], float(a2[2])
                                if aj_res is None: rec["checks"].append(f"CHECK FAIL {n2}-av-sync-{key}: no pictures or no read times pulled (sound-record needs a REGION)"); continue
                                offs = [e["offset"] for e in aj_res["events"] if e.get("offset") is not None]
                                if key in ("events-min", "flashes-min"):
                                    rec["checks"].append(f"CHECK {'ok' if len(offs) >= want else 'FAIL'} {n2}-av-sync-{key}: {len(offs)} of {len(aj_res['events'])} events with a sound and a picture (at least {int(want)})")
                                elif key == "early-max":   # the sound no more than WANT ms before its picture
                                    # judged without the sink's latency (the sound at its earliest: the review 2026-11-27, J-002)
                                    worst = aj_res.get("offset_min_mixed") if offs else None
                                    rec["checks"].append(f"CHECK {'ok' if offs and worst is not None and -worst <= want else 'FAIL'} {n2}-av-sync-{key}: the earliest sound {worst} ms against its picture without the sink's latency ({min(offs) if offs else None} with it), the median {aj_res.get('offset_median')} (at most {int(want)} early)")
                                elif key == "late-max":
                                    worst = max(offs) if offs else None
                                    rec["checks"].append(f"CHECK {'ok' if offs and worst <= want else 'FAIL'} {n2}-av-sync-{key}: the latest sound {worst} ms after its picture, the median {aj_res.get('offset_median')} (at most {int(want)} late)")
                                elif key == "picture-wait-max":
                                    w = aj_res.get("picture_wait_max")
                                    rec["checks"].append(f"CHECK {'ok' if w is not None and w <= want else 'FAIL'} {n2}-av-sync-{key}: a tap's first changed picture {aj_res.get('picture_wait_median')} ms after it at the median, {w} at most (at most {int(want)})")
                                else: rec["checks"].append(f"CHECK FAIL {n2}-av-sync-{key}: av-sync takes events-min, early-max, late-max or picture-wait-max")
                    else:
                        rec["checks"].append("CHECK FAIL sound-record: no recording pulled (the recorder's line: %s)" % (m0.group(0) if m0 else "none"))
                        # every check that reads the recording says so too, not silence (J-007)
                        for n2, v2, rest2, _sh in t["steps"]:
                            a2 = split_args(rest2)
                            if v2 == "expect" and a2 and a2[0] in ("sound-read", "av-sync"): rec["checks"].append(f"CHECK FAIL {n2}-{a2[0]}-{a2[1] if len(a2) > 1 else ''}: no recording pulled")
                if icons_pulled:   # 3 MB a frame: the device's copies go once the host has them
                    devsh("rm -f " + " ".join(sorted(set(icons_pulled))) + "\n", [], 60, tmp)
                # `expect icons KIND ...` (T-724): Mojo's bar read on the host from the frames kept above
                for n2, v2, rest2, sh2 in t["steps"]:
                    a2 = split_args(rest2)
                    if v2 != "expect" or not a2 or a2[0] != "icons" or (sh2 and sh2 != shell): continue
                    r5 = subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools", "host", "mojo-icons", "bar-read.py"), "--dir", os.path.join(round_dir, "icons"),
                                         "--prefix", f"{shell}-{t['id']}-"] + a2[1:], capture_output=True, text=True, errors="replace")
                    got = [l for l in r5.stdout.splitlines() if l.startswith("CHECK ")]
                    rec["checks"] += [re.sub(r"^CHECK (ok|FAIL) ", lambda mm: f"CHECK {mm.group(1)} {n2}-", l) for l in got] or [f"CHECK FAIL {n2}-icons-{a2[1] if len(a2) > 1 else ''}: no reading ({(r5.stderr.strip() or r5.stdout.strip())[-200:]})"]
                fails = [l for l in rec["checks"] if l.startswith("CHECK FAIL") or l.startswith("CALIBRATION FAIL")]
                ended = any(l.startswith("CHECKS ") for l in out.splitlines())
                if not ended and not any("CALIBRATION FAIL" in l for l in rec["checks"]):
                    rec["verdict"] = "fail"; rec["note"] = "the session did not reach its end (rc %d)" % rc
                    # the daemon's log of such a session is all there is to say why, and the next script begins it afresh
                    # (docs/rounds/t578-2026-11-22: a card that took 80 s to load, nothing kept): its last 400 lines
                    rc2, tail = devsh("tail -n 400 /var/palm/jihad/$1/daemon-gpu.log 2>/dev/null; echo; echo \"== $(cat /proc/loadavg) | $(grep -E 'MemFree|SwapFree' /proc/meminfo | tr -s ' \\n' ' ')\"\n", [shell], 60, tmp)
                    open(os.path.join(round_dir, f"finger-{shell}-{t['id']}-daemon-tail.txt"), "w").write(tail)
                else:
                    rec["verdict"] = "fail" if fails else "pass"
                    # a failed script's daemon log too, before the next one's start begins it afresh: the master password
                    # script found no question to answer in all three shells and nothing said why (t679-2026-11-27)
                    if fails:
                        rc2, tail = devsh("tail -n 400 /var/palm/jihad/$1/daemon-gpu.log 2>/dev/null\n", [shell], 60, tmp)
                        open(os.path.join(round_dir, f"finger-{shell}-{t['id']}-daemon-tail.txt"), "w").write(tail)
                    # `known: T-NNN word`: failures all holding `word` are that open defect's, reported and not new
                    if fails and t["known"]:
                        pairs = [k.strip().partition(" ") for k in t["known"].split(";")]
                        if all(any(w and w in l for _, _, w in pairs) for l in fails):
                            kids = ", ".join(k for k, _, w in pairs if any(w and w in l for l in fails))
                            rec["verdict"] = "known"; rec["note"] = f"the open defect {kids}: " + " / ".join(x[:90] for x in fails)
                open(os.path.join(round_dir, f"finger-{shell}-{t['id']}.txt"), "w").write(out)
                if o.make_refs:
                    for l in out.splitlines():
                        m3 = re.match(r"SIG (\S+) ([0-9a-f]{1152})$", l.strip())
                        if m3 and not os.path.exists(os.path.join(REFS, m3.group(1) + ".sig")):
                            os.makedirs(REFS, exist_ok=True); open(os.path.join(REFS, m3.group(1) + ".sig"), "w").write(m3.group(2) + "\n"); print(f"  reference stored: {m3.group(1)}")
            rc, out = devsh(open(os.path.join(HERE, "daemon-stop.sh")).read(), [shell], 120, tmp)
            fixtures_down(t, shell)
            rec["restore"] = next((l for l in reversed(out.strip().splitlines()) if "daemons running" in l), out.strip().splitlines()[-1] if out.strip() else "(no answer)")
            rec["seconds"] = round(time.time() - t0)
            print(f"[{shell}] {t['id']}: {rec['verdict']} ({len(rec['checks'])} lines, {len(rec['kept'])} kept, {rec['seconds']} s) — {rec['restore']}")
    wp_line = ""
    if wp0.startswith("{"):
        wp1 = wp_of(devsh(WP_READ, [], 30, tmp)[1])
        if wp1 and wp1 != wp0:
            devsh("luna-send -n 1 palm://com.palm.systemservice/setPreferences '{\"wallpaper\":" + wp0 + "}' > /dev/null 2>&1; echo put back\n", [], 30, tmp)
            name = lambda w: (re.search(r'"wallpaperName": *"([^"]*)"', w) or re.search(r"()", "")).group(1)
            wp_line = "DEVICE FAIL wallpaper: a script left %s; %s put back" % (name(wp1) or wp1[:80], name(wp0) or wp0[:80])
        else:
            wp_line = "DEVICE ok wallpaper: as the run found it"
        print(wp_line)
    if not o.no_end_check:
        rc, out = devsh(open(os.path.join(HERE, "device-check.sh")).read(), [], 60, tmp)
        report["end_check"] = (out.strip() + ("\n" + wp_line if wp_line else "")).strip()
        print("end-of-suite device check:\n" + "\n".join("  " + l for l in out.strip().splitlines()))
    report["seconds"] = round(time.time() - t_start)
    prev_path = os.path.join(round_dir, "finger-report.json")
    if o.merge and os.path.exists(prev_path):   # a rerun of some runs: the report of the round stays one report, and says what was run again
        prev = json.load(open(prev_path))
        new = {(r["shell"], r["id"]): r for r in report["tests"]}
        for r in report["tests"]: r["rerun"] = report["date"]
        for r in prev["tests"]:
            n = new.get((r["shell"], r["id"]))
            if n is not None:
                for k in r.get("kept", []):
                    if k not in n.get("kept", []) and os.path.exists(os.path.join(round_dir, k)): os.remove(os.path.join(round_dir, k))
        report["tests"] = [new.pop((r["shell"], r["id"]), r) for r in prev["tests"]] + list(new.values())
        report["shells"] = sorted(set(prev.get("shells", [])) | set(shells), key=SHELLS.index)
        report["first_date"] = prev.get("first_date", prev.get("date")); report["seconds"] += prev.get("seconds", 0)
        shells = report["shells"]
    # the report
    md = [f"# Finger suite report — {report['date']}", "", f"Shells: {', '.join(shells)}. Scripts: {len(tests)}. {report['seconds']} s.", "",
          "| shell | test | verdict | checks | evidence | kit |", "|---|---|---|---|---|---|"]
    if report.get("first_date"): md[1:1] = ["", f"First run {report['first_date']}; runs marked (rerun) were run again by `--merge`, and the device-check below is the last run's."]
    for r in report["tests"]:
        ok = sum(1 for l in r["checks"] if l.startswith("CHECK ok") or l.startswith("WAIT ok")); bad = sum(1 for l in r["checks"] if "FAIL" in l)
        ev = r["note"] or (" / ".join(l for l in r["checks"] if "FAIL" in l) if bad else (r["checks"][-1] if r["checks"] else ""))
        kept = ("; frames: " + ", ".join(r["kept"])) if r["kept"] else ""
        md.append(f"| {r['shell']} | {r['id']}{' (rerun)' if r.get('rerun') else ''} | **{r['verdict']}** | {ok} ok, {bad} failed | {ev[:300].replace('|', '/')}{kept} | {r['kit']} |")
    md += ["", "## The device at the end", "", "```", report["end_check"] or "(not checked)", "```", "",
           "## Every test's lines", ""]
    for r in report["tests"]:
        md.append(f"### {r['shell']} / {r['id']} — {r['verdict']}"); md.append("")
        if r.get("start"): md.append("    " + r["start"])
        md += ["    " + l for l in r["checks"]] or ["    " + (r["note"] or "(no lines)")]
        md.append("")
    open(os.path.join(round_dir, "finger-report.md"), "w").write("\n".join(md) + "\n")
    json.dump(report, open(os.path.join(round_dir, "finger-report.json"), "w"), indent=1)
    shutil.rmtree(tmp, ignore_errors=True)
    n_fail = sum(1 for r in report["tests"] if r["verdict"] == "fail")
    print(f"report: {os.path.join(round_dir, 'finger-report.md')} — {len(report['tests'])} runs, {n_fail} failed")
    sys.exit(1 if n_fail or (report["end_check"] and "DEVICE FAIL" in report["end_check"]) else 0)

if __name__ == "__main__":
    main()
