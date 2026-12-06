# PICKUP — Jihad Browser, current state (2026-08-10 body, deltas 2026-08-15 … 2026-11-21 below)

**Read this file first. It is the only current handoff.** Everything else in `docs/` is
reference material for a specific subsystem, not a status document.

---

## After Jihad Browser: Global Jihad (a distinct project — NOT started; begins only when Jihad Browser is finished)

Decided with the owner on 2026-10-18. System-wide Goanna: every webOS app rendered by Goanna, not
only the browser's pages. It is its own project with its own name; nothing of it is built inside
Jihad Browser, and it starts when Jihad Browser is finished.

**Facts that shape it (verified on the owner's TouchPad, 2026-10-18):**

- No engine-swap layer exists in Atlas or in webOS CE. Both replace the engine only for the browser
  app, behind BrowserAdapter → YAP → BrowserServer (Atlas: WPE WebKit 2.52 in
  `atlas-wpe-backend`; Jihad: Goanna). `luna-webkit-api` is an IME/field API, not an engine seam.
- The owner's TouchPad runs **webOS CE 3.1.0** (`/etc/palm-build-info`), not stock 3.0.5. Its web
  app manager is a forked second `LunaSysMgr -s` (ppid = the first; 124 MB) running the
  `WebAppManager` class from the LunaSysMgr binary and mapping `libWebKitLuna.so` (12.8 MB, Palm's
  WebKit; `SysMgrWebPage : QWebPage`). Stock 3.0.5 has the same child, closed-source.
- Apps load the JS frameworks by absolute path: 13 third-party apps and the stock ones use
  `<script src="/usr/palm/frameworks/enyo/0.10/framework/enyo.js">` (that directory IS Enyo 1;
  `enyo/1.0` is empty), Mojo apps `/usr/palm/frameworks/mojo/mojo.js` or `mojoloader.js`. A
  patched framework there serves every app, no per-app change.
- The frameworks' WebKit-only surface, counted on the device. Enyo 1 (`enyo/0.10`: 419 js, 170 css,
  12 MB): `-webkit-border-image` ×569 (no Gecko alias), `-webkit-box`/`-webkit-box-flex` ×16,
  `-webkit-gradient` ×11, `webkitTransform` ×23, `webkitTransitionEnd` ×11,
  `webkitRequestAnimationFrame` ×4, 31 `PalmSystem` members, `PalmServiceBridge` in 8 files. Mojo
  (10 js, 60 css): `-webkit-border-image` ×257, `-webkit-palm-mouse-target` ×19 (Palm-only), 46
  `PalmSystem` members, `PalmServiceBridge` in 6 files. 41 apps installed: 39 web, 2 PDK
  (unaffected), 3 Mojo.

**Scope (the owner, 2026-11-11):** "my goal is to replace webkit and chromium globally"; "no lunacy for global jihad"; "drop lg tv support".
The kit is `context/kits/cavekit-global-jihad.md`; the TouchPad comes first, and its plan is the strategy below.

**Will support:**
- HP TouchPad and TouchPad Go, stock webOS 3.0.x (Palm WebKit 534.6, `libWebKitLuna.so`).
- HP TouchPad, webOS CE 3.1.0 and later (the same WebKit, byte-patched; CE 3.2.0's OTAs rewrite `libWebKitLuna.so`
  and WebAppMgr files, so each is checked).
- webOS 2.x phones: Pre 2, Pre 3, Veer, on 2.2.4 (after the legacy port; 512 MB).
- webOS 1.x phones: Pre, Pre Plus, Pixi, Pixi Plus (after the legacy port; 256 MB; Pixi ARMv6 without NEON).
- LuneOS: Qt WebEngine (Chromium) behind webOS OSE's WebAppManager (WAM), and its browser: a Goanna WAM backend.
- webOS OSE: the same WAM backend.

**Won't support:**
- Lunacy, Android and iOS (the owner, 2026-11-11). Its source runs cards in `android.webkit.WebView` and `WKWebView`.
- LG webOS TVs (the owner, 2026-11-11: "drop lg tv support").
- Open webOS 1.x (HP, 2012, QtWebKit 2): no live users.

**CE OTA updates blocked while installed (the owner, 2026-11-11):** "global jihad should actively block ce ota updates
(via the community checker) until its uninstalled". CE's checker is OTA Ready (`org.webosarchive.otaready`, its root
daemon and its reroute of `com.palm.app.updates`). The kit's R3 has the criteria.
- Android and iOS generally: no system WebView swap on stock Android; iOS requires WebKit outside the EU.

**Replace, never run beside (the owner, 2026-11-11):** "the aim should always be to replace the system engine rather
than run beside it to save ram". On every row above, Goanna takes the system engine's place: the system's WebKit or
Chromium is no longer loaded, not kept running next to Goanna. That applies to the TouchPad too: there,
`libWebKitLuna.so` stops being mapped by the WebAppManager. While both still exist during a migration, the old engine
is the fallback, not a second resident.

**Also planned (the owner, 2026-11-11):** the Jihad Browser and its engine ported to legacy webOS 1.x-3.x, i.e. the
phones too. That legacy engine port is the base the phone rows above build on.

**The strategy (the owner's):**

1. **Rebuild the forked WebAppManager instance from the webOS CE source on Goanna**, in place of
   `libWebKitLuna.so`: the LunaSysMgr window protocol (`luna-sysmgr-ipc` messages; card, popup,
   dashboard and alert surfaces; lifecycle; launch parameters), the `PalmSystem` object,
   `PalmServiceBridge`, NPAPI hosting, the IME path (`luna-webkit-api`). Jihad's daemon is the
   engine host to start from (headless Goanna, many pages per process, offscreen rendering, the
   Luna bus, NPAPI, input bridging).
2. **Patch the frameworks in place** at `/usr/palm/frameworks` (Enyo 1 and Mojo:
   `-webkit-border-image` → `border-image`, the Palm-only CSS, the prefixed JS under
   `layout.css.prefixes.webkit`), once for all apps.
3. **Support both webOS CE 3.1.0 and stock 3.0.5.** On CE the open LunaSysMgr allows the chart's
   60 fps rows (the engine's compositor presenting into LunaSysMgr); on stock the shared-buffer
   readback path stays, at T-502's numbers.
4. First proof when the project starts: an Enyo 1 app loaded in the Jihad daemon with a
   `PalmSystem` shim, judged by eye (the frame dumps, not screenshots).

Memory: `global-jihad-project.md`. The workspace `CLAUDE.md` carries the pointer and the corrected
target line (both webOS 3.0.5 and CE 3.1.0).

## THE ORDER OF WORK (the owner, 2026-11-13) — READ FIRST

- **Finish the browser, then optimise.** "if the browser is not done, finish implementing it, then optimize after.
  otherwise youre just gonna have to optimize over and over". Implementation, correctness and defect rows first;
  optimisation rows are DEFERRED on the build site (T-505, T-592, T-604, T-628, T-629, T-652), not dropped.
- **PGO the same**: no retrain at milestones until the browser is done. Engine changes build incrementally in
  `obj-jihad-goanna-arm-pgo` on the existing profile (trained on fac2b0f814); a changed function loses its profile
  with a warning.
- **The end goal stands** (2026-11-13): better than the stock browser AND Atlas in speed AND memory. Scoreboard
  2026-11-12: ahead of Atlas on both; ahead of stock on speed, behind on memory by 1.3-2.7x (T-652's target, later).

## HANDOFF 2026-11-23 — START HERE

## STATE AT 2026-12-06 7:10 AM New York (read this block first; the blocks below are older)

**Committed tonight (unpushed; the owner pushes):** T-584's gate work and its review's fixes (999f4628), engine 0146
(7290b711), the daemon's children closing its descriptors (bb3cc746), the rounds' records. **Uncommitted:** the engine
working tree (`third_party/uxp/dom/media`): T-696 (give-back, watcher, test prefs; reviewed, fixed, on the device
since 6:20 AM) and the video sink's lead (`media.jihad.video-lead-ms`, built 6:23 AM, on the device with hw6's push).
Commit both on the engine branch (patch queue, pins, check) once hw6 has shown them.

**Device queue (detached, each ends by itself):** `t695/hw6.sh` (the descriptor fix: the close behind another card;
the lead at 110 ms), then `t584/probe85.sh` (a steady told delay with the phase from 2 s; the straight-MP4 clip with
traces; reordered, 30 a second and 720 rows in three shells), then `t695/hw7.sh` (a 480-row play's GPU lines).

**T-584 (R14), where it stands:**
- Met in this night's rounds: a pause, a resume and a seek with no finger, three shells (probe82, suite32); the gate
  with 15 buffers (no picture early, probe81/82); the phase's first right catch of a start with silence more (probe82).
- Open: (a) a start with silence more is late for its first 12 to 14 s (probe85 tries to read it from 2 s);
  (b) the first tap after a quiet spell: Mojo's sound 46 to 61 ms before the picture one run in two (not the core,
  the beat, the activation, the card or the compositor: README, probe81 to probe84; the engine's GC is the
  candidate); (c) the piano's notes 72 to 129 ms after their pictures (the title's own 50 ms; 1 run in 10 over);
  (d) Mochi's 480-row Flash clip once at 9.2 pictures a second (bar 9.3).
- `ActivateAhead` (a movie's page activated when it comes in front) measured no gain: take it out with the next
  daemon change (BrowserPageGoanna::activateAhead, GoannaRenderPage::ActivateAhead, the call in JihadBrowserServer.cpp).
- The kit's R14 text and the build site's T-584 row are NOT yet updated with tonight's evidence.

**T-695 / T-696 (YouTube acceleration R1), where it stands:**
- Hardware H.264 in a `<video>`: pictures identical to software at 360, 480, 720 rows, from a file and through Media
  Source Extensions, across a change of size (hw2, hw3). Software by itself at four kinds of failure, a pause's
  give-back, two videos: pass (hw4). Behind another card: failed on the close's time; cause found and fixed (hw5,
  bb3cc746), hw6 measures.
- Open: the sound 110 ms before the picture in every `<video>`, software too (the lead, hw6); a 480-row play drops
  15 % in hardware where the bar is 5 (hw7 looks where); the first picture 0.2 to 1.5 s later than software; a seek
  1.05 to 1.2 s in both decoders (the kit says a second); a resume after a give-back 1.5 s; Mochi and Mojo not run
  yet; scroll, zoom, rotate, CSS, full screen with a hardware video not scripted yet; Flash video after an HTML
  video not scripted; the setting in the three shells' preferences and the default (`media.jihad-omx.enabled`,
  with `media.video-queue.hw-accel-size` 10 and the lead) not made; the kit's rows not updated.
- The scripts: `docs/rounds/t695-2026-12-05/suite` (pictures), `suite2` (MSE, steps, sync, straight play), `suite3`
  (T-696). A line already in the log is `wait log`, not `wait line`. The range server must run:
  `python3 -I tools/host/range-serve.py 8078` from the repository root.

**STATE AT 2026-12-05 8:05 PM New York (the session's usage limit reached; this block is newer than the one below, whose "6:15 PM" was written at about 5:56 PM)**
- Commits since b8afeb96, unpushed: ea85ce93 (reg1: the gate on by default breaks no Flash script; 54 of 60, the six
  are the open residues and T-699), 6bb6e5e5 (T-695's brief, probe switches, clips, picture compare), 78398b56 (T-717
  DONE), 05ea2f96 (T-699: a failed rss-within keeps the daemon's mappings and whole log), and this record's commit.
- The device queue was still running by itself: `docs/rounds/t695-2026-12-05/probe.sh`, then
  `docs/rounds/t584-2026-11-27/probe77.sh` (first-tap legs), then `docs/rounds/t695-2026-12-05/probe2.sh`. Each ends
  with close-usb-alert; read `probe.txt`, `probe77.log`, `probe2.log` first. Check with pgrep that none is still
  running before touching the device.
- T-584: read the README's last section (`docs/rounds/t584-2026-11-27/README.md`, "8 PM"): the reordered clip's
  60 ms (a fix to try in JihadOmxShim.c's start, `c->startTs`), the start's silence (4 runs of 12, never Enyo), the
  SWF with the clock's controls NOT regenerated yet, suite32 not run.
- T-695: a builder agent was writing the decoder module in `third_party/uxp/dom/media/platforms/jihadomx/`
  (uncommitted, pref off) and was told to stop and leave the tree compiling; its notes, if written, are
  `docs/rounds/t695-2026-12-05/module-notes.md`. VERIFY the engine tree builds (and what the PDMFactory hook's state
  is) before any engine build for the device. Nothing of it is committed or in the patch queue.

**STATE AT 2026-12-05 6:15 PM New York** (the blocks below hold where this does not speak).

- **T-584, residue 2 (H.264's sync): found and gated.** The belief "the hardware decoder holds each picture 154-332
  ms" was wrong in its cause. An OpenMAX core shim (`render/goanna/JihadOmxShim.c`, shipped as `libmm-omxcore.so`: the
  name the player dlopens first and the TouchPad lacks; it opens `/usr/lib/libOmxCore.so` and stands between the
  player and the component) showed: the decoder is a pipeline of two pictures with no time of its own; what wandered
  was when the PLAYER hands a picture in (levels a frame apart, 150-200 ms across a clip). **The gate** (on by
  default; `/media/internal/.jihad-flash-omx-gate` holding 0 turns it off): each decoded picture goes to the player at
  its own moment of the sound, by the ALSA shim's "written clock" (the wall clock set by the frames written; the
  device's reported delay is no clock for a stream's first six seconds), the sound's line 440 ms while it is on, the
  output port raised by 8 buffers (told to the player at its GetParameter, set into the component at the port's
  enable). The sync clip: 6 runs of 6 in the three shells, every event 22 ms early to 76 late (`probe75`), where 2-5 of
  6 had failed. A resume keeps the sync by an exact rule (the player's mixer goes on from the 1024-frame chunk it had
  written up to); after a seek the pictures are held as without the gate until the player's own hand-ins tell the
  stream time ("the hand-ins' floor": their 25th percentile sits 194 ms behind the sound written), and the events
  after a seek are in the bar from the first. One review (ck:inspector on Fable; Codex was out until 6:03 PM): four
  majors, all fixed (`docs/rounds/t584-2026-11-27/review-2026-12-05.md`). The whole account: that round's README, its
  2026-12-05 sections; the readers `hold.py`, `drift.py`, `calib.py`, `anchor.py`; `gate-round2.sh` plays a gated round.
- **Open in T-584:** (a) in about one run of five the player writes 70 or 93 ms of silence more before its sound (a
  race inside it; no wait at the stream's start settles it: probes 66, 69, 72, 73) and that run's first 15 s read
  90-160 ms late until the floor has told it; (b) single events late AFTER the gate (the player's show, the card:
  one of 108 in probe69); (c) the gate's constants on other clips (reordering, AAC, 30 a second) and at larger sizes
  (the 12 MB limit on the buffers added: a component with fewer than 6 added is not gated); (d) residue 1, a page's
  first tap on a movie (Mochi's piano 299 ms against 250 in probe57): untouched today; (e) the events just before a
  finger's tap on a playing clip read early in suite30 (the harness, to be told apart by a pause without a finger).
  Three open criteria stand in cavekit-flash.md R14 for (a), (c) and the pause/seek script.
- **Tried and dropped today** (do not retry without new evidence): a negative snd_pcm_delay (the player clamps it at
  0); OMX_BUFFERFLAG_ENDOFFRAME on each input (the two-picture wait unchanged); a wait before the sound stream's first
  write, in its open, after its first write (the silence comes as before); a component's first pictures kept for its
  sound stream (Mochi and Mojo then ran their pictures 400-650 ms AHEAD of the sound for the whole clip: the player
  goes by its own timer when held at its start); the start's silence read from the gate's waits or from three-second
  windows of hand-ins (too rough for a chunk's 23 ms).
- **Traps found today:** the player's timestamps are MILLISECONDS (the standard says us; the shim tells by the step);
  a component refuses SetParameter on an enabled port (OMX_ErrorIncorrectStateOperation) though the player reads the
  count just then; a pause CLOSES the sound stream and a resume opens a new one, a seek FREES the component and takes
  a new one while the sound stream goes on, and after a seek the player writes silence for 20-770 ms; MP3's echo before
  a beep defeats a "quiet then loud" onset test set at 200; the runner pairs TAPS when a recording holds any (ask
  `expect av-sync flashes-min N`); a pause before an `expect` is refused by the lint; **I edited a queued round's
  script while bash ran it (again): restored byte for byte before it read on; keep changes in a copy
  (`gate-round2.sh`)**; a USB drop in a run reads "no element m" and "plugin-container none: gone".
- **T-717 done in the tree, its proof queued:** the finger suite's device folder is `/media/internal/.jihad-finger`
  (hidden: the file watcher ignores it) in the eleven files; `docs/rounds/t717-2026-12-05/prove.sh` runs behind reg1.
- **Rounds running at this writing:** `docs/rounds/t584-2026-11-27/reg1.sh` (the gate ON BY DEFAULT, no switch file:
  22 Flash video, sync, sound, lane and crash scripts in the three shells; started 5:54 PM, some two hours), then
  T-717's proof. Read their logs first; a failure there is the next work.
- **Committed today** (the owner pushes): 689add5a (the shim and its trace), 8f28cb3f (the gate, on by default, the
  review's fixes), 3a59bc0d (`flashes-min`), 6bf7fac0 (the kit), ebfefd73 (the round's record), and the build site.
- **The device:** the three shells run the daemon and shims of 8f28cb3f (engine 0144 unchanged); battery 97 % at
  5:54 PM (4 mA out on USB); no switch file left by a finished round; host servers 8077, 8079, 8097 up (8097 is
  the child of an old `pvz2.sh` bash, left alone).
- **Reviews:** Codex has credit again from 6:03 PM; the order stays Codex, Fable, Opus, one review a piece.

**STATE AT 2026-12-02 3:15 AM New York — THE HANDOFF** (the blocks below hold where this does not speak).

- **Work in progress: T-584, its last two residues** (the owner, 2026-11-30: "Keep T-584 open"; no single picture
  late; these hitches before Tier 101). Later taps 45-80 ms in the three shells; Spark's sync 6 of 6; the keys' sync
  passes in the three shells (probe57). Both residues sit in the Flash player; Codex (2026-12-02) judged neither a
  demonstrated limit (`docs/rounds/t584-2026-11-27/codex-core/`):
  1. **A page's FIRST tap on a movie: 92-300 ms** (worst in Mochi; the piano's first press is the movie's own
     activation picture, 299 ms against 250). With the reaction frame identified by its signature (legs.py), the excess
     is in every leg at once: the card's in (19-41 ms against 12), the player's first press (30-157 against 10), the
     card's out (33-104 against 24); the daemon's own legs are now short (frames off the main thread; the gain-focus
     without a wait, engine 0144). **Held for the owner:** focusing the movie's element at load would take the focus
     work out of the first tap but hands the movie the keys before a person touched it (cavekit-flash.md R5,
     GoannaRenderPage::FocusedIsPlugin). Next without a decision: Codex's warm-up that moves no focus (measure each
     process's first-touch work on one clock: focus entry/exit, the child's handler, the reaction frame, publish, flip).
  2. **H.264's sync: 2-5 of 6 a round.** Our pipeline is on time at every miss (publish 4-6 ms after the player's show,
     card 23-30 ms). The hardware decoder's hold per picture, read from the shim's trace (`probe58`): 154-332 ms,
     wider than R14's bar (170 ms), so NO fixed lead fits (the shim's is 220 ms). The clip's first event is late
     because H is low (154-169 ms) while the decoder's pipeline fills. **Next:** time the hardware decoder's calls in
     the player's process (an ioctl interposer on /dev/msm_vidc_dec, or the OMX component's buffer callbacks) to get
     each picture's own hold, then hold each decoded picture to a constant total (or let the lead follow H). The
     README's last sections have the formula and the tools.
- **Committed 2026-12-01/02** (the full account: `docs/rounds/t584-2026-11-27/README.md`, from "evening: a run's
  first tap"): the core hold's policy settled with Codex (touch or 8 fps, leases; 088a3833, 44305f4e); core 1's
  write on its own thread (42148727); the lane's frames off the main thread (engine 0143, 708e7eea, 749aaff0;
  `JIHAD_PLUGIN_LANE_OFFMAIN_MS`, 15 by default, 0 off; reviewed by ck:inspector on Opus, five findings fixed); the
  element's gain-focus without a wait (engine 0144, 94aecc0e); the harness's marks and waits by the file's listing
  (e5c2a92e); instruments: `jihad_ipc_waits` (0142), the pen down's and each lane publish's stamps with a picture
  signature (`JIHAD_FRAME_GAP_MS`), the shim's trace with the device's delay and the lead's line (a5a500ce).
- **Tried and dropped** (do not retry without new evidence): the lane's look lengthened by stalls or after a touch;
  10 ms GC slices (engine pref); the daemon's thread in UX/APP (T-576). Not the CPU (core 1 on at every first tap),
  not IPC waits (2 calls, 3 ms), not the card's thread (asleep in 141 of 167 samples).
- **Engine:** branch jihad/uxp-RB_20261027 at 70361f9f00, patch queue 0001-0144, the pins moved there (8b408e28:
  UXP_PIN had stayed at 0137's commit; `patch-queue.sh --check` passes now). The gitlink bump is the owner's.
- **The device:** the committed engine (0144) and daemon (a5a500ce) in the three shells; powerd's MPD rule on; the
  shim's trace switch file removed; battery 97 % (4 mA out, USB). Host servers: 8077, 8079, 8097 (PICKUP below).
- **Tools new this session** (`docs/rounds/t584-2026-11-27/`): `legs.py` (a tap's picture in legs), `vlegs.py` (a
  clip's events against the stages), `pcwatch.c` + `pcwait.sh` / `pcwait-player.sh` + `pcread.py` (a thread's PC
  every 2 ms from /proc, named against the unstripped libxul or the device's libraries' exports), `procwatch.c`
  (per-process ticks), `gapstate.py` (the player's thread in its show gaps), `cpuwatch.c`. Pushed to /tmp/fl-* on
  the device as needed (the scripts show how).
- **Traps** (memory `jihad-engine-ipc-traps`): async IPDL messages carry seqno 0; an actor's Id() is 1 in its
  destructor; MOZ_IPC_MESSAGE_LOG is DEBUG-only; libxul hides data globals (export a jihad_* function); bringing core 1
  on line holds the writer 100-270 ms (never from the main thread); patches go through `patch-queue.sh --add` and
  `update-engine.sh --pins` (format-patch by hand leaves the pin behind).
- **After T-584:** Tier 101 (YouTube acceleration, T-695..T-698), the in-progress rows (T-583, T-699, T-706, T-655,
  T-715, T-717), Tier 102 (email and phone links, T-707..T-714), then Tier 97 (Eaglercraft). Deferred until the
  browser is finished: T-505, T-592, T-604, T-628, T-629, T-652, T-656, T-673, the PGO retrain; T-576 stays open.
- **Untracked leftovers:** ~1,050 run outputs under docs/rounds/t686-, t703-, t704-, t705-2026-11-27 (12 MB) from
  earlier sessions' re-runs; their rounds are committed; not needed.
- **Reviews:** Fable is limited until 2026-12-05 6 AM; Codex has credit again (it ran out once on 2026-12-01 until
  12:14 AM); the order stays Codex, Fable, Opus, one review per piece.

**STATE AT 2026-12-02 12:00 AM New York** (the 2026-12-01 9:30 AM block below holds where this does not speak).

- **T-584 still open** (the owner: until no single picture is late). Enyo and Mojo pass every sync script (probe48);
  Mochi's FIRST tap of a page is still late (the piano's activation picture 273-481 ms, at most 250; the keys' first
  sound up to 119 ms before its picture), with the card's thread asleep and both cores up (probe49, probe50). Every
  later tap 45-80 ms. The whole account: `docs/rounds/t584-2026-11-27/README.md`, its last four sections.
- **The core hold's policy settled with Codex** (the owner: "ask codex about the core rule not me"; `codex-core/`):
  held while a front-card movie draws 8+ fps or was touched in the last 5 s, screen on; holder records are leases
  (written before the ask, removed after luna-send succeeds); the kernel's thermal guard never fought (088a3833,
  44305f4e). Core 1's write now on a thread of its own (42148727: from the main thread it held the daemon 106-273 ms
  in the kernel's hot-plug just after each first press).
- **The lane's frames off the main thread** (engine 0143, 708e7eea): the IPC link thread notes each JihadShow, the
  express thread publishes the newest while the main thread is away 15 ms (`JIHAD_PLUGIN_LANE_OFFMAIN_MS`, 0 off);
  every answer to the player stays on the main thread in order. Reviewed (ck:inspector, Opus; five findings fixed).
  The Flash scripts and the clips pass with it in the three shells (probe46). Engine 0142: `jihad_ipc_waits`.
- **Owner's gitlink:** the uxp fork is at 3d03d66c58 (patches 0142, 0143 exported); the main repo's gitlink is not bumped.
- **Traps:** memory `jihad-engine-ipc-traps` (async IPDL messages carry seqno 0; an actor's Id() is 1 in its
  destructor; MOZ_IPC_MESSAGE_LOG is DEBUG-only; libxul hides data globals); our harness's `wc -c <` on the daemon log
  costs ~450 ms of a core before every tap (not fixed yet).
- **The device:** the committed engine and daemon; powerd's rule on; battery 97 %.

**STATE AT 2026-12-01 9:30 AM New York** (the 2:00 AM block below holds where this does not speak).

- **T-584's late single pictures: the cause and the fix.** `powerd`'s MPD rule (`/var/preferences/com.palm.power/
  powerd.conf` `[mpdecision]`) hot-plugs core 1 every few seconds while a movie plays; each late picture came 67-215 ms
  after core 1 came back. The daemon now holds core 1 while a movie draws (`LunaServiceCoreHold`, d42f1d65): the rule
  asked off through the system's `luna-send` (powerd answers the daemon's own Luna call and ignores it) and core 1
  kept on line; asked on again 3 s after the last frame, with the screen off, at the daemon's start, and in the job's
  post-stop (0492d683: the device's installed job files get it with the next package install). Clips 9 of 9 in the
  three shells (probe25). Battery: core 1 stays on while a movie plays with the screen on (asked the owner).
- **Also committed since 2:00 AM:** the sound buffer's cap 80 ms; the stream opened ahead only while a movie lives
  (engine patches 0140, 0141: uxp fork 34a76fe4bd, 04f4f6ec64; the owner bumps the gitlink); the lane's beat a 30 s
  backstop and a second's look after its blind time; a frame-gap switch (`JIHAD_FRAME_GAP_MS`) and `cpuwatch.c`.
- **Traps:** a hot-plug stops every core: bursts of lateness every few seconds on the TouchPad are core 1 first
  (memory `touchpad-powerd-mpd-core1-hotplug`). `powerd` ignores Luna calls to `mpdecision` from the daemon's own
  handle (answers true). `{"enable":false}` leaves core 1 where it was (often off): bring it on line after.
- **The device:** the committed daemon and engine; powerd's rule on (each round ends asking it on); battery 98 %.

**STATE AT 2026-12-01 2:00 AM New York** (the 2026-11-30 2:45 PM block below holds where this does not speak).

- **Tier 100 is done and committed** (five commits ending c469367a; the owner pushes).
- **T-584 (in progress; the owner keeps it open until no single picture is late):** the late single pictures were the
  plugin lane's closes, now fixed: the lane knows WHERE the page painted (`jihadPageCommands.js` listens for the
  engine's `MozAfterPaint` on the window root; `GoannaRenderPage::PaintedOutside`; 22659888, one Codex review, nine
  findings fixed; new script `flash-lane-beside`). The first key's picture 81-150 ms in the three shells. The piano's
  silent first press is the movie's own "CLICK THE SCREEN TO ACTIVATE KEYPAD" (the stock browser alike): closed. Open:
  H.264 (single events early; sometimes its sound 200-250 ms behind from mid-clip on), single Spark events 48-56 ms
  early, the app sounds at the bar's edge. `probe16.sh` (running) measures the sound buffer's cap at 120/80/60 ms.
- **Traps found tonight:**
  - **A focus or pen experiment in the engine needs a FULL push** (`push-engine-update.sh` without `--daemon-only`),
    and the device then runs it until the next full push: say which engine a round ran on.
  - **Taking "gained focus" away from an element's focus** (an experiment, reverted) left a movie in Mochi at 5 frames
    a second after a pinch: a movie without the focus gets no frames of its own. Keep that event.
  - **`MozAfterPaint` goes to the window root only** (this embedding's docshell has no chrome event handler of its own)
    and arrives some 100 ms after its paint while the daemon pulls no composite; a frame's own event repeats damage
    the top window's event already holds.
  - **The stock bench renders landscape and its stream opens at 0 %** (an unknown process to the audio policy): its
    taps and its sound say nothing without both handled.
  - **Fable's usage limit runs out until Dec 5, 6 AM:** reviews and subagents run on Opus meanwhile (the ck:inspector
    still drives Codex).
- **The device:** the committed daemon (build of 1:14 AM) and the committed engine (full push 12:57 AM); wallpaper
  19.jpg; battery 99 %.

**STATE AT 2026-11-30 2:45 PM New York** (the blocks below hold where this does not speak).

- **The order of work (the owner, 2026-11-30):** Tier 100 (the image hold menu) -> T-584's open items (the owner keeps
  T-584 open until no single picture is late: the main loop's busy spells are worked NOW, an exception to "finish, then
  optimise" for these hitches only) -> Tier 101 (YouTube acceleration, T-695..T-698) -> T-583, T-699, T-706, T-655,
  T-715, T-717 -> Tier 102 (email and phone links, T-707..T-714; kit `cavekit-email-phone-links.md`, commit 11e4f5e3)
  -> Tier 97 (Eaglercraft, T-666..T-671: "defer eaglercraft until after email + phone"). Commits: the agent commits
  (one a step, explicit paths, unsigned, never the `third_party/uxp` gitlink, the trailer `Co-Authored-By` only), the
  owner pushes. Copy To Photos' word stays as it is when the system's indexer hangs.
- **Tier 100 (cavekit-image-menu.md, T-687..T-693): DONE on webOS CE 3.1.0, 29 of the kit's 33 criteria ticked (R6's four wait for a stock 3.0.5 and a LuneOS device). The last sweep: round 11, 64 runs in the three shells, none failing, and round 12 (a Persona worn), 3 of 3; one verifier pass (four defects found and fixed) and one Codex review of the fixes (nine findings, each fixed).** `docs/rounds/t693-2026-11-27/README.md` is the record:
  the scripts, twelve rounds, what was wrong and what was done, the verifier's pass and the one review of each piece.
  T-694 (webOS 3.0.5 and LuneOS) waits for the devices.
- **Traps of this work, none discoverable from the source:**
  - **A fixture deleted files that were not its own (2026-11-29):** "remove every file a kept list does not name",
    the list tested with `grep -x`, which the device's BusyBox 1.17.3 lacks. Lost for good: `hud1.png`, `hud2.png` at
    the top of the media storage (the wallpapers were imported again). A cleanup removes only the names its script
    makes; run a new device line by hand first; a round that touches media lists the folders before and after.
  - **`filenotifyd` hangs** (T-716, the system's): its helper adopts an activity and never ends it, and nothing new
    under `/media/internal` is indexed until `initctl stop filenotifyd; initctl start filenotifyd`. The photos fixture
    reads the state and restarts it. Hidden files and folders are ignored by the watcher.
  - **`PalmServiceBridge` does not keep `onservicecallback` alive:** a card that holds the bridge and not the
    function goes deaf when the collector runs (Mochi, once in five runs). Keep the function (`JihadServices.js`
    `keepCallback`).
  - **The adapter's `clickAt` takes VIEW pixels** (it adds its scroll, divides by the zoom); a point remembered before
    the keyboard moved the page is another place after. The daemon keeps the ELEMENT a hold was on instead.
  - **The adapter checks the hit test's answer against its own schema (`additionalProperties:false`):** one new field
    in the JSON and the whole answer is empty to the card (every hold raises the page's menu). Its strings have no
    length bound there; the daemon sends addresses whole up to 4096 bytes.
  - **A YAP string that does not fit a message (16 KB) goes out EMPTY**, the fields after it in place: bound every
    string a page can lengthen (a `data:` address).
  - **A card's clipboard write (a hidden textarea's cut) raises the keyboard** unless the keyboard is held manual for
    that moment (Enyo `enyo.keyboard.suspend/resume`, Mochi `PalmSystem.setManualKeyboardEnabled`).
  - **The finger suite reads its scripts and `fingerlib.sh` once, when `finger-run.py` starts**; a queued round
    starts a new one per call. Edit the suite only between calls; never a round's own script while bash runs it.
  - **`wait word TEXT`** (new): the card's log line "[word] TEXT" of this interface's card, TEXT from the word's
    first character. Only the image entries' toasts are logged (their callers pass `true`); never log a toast by
    its text.
- **T-584, where it stands:** the piano's first note is silent though its key is drawn pressed, the same key's second
  press sounds; it is not the sound's format (the control movie's MP3 key pressed first sounds, `probe6`). The piano
  opens its sound stream at its load, the control movie at its first key. Queued behind Tier 100's rounds, each with
  its log beside it in `docs/rounds/t584-2026-11-27/`: `probe7.sh` (the sound shim's trace, `JihadAlsaShim.c` THE
  TRACE: what the player writes each half second), `late.sh` (each late single picture against the main thread's long
  ticks, the lane's beats and the collections; the long-tick and lane lines carry the wall clock now), `firstpic.sh`
  (Mochi's first picture after a load), `group.sh` (the main thread in a CPU group of its own, `/dev/cpuacct/UX/JIHAD`
  at 1000, 2500, 5000 shares, against REST/DAEMONS and UX/APP: the long ticks are the thread standing runnable with a
  few ms of work, its group past its share).
- **The device:** the three shells run the daemon of this state (build of 12:43 PM) and its cards; the wallpaper is `19.jpg`, the wallpaper folder and the media storage as found; battery 100 % on the host's USB. The T-584 rounds named above run chained after 2:35 PM (each ends with the USB alert looked for).

**STATE AT 2026-11-29 3:45 PM New York — HANDOFF for the next agent (`/ck:resume`; the prompt is
`.cavekit/handoff-2026-11-29/next-agent-prompt.md`).** The blocks below hold where this does not speak.

- **Done today:** Tier 99 (cavekit-login-autofill.md, T-680..T-686): all 37 criteria ticked on the device in the three
  shells (`docs/rounds/t686-2026-11-27/criteria.md`; the closing sweep 117 of 117; 41 login scripts in the finger
  suite). T-704 (pvz: engine 0139, the signed library verifies; the corpus copy is incomplete, a limit). T-705
  (samorost: the scene comes and takes taps; its reaction a limit, the stock browser alike). The owner: the login sheet
  is themed per interface, never per Persona (memory jihad-owner-decisions-2026-11-29).
- **T-584 (in progress):** the first sound after a tap fixed (the ALSA shim opens the player's PCM ahead, cbec38da: not
  while the hardware video decoder is open). Open: the first picture after a load (Mochi 413-493 ms), the piano's
  silent first note (all shells), single late pictures in the clips. `docs/rounds/t584-2026-11-27/README.md`.
- **Fixed along the way (each proven on the device):** Enter reaches a page's key handlers (engine 0138 + HandleEnter);
  the inject readers follow `inject target` (9bca6894); Mojo's key and padlock taps start no edit (90a604ed); a dead
  weak reference failed a page's web-compat shims (5401b230); Mojo's list scenes hid their newest row (d6fc71e9: the
  palm-header spacer); `fl_inject` one command at a time (9cfc8e06); the USB alert closer bounded (a8f67633).
- **TRAP, new (cost a device restart):** never read or write cpu1's cpufreq files (`/sys/devices/system/cpu/cpu1/cpufreq/`):
  cpu1 is hot-plugged and a touch there while it goes off line deadlocks the kernel (every Luna call in D state in
  `get_online_cpus`; the symptom: the USB alert closer's screenshot never answers, then "the daemon did not start").
  Only `sync; sync; reboot -f` clears it. The daemon's clock hold and every tool now touch cpu0 alone (6f491f2e).
- **TRAP:** `setsid nohup bash X.sh & echo $!` prints setsid's pid, not the script's: read it from `ps -eo pid,args`
  before a kill, and check one instance runs after a restart (memory jihad-queued-scripts-never-edit-running).
- **TRAP:** `push-card-js.sh mojo <html views>` reports "FAIL: card did not prove reload" (its stamp is written into
  JS only); the files are pushed (md5 ok) and LunaSysMgr restarted: the views load.
- **Device (3:45 PM):** restarted 11:36 AM (the deadlock), charger 1400 mA, battery 100 %. The three shells run engine
  0139 (uxp 37d7485fdf, patches 0001-0139), the daemon, components and shim of the working tree at a6f931f3 (bundle
  11:39 AM + daemon-only pushes 2:55 PM), Mojo's card JS and views of d6fc71e9. Test bookmarks of
  jihad-login-ok.html?page=2/3 are in each shell's list. Host servers up: 8077 (render/goanna/test), 8079
  (jihad-image-server.py), 8097 (flash-serve.py). The last round, `keyboard2.sh` (site-logins-offer-keyboard with its
  corrected check), passed in the three shells (3:32 PM); the device is idle, the USB alert closed.
- **Repo:** main at the handoff commit after a6f931f3, 314 commits ahead of Gitea's origin/main: the owner pushes
  (Gitea only). The third_party/uxp gitlink bump is the owner's: never commit it.
- **NEXT (oldest first; finish, then optimise):** Tier 100, the image's menu (T-687..T-693: the daemon's half and
  Copy Image proven in image-menu-daemon; to do: each shell's menu by touch, measured from `docs/rounds/t693-2026-11-27/touch`,
  Copy To Photos and Set Wallpaper (T-689), the kinds; then T-694 is BLOCKED on a stock 3.0.5 / LuneOS device); then
  Tier 101 (YouTube acceleration, T-695..T-698) and Tier 97 (Eaglercraft, T-666..T-671); T-584's three open items;
  T-583, T-699, T-706, T-655 in progress. T-576 stays open (the owner, 2026-11-28).

**STATE AT 2026-11-29 8:30 AM New York** (the blocks below hold where this does not speak).
- **T-686**: suite6b (12:53-2:48 AM) and fix3 (7:14-7:49 AM): every one of the 19 new login scripts passes in the three
  shells. Fixed on the way: Enter reaches a page's key handlers (engine 0138, the daemon's HandleEnter); the inject
  channel's readers follow `inject target` (9bca6894: gettext had read the newest page); Mojo's key and padlock
  listeners sit on the field's parent (90a604ed: the TextField focused the field first); offer-close reads the page's
  own address (the log cuts queries). A verifier read R1-R4 again (`criteria.md`): **21 proven, 11 partly, 0 not
  proven**; its gaps and their script changes are in criteria.md; six changed, the 39 login scripts moved into the
  finger suite (81cab088). The kit words the private context as site-data's does. Owner question open: under a
  Persona the bar changes colour, the login sheet does not; should it?
- **T-704 DONE** (8bf6d13a): engine 0139 lets the Flash player's own certificate store take Adobe's expired 2015 root
  for its signed libraries; pvz's menu draws (the stock browser stays white); its Adventure needs
  images/interface/background1.jpg, which archive.org's copy never held: a limit of the corpus file.
- **T-584**: beat8: the sound server's latency does not grow with uptime. The first key's lateness was the player
  opening its PCM at its first sound (160 ms, first.sh); the shim now opens it ahead (c9ac7089): Enyo's keys pass
  twice, first key 121 and 144 ms (was 260-470). README section "The sound server holds no growth".
- mojo-address-typing: its nav-paint order check fails now and then (DuckDuckGo Lite done 66 ms before the first
  paint): flaky by its premise on a small page, not looked at further yet.

| # | script (log beside it) | what | ETA |
|---|---|---|---|
| 1 | `docs/rounds/t686-2026-11-27/close.sh` | one build: the 39 login scripts in the three shells, every log's count printed | ~1:00 PM |
| 2 | `docs/rounds/t584-2026-11-27/sync4.sh` | the four sync scripts in the three shells with the PCM opened ahead | ~1:45 PM |

Next after them: tick criteria from close.sh; T-705 (samorost's play points after the intro).

**STATE AT 2026-11-28 5:30 PM New York** (the 3:20 PM block below holds where this does not speak).
- **T-686, the sweep** (3:17-5:02 PM): the 24 login scripts pass in the three shells, 72 runs, 0 failed. Its log
  search found site-logins-switches' GET logins in every daemon log (the whole address logged): the daemon now logs an
  address without its query, fragment or user part (`jihad::LogUri`, 32901c0c). The search saw little: the 2 MB cap
  keeps about one script, so `logs2.sh` searches after every run. A verifier mapped the scripts to login-autofill
  R1-R4 (`docs/rounds/t686-2026-11-27/criteria.md`): 8 proven and ticked (a00e094e), R4.5's contract check run and
  ticked (8a4bf026), the rest partly or not.
- **Two behaviour fixes** from that map (8975811d): a tap in a filled login form no longer fills a password the person
  took out (the tap fills only a form the fill never saw); the key goes when the daemon ends (each shell drops it at
  the view's disconnect). The private-context clauses cannot be exercised: the embedding has no private window
  (autostart reaches only windows the engine's window services make).
- **suite6** (16 scripts, 5b5f1949 and 777dd696): the gaps that need no new instrument. Left for a later batch: R4.1
  (https with a padlock, a Persona), R4.2 (keyboard up, landscape: the chrome points are portrait only), R3.5's
  bookmark, R3.1's R2-filled case (no formless fill).
- **T-584, beat6**: on the plain scripts the keys are 142 ms late (66 this morning), the piano 165 (95): the switches
  were not it. Both app sounds moved ~70 ms; the videos did not (the player times pictures by its sound delay).
  `beat7.sh` reads PulseAudio's latency lines, restarts the device and measures on a fresh one.

| # | script (log beside it) | what | ETA |
|---|---|---|---|
| done | sweep, beat6 | above | - |
| 1 | `docs/rounds/t705-2026-11-27/samorost4.sh` | samorost on the intro's stage (first line: 2 of 12 reacted) | 6:05 PM |
| 2 | `docs/rounds/review-2026-11-28/mem2.sh` | each process's smaps every 5 s, one shell on the spark clip | 6:20 PM |
| 3 | `docs/rounds/t704-2026-11-27/pvz-sol.sh` | the player's .sol settings (its asset cache) and uid while pvz loads | 6:25 PM |
| 4 | `docs/rounds/t703-2026-11-27/duck-whole.sh` | duck-life-4's script in three shells | 6:50 PM |
| 5 | `docs/rounds/t686-2026-11-27/logs2.sh` | the LogUri daemon and the component pushed; each login script in Enyo, the logs searched after each | 7:50 PM |
| 6 | `docs/rounds/t584-2026-11-27/beat7.sh` | PulseAudio's lines; the device restarted; the four sync scripts | 8:20 PM |
| 7 | `docs/rounds/t686-2026-11-27/suite6.sh` | the cards' fix pushed; suite6's 16 scripts in three shells, the logs searched after each | 9:50 PM |

After beat7's restart the device charges at 500 mA until the USB cable is replugged (suite6 stops below 45 %).

**STATE AT 2026-11-28 3:20 PM New York** (the 08:10 block below holds where this does not speak).
- **T-686**: the nine site-data login scripts pass with the offer in the three shells (rewritten.sh's eight, frame3's
  site-logins-frame); **the offer is on by default** (593492f8; pushed by handoff3); login-autofill R5's third criterion
  ticked. `sweep.sh` (queued last) runs all 24 login scripts in the three shells on the default and searches every
  daemon log and the system log for the test passwords (R5's last criterion).
- **Handoffs** (cavekit-navigation-events R6): UXP asks the content policy only when a channel opens, and mailto: gets
  none (no external handler: NS_ERROR_UNKNOWN_PROTOCOL); PageChrome answers nsIWebBrowserChrome3::ShouldLoadURI now
  (4511c3c3). Enyo and Mochi pass (handoff3). Mojo had 0 rules: the widget's webViewServerConnect comes only on a
  reconnect; the assistant registers from setup now (5cbda81b), `handoff4.sh` pushes and tests it.
- **The device's lost connections (1:13-1:34 PM)** were our own scripts: a dropped novacom link leaves its device
  script running, and the leftover wait loops took the load to 10 ("device not responding" for every round after).
  dev-sh.sh pushes `dev-sh-wrap.sh` with each script now (92a2d815): the host's abandoned scripts end, and each has a
  device-side ceiling. Memory: `jihad-device-orphan-scripts.md`.
- **T-584**: beat2's keys run waited 0.5-2.2 s in "paint" with 2-3 ms of CPU, the device 6 h up with 198 MB in swap;
  the long-tick line now carries the main thread's major faults and no idle gaps (1ccc2b24); `beat3.sh` reruns it.
- **T-703**: duck-life-4's race runs (CONTINUE at y 0.912); its play drags the food to the duck now (b7f1f672).
- **T-705**: samorost's play is the scene's nine buttons, read from lyzar1.swf (`tools/host/swf-buttons.py`).
- **R10**: behind-ab gave no A/B (the first lost connection); `mem.sh` samples each daemon's smaps through a
  two-shells run (`tools/device/mem-anatomy.sh`).

| # | script (log beside it) | what | ETA |
|---|---|---|---|
| done | beat3, beat4, beat5 (T-584) | no swap and no major fault in a long tick; the log's writes held the main thread up to 971 ms (fixed, 7a798eef: its own thread); the rest is the main thread put off a core while the player decodes; the spark clip passes (one event 47 ms early in beat5); the keys ~140 ms late | - |
| done | samorost3, mem, pvz-user2, handoff4 | samorost's points were in the scene's stage, not the intro's 950x750 (2621b92b); two shells froze the device 17 min (mem); Mojo's handoff passes; duck-life-4 12/12 | - |
| 1 | `docs/rounds/t686-2026-11-27/sweep.sh` | the 24 login scripts in three shells on the offer's default; the logs searched for the test passwords | 5:20 PM |
| 2 | `docs/rounds/t584-2026-11-27/beat6.sh` | the four sync scripts plain (no measurement switch) in Enyo: the keys near 66 or 140 | 5:40 PM |
| 3 | `docs/rounds/t705-2026-11-27/samorost4.sh` | samorost on the buttons in the intro's stage; its script in three shells | 6:05 PM |
| 4 | `docs/rounds/review-2026-11-28/mem2.sh` | each process's smaps every 5 s, one shell on the spark clip | 6:20 PM |
| 5 | `docs/rounds/t704-2026-11-27/pvz-sol.sh` | the player's .sol settings (its asset cache) and uid while pvz loads | 6:25 PM |
| 6 | `docs/rounds/t703-2026-11-27/duck-whole.sh` | duck-life-4's script in three shells | 6:50 PM |

The device (3:08 PM): a second Mochi daemon left by the frozen two-shells run was stopped and both shells' prefs put
back (`daemon-stop.sh` for Enyo; Mochi's by hand, its job having respawned). `daemon-stop.sh` no longer kills its own
dev-sh wrapper (a86a8ace).

**STATE AT 2026-11-28 08:10 AM New York** (the 11-27 queue below ran to its end at 05:49; its results are commit
47cdb69e). The device restarted by itself at 07:45 (`lastboot=reboot`, no panic); the owner reported its wallpaper
grey afterwards (to be read after the login round: the wallpaper preference and its file).
- **flash-two-shells: the memory guard's shed, not J-016** (81d864b4). Every failing run ended a Flash player by the
  swap rule (1268-4306 pages per 5 s, twice) with 357-397 MB available and the two shells' processes over the 330 MB
  share; no passing run shed. The rule is not changed blind: the 11-08 storm began at 266 MB available. `swap-why.sh`
  measures swap-in against swap-out and iowait each second.
- **T-686** (46d63c4f): a form a script adds is filled (the window root's DOMFormHasPassword/DOMInputPasswordAdded);
  a password-only list no longer closes at once; the keyboard's resize redraws a list (a taller view closes it, R5);
  a pick from the list is not a press on the page. Enyo's late and pwonly passed in `fills.sh`.
- **T-687** (a88ee7c9): the paste into an editor a script focused: the caret put inside it first.
- **T-701 answered**: Mojo's bar after a tap is its field's blur (an `<input>` focused, a `<div>` blurred, 170 against
  187 colours, the same picture to the eye; three runs alike); one repaint of the card's bar, nothing of the movie's.
  The diagnosis's second check was wrong: a tap in the field selects the URL.
- **Flash baseline** (859a2ff8): `flash-baseline.py --only`; gemcraft's stock minute folded (18.6/s: our 12-14 now
  fails R3's bar, the T-576 gap); bejeweled-2's play taps Play Again first in each window (the old play lost at 1:35).
- **T-584** (open, oldest): the delay knob fits the spark clip at 60 ms (-3 ms) but H.264's picture lags 200 ms more
  (Flash's own OMX path) and the knob saturates at the 128 ms buffer: H.264 needs a mechanism of its own.
- **Enyo's launch error**: not framework_config.json (removed); the framework's resource loaders to be read on the device.

| # | script (log beside it) | what | ETA |
|---|---|---|---|
| done | `docs/rounds/t686-2026-11-27/fills.sh` | 12 of 18: late and pwonly pass in three shells; the two others fixed for fills2 | - |
| 2 | `docs/rounds/t686-2026-11-27/fills2.sh` | the daemon and bundle of 08:13 pushed (the paste caret, the ALSA shim's lead); logins, forms-offer-close, image-menu-daemon, image-menu-wallpaper (a real photo; the device's own wallpaper put back) | 09:12 |
| 3 | `docs/rounds/review-2026-11-28/swap-why.sh` | flash-two-shells x2 (Enyo, Mojo) with swap in/out and iowait each second | 09:37 |
| 4 | `docs/rounds/t702-2026-11-27/bj3.sh` | bejeweled-2's new play in three shells and the stock browser, into base/ to fold | 10:07 |
| 5 | `docs/rounds/t584-2026-11-27/lead.sh` | the sync clips and apps in three shells: the delay 60 ms off, H.264's sound led 220 ms | 10:22 |
| 6 | `docs/rounds/t704-2026-11-27/pvz2.sh` | the corpus server logging every request, pvz on Enyo, the device searched for the player's asset cache | 10:30 |
| 7 | `docs/rounds/t686-2026-11-27/offers.sh` | the offer's four scripts in three shells (the key and sheet just measured into fingerlib) | 10:50 |
| 8 | `docs/rounds/t703-2026-11-27/busy.sh` | engine 0137 + the daemon of 08:48 + Enyo's card JS pushed: Enyo's launch log, duck-life-4 x3, the mailto: handoff, flash-crash | 11:30 |

**The wallpaper (owner, 2026-11-28):** a probe's fixed-point tap set the owner's wallpaper to a 73-byte test picture;
19.jpg put back. "You can test setting wallpaper from jihad but use a real image": fixtures/wallpaper.sh and
finger-run's start/end guard keep the device's own. **PGO (owner, 2026-11-28): deferred**; an engine change is built
on the existing profile, no training: `in-container.sh --arm build/webos-oe/build-goanna-arm.sh build 4
mozconfig.goanna-arm-pgo use`. Never `build-goanna-arm.sh build` alone: the plain objdir is from 2026-11-03 and it
rebuilds everything (an aborted one dropped dist/bin/libxul.so, put back as the link to toolkit/library/libxul.so).

**STATE AT 2026-11-27 18:55** (the morning's 13:50 state below it still holds where this does not speak).

**Flash: no title fails in any shell** (261 runs: 219 pass, 27 limit, 15 known, 0 fail; R12's first three criteria
ticked). **The owner's standing rule, 2026-11-27: "even if the root cause of a failure is not ours, if it can be fixed
within the scope of jihad browser, it should be"** (in cavekit-flash.md's verdicts; memory
`feedback-jihad-fix-even-if-not-ours`). The nine limit titles got rows T-702..T-706: bejeweled-2 was the play's fault
(T-702), plants-vs-zombies the corpus's missing runtime library (T-704), qb-typing a dead site's lock (a limit with its
reason), duck-life-4 one 243-frame jump (T-703, its fix waits its turn), learn-to-fly-3 (T-706) and samorost-intro
(T-705) not begun. JPEXS (the owner allowed the decompiler, 2026-11-27) is unpacked in the session scratchpad only;
`tools/host/abc-dump.py` is the repository's own small AVM2 reader.

**THE DEVICE QUEUE (all detached, each script waiting on the one before by its log's `exit` line; a host restart
kills them all: then novacomd and the servers first, see "The host" and memory `jihad-host-reboot-recovery` (now three
servers: 8097, 8077, 8079), and start the first unfinished one again):**

| # | script (log beside it) | what | ETA |
|---|---|---|---|
| done | `docs/rounds/t583-2026-11-25/after-rerun.sh`, `stock-gemcraft.sh`, `rerun-c.sh` | 0 fail; the stock gemcraft minutes had no window pictures (README section 7) | - |
| 3 | `docs/rounds/t584-2026-11-27/round1.sh` | DONE 19:53: the videos' scripts wrong (fixed), the piano 700 ms late: the player's 500 ms ALSA buffer (README) | - |
| 3b | `docs/rounds/t584-2026-11-27/ab.sh` | DONE 21:07: the shim brings the piano to 49-74 ms (632-764 without), no dropout; the videos' pictures late whatever the buffer (README) | - |
| 4 | `docs/rounds/t699-2026-11-27/run.sh` | flash-crash x10 Mojo + x3 Enyo, each whole daemon log kept | 21:15 |
| 5 | `docs/rounds/enyo-launch-2026-11-27/run.sh` | the launch log with and without `framework_config.json` | 21:20 |
| 6 | `docs/rounds/t679-2026-11-27/run.sh` | DONE 22:42: 48 runs, 6 failed: zoomed-in x3 (the bound 1.6 a guess, 1.57 got; Mojo's tap 45 px low after a pinch hid its bar: the tool fixed, e7e6424b), site-logins-master x3 (a new key store read as locked: no login ever offered to a new profile, fixed 9f642045) | - |
| 6b | `docs/rounds/t584-2026-11-27/round2.sh` | DONE 23:39 (README "Round 2"): no key format slower (SeekSamples skipped); the first press slow and the piano's first note lost in every shell; quiz not a clean sync title; videos unchanged; the STOCK BENCH WAS SILENT (no stock offset) | - |
| 7 | `docs/rounds/t686-2026-11-27/probe.sh` | DONE 23:48: the offer held, never told (the window subject reached C++ as its inner window): fixed c66cf108 | - |
| 8 | `docs/rounds/t687-2026-11-27/run.sh` | DONE 00:10: the daemon aborted at the framed image in every shell (GetContentDocument's subject principal): fixed eacdc138 | - |
| 9 | `docs/rounds/review-2026-11-27/adapter2.sh` | DONE 00:52: 11 of 15; flash-two-shells failed in the three shells (passed 11-27 13:35, before the shim): a movie starved or standing still with two shells' movies; suspect the shim's 120 ms buffer. Keyboard arbitration passes | - |
| 10 | `docs/rounds/t689-2026-11-27/probe.sh` | DONE 00:55: the first save killed the daemon (a listener freed in its own call, fixed ca8faff6); db8's media kinds refuse an anonymous luna-send: probe2 reads the Photos app's screen | - |
| 10b | `docs/rounds/t584-2026-11-27/twoshells-ab.sh`, `-ab3.sh` | the shim A/B on flash-two-shells: both lost USB after the cap-on half (errno 110 through the two-shells runs only); cap on failed again | - |
| 11 | `docs/rounds/t704-2026-11-27/pvz.sh` | the corpus server restarted (its asset fallback), plants-vs-zombies on Enyo | 23:45 |
| 12 | `docs/rounds/t583-2026-11-25/stock-gemcraft-b.sh` | the stock browser's gemcraft twice WITH each window's picture | 00:05 |
| 12b | `docs/rounds/t584-2026-11-27/twoshells-ab4.sh` | tonight's build pushed, then flash-two-shells (Enyo, Mojo) with the cap OFF then on, CPU from /proc around each | 01:50 |
| 13 | `docs/rounds/t702-2026-11-27/bj2.sh` | bejeweled-2's new play: winshots, three shells, the stock minute | 00:35 |
| 14 | `docs/rounds/t693-2026-11-27/kinds.sh` | image-menu-kinds (8079's kinds page) in three shells, the server's log read | 00:50 |
| 15 | `docs/rounds/t686-2026-11-27/scripts2.sh` | FIRST pushes the current out-arm daemon (00:15: eacdc138 framed image) + bundle (c66cf108 offer told, 9f642045 new key store, 841f2745 shim delay knob, off), then eleven login scripts (R1 no page, R2 several/late/pwonly, R3 seven) | 02:30 |
| 16 | `docs/rounds/t594-2026-11-27/probe.sh` | the OMX probe (line-buffered, the port change followed) on today's boot | 02:40 |
| 17+ | t705 samorost, t706 levers, t701 diag, review turned, t686 secrets (in that order), then `docs/rounds/t693-2026-11-27/touch.sh` (each shell's image menu by a long press, pictured to measure), then `docs/rounds/t703-2026-11-27/measure.sh`, then `docs/rounds/enyo-launch-2026-11-27/run2.sh` (the launch error after a LunaSysMgr restart) | duck-life-4's jump timed with the hang timeout and watchdog lifted (hand daemon, 240 s) | +6 min after secrets |
| 18 | `docs/rounds/t679-2026-11-27/rerun.sh` | after enyo-launch run2: the bundle of 9f642045 pushed (built 23:10), zoomed-in + site-logins-master + site-logins-save in three shells | +20 min after run2 |
| 19 | `docs/rounds/t584-2026-11-27/audio-probe.sh` | after the t679 re-run: keys across quiet spells in Enyo with the sound server's streams logged every 250 ms + the daemon's audio lines; the stock bench's sync clips with the same log (why silent) | +10 min |
| 20 | `docs/rounds/t584-2026-11-27/delay-ab.sh` | the sync clips in Enyo with 0, 60, 200 ms off snd_pcm_delay: does the player time its pictures by it | +12 min |
| 21 | `docs/rounds/t686-2026-11-27/probe2.sh` | the offer's sheet and key pictured again, three shells | +6 min |
| 22 | `docs/rounds/t687-2026-11-27/run2.sh` | image-menu-daemon again, three shells (eacdc138, pushed by scripts2) | +8 min |

The battery rule: read it between jobs (40 % stop, 90 % resume); it was 100 % at 18:09.
The Flash suite regenerated after job 3 (indestructo-copter and alien-hominid-hw carry `known: T-576` from the new
baseline). The queue from job 7 on runs about an hour later than its ETAs (6b inserted after job 6; job 7 waits on round2.log).

**Written today on the host, not yet on the device** (each in its commit and build-site row):
- T-584's instrument: `tools/host/av-sync.py` (self-test), `hwinput` FILE.t + HWINPUT_STOP, `fbstream -T`, `sound-record MS
  REGION`, `expect av-sync ...`, `game-round.py --sound`, the sync clips, three scripts. The bar: 45 ms early, 125 late.
- T-679's limit (the list bounded by the card's view; daemon "jihad-formfill-view").
- The login-autofill kit, all behind `jihad.logins.offer` (off, the old question stays): T-680 (daemon half), T-681 (the
  login used last filled; the usernames listed under the field on a tap), T-682/683/684 (the key and sheet in each
  shell), T-685 (logins a script sends), T-686 (pages and four scripts; chrome names `login-save|never|later|key` to be
  measured from the probe's pictures, then added to `fingerlib.sh`'s `fl_chrome`). Harness:
  `node docs/rounds/t680-2026-11-27/harness.cjs $(pwd)/render/goanna/components/jihadLogins.js` (70 checks).
  **To ship:** measure, run the four scripts and the nine site-logins with the pref on, then set the pref on by default
  (goanna.js) and rewrite cavekit-site-data.md R1's text for the offer.
- T-687 (the image's info and save answered) and part of T-690 (Enyo's Copy Image Address and the entries' words).
  Next for the image kit: T-688's Copy Image (the engine's clipboard), T-689, Mochi's and Mojo's menus (T-691, T-692).
- The review of 2026-11-27 morning: 14 of 15 answered. **An Opus review of the afternoon's code is running** (Fable and
  Codex were out of credit; the owner, 2026-11-27: "if codex and fable are out of credit use an opus subagent").

**STATE AT 2026-11-27 13:50.** T-583's whole round ENDED 10:22 (261 runs in the three shells on games begun new: 208
pass, 27 limit, 7 known, 19 fail; `docs/rounds/t583-2026-11-25/README.md` section 5 names every fail: plays that broke
on a game begun new, baselines stored over saves, three bounds stood on; no fault of the player, the daemon or a
shell). Since then, all on the device (the three shells run engine 0136, the daemon and the adapter of the tree):
- **T-700 DONE but for its kit line**: an element's blur tells a movie nothing (engine 0136, `cd465fa2a7`; the stock
  host read in libWebKitLuna). `flash-focus-field` after the field's tap: 6.6 to 6.8 a second on 0135, 20.0 to 23.6 on
  0136 (`docs/rounds/t700-2026-11-27/README.md`). The thaw's focus call is gone from the daemon (the two cards hold
  their rate without it).
- **The review of 2026-11-27** (`docs/rounds/review-2026-11-27/README.md`): fifteen findings, fourteen answered and
  run (the adapter's frozen flag, the finger library's `wait quiet` and turned geometry, the battery round's script);
  open: H-015, a note beside `game-round.py`'s removal of the saved data.
- **The plays written again from pictures** (`docs/rounds/t583-2026-11-25/plays/`): papas-burgeria (CONTINUE),
  gemcraft (a new game's two panels, a gem of the lowest row dragged to a tower), achievement-unlocked (longer
  pushes), paper-airplane (PLAY AGAIN and the throw in every window): each 12 of 12 on Enyo.
- **RUNNING since 13:47, detached: `docs/rounds/t583-2026-11-25/rerun-a.sh`** (log `rerun-a.log`): three short
  scripts on the changed library in the three shells (`lib/`), then the five scripts whose play changed in the three
  shells (`rerun-a/`, some 75 minutes). **When it has ended:** (1) a corpus folder of `whole/corpus` with those
  titles' minutes taken from `rerun-a/corpus` instead (their old minutes are another play's), `flash-baseline.py
  --from` it; (2) every script that failed in the whole round once more in the three shells, merged into `whole`
  (`finger-run.py --round docs/rounds/t583-2026-11-25/whole --merge --only ...`: the five, effing-meteors, raft-wars,
  indestructo-copter, alien-hominid-hw, happy-wheels-demo-hw, red-ball-4-v3, the end-of-the-world cartoon);
  (3) `flash-table.py docs/rounds/t583-2026-11-25/whole`; (4) R12's criteria ticked as they stand, the build site's
  T-583 and T-700 rows, `cavekit-sync.py --write`, `readme-progress.py`, `finger-list.py --write`.
- **Not in the tree on purpose:** T-680's host side, `docs/rounds/t680-2026-11-27/t680-host-side.patch` (its README).
- **The owner, 2026-11-27:** R14's sync bar is "not noticable at all" (45 ms early, 125 ms late, in the kit); the
  host's two restarts of 2026-11-26 were power outages; the cavekit builder agents' `tools:` line is fixed (a new
  session reads it).
- Known and small: `happy-wheels-demo-hw` failed its first screen once on Mojo (a title that moves against one
  reference frame); Mojo's address bar is drawn again at a movie's tap with other colours (`keyboard-arbitration`
  samples after the tap now); T-679's limit needs the card's visible region mapped by `docToViewport`, not the
  render pan (the pan is 0 on the GPU path).

Flash: 60 met / 1 partial / 14 open. The corpus title by title: `docs/FLASH-TITLES.md` (generated). The records: `docs/rounds/t580-2026-11-24/README.md` (section 8 is the evening),
`docs/rounds/review-2026-11-24/README.md` (two review passes, their fixes on the device, the first runs of what was
written while it charged, the second card's cause), `docs/rounds/t579-2026-11-25/`.

- **On the device now:** the bundle made 2026-11-25 00:14 pushed whole to the three shells (engine through 0135
  at `14366c4cc1`, the daemon, the guard); Mochi's card JS with the reload button's fix (`push-card-js.sh mochi`:
  the files under its app folder, the `.ipk`s NOT rebuilt). **Not on the device:** the blocker's log line fix of
  `fcea5264` (a component: in the next bundle). Upright, the three jobs running, the USB alert closed, the battery
  at 100 %.
- **Met since the last handoff, each in the three shells** (`cavekit-flash.md`): R10's twenty cycles (nine runs,
  every check) and its new criterion, a crash loop the page drives itself (`flash-crash-loop`); R10's two cards,
  the open rate item closed (below); R11 whole (the pan with its control, the zooms, the rotation with taps in landscape, the verify mode, the
  stacking order);
  R9's game sound (`flash-game-sound`, Winterbells in play) and its ten minute music player
  (`flash-app-music-10min`).
- **The second card's movie at 4 to 5 a second: found and fixed (engine 0135).** By each plugin instance's own
  counts (engine 0132: a line an instance in the child's two-second report while more than one lives) and the
  daemon's log: a tap on one card's movie sends the other card's movie Palm's lose-focus, because an element's
  blur becomes that event here and the process has one focused window; Flash gives a movie without the focus no
  frames of its own; nothing gave the focus back with the card. `thaw()` tells the card's movies they have it:
  11 to 14 a second. **Worth knowing beyond two cards:** a movie whose element is blurred inside ONE page (a tap
  on a text field beside it) gets the same lose-focus and is drawn by the daemon's fallback alone, 4 to 6 times a
  second, until it is tapped. Not looked at: whether the stock browser does the same, and whether any of T-576's
  slow titles sit in that state.
- **LEFT, in the owner's order:**
  1. ~~T-581~~ DONE 2026-11-25 03:18: `flash-page-rotate` 30 of 30 in the three shells with taps in both
     landscapes; the finger library turns a point of the page area into the panel's upright pixels (`fl_phys`,
     `FL_ORIENT` set by `turn`; taps on elements, stage points and regions follow it; the chrome table, the
     keyboard and the calibration are still the upright card's). Not read, and no criterion's: whether a drag begun
     on page content lying over a movie pans the page (the card knows the movie's rectangle, not what covers it,
     and sends such a touch as the movie's pen events; a tap reaches the element on top by the engine's hit test).
  2. ~~T-582~~ DONE 2026-11-25 20:45, R13's four criteria met (`docs/rounds/t582-2026-11-25/README.md`). The
     whole corpus from one command in the three shells: 249 runs, 14 h 41 min unattended, the device as it began,
     **203 pass, 26 limit, 13 known (T-576), 7 fail**; the corpus is no longer kept on the device
     (`Cache-Control: no-store`); the smoke subset is nine scripts, 868 s on Mochi; the four titles that were not
     scripts are (`flash-video-cartoon-*`, `flash-video-bbb-512kb`, 12 of 12). **The stored baseline is the MIDDLE
     of a title's good minutes** (`flash-baseline.py --from ROUND/corpus --also RERUN/corpus`: `mid`, `mid-hw`;
     the shells do not differ in rate, one title's minutes differ by more than a tenth for one title in five, so a
     single stored minute failed good minutes: the review's G-009, closed). `tools/host/flash-table.py` writes
     `docs/FLASH-TITLES.md` from the rounds it names (`--check` alone checks it; run it alone after a `known:`
     header or a limit's text changes, with `--also ROUND` after a new round).
  3. **T-583, IN PROGRESS** (R12: the table is there; "no title's verdict a fail" is not;
     `docs/rounds/t583-2026-11-25/README.md`).
     - DONE: **learn-to-fly-3 plays** (it was recorded as a movie that stays empty; its blind taps met a sponsor's
       link). Its play is read from its screens (thirteen probes with a scratch suite: `--suite DIR`, `stage-tap`,
       `shoot`); 12 of 12 windows in the three shells; 2.6 to 4.4 pictures a second against 60 authored, the
       player's main thread holding 80 % of its core and never waiting: a limit, with that evidence in its text.
     - DONE: **a game's saved data decided its next minute.** The player's shared objects for the corpus host
       (`/var/palm/data/.macromedia/Flash_Player/#SharedObjects/*/192.168.1.245`) held 22 titles' saves;
       `game-round.py` removes that folder before a game. In doubt until the next round is read: the rates that
       rose between the last two rounds in the three shells alike, paper-airplane's two kinds of minute, any play
       written from pictures taken with a save present.
     - **RUNNING since 23:45 on the battery: the whole corpus again, three shells, in 30 pieces**
       (`docs/rounds/t583-2026-11-25/battery-round.sh`, log `whole.log`, each piece's runner text `whole-K.out`,
       one merged report under `whole/`; `battery-round.sh --plan` says which pieces are done; `touch
       docs/rounds/t583-2026-11-25/whole.hold` stops it before its next piece, and it goes on where it stopped
       when run again). **Why in pieces: the battery.** I restarted the device at 22:02 (37 hours up under
       novacom); since then its charger (`/sys/power/charger`: `chargerstatus` progress, `currentlimit`
       current500ma; the kernel: "USB host Adaptor(500mA)") gives less than the device uses: 330 to 390 mA out
       of the battery at idle with the display at its 71 %, 140 mA out at 5 % (`luna-send
       palm://com.palm.display/control/setProperty '{"maximumBrightness":5}'`, LEFT AT 5: put back to 71 when
       the power is settled; `setState off` does not turn the display off while connected). Before the restart
       the same port held it at 100 % through thirty hours of rounds and on 2026-11-24 put 700 mA into the
       battery while it ran: the limit was not 500 mA then, and what set it higher is not known. **The owner,
       asked, 2026-11-25 23:40: "Keep going until it drops down to 40% then pause"** and on again when it is
       back up to 90 (my reading of a voice-typed second sentence). They did NOT choose raising `currentlimit`:
       never write it without their word. The script reads the battery between two pieces (never under a finger
       run), writes PAUSED at 45 % or under (the owner's floor is 40 %; a piece costs some 3 points) and reads every ten minutes until 90 %, then RESUMED. **At a pause,
       tell the owner at once: on this port the device does not charge even idle (140 mA out); getting to 90 %
       needs their charger (novacom is gone meanwhile; the script waits and goes on when the device answers at
       90 %) or their word on the limit.** 93 % at 23:45; expect the pause after some six hours.
       **2026-11-26 07:24: the owner replugged the cable and the device charges again** (`currentlimit` `current1400ma`,
       848 mA in at idle): a restart while plugged leaves the charger at 500 mA, a replug once the device is up gets
       1400 mA. After any restart, ask for a replug and read the current. The pause below is then unlikely.
       **2026-11-26 09:35: the HOST restarted under piece 19** (18 pieces were done: Enyo whole, Mochi to its
       first video). The runner, novacomd and the two servers went with it; the device stayed up and charged to
       100 % at 1400 mA (a restart of the host is a replug to the device). Started again at 11:28 and the round
       went on at piece 19: `cd / && pkexec /opt/nova/bin/novacomd` (in the background: it does not leave the
       terminal; the owner types the password at the desktop's prompt), `tools/host/flash-serve.py` on 8097, the
       test pages on 8077 (their lines under "The host" below), then `battery-round.sh` again, detached
       (`setsid nohup bash docs/rounds/t583-2026-11-25/battery-round.sh >> docs/rounds/t583-2026-11-25/whole.log
       2>&1 < /dev/null &`). **After any restart of the host, those three first.** Expected end: about 17:00.
       When it has ended (ALL 30 pieces done): read every title's verdict and rate against the round of the
       morning (`docs/rounds/t582-2026-11-25/whole/corpus`), the failures' frames (`whole/kept`); where a play
       broke on a game begun new, write it again from pictures; then `flash-baseline.py --from
       docs/rounds/t583-2026-11-25/whole/corpus` (the old rounds' minutes were played over saves: not `--also`)
       and `flash-table.py docs/rounds/t583-2026-11-25/whole`.
     - Open: **one window of twelve short on "reacted", now and then** (achievement-unlocked, super-mario-flash,
       paper-airplane; 4 of 12 minutes): to be read again in this round before the plays are changed.
       fancy-pants-1 on Mochi sat on its start screen for one minute of three. `flash-video-h264-240`'s audio
       watch read past the clip's end once when two steps stalled (a watch should stop at the clip's end).
       A Mojo scene (a movie's new window) is closed by the round as a card that left; no title opens one now.
     - Then R12's other criteria: the controls (titles newer than the player) recorded as drawn or not with their
       frames; every criterion the kit's preamble moved here closed in its own kit citing a script id.
  4. **T-584** (R14): its instrument works on the device (`flash-sound-read` in the three shells:
     ten seconds of the tone, no dropout, click or cut; `tools/host/sound-read.py`, `hwinput record … FILE`,
     `sound-record` … `expect sound-read`). To do: the titles' minutes (five games, two apps, two videos), the
     sync bar written into the kit before its round, and the sink's latency read with and without
     `HWINPUT_FRAG=1` before a tap's sound is timed against its picture (G-008).
  5. **T-699** (new): Mojo's daemon stood 43 to 66 MB over its mark at the end of `flash-crash` in four runs of
     ten (once in `flash-crash-loop` too); Enyo's and Mochi's never. One of the four was an update of the
     blocker's lists inside the run (by design the full collection then waits for the last card to go); the look
     is put off in the two scripts now, and one run was over the mark all the same. Three runs with the memory
     read after every step (`docs/rounds/review-2026-11-24/mojo-look*`) rose 11 to 18 MB, ten of them at the
     reload inside the hold: the large rise did not come again. A failing run's whole daemon log is what is
     missing.
  6. Then the list below from item 3 (Eaglercraft T-666..T-671, T-655, T-605/T-606, T-594/T-611, Enyo's launch
     error, T-679's limit, the three kits of 2026-11-23).
- **Reviews:** two passes on 2026-11-24 (`docs/rounds/review-2026-11-24/`), 12 and 19 findings, all but four fixed
  and the fixes run. G-009 is closed (the stored middle, item 2). Open from them: G-014 (a hidden movie shown inside the guard's hold stays
  empty after it, with no box to tap), F-009 (the stopped box forces its visibility), G-016. Not yet reviewed:
  engine 0135 and `thaw()`'s call, the Mochi label fix, `fl_wait_quiet` and `fl_daemon_pid` as they are now.
- **Traps of this night, none of them in the source until now:**
  - **`tail -c N` takes the file's last N bytes as it is when tail opens it.** Anything done between reading the
    log's size and the tail slides the window past what stands just after the mark (an inject's answer): a
    rotation check put there made the first script miss every third answer. `fl_since` reads the size last.
  - **A finger library changed without the device gets one short script before a long run** (`run7.sh` does it and
    stopped itself after ten minutes instead of ninety).
  - **`pause N` is milliseconds.** `pause 6` was 6 ms; the largest title was read on its intro page for a day.
  - **`wait quiet` kept no clock** (600 s took 930): it does now, and reads only what is new.
  - **The blocker's "the compile: N ms" line was also printed at a load from the cache** (the cache's own
    numbers): read as a compile at every start. Gone for that case.
  - **`pgrep -f NAME` in a command line that holds NAME finds itself**: "still running" for a run that had ended.
    `ps -eo pid,etime,args | grep '[f]inger-run.py'`.
  - A forked child of the daemon carries its command line for a moment: `fl_daemon_pid` takes the candidate
    started first.
- **The battery** held 100 % through eight hours of rounds this night on the same USB port that emptied it in
  five hours the morning before (2 % at 11:26). What differed is not known (it began full this time; it had not
  been read before the morning's rounds). `tools/device/battery.sh` reads it; the round scripts print it between
  their parts. **The owner, 2026-11-24, after it died: "wait until it charges to 100% and stays there for 30
  minutes"** before the device is worked again.
- Commits not pushed (pushes are the owner's, Gitea only): everything after `726cd1b0` (`git log --oneline
  726cd1b0..HEAD`). The engine branch is at `14366c4cc1`; the gitlink bump stays the owner's.
- New in the finger tools since 2026-11-23: `card-second`, `card-view`, `card-pick`, `shell other|own`,
  `shoot-screen`, `expect memory-left`, `expect verify-outside`, `sound-record MS` … `sound-record-end`, `expect
  sound-read …`, the header `corpus: game ID [hw]`, `smoke:`, the runner's `--match` and `--smoke`; in the daemon's
  test channel `inject target first`; in its log `card frozen` / `card thawed` / `card thawed: N of its movies
  told they have the focus`; pref `jihad.blocking.firstLookSeconds` puts the blocker's look off for a script.


The start prompt is `.cavekit/handoff-2026-11-21/next-agent-prompt.md` (local, not in git). This section is the state
it points to; the dated sections below it are the record, newest first.

**Repository.** `main` is pushed to Gitea through `726cd1b0` (the owner, 2026-11-21); the commits after it (through
`1d986388` of 2026-11-22 and 2026-11-23's `20376f76`, `075d5ce6`, `9ef48b26`, `e33a7278`, `35b2b681`, `369760aa`, `867b5053`,
`f50bd79e`, 2026-11-24's `7885c5c7` and the commit after it) are the owner's to push (Gitea only:
`bash .cavekit/handoff-2026-11-08/push.sh`; the `github` remote is a mirror with no push URL). **Engine:**
`third_party/uxp` on branch `jihad/uxp-RB_20261027` at `14366c4cc1`, patch queue 0001-0135 (0135: a page's movies told they have the focus; 0134: no plugin instance is started while the Flash guard holds; 0133: the pen's click begins not handled; 0132: each plugin instance's own counts in the child's report; all on the device since 2026-11-25; 0130: the lane's copy with NEON; 0131: the pen's click without a wait; 0128: a press on a plugin
does not begin a selection drag; 0129: nor a drag gesture of the page's), and `build/engine/patch-queue.sh --check`
reproduces it exactly. The gitlink bump (`fac2b0f814` → `14366c4cc1`) is in the working tree, uncommitted: it is the
owner's. Never commit it.

**Everything is committed (2026-11-24)** but the gitlink, which is the owner's. **T-578 is DONE (2026-11-24, R8's six
criteria met, `docs/rounds/t578-2026-11-23/`): next is T-580.** What the day held, in short: the content blocker's
list update stopped a playing movie for 8 to 12 s (found by the video scripts in Mojo, whose lists had come due):
`jihadContentBlocker.js` now does every loop in slices sized by the daemon's pace (the daemon tells the engine
`quiet`, `plugin` or `work` on the topic `jihad-daemon-pace`, `Main.cpp`'s `jihadTellQuiet`), writes every file off
the main thread and puts the collection after an update off while a card is open; the movie's longest wait through
an update is 1.2 to 1.6 s (1.0 to 1.2 with none), the compile's result byte for byte the old code's
(`blocker-cmp.js` there). The suite has 199 scripts: three real pages with a Flash video player (`needs: internet`)
and `blocking-rules`. **Known and left:** the suite's Mojo profile carries a `jihad.blocking.lastUpdate` four days
old and `daemon-stop` puts the profile's prefs back, so every long Mojo run of the suite fetches and compiles the
lists again (harmless now, but it is traffic to easylist.to at every run). Item 0 under Next is 2026-11-23's
record; **The rate work's levers of this browser's own are used up for now** (the count round's README to its end: the
adapter paints for every frame it is sent, `run18`; the daemon's main thread in the system's CPU group shows fewer
frames, twice measured, `run7` and `run19`): 28 a second of the player's 32 reach the screen with nothing touched
(the stock browser 31) and 22 to 25 under taps (27). What is left of T-576 is in the build site's row; the owner's
"work on it now" has had its day's work. **The owner, 2026-11-23 evening, asked what next for this gap: "Move on,
keep it open"**: T-576 stays in progress with the gap written down, work goes on in order, and the gap is taken up
again if a later change gives a new lever (not the deep change of the player drawing into the card's buffer now,
and not a recorded limit). Next in the order of work: T-580, T-579, T-581 to T-584, then the list below from item 3, the three kits of
2026-11-23 last (items 8 to 10).

**The device** (TouchPad, webOS CE 3.1.0, on USB via novacom) runs engine 0131 in the three shells (the committed
queue, pushed 2026-11-23 15:10) with the
daemon, its chrome and components of the working tree (`make-device-bundle.sh`, then `push-engine-update.sh enyo mochi
mojo`; the daemon rebuilt and pushed with `--daemon-only` on 2026-11-24, commit `7885c5c7`'s); the cards' JS as before (`push-card-js.sh`; the installed .ipks are older:
`build/webos-oe/build-all-device.sh` puts it all in packages). **Its kernel panics in the USB gadget driver after
some 14 hours up with novacom sessions coming and going** (twice on 2026-11-21: `lastboot=panic` on the kernel's
command line, `docs/rounds/t576-raft-2026-11-21/kernel-panic.txt`); it is the kernel's, not the browser's. It ran 54.5 hours
from that panic's restart and **was restarted on purpose on 2026-11-24** (`docs/rounds/t578-2026-11-23/restart.sh`,
for the first clip after a restart; the three jobs started after it, the stock bench down): a panic may still come
at any time. After one `/tmp` is empty and only Enyo's job runs: `close-usb-alert.sh`, `start jihad-mochi`,
`start jihad-mojo` (`game-round.py` does both and puts its frame reader back by itself; `finger-run.py` pushes its
tools at every start). If a round was cut short: close the card by its processId, check no `plugin-container` is
left, `suite/fixtures/kernel-kbd.sh down enyo`, `daemon-stop.sh enyo`, `flash/stock-bench.sh down`, then
`device-check.sh`.

**The host** serves the test pages on :8077 (`cd render/goanna/test && python3 -m http.server 8077 --bind 0.0.0.0`) and
the Flash corpus on :8097 (`cd tools/host && python3 -I ./flash-serve.py`); start either if it is gone.

**The kits** (`context/kits/cavekit-overview.md`'s table matches every kit file; the sums here were counted 2026-11-21
evening, before the three kits of 2026-11-23 and the criteria ticked since): 976
criteria met, 37 partial, 105 open; 15 of 38 kits complete. Open:
- **Flash, finished** 44 met, 1 partial, 29 open (2026-11-24): T-576 (games) in progress with its gap written down,
  T-578 (videos) DONE, T-580 (the movie's life) in progress, T-579 and T-581..T-584 pending (`cavekit-flash.md` R6 onward, the build site's Tier 93).
- **Eaglercraft** 3 of 21: T-666..T-671 pending; T-673 (BigInt's speed) DEFERRED by the owner.
- **Device headroom** 10 of 18: T-594 (hardware H.264, in progress), T-611 (Atlas's recipe), T-651 (Atlas's leak,
  outside this repo, staged for the owner), T-592 deferred.
- **Autonomous finger testing** 1 open: device scripts never delete a directory another may still be writing
  (`daemon-stop.sh` deletes `/media/internal/jihad-stream`).
- **Tabs** 0 of 27: held by the owner. **Global Jihad** 0 of 11: begins after the browser.
- Partials and single open items in GPU rendering, modern web, offscreen rendering, add-ons, device build, GRE
  widgets, preferences, chrome look, engine update, persona formats, add-on site, proxies, finger emulation, the engine
  release, the webOS SDK: see the overview's table and each kit's `[ ]`/`[~]` lines.
- **DEFERRED until the browser is done** (the owner, 2026-11-13: finish, then optimise): T-505, T-592, T-604, T-628,
  T-629, T-652, T-656, T-673, and any PGO retrain.

**Next, in order.** (`cavekit-tools.cjs next-task` proposes T-651; that is the owner's Atlas branch outside this repo:
follow this list.)
0. **Committed 2026-11-23 as `20376f76`, `075d5ce6`, `9ef48b26`, `e33a7278`, `35b2b681` and the commit after them** (unsigned, on main, not pushed: pushes are the owner's). What follows is what that commit holds and what is still unrun; the next commit is small (the Find step's fix proven, `run3`'s reading, Motherload's legs). The working tree of 2026-11-22 evening: Verified on the device: the lane's wait
   after a change of the page's as first written (`docs/rounds/t578-lane-2026-11-22/`), the sixteen video scripts
   (`docs/rounds/t578-2026-11-22/`, with `flash-video-flowplayer` and `flash-video-h264-mp4` reading earlier),
   `finger-run.py`'s `env:` header and `--clock`. **The review's fixes run on the device, 40 of 45**
   (`docs/rounds/review-2026-11-22/verify.log`, `verify/finger-report.md`), and three things came of it:
   (a) **`find-field-many` fails in the three shells**: past the count's stop the field is still not known (a step
   back from the field's match went to "end" again, a step forward to the top). The first fix read the focused
   field; the device said why that is empty (`verify2/find-diag.txt`, 2026-11-23: with the finder's match standing
   selected in the field the page has **no focused element at all**; the find bar has the keyboard). `findCount`
   now reads the fields' own selections when it stops short of the match (a bounded walk; the diagnosis line is
   out again; `verify3.sh` ran it, below);
   (b) **the look at 300 ms cost the loud video a fifth of its frames** (H.264 360 rows 15.6 and 17.5 shown a second
   where the lane without a look had 19.1 and 19.3: `docs/rounds/t578-lane-2026-11-22/look-300/`): the look's default
   is now 800 ms, later than a busy page's next change (the suite there has `-look300` and `-nolook` variants of the
   two loud clips; `verify2.sh` runs the three); (c) two one-off failures, Mojo `find-reopen` (the third Next searched
   nothing) and Enyo `flash-input-lock` (the last drag scrolled 25 px, 97 before): run again three times each by
   `verify2.sh`.
   **2026-11-23, what the night's runs said** (each has its README):
   - `verify2`, `verify3` (`docs/rounds/review-2026-11-22/README.md`, "The fixes on the device"): the look at 0.8 s
     costs nothing; the two one-off failures passed three times more; `find-field-many` passes with the count
     reading the fields' own selections; three new scripts for F-008 (`find-field-word`, `find-field-pick`,
     `find-field-done`): 44 of 45, and `find-field-word`'s last step was a defect (after a letter too many at a
     field's second match the word came back at its first). `verify4`, `verify5`: still so. The cause, read at last
     in the count's handler: it forgot the field whenever a word was not found. The field is kept now while the
     missed match's place stands (`findMiss`); **`verify6`: 21 of 21**, every find script passes in the three shells
     and the review's F-008 is answered.
   - The six games' round (`docs/rounds/t576-games-2026-11-22/README.md`): five games 12 of 12 in the three shells.
     **Motherload's script is rewritten** (x9, `docs/rounds/t576-scripts-2026-11-22/`: four pushes of 0.8 s in a
     window's measured five seconds; 12 of 12 in five runs: Mojo twice, Enyo, Mochi, the hardware keyboard) and is
     `tools/host/flash-games.json`'s now; its legs of the round again (`motherload.sh`): 12 of 12 in the three
     shells, on the software path and the hardware keyboard. The corpus: pass 65, fail 25, limit 21 of 111.
   - **The rate work's finding** (`docs/rounds/t576-count-2026-11-22/README.md`): the stock browser loses 13 % under
     taps too; our player draws 32 to 33 frames a second and 27 reached the screen with nothing touched (stock: 31);
     every frame the lane did not carry was one the daemon took before it had painted the one it held. **The pump
     now returns at the event that brings a frame** while the lane is open (`PumpReadyMainThread`'s
     `stopAtPluginFrame`; `run3.sh`, the A/B): nothing is lost late with nothing touched, half as much under input,
     and the screen gains 2 % and 5 to 6 %: 29 a second left alone, 22 under taps (stock 31 and 27). What is left:
     Then the day's three finds under a tap (`run9` to `run17`): **our own popover shim's click listener looked a
     property up on the click's target**, which on a plugin's element asks the player in waiting calls (150 to 250 ms
     of the main thread a tap; `jihadWebCompat.js` now calls `Element.prototype.closest` on the target); **the pen's
     click was the one pen event still sent with a wait** (engine patch 0131); and the lane's copy took 5.5 ms of
     CPU a megabyte (0130, NEON: 1.1 ms). **Nothing is lost late now, touched or not.** Enyo as played: Age of War
     17.6, Effing Meteors 13.2, Indestructo Copter 14.0, Desktop Tower Defense 22.8 to 23.0 (each over the stock
     browser's bar), Raft Wars 13.8 to 14.0 (bar 14.8). Tried and worse: the daemon's main thread in UX/APP while
     a lane is open (`JIHAD_LANE_CGROUP`, off).
     **What is left** (the count round's last section): three or four frames a second published and not shown, with
     and without a touch (the card's side: the adapter's blit, the system's composite, on the core beside the
     player's); a pen-up that still stands 46 ms at two taps of five; the player's own 10 % under a touch, which
     the stock browser has too. **A rule for any listener of ours that runs in a page**: never read a property of
     an event's target before knowing it is no plugin's element.
     The instruments are all in: `JIHAD_PLUGIN_COUNT_MS`, `JIHAD_TICK_LONG_MS` ("long tick", "long lane frame",
     "long pump", "long input"), `JIHAD_PUMP_EACH_PLUGIN_FRAME`, `JIHAD_STALL_SAMPLER` (with each sample's callers
     into libxul in `/tmp/jihad-stall-stacks.txt`), and `game-round.py --threads`' `counts.txt`.
   - **The device's queue now: empty.** The three shells have engine 0131 and the daemon of the tree. The games
     after the day's fixes: `docs/rounds/t576-games-2026-11-23/README.md` (**pass 71, fail 19, limit 21**; the rate
     like for like is played with no pictures; a stock minute of a drag game needs `JIHAD_GAME_QUERY=?fit=1`).
   - **The README** was brought up to date at the owner's word (2026-11-23): features, a new "In the works", known
     issues, and two toolbar pictures taken on https://riverstonerelay.org/ in the three shells, cropped to the
     toolbar: `toolbars.webp` and, each shell wearing a Persona of the project's own, `toolbars-themed.webp`
     (`docs/screenshots/toolbar-shots.sh` takes them, `toolbars.py` composes; the raw captures are not kept). What
     that cost to learn: `finger-run.py` gives a shell its profile back after a run, so a Persona worn by a run is
     gone after it (the themed frame is kept inside the run, `FINGER_KEEP_PNG=1`); a frame read from the framebuffer
     has no system bar; Mojo's own bar goes with a scroll, and its buttons float over whatever the page's foot holds.
   - palm-install's line in round logs named the device's id in part: `stock-bench.sh` masks it now and the kept
     logs were scrubbed; the commits before today still have it in history (the owner's call whether that matters).
   Tools changed and unrun in part:
   `game-round.py` (`--games`, `--actshots`, `["wait",s]`, `["key",name,ms]`, `["chain",...]`, `["key2",a,b,ms]`, a
   game's `grid`, the `CNT` and `SPAN` lines, the pins given back; and `EDGE` and `PCNT`
   lines with `<label>-<game>-counts.txt`: the daemon's `JIHAD_PLUGIN_COUNT_MS=250` logs the player's frames taken,
   carried by the lane and published every quarter second on the kernel's clock, and the tool lays them over every
   control and window), `fbstream -G WxH`, `uinput_kbd`'s `hold2`,
   `finger-run.py` keeping the daemon's log of a session that did not end, the two build scripts' patch loop.
1. **Flash T-576, by the owner's two answers of 2026-11-22** (asked when the round was read; the round is
   `docs/rounds/t576-games-2026-11-21b/`: pass 52, fail 38, limit 21; every window that did not react is a game's own
   state, no fault in any minute):
   - **The rates under the stock browser's bar: "work on it now"**, not a deferred row and not a limit. Raft Wars
     13.0 / 11.4 / 12.0 a second in the three shells against 16.4 (the bar 14.8), Age of War 14.8 / 12.8 / 13.2 against
     17.4, Effing Meteors 10.8 / 10.4 / 10.2 against 12.2, Paper Airplane and Indestructo Copter by their spacing.
     **Where it is, found 2026-11-22** (read `docs/rounds/t576-idle-2026-11-22/README.md` and
     `docs/rounds/t576-account-2026-11-22/README.md` first): **with nothing touched our games run as the stock
     browser's** (Raft Wars 18.9 a second against 19.4, Age of War 19.2-20.2 against 19.9; Age of War left alone 28-30
     against 26-29); **the loss is under a touch.** `game-round.py --threads` prints `CNT` after every window (the
     screen's flips and changes in the 5 s control with nothing touched and in the 5 s window under input) and `SPAN`
     (the player's draws, the frames the daemon took and the lane carried, over the same stretch). Age of War left
     alone, four taps a window where the game has nothing: taps on the page cost a quarter of the window's frames,
     taps on the system's own bar a seventh, clicks put to the daemon with no touch (`["click",x,y]`) a sixteenth;
     the player's thread keeps its share of a core (79-82 %) while the screen's flips fall. Nothing is lost between
     the player and the daemon (the daemon takes every draw).
     **Tried and not kept** (`docs/rounds/t576-pin-2026-11-22/README.md`, `t576-daemon-core-2026-11-22/`,
     `t576-pump-2026-11-22/`): the player's thread held to core 1 (a larger share, no more frames), the daemon's
     threads held to core 0 (nothing), the player at nice 0 (nothing: it is at nice 5 since 2026-11-07 by the daemon's
     own doing, the stock player at 0), the player's loop pumped when its next timer is due (far worse). No pin is
     shipped.
     **Next**: (0) read `docs/rounds/t576-count-2026-11-22/` when it has run (queued, see item 0): the stock
     browser's idle minutes under the sky's and the bar's taps, four runs, and ours with the daemon counting the
     player's frames in every control and window (`*-counts.txt`, its last line the means): **does the player draw
     fewer frames under a touch, or draw them and they do not reach the screen?** Fewer taken: the loss is in the
     player's process (what a touch gives it to do, or its core). As many taken and fewer flips: it is after the
     daemon (the lane's copy, the card, the window server).
     (1) more stock minutes of the idle game (its loss under the same taps rests on three windows: 5 %), which that
     round has; (2) the daemon's own work on a click timed in its log (`BrowserPageGoanna::pump`, PM_CLICK: the hit test that
     flushes layout, the activation, the synthesised events) and a drag's moves (`a press of N ms: M moves from the
     card ... sent on` is already there); (3) the card's side: a tap the card takes and does not pass on; (4) in the
     plugin process `PluginInstanceChild::JihadDrainPen` hands the player every queued pen move one by one: a run
     of moves could be handed over as its last. The three shells differ by 10-15 % on the same engine under input.
     **A trap found on the way**: `game-round.py`'s `JIHAD_PIN`/`JIHAD_ISOLATE` put every thread's core mask "back"
     from a reading taken while core 1 was unplugged, and held the whole device to core 0 (Age of War at 4 a second);
     fixed (both cores are given back at the end, whatever was read). If numbers ever collapse like that:
     `/tmp/pin 3 <pid>` for every pid.
   - **The minutes a scripted play cannot hold "reacted throughout" in: "keep scripting"**, not a recorded limit.
     **All six react in all 12 windows in Enyo at the real pace** (`docs/rounds/t576-scripts-2026-11-22/`: `x4`, `x5`,
     `x7`; `x1..x6` are explorations with `--actshots`, a picture after every action; `<label>-games.json` is the
     script tried, `<label>.json` the result), and the scripts are in `flash-games.json` with a note each: Alien
     Hominid (GO tapped first in every window), Desktop Tower Defense (24 towers on distinct squares along the lane),
     Happy Wheels (the level restarted every second window), Red Ball 4 (a jump and the way at once: `key2`, on a
     hardware keyboard `uinput_kbd`'s `hold2`), Wonderputt (taps at the hole, the reaction's pictures in 64 x 48 cells:
     the game's `grid`, `fbstream -G`), Motherload (the tank is dry 50 s into any game, so its end is part of the
     minute: dialog-dismiss, Continue and a dig at once, two seconds, NEW GAME, a dig).
     **The round** `docs/rounds/t576-games-2026-11-22/` (`run.sh`: the six on the software path, the four keys games
     on the hardware keyboard in the three shells, the six in the three shells with sheets; every other game's entry
     copied from `t576-games-2026-11-21b`; `report.md` at its end) was started late on 2026-11-22: **read its sheets
     first** (`<shell>-<game>-windows.jpg`), then its report, write its README, and bring `cavekit-flash.md` R6's notes
     and the build site's T-576 row up to date.
2. **Flash T-578: DONE 2026-11-24** (`docs/rounds/t578-2026-11-23/README.md`, nine sections: the bars on five stock
   runs, VP6-alpha's two speeds a reading past the clip's end, three real pages, the first clip after a restart at
   14.5 to 17.8 a second, the blocker's update). **Start at T-580**, then T-579, T-581..T-584. The record before it,
   2026-11-22 (`docs/rounds/t578-lane-2026-11-22/`, `docs/rounds/t578-2026-11-22/`): **the
   dropped frames of R8's table were the test page's own changes**, not the codec: on a page that stands still
   (`jihad-flash-instr.html?quiet=1`) H.264 and Spark show 22 to 23.5 of their 24 frames a second and drop 0 to 10 of
   480. The plugin lane now opens again at once after a change of the page's (it waited half a second); the sixteen
   `flash-video-*` scripts in the three shells on that daemon: every clip to its end, the dropped frames about half
   the old table's, 46 of 48 runs pass and the two failures were the scripts' (a reading that ended at a short
   clip's last second). Left then (all but the first closed since): about one frame a change of the page's (the stock browser pays none: an
   optimisation); one Enyo session whose card took 80 s to load (nothing kept; the runner keeps the daemon's log of
   such a session now); the first clip after a restart of the device; two real pages; five stock runs for the bars.
   Then **T-580** (its `flash-life-cycles-*` scripts open a new card with `card-open`; never run to their end), then
   **T-579, T-581..T-584**.
3. **Eaglercraft T-666..T-671**, as far as they go without T-673.
4. **T-655** (a daemon segfault on Etsy's search, once in six loads), **T-605/T-606** (verify-frame correctness on
   desktop Wikipedia), **T-594/T-611** (hardware H.264).
5. **Enyo's launch error**, "Unexpected end of input, index.html:0" at every launch. Read on the host 2026-11-20:
   `setuplogging.js` reads the app's `framework_config.json` by `palmGetResource(path, "const json")` with no try, and
   `app/` has none (an empty answer parsed is V8's error); `xhr.js` logs the failed sync request. On the device: the
   launch log beside a stock Enyo app's, then with an `app/framework_config.json` of `{}`, before any change is kept.
   **2026-11-27 21:07** (`docs/rounds/enyo-launch-2026-11-27/run.log`): the error at Jihad's launch, none of the
   calculator's own; with the `{}` file it stayed, but no LunaSysMgr restart came between (a "const json" resource the
   web app manager keeps). `run2.sh` (after T-703's job) puts the file, restarts LunaSysMgr, launches twice, and keeps
   the file only if the error has gone: then `app/framework_config.json` joins the tree.
6. **Reviews:** after the next milestone, ck:inspector on Fable (its usage limit resets at 06:00 New York; an agent cut
   off by it cannot be resumed, relaunch it with the same brief), or Codex (`codex exec -s read-only -C <repo>
   --skip-git-repo-check -o review.md "$(cat PROMPT.md)" < /dev/null`). The review of 2026-11-21 night
   (`docs/rounds/review-2026-11-21b/`: Find's step from a field, the lane's beat, engine 0128, the games tools) is
   closed, its nine findings fixed and run on the device. The Find rework, engine 0129 and the lane's wait were
   reviewed on 2026-11-22 (`docs/rounds/review-2026-11-22/`), the code of 2026-11-23 and 2026-11-24 on 2026-11-24
   (`docs/rounds/review-2026-11-24/`: its fixes built, not yet on the device). Not yet reviewed: T-679 after its own
   review's fixes, the sound reader (`tools/host/sound-read.py`, `hwinput record … FILE`), the Mochi address-field fix.
7. **T-679's known limit**: the suggestions list is bounded by the engine's view (innerWidth/innerHeight), not by the
   zoomed visible region.
8. **The owner's new kit of 2026-11-23, `context/kits/cavekit-login-autofill.md`** ("new kit: password autofill, with
   suggestions in the address bar by the certificate for saving after logging in, like a desktop browser"): T-680 to
   T-686 (build site, Tier 99), nothing built. Three answers the same day: the offer by the padlock **replaces** the
   modal question at the submission (`jihadLogins.js` `_onSubmit`'s `confirmEx`); several saved logins: the one used
   last is filled, the others listed under the username field (T-679's list); the offer stays until answered or the
   site is left. What the card may be told is that an offer stands and its kind, never a username or a password (the
   variant's Luna channel is a public bus). Start at T-680 (the daemon's half), then T-681 and the three sheets.
9. **The owner's second kit of 2026-11-23, `context/kits/cavekit-image-menu.md`** ("new kit: hold on an image to copy,
   or set desktop background, in a way that works with webos and webos CE and luneos"): T-687 to T-694 (Tier 100),
   nothing built. The owner's answers: Copy Image, Copy Image Address and Copy To Photos, beside Set Wallpaper, in
   each interface's own menu "with per variant themeing"; webOS 3.0.5 and LuneOS: **"Wait for real devices"** (T-694
   is blocked on them: pause and ask). Read in the source that day: the daemon's `asyncCmdSaveImageAtPoint` and
   `asyncCmdGetImageInfoAtPoint` are empty stubs, so Enyo's three stock entries do nothing; Mochi fetches the address
   again through the download manager (no cookies); Mojo has Copy Image URL only. Start at T-687.
10. **The owner's third kit of 2026-11-23, `context/kits/cavekit-youtube-acceleration.md`** ("new kit: youtube
   acceleration"): hardware H.264 decoding in the engine's own media pipeline with software as the fallback by
   itself (R1), YouTube at **480p under 5 % of its frames dropped** (R2, the owner's bar), its pages faster by
   levers each measured (R3: T-592 is no longer deferred, the owner asked for "the pages themselves"), one table
   (R4). The owner did not choose a watch page of the browser's own. T-594 and T-611 (item 4) are its first rows
   and name it now; then T-695 to T-698 (Tier 101). Six open criteria of `cavekit-device-headroom.md` moved into it.

**Traps of 2026-11-22:**
- **A thread's core mask read while core 1 is unplugged says "core 0"** (`sched_getaffinity` leaves out cores that
  are off, and core 1 goes off whenever the device idles). Never save masks to put back; give both cores back. A pin
  to a core that is off is refused, and one that held is dropped when the core goes.
- **The ARM and desktop engine builds apply `build/desktop/patches/*.patch` to the tree they are given.** On the
  branch that already holds the queue a patch that only adds lines applied a second time (0129's block stood twice in
  `EventStateManager.cpp` after a build). The loops now ask first whether a patch comes off cleanly; after any engine
  build, `git -C third_party/uxp status --short` must show only what was meant.
- **`pcsample`'s hottest address is not a cost.** For a running thread `/proc` gives the place of its last entry into
  the kernel, so a system call made often (`clock_gettime`) is over-counted. Sum its lines by library. And the
  player's own readout in the daemon's log (`palm draw`, `per draw`, `the loop`) says where its thread's time goes.
- **An engine experiment is not on the device after it is "not kept" until the committed tree is built and pushed
  again**: say which build the device runs in the round's README.
- **A long hold on a movie is the shell's** (its own bar comes up over the card): a game is played with taps, drags
  and keys.
- **`--winshots` changes a game with waves.** Desktop Tower Defense read p90 119 ms with a picture after each window
  and 56-58 without: the pictures shift when the script's taps fall. Rates are read without them; pictures are for
  what the game did.
- **A script that fails a rate check may be reading after its clip.** `finger-run.py --clock` prints the second each
  step began; Flowplayer's 14 s clip had ended before its second reading.
- **The suite's daemon writes `daemon-gpu.log`, begun afresh by every script**; `game-round.py`'s job daemon writes
  `daemon.log`. `docs/rounds/t578-lane-2026-11-22/lane.sh` reads the first, `game-round.py`'s `LANE` line both.
- **A game whose file loads late is never started** (Bubble Tanks 2 on "Click to Play" for its minute, 0 of 12): the
  start's taps go by the clock after the first screen. Look at the sheet; play it again.
- A game's hardware-keyboard minute can need its own script (`flash-games.json` `hw`): a key held is not a push of
  the system keyboard's joystick.

**Traps of 2026-11-21** (each cost hours):
- **A Flash run is its pictures.** A minute's rate, memory and "reacted" describe whatever the game did. QWOP's
  "leak" was two different games from the same keys (the runner falling and restarting, or kneeling), and a preloaded
  instrument only moved the timing: a mechanism was built on the numbers, an engine patch shipped and withdrawn
  (`docs/rounds/t576-qwop-2026-11-21b/`). `game-round.py --winshots`, then `game-sheets.py DIR --prune`, and look first.
  Before writing a fix, make the one run that can only come out one way if the cause is right (`?nosel=1` for 0128).
- **The player's own draws a second are not shown frames** (`DRAWS`): a draw with nothing new is a draw.
- **The stock browser's minute of a game it cannot drive is a menu at a high rate.** It pans on a drag (use
  `JIHAD_GAME_QUERY="?fit=1"`), cannot raise the keyboard, and shows a sponsor's video on Red Ball 4's title.
- **A device script that kills by a pattern its own command line holds kills itself** (`/tmp/dev-sh.*`): exclude `$$`
  and its children, or kill by number.
- **The engine's cache serves an old test page**: bump a query (`&v=2`) in the test's address when its page changes.
- **`initctl start jihad` beside Enyo's hand daemon makes two**: `game-round.py`'s `device_ready` starts jobs only
  where `/tmp` has lost its frame reader.
- The view with the system keyboard up is 768 wide and 651 (Enyo), 655 (Mochi), 705 (Mojo) high.

**Traps of the week** (the dated sections below have the evidence):
- **An evening of LunaSysMgr restarts slows the device** to a third in every shell; nothing at rest shows it. Reboot:
  a dev-sh script with `nohup sh -c "sleep 3; reboot" &` (a plain background job dies with the session), then
  `close-usb-alert.sh`, `start jihad`, `start jihad-mochi`, `start jihad-mojo`. A reboot wipes `/tmp`: `/tmp/finger`
  comes back with `close-usb-alert.sh`, `/tmp/fbstream` with the next `finger-run.py`. Measure an Enyo control before
  believing a regression.
- **On CE both LunaSysMgr instances run as `LunaSysMgr -s`.** The window server's comm is `LunaSysMgr`, the web app
  manager's (it holds every card) is `WebAppMgr`.
- **`daemon-stop.sh` deletes `/media/internal/jihad-stream`** and everything a tool keeps there: pull first.
- **The stock bench app exists only during a stock round** (`tools/device/finger/flash/stock-bench.sh up` / `down`).
- **A Mojo card is painted in software unless its CSS gives the plugin a layer** (`translate3d`), and nothing
  `position: fixed` may stand over that layer: a fixed element there starved the device during a Flash video.
- **The engine's cache serves an old copy of a changed test page:** give the page a query of its own.
- **A sandboxed document may not touch `document.cookie`:** a test page's script must guard it.
- **The TouchPad can leave USB after a long run of games on USB power** (2026-11-21, during a soak; back rebooted an
  hour later): it needs a person at it.
- **Claude Code may end a long background host shell when the host is low on memory** (a games round was cut at 9 of
  37 Mojo games): a round's results merge per game, so rerun the missing ones with `--only`, when the owner says so.

**Standing rules (the owner's).**
- **Device:**
  - one novacom session at a time;
  - heavy device tests detached (`run_in_background`), never a long foreground session;
  - `tools/device/close-usb-alert.sh` after any USB drop or restart, and as the last device step of every turn;
  - never write cpufreq's `scaling_governor`; never kill sensord.
- **Product:** the Relay is never a default; No Persona by default.
- **Testing:**
  - verify frames by eye;
  - no finger test is the owner's: the agent's tools run them all;
  - finish, then optimise.
- **Commits and pushes:**
  - commits unsigned, on main (the engine on its branch);
  - never commit a gitlink;
  - pushes are the owner's, Gitea only;
  - the repository holds no binaries (a round's kept frames are the exception, as every round has them).
- **Bookkeeping:**
  - after a build-site edit, run `python3 -I tools/host/cavekit-sync.py --write`;
  - after a kit edit, run `python3 -I tools/readme-progress.py`;
  - after a round, run `python3 -I tools/device/finger/finger-list.py --write`;
  - leave this section current when you stop.
- **Working with the owner:**
  - decisions that are the owner's go as multiple-choice questions;
  - no "say go" between tasks;
  - pause and ask before root commands on the host (the admin password only ever in the pkexec dialog);
  - never touch backup drives or `~/Downloads`; never print tokens;
  - stay in `~/eclipse-workspace`;
  - new subagents use model "fable".
- **Logging:** never log what a person types (F-163): not keys, not a search's text.

## 2026-11-21 — the Mojo shell's 13 % fixed; the games round re-read; soaks; the inspector's review

- **The Mojo shell's 13 %** (`docs/rounds/t576-trial-2026-11-20/README.md`): WebAppMgr painted the Mojo card in
  software and repainted the whole plugin at every frame (765 kpx in Piranha against Enyo's 205; its main thread up to
  98 % of a core). The adapter asks for the movie's rect; WebKit widened it because the Mojo card had no composited
  layer (Enyo's BasicWebView and the Mochi shell give the plugin a `translate3d` layer; their cards go through GLES).
  Fixed in `app-mojo/stylesheets/jihad-browser.css` (`5c7133ba`): the plugin on that layer, the screen lock's button
  and shield `absolute` (fixed, over the layer, they starved the device while a Flash video played), and later the
  error panel too. Bubble Tanks 2 27.8 frames a second in Mojo as in Enyo.
- **The games round re-read** that night (`docs/rounds/t576-games-2026-11-19/`, `rerun-2026-11-20.sh`): Mojo's two
  passes on the fix and the three fixed scripts (Age of War, Alien Hominid, Motherload) in every pass, Age of War's
  stock minute in play. Enyo 10 pass / 20 fail / 7 limit, Mochi 14/16/7, Mojo 12/18/7; Mojo 1.01 of Enyo's rate.
- **Soaks on 0126** (`docs/rounds/t576-soaks-2026-11-21/`): Effing Meteors and Robot Unicorn Attack hold rate and
  memory for 15 minutes (R6's two "others" met with Helicopter); Bubble Tanks 2 falls 14 %, Age of War's load grows;
  Hobo 2 was void (the device left USB), Red Ball 4 not run. QWOP's player stayed at 33-34 MB over 10 minutes
  (`docs/rounds/t576-qwop-2026-11-21/`; it grew 1.4 MB a minute on 0113).
- **The ck:inspector review on Fable** (`docs/rounds/review-2026-11-21/`): fourteen findings, thirteen fixed and proven
  on the device (48 runs in the three shells): engine 0127 (a plugin the scan could not judge is no longer made invalid
  in `pluginreg.dat` for good; the scanner reaped within its limit), Ctrl+F (a page keeps it in a field; a movie that
  holds the keys gets it), logins (a password change with no username field; sandboxed frames), Forget this site
  (cache, auth, HSTS, plugin data), the form data's expiry, the device tools' traps (HUP/PIPE, a lost run's masks, an
  orphaned player). The owner chose suggestions for the form history (T-679).

## 2026-11-20 (evening) — R1 on engine 0126: the stress held; the player's group stays

- **The stress** (`docs/rounds/headroom-2026-11-20/README.md`, `headroom-stress.sh` as on 2026-11-08): 107 of 107 USB
  probes, worst 1.7 s; the application manager under 1.2 s; the SCHED_FIFO witness 1 ms late at worst; Mochi's guard
  ended the player at t=127; YouTube kept playing (the CPUs 92 % busy after).
- **Two busy players in Mochi and Mojo** (`tools/device/finger/headroom-players.sh`, twice each way): the application
  manager's median 530-640 ms in UX/APP against 570-620 ms in REST/DAEMONS, the screenshot 1.7-2.6 s both, 320 of 320
  probes. The group gives the players 91 % of a core against 65 % and takes WebAppMgr's share from 58 % to 41 %.
  No starvation, so the group stays (kit R1's first criterion, the review's README).
- **WebAppMgr takes 41-58 % of a core with two game cards up**: the cards' own cost, a lead for the Mojo shell's 13 %.
- **Trap: on CE both LunaSysMgr instances run as `LunaSysMgr -s`.** The window server's comm is `LunaSysMgr`, the web
  app manager's is `WebAppMgr`; tell them apart by `/proc/PID/comm`. A script that looked for the one without `-s`
  found nothing and left two game cards running for 15 minutes.
- **Trap: an evening of LunaSysMgr restarts slows the device** to a third in every shell (some fifteen restarts in four
  hours; nothing at rest shows it). A reboot fixes it: a dev-sh script with `nohup sh -c "sleep 3; reboot" &` (a plain
  background job dies with the session), then `close-usb-alert.sh`, `start jihad`, `start jihad-mochi`, `start
  jihad-mojo`; `/tmp/fbstream` comes back with the next `finger-run.py`. Measure a control in Enyo before believing a
  regression (`docs/rounds/t576-trial-2026-11-20/README.md`).
- **The trial** was `docs/rounds/t576-trial-2026-11-20/run.sh`: Motherload 3 times with the kernel keyboard
  and 3 times without (`--seconds 20`), then `game-round.py enyo DIR --only age-of-war,alien-hominid,wonderputt --steps
  --winshots`, then Bubble Tanks 2 with `--threads` in Enyo and in Mojo (WebAppMgr's share in each shell).

## 2026-11-20 — T-576: the games round on engine 0126; game-round.py's review fixes

- **The round** (`docs/rounds/t576-games-2026-11-19/README.md`, `report.md`): the software path, the 16 keys games on
  the hardware keyboard in three shells, every game on the system keyboard in three shells (Mojo's last 28 after the
  host shell was ended, on the fixed `game-round.py`). Enyo 10 pass, 20 fail, 7 limit; Mochi 13/17/7; Mojo 10/20/7
  (5/25/7, 5/25/7, 3/27/7 on 2026-11-16); no faults. Mojo reads 0.87 of Enyo's rate, as on 2026-11-16 (0.89): a cost
  of the Mojo shell, not yet looked for. The keys games pass on the hardware
  keyboard (1.2-1.3 times their system-keyboard minute). The other games' rates read as on 2026-11-16: the new passes
  are R6's rule and the software-path bar, not a faster player. The gap that stands: the vector-heavy games against
  the stock browser (Raft Wars 7.2 against 25.0, Ragdoll Cannon 2, Paper Airplane, Indestructo Copter), the software
  path slower still in each.
- **Scripts, not the browser** (frames looked at): Age of War's minute ends on its instructions page in both rounds,
  Motherload's software-path minute never left the XGen splash, Alien Hominid dies within the minute ("PLAY AGAIN?").
- **`game-round.py`** (the Codex review's 1 and 2): the player is this shell's (`myplayers`: a plugin-container whose
  parent's command line holds `/<app id>/deviceroot/hl`); another shell's is named (`OTHERPLAYER`, `other_player` in
  the json), not killed. `JIHAD_ISOLATE` and `JIHAD_PIN` save every thread's mask first (`pin get PID`, new in
  `pin.c`) and put each back on the script's exit, the daemon's too.
- **Trap: Claude Code ends a background shell when the host runs low on memory** while the session waits (12:53: the
  round's host shell, not the device's work; the host had 2.8 GB free with other programs' 20 GB). The device is left
  mid-game: the card and its player up. Its note says to start the stopped command again only when the owner asks.

## 2026-11-19 (night) — T-576: the player's share of a core was webOS's CPU groups (engine 0126); the system keyboard's cost (READ FIRST)

- **The cause** (`docs/rounds/t576-threads-2026-11-19/README.md`): the kernel schedules by cgroup first
  (`CONFIG_FAIR_GROUP_SCHED`; `/etc/default/cpushareholder`: UX 7500 with UX/APP 10000 under it, REST 2500 with
  REST/DAEMONS 2200). Upstart's `*browserserver` rule puts the stock browser and its in-process player in UX/APP; our
  jobs match no rule and fall to REST/DAEMONS with some 270 other tasks, and every player forked from them with them.
  Nice moves a thread only inside its group, which is why renicing changed nothing. **Engine patch 0126**
  (`plugin-container.cpp`): a Flash player writes itself into `/dev/cpuacct/UX/APP/tasks` at its start
  (`$JIHAD_PLAYER_CGROUP` names another, `0`/`none` leaves it): preempted 290-310 → 100-165 a second, its share
  66-67 → 71-72 %, its draws up 5-14 %. The daemon stays in REST/DAEMONS (cavekit-device-headroom.md R1).
- **The system keyboard costs LunaSysMgr about 17 ms a shown frame** (1.5 % → 11 % of a core at 5.6 frames a second,
  the three shells alike) on core 1, where Palm pins LunaSysMgr's main thread; WebAppMgr is pinned to core 0. The stock
  browser cannot raise the keyboard over a movie, so its keys-game minute is mostly a game standing still. **The owner
  (2026-11-19):** a keys game's rate is read on a minute played from the emulated hardware keyboard
  (`JIHAD_KERNEL_KEYS=1`, `kernel-kbd.sh up`; label `<shell>-hw`), held to this browser's software path played the same
  way (label `soft`); the system keyboard's minute must still react in every window. R6 reworded; `game-report.py`
  judges it so.
- **The regression subset on 0126** (`docs/rounds/cgroup-2026-11-19/README.md`): 25 of 30, none the patch's. The
  `flash-life-cycles-*` scripts had never run: after `card-close` their `launch` sent a URL to a page gone with the card,
  and `fl_daemon_pid` asked upstart while a round runs a hand daemon. New step `card-open URL [SECS]`; `fl_daemon_pid`
  reads the hand daemon first. H.264 360 with the player moved back to REST/DAEMONS reads the same as in UX/APP (Mojo,
  four runs each): the drops are not the group.
- **Tools:** `cputop.c` (per-thread switches, voluntary and preempted, the core, the ten wakers, core 1's online share
  and the clock), `game-round.py` (`JIHAD_NO_PC`, `JIHAD_PLAYER_CGROUP`, `JIHAD_ISOLATE`, `JIHAD_PIN`,
  `JIHAD_KERNEL_KEYS`, `DRAWS`, flips), `video-round.py` (`--label`, `JIHAD_PLAYER_CGROUP` on this shell's player).
- **Traps:**
  - never put `&` in a command given to `run_in_background`: the job detaches, the tool reports it done, and the next
    device session overlaps it (two runs voided);
  - `finger-run.py --self` is not a lint: it runs the whole suite on the device (it ran two minutes beside an A/B and
    left twelve test pads in Enyo's profile: `suite/fixtures/pads.sh down enyo`). Lint is `--lint` alone;
  - `pgrep -n -f plugin-container` can be another shell's player: a player lingers 30 s after its last movie;
  - a process's CPU group, not its nice, decides its share against the system: compare `/proc/PID/cgroup` first;
  - `JIHAD_ISOLATE` cannot give the player a core: the system puts LunaSysMgr back on core 1 within a second.

## 2026-11-19 (evening) — Find on Page in each interface; the Codex review's fixes; Ctrl is 0x40 (READ FIRST)

**State:** commits `af3531de` (the Codex review of the guard and the logins: engine patch 0125, the macro budget) and
the Find on Page commit after it (unpushed, the owner's; the gitlink is the owner's to bump: `third_party/uxp` at
`734eeedac4` holds 0125). **The device runs engine 0125** (queue 0001-0125), the daemon and components of the find
commit (`make-device-bundle.sh`, then `push-engine-update.sh --daemon-only enyo mochi mojo`), the PDK adapters with
`findInPage(text, backwards)` (`push-adapter.sh enyo mochi mojo`), and the three shells' find files (`push-card-js.sh`).

**Done:**
- **cavekit-find-on-page.md: all 19 criteria met** (T-674..T-678 DONE). Eight `find-*` scripts and the two modifier
  scripts, 30 runs passing in the three shells: `docs/rounds/find-2026-11-19/README.md`, which lists what each
  interface had wrong (Enyo searched on Enter only, Mochi's buttons slid under the finger, Mojo never saw Enter, and
  more) and the Codex review's ten findings with what was done.
- **The answer carries no text.** `find-result` is `{index,total,more,wrapped}` on the notification channel (a public
  bus: any app may subscribe), and the daemon logs a search's length, never its text (F-163). A card takes an answer
  while it is in front with one of its searches out; the daemon answers in order.
- **Ctrl is the mask 0x40** (Ctrl+F, G, H, both Ctrl keys). Since T-658 the daemon read 0x40 as Alt: every Ctrl+letter
  reached pages as Alt+letter. 0x20 is the window server's own Ctrl+V; Alt sets no bit. `cavekit-input-bridging.md` R2
  was corrected; `keyboard-modifiers` reads it.
- **Review fixes (`af3531de`)**: 30 runs passing, `docs/rounds/review-2026-11-19`.
- **finger:** `fl_vkb` (the system keyboard on the screen) beside `fl_kb` (a field focused); the `kernel-kbd` fixture
  ends a keyboard a failed teardown left; `finger-list.py` takes a script the whole-suite round lacks from its newest
  run in a round of its own (no merge run needed for a new kit's scripts).

**Traps (new):**
- A `kernel-kbd` teardown that fails leaves "Jihad Test Keyboard" attached (`/proc/bus/input/devices`, process
  `uinput_kbd`): the system keyboard then stays down for every later script, and its taps fall on the page. The fixture
  now ends it; if a run's keyboard checks go strange, look there first.
- Mojo: Enter in a text field becomes a Tab unless the field takes Enter (`requiresEnterKey`); key 17 (Ctrl) is the
  phones' Sym key, and its release over a focused field opens the accent picker.
- Enyo's web view keeps the px height it measured at its start; a bar shown without a window resize is painted over.
- Mojo's `Mojo.Log.error` reaches the syslog; Enyo's `console.error` did not, here.
- An inline count that grows moves the buttons after it: a tap aimed at Next lands on Prev (Mochi, then Mojo).

**Next, in order:**
1. ~~The Tablet UA scoreboard rerun~~ done: `docs/rounds/tablet-ua-2026-11-19/README.md`.
2. The ck:inspector review when Fable is back (2026-11-21), or Codex: the site-data and freeze work and the guard's
   thread (the review of 2026-11-19 covered the guard, logins and find).
3. Every Enyo launch logs "Uncaught SyntaxError: Unexpected end of input, index.html:0" beside an XHR NETWORK_ERR in
   `BrowserApp.create`; the card works. The app makes no XHR of its own there, and `app/` has no `resources/` (nor had
   isis-browser): most likely Enyo's `$L` asking for a locale's strings file that is not there. Unverified; read it.
4. Flash's remaining R9/R10 and the real sites; Eaglercraft waits for T-673 (deferred).

## 2026-11-19 — Eaglercraft 1.8.8 past four engine defects; the Tablet UA; the CPU count (READ FIRST)

**State:** commits up to engine 0123 (unpushed, the owner's; the gitlink is the owner's to bump). **The device runs
engine 0123** (queue 0001-0123, engine branch head `ebde0b162a`, PGO use build) and the daemon of `035f6d12`.

**The owner, 2026-11-19 (memory `jihad-owner-decisions-2026-11-19`):** "Tablet" in the UA everywhere (`...; TouchPad;
Tablet)`, Firefox's tablet token); `dom.max_script_run_time` stays 60 s.

**Done (each a script, `docs/rounds/t666-2026-11-18/README.md` has the readings):**
- **0121** `TryPreserveWrapper` for non-nsISupports DOM classes: WebGL objects, AudioParam, ... are WeakMap/WeakSet keys
  (`weakmap-dom-keys`, three shells). EaglercraftX stopped at its Launch on "cannot use the given object as a weak map key".
- **0122** ANGLE's preprocessor: UXP Issue #2978 (2026-03) had stopped EVERY function-like macro in WebGL shaders from
  expanding (`replacements->size() == 0 ||`, always true). Restored, argument nesting bounded at 256 (`webgl-macro`, three
  shells). An upstream defect: worth telling Pale Moon (the owner's call).
- **0123** `js::GetCPUCount` counts configured cores: the TouchPad parks core 1 when idle, the engine counted 1 CPU, and
  Ion then refused every script over 2000 bytecodes / 256 locals ("too large", no off-thread compilation). Benchmark
  `docs/rounds/cpucount-2026-11-19/{before,after}` (3 runs each, lowpower-bench.sh).
- **Tablet UA** (`30f3d77f`): the client shows its "Mobile Browser Detected" panel; Launch is tapped.
- **finger:** `wait rect-ok SEL BOUND` / `wait dialogs-ok SECS` tap OK on every card dialog meanwhile (the slow-script
  dialog comes 1-3 times in the extraction and every minute in the game's start); a script's device limit is the sum of
  its steps' own bounds; `fl_type` types ':' (symbols layer).
- **Trace mode** (`035f6d12`): a slow-script prompt writes the running JS stack to the daemon's log (libxul's
  DumpJSStack). It showed the game's start to be Minecraft's block-state tables (TeaVM HashMap.get), slow, not stuck.
- On 0122, 20 minutes past Launch with Continue tapped: the Mojang screen by 10 min, "Created: 1024x512 textures-atlas"
  at ~20 min, no title screen yet.

**Traps:** the 2026-11-18 (evening) section's still hold (Fable's limit until 2026-11-21; `launch` is not the address
bar). Page console messages do not reach the daemon's log (the bridge is chrome-only): a probe that hooks `console.*` and
`onerror` at the load's start and is read later does (`zz-eagler-console`'s first probe). Eaglercraft's pictures carry
Mojang's art: they stay in `~/.cache/jihad-eaglercraft/rounds/`.

**Later the same day:** 0123 kept on the bench (`docs/rounds/cpucount-2026-11-19`: Wikipedia's load -25 %, its pan +24 %,
memory within 2 %). On 0123 EaglercraftX reached its atlas at 15-20 min and, untraced, **hung the GPU twice** (kgsl
postmortem, the ring never idle; every card and the system UI stuck; LunaSysMgr's restart not enough; **the device was
rebooted twice**, battery 100 %). TeaVM's Java longs are BigInts, and UXP's BigInt is ~60x its numbers
(`jihad-bigint-bench.html`). **The owner: "GPU hang now, speed later"**: T-672 (the hang) now, T-673 (BigInt) DEFERRED.

**T-672 DONE (later still):** not one GL call: memory. The daemon at 621 MB with MemFree 30-40 MB hung the GPU's driver
(a third hang, a third reboot). Engine patch **0124** (`jihad_js_stop_scripts`) and a thread of the memory guard's own
(past half the RAM with MemFree under 64 MB: the running script stopped, the page shed to about:stopped);
`memory-guard-task` passes in the three shells, `eagler-guard-188` on Enyo; `expect gpu-calm` is the check. about:stopped
now shows the address and "Try it again" (it read `location.search`). `docs/rounds/t672-2026-11-19/README.md`.
**The device runs engine 0124** (queue 0001-0124, branch head `36f4d3558e`) and the daemon built from `b77e271a`.

**Next, in order (replacing the list below):**
1. The ck:inspector review when Fable is back (2026-11-21): the site-data and freeze work, and now the guard's thread.
2. Flash's remaining R9/R10 (the 10-minute player, "games heard again", twenty cycles, crashes, two cards) and the real
   sites; the Tablet UA's effect on sites (the scoreboard's sites, a round).
3. Eaglercraft waits for T-673 (deferred): R2-R6 stay open with the readings in `docs/rounds/t666-2026-11-18`.

**The list as it stood before T-672 closed:**
1. T-672: the GL call that hangs the GPU. A WebGL trace (every call and the client's console, beaconed to a logger on the
   host, :8098; `tools/host/webgl-trace/`: `python3 -I beacon-log.py LOG` then the probe its gltrace.js names) runs 45 min; on a
   hang, reboot (`reboot` from a dev-sh script; novacom is back in ~70 s), close the USB alert, start the three jobs.
   Then a synthetic page that hangs it, and the engine's guard.
2. The ck:inspector review when Fable is back (2026-11-21). 3. Flash's remaining R9/R10 and the real sites.

## 2026-11-18 (evening) — site data done; "Adobe Flash is off"; Eaglercraft's first load and "webgl"

**State:** commits `dd02867e` and the engine's 0120 after it (unpushed, the owner's). **The device runs engine 0120**
(queue 0001-0120, engine branch head `1c5e46a716`, PGO use build; `"webgl"` is the alias of `"experimental-webgl"`), the
daemon with the clipboard fix and the bundle's chrome of these commits (`make-device-bundle.sh`, `push-engine-update.sh
enyo mochi mojo`, then `--daemon-only`). The gitlink is the owner's to bump (check-engine-pins.sh says so and nothing
else). Eaglercraft's kept pictures go to `~/.cache/jihad-eaglercraft/rounds/` (`docs/rounds/.gitignore`).

**Done:**
- **cavekit-site-data.md: all 26 criteria met** (T-661..T-664 DONE), each a script passing in the three shells
  (`docs/rounds/finger-2026-11-17`). Found and fixed: Copy username/password reached no clipboard (the engine's clipboard
  helper kept the text in the daemon; it now writes `/var/tmp/webkit-clipboard`, which every card's Paste reads); the
  databases' Clear re-read before the quota manager had cleared.
- **cavekit-flash.md:** R9 sound closing with the movie and sound behind another app; R10 hostile libraries, background
  card, the Flash switch. With Flash off the movie's place was an empty box (the toolkit binds no placeholder for
  `:-moz-handler-disabled`): `packaging/prefsui/flashoff/` says "Adobe Flash is off" (also for a site set to Block).
  Its second line draws the "t" of "this" broken at the same spot in two shells: the engine's text, to look at.
- **Eaglercraft (T-666, first round `docs/rounds/t666-2026-11-18`):** 1.8.8 reaches "Extracting Assets…" and, in Mojo,
  "press any key to enable sound" in 180 s; then the slow-script dialog (a script over `dom.max_script_run_time` 60 s)
  in Mochi and Mojo, and in Enyo the client's alert that WebGL is "experimental". Cause of the alert:
  `getContext("webgl")` answered null in this engine whatever the attributes (`jihad-webgl-attrs.html`,
  `eagler-webgl-attrs`): the name was compiled in only with `MOZ_WEBGL_CONFORMANT`. Patch 0120, on the device:
  `eagler-webgl-attrs` passes in the three shells (`docs/rounds/t666-2026-11-18/README.md`).

**Traps met:**
- The Fable model's limit was reached (resets 2026-11-21): the ck:inspector review of the site-data and freeze work
  stopped at its start; resume it then (the agent's brief is in this session's history: the two pieces of work, the
  questions on privileged reach, passwords at rest, Forget's scope, freeze/thaw).
- `launch` opens a page through the inject channel, not the address bar; `chrome address` + `type-keys` is the address
  bar. A tap on the address field while it still has focus (its clear button showing, just after Enter) places the
  caret: wait for `expect keyboard down`.
- An Enyo tap once reached a button without a click (Copy username); a rerun passed. Watch for it.

**Next, in order:**
1. `eagler-load-188` again on engine 0120: answer the slow-script dialog (a person presses OK: Continue) or measure what runs past 60 s;
   the "press any key" screen wants a key (the system keyboard) or a tap; then the title screen's reference picture
   (in `~/.cache/jihad-flash/refs` style, host cache only: Mojang's art), menus by touch; 1.12.2 and 1.5.2.
2. The ck:inspector review when Fable is back (2026-11-21).
3. Flash: R9's 10-minute player and "games heard again", R10's twenty cycles, crashes, two cards; the real sites.

## 2026-11-18 (later) — the owner's three new kits; a card behind is frozen

The owner, 2026-11-18: **"new kit: ensure about:data works (all variants)"**, **"new kit: ensure about:logins works
(all variants)"**, **"new kit: eaglercraft support"**. Kits `cavekit-site-data.md` (R1-R4) and `cavekit-eaglercraft.md`
(R1-R7); build-site Tier 97, T-661..T-671.

**State of the device:** the three shells on engine 0119 (queue 0001-0119 exact, engine branch head `909edf2698`), the
daemon and adapter of commit 353baa3c (the adapter's `cardActivated`), the shells' JS of that commit pushed by
`push-card-js.sh`; servers on 8097 (corpus), 8077 (test pages), 8099 (Eaglercraft's cache, `python3 -m http.server
8099 --bind 192.168.1.245` in `~/.cache/jihad-eaglercraft`); the second-origin fixture starts and stops :8079 itself.
Commits from `965aab42` on are unpushed (the owner's).

**Done:**
- **Saved logins (T-661):** the password manager is NOT connected in this embedding (its content half needs a frame
  message manager); `render/goanna/components/jihadLogins.js` saves and fills through `nsILoginManager` itself, asking
  the card AT SUBMIT TIME (see the traps). Form history is written there too (about:data's second pane).
- **about:logins, about:data (T-662/T-663):** chrome pages in the prefs package (`logins.*`, `data.*`, `sitedata.css`),
  registered in `jihadAboutPreferences.js`; Settings' Passwords and Cookies groups link them. localStorage is read from
  `webappsstore.sqlite` (UXP keeps it outside the quota manager) and cleared by `browser:purge-domain-data`.
- **Suite:** `site-logins-{save,refuse-update,switches,page,frame,persist,master}`, `site-data-{page,reach}`; fixtures
  `site-data-clean` (logins, form history, permissions set aside per run and put back), `key-store-clean` (key4.db),
  `second-origin` (:8079). The master password is set by a trace-mode test hook (`jihad.test.masterPassword`).
- **A card behind another app is frozen (T-580, cavekit-flash.md R10):** isis froze only a second card of the same
  process; a card behind another app kept painting and the boost never followed it. The adapter's new scriptable
  `cardActivated(bool)`, called by the three shells, freezes and thaws through the contract's own freeze/thaw.
  `flash-background-card` passes on Enyo (no frames behind, boost released and retaken, a tap within 2 s).
- **Eaglercraft T-665 done** (R1 ticked): `tools/host/eaglercraft/`, `docs/rounds/t665-2026-11-18/README.md`.

**Traps met today:**
- **`Services.prompt` hangs** (nsPrompter.js opens a chrome window this embedding has not): a component asks the card
  through `Cc["@mozilla.org/prompter;1"].getService(Ci.nsIPromptFactory).getPrompt(null, Ci.nsIPrompt)`.
- **A card dialog sent while the page navigates is lost:** Mochi's card never takes it up (the daemon waits 60 s with its
  main thread blocked), Mojo's answers Cancel at once, and a dialog that shows late swallows every later tap ("no
  clickAt"). Ask before the navigation (earlyformsubmit is synchronous, like a page's confirm()).
- **A JS component pushed is not loaded** until `<app>/cache/startupCache*` is cleared (push-engine-update.sh does it
  now) and a full push does not reliably replace the daemon (`--daemon-only` after it).
- **The compat probe ran once per page** loaded in the same window (the window is the same object): `_tops` is one
  entry per window now, and `fl_probe` empties the pref once answered. A probe that clicks a submit button blocks while
  a dialog is up: scripts fill by probe and submit with `tap go`.
- **about: addresses have no `location.search`/`hash`**: read the whole `location.href`; a `#pane` change is no load
  (the card reports no load done and keeps the last scroll): use `?pane=`.

**Next, in order:**
1. Read the batch `finger-2026-11-17` round (the nine site scripts and five Flash R9/R10 scripts in three shells), fix,
   tick cavekit-site-data.md and cavekit-flash.md R9/R10, commit the round.
2. ck:inspector (model fable) on the site-data and freeze work.
3. T-666: each Eaglercraft client from :8099 in each shell (title screen, menus); then T-667..T-671.
4. The real Flash sites (`site-*`, `site-report.py`), `flash-life-cycles-*`, `flash-app-music-10min`; then the
   2026-11-18 section's list below (H.264 drops, T-576, T-578's rest).

## 2026-11-18 — Flash video rerun on the pinned build; the table against the stock browser

**State of the device:** the three shells on engine 0117 (queue 0001-0117 exact, head `75b7118913`) and the daemon of commit
7af318c3; charged (its battery died on 2026-11-17 mid-round: on the host's USB it gains little under a round's load,
`batt.sh`'s query is `luna-send palm://com.palm.power/com/palm/power/batteryStatusQuery` with a `batteryStatus` match
added first); USB alert closed; servers on 8097 and 8077. Commits from `965aab42` on are unpushed (the owner's).

**Done since the section below:** ck:inspector's review of the video batch applied (the stall's proof, each run's own
day in FINGER-TESTS.md, the dropped-frames bound, the decoder check, the subscriber check); every `flash-video-*`
script rerun in the three shells on the pinned build; `docs/rounds/t578-2026-11-17/README.md` rewritten with the stock
browser's dropped frames beside the shells'. R8: the table and the slow download ticked.

**Next, in order:**
1. (T-660 is closed: the paused picture "flipping between two frames" was one frame by two paths, 2 levels of 255
   apart; look at the pixels before believing two hashes. `expect region-near` is the comparison for a movie's rect.)
2. **H.264 drops frames here and none in the stock browser, and a card's first H.264 clip starts late** (the
   round's README has the readings and three causes ruled out by measurement on 2026-11-18: the test page's reports,
   the daemon's loop not woken for a waiting call, the plugin's glib loop being polled). Next to look at: the draw
   event's cost at video size and the decoder threads' share of the cores (`game-round.py --threads`' tools work on
   any plugin page). The child's readout now has `waits on the parent` (engine 0117): a movie that calls its page pays
   20 to 40 ms a call here, queued behind the daemon's paint; games make none while they play.
3. (T-659 done: engine patch 0116; test switch `JIHAD_GPU_TEST_PBUFFER_FAIL_AFTER=0` with `tools/device/t502/gpu-spike-start.sh`.)
4. T-576's open question (the player's share of a core). Pinning gave nothing (2026-11-18, Enyo, content rate
   unpinned / player on cpu1 and daemon on cpu0 / the reverse): Achievement Unlocked 12.8 / 12.4 / 11.2, Effing
   Meteors 9.4 / 6.8 / 8.2, Hobo 2 7.0 / 6.4 / 5.8. (The `pinned` line was not kept in the round's output: `pin` ran
   under `--threads`, its answer was not read back.) Left: the context switches per thread, the sync messages a frame.
5. T-578's rest: two real pages; the audio over a clip's whole length; five stock runs for the bars; the first H.264
   clip after a restart.

## 2026-11-17 (later) — Flash video (T-578): the scripts, the decoder's dead boot, two wrong turns undone (READ FIRST)

**State of the device:** the three shells on engine 0115 (queue 0001-0115 exact, engine branch head `abfe97ca13`) and
the daemon of this section's commit; restarted today (the hardware decoder, below); USB alert closed; corpus server on
8097, test pages on 8077. Commits from `965aab42` on are unpushed (the owner's).

**Done:** `docs/rounds/t578-2026-11-17/README.md` is the round: the dropped frames' table, the stock browser's three
runs, what the bars are. Sixteen `flash-video-*` scripts in the suite (each codec and size to its end by the player's
own `NetStream.Play.Stop`, pause/resume/seek, a throttled and stalled download, Flowplayer, MediaElement); in
`docs/rounds/finger-2026-11-17` all pass in the three shells but Mojo's VP6-alpha rate (9.4/s under 9.8) and Mochi's
`flash-video-controls` in two runs of four (the paused picture reads differently some seconds into the pause; cause not
found, look at the kept frame of a failing run first). That round's report carries the runs of 2026-11-16 for every
script not rerun (`carried_from`), so `finger-list.py` keeps its ticks.

**Traps met today, each cost hours:**
- **H.264 blank everywhere = the device, not Flash.** `dmesg | grep "arena is not initialized"`: the kernel's hardware
  decoder had no memory on a boot five days old (`lastboot=panic`); the stock browser and the system's video player
  were blank too. A restart cures it. `expect decoder ok` (fingerlib) says so in a script.
- **A seek that "runs to the clip's end" was the script**: target within 16 s of the end, then seconds of checks. A
  seek's checks need a target far from the end. The 100 ms plugin stream timer is NOT a cause of anything: the log
  added with engine 0115 (`streams:` in the daemon log) shows a 5 MB clip delivered in 3 s, no wait asked.
- **The volume subscriber of f0f4043c leaked** one `luna-send -i` per killed daemon; after dozens the novacom sessions
  dropped (a whole round of "0 lines"). Fixed: the script's watcher ends its process group when the daemon goes;
  `device-check.sh` has `volume-subscribers`. If sessions drop mid-round again: `ps | grep media/status` first.
- **Never `pgrep -f NAME` / `pkill -f NAME` from a command line holding NAME** (exit 144, a third time today).
- A partial `--merge` round in a new directory makes `finger-list.py` drop every other script's tick: carry the last
  round's runs into the report (as done) or merge into the last round's directory.

**Next, in order:** (1) T-576's open question, unchanged from the section below (the player's main thread gets 63-70 %
of a core here, 84-87 % in the stock browser): `JIHAD_PIN="2 1"` with `game-round.py --threads` is ready (pin.c): the
player's main thread on cpu1, the daemon on cpu0; then the context switches per thread. The games report
(`docs/rounds/t576-games-2026-11-16/report.md`: 13 pass, 77 fail, 21 limit) is that question's size. (2) T-578's four
open points (README's "Open"). (3) T-579 onward.

## 2026-11-17 — Flash in play against the stock browser: two causes fixed, one open; T-578's tools (READ FIRST)

- **Commits (unpushed, the owner's):** `965aab42` (T-658, hardware modifier keys), `8d47b966` (the level by events,
  engine 0114), `2447452d` (the write-up, stacksample). Engine branch head `edb4f3738e`, queue 0001-0114 exact; the
  gitlink is the owner's.
- **The stock browser's minute of each game is measured** (`docs/rounds/t576-games-2026-11-16/README.md`, READ IT):
  games in play ran at a third of its rate. Fixed: (1) the daemon's level scripts every 400 ms while a movie had a
  sound open (60 % of a core in amixers and `pactl list`): now one subscriber to the audio service's status
  (`<state>/audio-track.sh`, its pid beside it), one amixer every 2 s, `flash-vol.sh` only without the pulse watch;
  (2) engine 0114, a whole second tick of the movie before every draw. Achievement Unlocked 6.8 → 12-16 a second
  (stock 22), Effing Meteors 3.8 → 10.2 (stock 12.2).
- **OPEN, the next thing to find:** the player's main thread is runnable 94 % of the time and gets 63-70 % of a core
  (84-87 % in the stock browser) with each core a fifth idle. Ruled out by a run each: nice, the frame reader,
  quality, timers, our code on its stack. The README lists what is not ruled out. This is R3/R6's rate criterion:
  not one of the deferred optimisation rows.
- **A stock reading is void where the stock browser stayed on a menu** (no gesture lock there: Ragdoll Cannon 2,
  Paper Airplane, Raft Wars): those games go to the software path's bar (`game-round.py --label soft`, not yet run).
  Run 3 plays in the stock browser and is blank here: open.
- **Tools:** `game-round.py --threads` (cputop.c, pcsample.c, stacksample.c; the switches by environment are in the
  README). `thread-top.sh` deleted (it measured itself).
- **T-578 prepared, not yet run to a verdict:** the instrumented AVM2 movie plays `vars=video=URL` and a press on
  its bottom band pauses (left), resumes (middle), seeks to `seek=` seconds (right), reporting `vctl`, `vstatus`
  (with the time) and `vend`; `tools/host/flash-video-clips.sh` makes Spark and H.264 at 240/360/480 into the
  cache (`gen-*.flv`); `flash-serve.py` `/slow/BPS/STALL_AT/STALL_S/<path>` throttles and stalls;
  `flash/video-round.py stock|enyo|mochi|mojo DIR` reads each clip's rate (`docs/rounds/t578-2026-11-17/`). A draft
  script `flash-video-spark-360` exists only in the session's scratch: write the suite's from the round's reading.
- **Running when this was written:** the video rounds (stock, then the shells), then `game-round.py` for the three
  shells into `docs/rounds/t576-games-2026-11-16/` and `game-report.py` (`report.md`), some seven hours.
- **Device as left:** the three shells on engine 0114 with the daemon of `8d47b966`; corpus server on 8097 (started
  with setsid from tools/host), test pages on 8077; media volume 23.
- **NEXT:** read the rounds; the open share-of-a-core question; the suite's `flash-video-*` scripts (T-578); then
  T-576's other leftovers (the four low-reacting games, soak scripts, QWOP's memory), T-579..T-584, T-605/T-606,
  T-594/T-611. Deferred rows as before.

## 2026-11-16 (evening) — T-577 the Flash apps, T-657 short sounds, the UA's Gecko token

- **T-577 done but for the clipboard** (`docs/rounds/t577-2026-11-16/README.md`): the ten apps each do a task in the
  three shells (`flash-app-*`), judged by the result (a display's picture, a filled part, the chart's row back
  over ExternalInterface, the samples at the sink). New verbs: `stage-tap`, `stage-drag`, a stage rectangle as a
  region (`m@SW,SH:X0,Y0,X1,Y1`), `sound-watch MS` + `expect sound-watched` (a short sound needs the recorder
  running ACROSS the tap), `kernel-chord MOD CODE` (the emulated keyboard, rebuilt), `chrome field-paste`.
- **T-657 done: a movie's short sounds were never heard.** The plugin's streams were raised from the policy's 0 %
  once a second by a script and the amp came on after a scan. `render/goanna/JihadFlashAudio.h` follows the sound
  server's events (the device's libpulse 0.9.22 by dlopen; the build sysroot's headers are that version) and raises
  a plugin's stream as it opens; the amp is held from a plugin's start.
- **The owner, 2026-11-16, on the user agent: "add the gecko version from when pale moon last forked gecko"**:
  `Gecko/52.9` before `Goanna/6.9` (JihadUserAgent.h). Asked because YUI 2 found no Flash without a Gecko/ token.
- **T-658 done: the clipboard between a movie and the page is the player's limit, both ways**
  (`docs/rounds/t658-2026-11-16/README.md`): the stock browser's Paste gave the older text too (the player imports
  nothing of the system clipboard), and the player has no paste on a key. Fixed on the way: a key pressed with
  Ctrl or Shift held on a hardware keyboard reached the engine without the modifier (the device's mask is 0x80 Shift, 0x20 Ctrl, not npPalm's;
  `BrowserPageGoanna::palmModifiers` reads it, no state kept), and Shift put a control glyph in a
  movie's field (it now goes to the player as raw 0x80). Ctrl stays the DOM's 17 on purpose (raw 0x82 emptied the
  field and read -1 in ActionScript). In a page's field the modifier keys alone typed U+0080-83 and Shift+Tab never went back: fixed
  (`keyboard-modifiers`). The system clipboard is the file `/var/tmp/webkit-clipboard`: `clipboard-set`, `expect
  clipboard` prime and read it (`flash-clipboard-out`, `flash-key-modifiers`); `expect text-lacks` is new.
  One ck:inspector review (Fable): its P1 (tests passing on a leftover clipboard) and P2s are in.
- **A sound check that failed one run in ten was the instrument's**: finding a stage tap's point takes one to
  three seconds on a loaded device and a 4 s recording ended before the sound. `sound-watch` prints a 0.2 s
  envelope and a stage tap its time in the recording; a failed `sound-watched heard` prints the sound server's
  streams. The audio watch's bound on raises is a rate now (4 a second), not a count for the stream's life.
- **T-655**: 0 crashes in 18 Etsy loads; the crash capture waits for a recurrence (`docs/rounds/t655-2026-11-16/`).
- **The corpus's server** (`tools/host/flash-serve.py`, port 8097) was restarted by hand today (it now makes the
  chart's YUI page, the postcards' gallery XML and pictures). Kill it by its port's pid (`ss -ltnp`), never by
  `pkill -f flash-serve` from a command that names the file: the pattern matches the shell that runs it.
- **Device as left:** the three shells on engine 0113 with today's daemon (the UA token, the audio watch, the held
  modifiers); the stock bench app removed; upright;
  media volume 23; USB alert closed.
- **NEXT:** T-576's leftovers (Wonderputt's start taps, the four low-reacting games, soak scripts, QWOP's
  memory), T-578 (videos), T-579..T-584, then T-605/T-606, T-594/T-611. Deferred rows as before, plus T-656.

## 2026-11-16 (later) — T-653 and T-654 DONE: every test an instrument's; T-655 next (READ FIRST)

- **T-653 done** (`docs/rounds/t653-2026-11-16e/README.md`; the last runs merged into `docs/rounds/finger-2026-11-16/`:
  291 runs, 0 failed, 8 at the known T-567 and T-656; `docs/FINGER-TESTS.md` has no `[P]`):
  - **Sound**: the device's `parec` refuses every stream name. `hwinput record pcm_output.monitor 1000` records through
    libpulse-simple (dlopen). `expect sound heard|silent|muted [BOUND] [MIN_RMS] [HZ]`. **The media volume is the
    codec's, after the sink**: the sink's level is the same at volume 0, so "heard" also wants the amp on and the
    volume above 0. No state passes on an instrument that did not answer.
  - **Volume keys**: `volume-set`, `volume-mark`, `volume-key`, `expect volume higher|lower|same|zero`, `expect
    volume-hud` (LunaSysMgr's transient alert in its syslog; it draws nothing on CE 3.1.0).
  - `mojo-launch-from-app` (Notes in front), `rotate`, `expect nav-paint` (the daemon's `nav: first paint N ms after
    the load started`: 2.8-3.3 s for a search from Mojo's bar), `expect stream gap-median|gap-p90` (R12's bars: pans
    34 / 50 ms, Wikipedia's zooms 45 / 80). **Mojo's long flick misses its bar (35 / 53): T-656, deferred.**
- **T-654 done**: a hold on a field in a frame gets the editing menu (`frame-field-hold`, three shells).
  **TRAP: `GetContentDocument` (and anything else that asks for the subject principal) called from the daemon with no
  script running ABORTS the engine** (`nsContentUtils::SubjectPrincipal`): reach a frame's document by
  `jihadFrameDocShell` (the frame loader's docshell). A framed field whose keyboard was hidden and brought back by a
  tap leaves the top document's focus on `<body>`; the page's commands mend that case only.
- **For T-655 (next):** the fatal report now ends with the stack's words that point into libxul
  (`_Unwind_Backtrace` gives nothing from the signal frame), and a daemon that dies while a page starts leaves its
  report in the round as `crash-<shell>-<id>-<time>.txt`. So: `finger-run.py --shells enyo --only etsy-search` in a
  loop until a crash file appears, then addr2line the `sp+` words on
  `build/webos-oe/out-arm/obj-jihad-goanna-arm-pgo/toolkit/library/libxul.so`.
- **Two reviews by ck:inspector (Fable)**: 1 crash path and 8 wrong-result paths found and fixed before the final
  runs (listed in the round's README). `show-log [PATTERN]` in a script prints the daemon's log since the mark.
- **Device as left:** the three shells on engine 0113 with today's daemon and `jihadPageCommands.js` (pushed by
  `push-engine-update.sh --daemon-only`); upright; media volume 23; USB alert closed.
- **Then:** T-655, T-576's leftovers, T-577 onward. The order of work above stands.

## HANDOFF 2026-11-16 (morning; superseded by the section above where they disagree)

The prompt for the next session is `.cavekit/handoff-2026-11-16/next-agent-prompt.md` (local, not in git). In short:

- **State:** main, commits from `c27cc32a` on unpushed (the owner's). Engine 0113 in the three shells. The whole
  finger suite of today: 285 runs, 0 fail (`docs/rounds/finger-2026-11-16/README.md`). The kits, `docs/FINGER-TESTS.md`,
  the overview and the README agree; no kit criterion waits for a person.
- **In progress, T-653 (no test is a person's):** `tools/device/finger/hwinput.c` turns the device (sensord's
  orientation event to its subscribers' sockets), presses the volume rocker (a key written to the kernel's gpio-keys
  device) and reads a sound level file; the suite's verbs `turn`, `volume-key`, `volume-mark`, `launch-from`, `expect
  sound`, `expect volume`. `rotate` passes on Enyo and the volume keys move the media volume while a clip plays (23 → 45 → 23). **Not working: the sound level** (parec of `pcm_output.monitor`
  wrote 0 frames). Not run: `mojo-launch-from-app` (its other app's id is a guess), Mochi and Mojo for all five.
  Per-criterion state: `context/kits/cavekit-finger-testing.md` R7. Round: `docs/rounds/t653-2026-11-16/`.
- **Then:** T-655 (the daemon's segfault on Etsy, once in six), T-654 (an iframe field's hold menu), T-576's
  leftovers, T-577 onward. The order of work above stands.
- **Device as left:** upright, no card of the suite's, USB alert closed, `/tmp/hwinput` and `/tmp/finger` on it
  (pushed anew by every `finger-run.py`).

## 2026-11-16 — no owner-driven tests; the README; the whole games round; an Enyo tap fixed (READ FIRST)

- **The owner, 2026-11-16: "there should be no owner driven finger tests, you should learn how to orchestrate tools
  to accurately run all finger tests".** No row or criterion waits for a person at the device any more: finger-testing
  R7 and flash R14 rewritten, T-566 withdrawn, **T-653** (tools for the rotation, the launch from another app, sound
  read at the sink or a host microphone, the volume keys) and T-584 (sync, dropouts, feel by instruments) are the
  agent's. Also the owner's: the README carries no test counts.
- **The README and the kits harmonized (asked 2026-11-16), done:** the whole finger suite on today's build,
  `docs/rounds/finger-2026-11-16/README.md`: 285 runs, 254 pass, 0 fail after the rerun of three, 9 at the known T-567,
  9 not run (tabs, TouchPad Go, WebOne), 10 waiting for T-653's tools. The 20 open criteria that waited for a person:
  11 ticked by script id, 9 reworded and open as tools' work (T-567, T-653, **T-654** a field in an iframe's hold menu,
  the stock 3.0.5 hardware). `docs/FINGER-TESTS.md`, the overview's counts and the README's table regenerated;
  `readme-progress.py`'s person pattern now matches no open box. `finger-list.py` picked a named part round
  (`finger-zoom-…`) as "the last report": it takes the dated whole rounds only now.
- **Open, new: T-655, the daemon's segfault on Etsy's search** (Enyo, once in six loads): the JS interpreter on a
  script whose bytecode is gone (`Interpreter.cpp:3756`; the trace in the round's README). Not reproduced yet.
- **T-577's first piece is in:** `flash-text` (text typed exact into a movie's field, capitals by the shift key at
  34,933) passes in the three shells; `fl_type`'s capitals are committed.
- **NEXT:** T-653 (the four tools: rotation, launch from another app, sound at the sink or the host's microphone, the
  volume keys; then the `person:` lines go from `audio-heard`, `flash-sound`, `rotate`, `mojo-launch-from-app`), T-655,
  T-576's leftovers, T-577 onward.
- **README** (commit `78b0ebb3`): 343 to about 135 lines; `docs/screenshots/toolbars.webp` (the three shells' bars) and
  `flash-games.webp` (six games in play, two a shell) composed from fresh device shots; known issues whole in
  `docs/KNOWN-ISSUES.md`; the status table without counts. `readme-progress.py` had refused to run since the Global
  Jihad kit was added (a kit in no area): that kit is now left out by name.
- **T-576, the 37 games in three shells** (`docs/rounds/t576-games-2026-11-15/README.md`): input reaches the games, no
  faults; every "fail" of the report is the content rate (parked). **Fixed** (`1f5cf1be`, pushed to the device's Enyo
  card): the framework's modal Popup still came when a movie was engaged and took the next tap, so a first double tap
  brought no keyboard. Open: Wonderputt's start taps hit a sponsor's link (script), the low-reacting four
  (Alien Hominid, GemCraft, Happy Wheels, Motherload) want step shots, the soaks' scripts, QWOP's memory under gdb.
- **Device:** adapter log switched off again (`/var/palm/jihad/enyo/adapterlog` removed, LunaSysMgr restarted); USB
  alert closed; the suite's own end check closes it after the run.

## 2026-11-15 — T-576: the menu games, the soaks, QWOP's memory; the full rounds running (READ FIRST)

- **Commits (unpushed, the owner's):** `c27cc32a` (Hobo 2 and Wonderputt play; Duck Life 4 the player's limit; the
  round tool's log mark), `a13bd223` (the soaks). The gitlink still uncommitted, as before.
- **Done in T-576** (`docs/rounds/t576-games-2026-11-14b/`, `docs/rounds/t576-soaks-2026-11-14/`): Hobo 2 was a script
  fault (plays 12 of 12 in the three shells); Wonderputt plays (taps, not drags); Bejeweled 2 stays a limit; Raft Wars'
  lost drag not reproduced; Duck Life 4 is the 10.3 player's (the stock BrowserServer spins 40 s and dies the same way).
  Soaks: Happy Wheels and Helicopter pass; Bubble Tanks 2, SAS, Desktop Tower Defense, GemCraft hold their memory but
  their games change state, so their rates are no reading (a soak script must keep one state for 15 minutes).
- **OPEN: QWOP's player memory grows 1.4 MB a minute while rounds are played** (anonymous memory outside the engine
  allocator's chunks; flat when idle and without restarts; the stock browser cannot restart QWOP by Space or R, so it
  decides nothing). Next step there: gdb on the player's heap growth while QWOP restarts.
- **A trap found:** the device's busybox `tail -c +N` skips some 8 KB whatever N is. Every "log since the mark" on the
  device counts from the end now (`tail -c $((size - mark))`). Old rounds' event counts were of the whole log.
- **Running when this was written:** the full 37 game rounds, Enyo then Mochi then Mojo, detached, into
  `docs/rounds/t576-games-2026-11-15/` (2.8 h a shell). After them: `game-report.py` over the three, R6's boxes, then
  T-577.
- **T-577 prepared on the host, untested on the device (uncommitted):** `jihad-instr-text.swf` (an input field, the
  clipboard and FileReference bands; `make-instrument-swf.py build_text`), `jihad-flash-instr.html?movie=text&clip=1`,
  `fl_type` with capitals and `<` for Backspace (`kb-shift`'s position 34 933 is a GUESS: check it on a screenshot),
  `suite/flash-text.test`.
- **Device as left:** the three shells on engine 0113, committed prefs and adapter; stock bench removed; kernel
  keyboard fixture down; USB alert closed.

## HANDOFF 2026-11-14 (end of session) — where a new agent starts (READ FIRST)

- **Pushed:** main at `eeb52904` is on Gitea (the owner, 2026-11-14). Nothing of this session is unpushed but this
  handoff commit. The `third_party/uxp` gitlink in the working tree points at engine `05bfdf099b` (queue 113 exact) and
  is NOT committed: bumping it is the owner's (never commit a gitlink yourself).
- **Device (TouchPad, CE 3.1.0, USB/novacom):** all three shells on engine 0113 (libxul md5 c0412009, daemon 1de90826)
  with the committed prefs (goanna.js 4629ba17: `dom.ipc.plugins.timeoutSecs` back to 45 after the Duck Life 4 trial);
  adapter = the committed build; kernel keyboard fixture down; no extra cards; USB alert closed.
- **Start prompt:** `.cavekit/handoff-2026-11-14/next-agent-prompt.md` (local, gitignored). Push script unchanged:
  `bash .cavekit/handoff-2026-11-08/push.sh` (the owner runs it).
- **Open rows** (`.cavekit/task-status.json`): in progress T-576 (games), T-594 (hardware H.264 probe), T-605, T-606,
  T-651 (Atlas leak, staged for the owner); pending T-577..T-583 (Flash apps, videos, sound life, movie life, page
  gestures, corpus suite, finish), T-611; (T-566 withdrawn and T-584 the agent's since 2026-11-16, see the top section); DEFERRED optimisation rows
  (finish first): T-505, T-592, T-604, T-628, T-629, T-652.
- **T-576 next, in order:** Bejeweled 2, Hobo 2, Wonderputt start taps (never leave their menus, all shells); Raft Wars'
  second drag lost (88 ms press, no moves; Raft Wars only); Duck Life 4 (> 45 s in the player after its speed screen:
  decide by a stock reading whether it is ours); then R6's keyboard games on the system keyboard and the four 15 minute
  soaks. Then T-577 onward in build-site order.

## 2026-11-14 — Flash pen events without the wait (engine 0112), T-576 continues (READ FIRST)

- **Engine 0112 (pin 6331ef3f87, queue 112 exact):** pen down/move/up go to the plugin as one async message
  (JihadPenEvent); the child queues them and a loop task delivers them (never on receipt: inside the movie's own call
  to the host a release, then a down, was lost); the parent returns the movie's last answer per kind
  (JihadPenHandled; an AVM2 movie answers 1, and a fixed 0 lost Enyo's drag after a hold). Switch
  `JIHAD_PLUGIN_PEN_ASYNC=0`. Flash finger suite 44 of 45 (Mochi flash-input-cover failed before too); R5 moves sent on
  25-28/s against 11-14. Rounds a-e and what each showed: `docs/rounds/flash-pen-async-2026-11-14e/README.md`.
  A daemon-side move cap was tried and reverted (11.6/s). The gitlink is the owner's to bump.
- **Engine 0113 (pin 05bfdf099b, queue 113 exact):** a movie's getURL(url, "_blank") to a web address, within a second
  of a pen event on it, opens a NEW card (daemon: jihad_plugin_take_new_window, the window.open path); anything else a
  movie asks for in a new window is refused. It used to load in the game's own card (sponsor splashes).
- **T-576 games** (`docs/rounds/t576-games-2026-11-14/README.md`): Raft Wars 0.6 → 3.8 frames a second under drags;
  the 11-13 stock verdicts for Raft Wars, Ragdoll Cannon 2 and Paper Airplane are VOID (stock stayed in their menus).
  Super Mario Flash plays (the round never pressed down, the only way off the start square: not a defect).
  Achievement Unlocked 12 of 12 windows in all three shells. Duck Life 4: reaches its speed screen, then the player
  computes > 45 s (one list search in libflashplayer.so) and the plugin hang timeout ends it: recorded, open.
  Where stock and Jihad show the same screen the gap is drawing speed (Effing Meteors 5.0 vs 11.0): parked.
  New test `flash-input-kbdrag`. game-round.py closes a sponsor's new card and goes on (`new_cards`).
- **Next:** T-577..T-583 (apps, videos, sound life, movie life, corpus suite), T-605/T-606, T-594/T-611; Duck Life 4's
  45 s if a stock reading shows the stock player gets through it.

## 2026-11-13 — GitHub's hang fixed for good (engine 0109-0111), T-598 done, Atlas leak PR staged, milestone PGO under way (READ FIRST)

- **Engine 0110 + 0111 (pin fac2b0f814, queue 111 exact).** 0109 alone still hung GitHub in 6 of 12 loads: the GC
  waits for its own helper tasks while holding the exclusive-access lock, and with the job's pool of two
  (JIHAD_JS_HELPER_THREADS=2) both helpers could be parses blocked on that lock. 0110 runs a GC task no helper took on
  the joining thread; 0111 caps parses at the pool less one (checkTaskThreadLimit skipped its isMaster idle-helper
  reservation when the limit reached the pool size). 12 of 12 loads in 75 s on one daemon. Any future cap on helper
  threads must keep parses below the pool.
- **T-598 done.** fingerlib counted Mojo's header gone after every drag; only a gesture that scrolled the card does now.
- **PGO:** pgo-profile.sh deletes every .o still carrying `__gcov_init` before the use build (the gen phase left four
  xpcom/base objects under use-phase names; the use link failed). The milestone retrain (gen, TouchPad training, use)
  ran on fac2b0f814 (2078 profiles, use build: mismatch 0, not in profile 0) and is on the 3 shells (libxul md5 f4736d73);
  GitHub 6 of 6 on one daemon in Enyo, rendered right in all three. The gitlink is the owner's to bump.
- **T-651 Atlas shared-memory leak:** fix staged (not committed) on `shm-leaks` in ~/eclipse-workspace/atlas-wpe-backend,
  origin = Gitea NotAlexNoyle/atlas-wpe-backend (GitHub fork mirrors it); PR text in .cavekit/handoff-2026-11-14/atlas-PR-backend.md (copied from the session scratchpad
  `atlas-up/PR-backend.md`); not build-tested (Atlas does not rebuild from its public repos). The owner commits, pushes,
  opens the PR.

## 2026-11-12 — results since the late 11-11 section, the GPU-hang fix in test, PGO retrain under way (READ FIRST)

**State:** main ahead of Gitea, NOT pushed (the owner: `bash .cavekit/handoff-2026-11-08/push.sh`, which now also stores
the Gitea access token in the libsecret keyring: step 0 says none/token/other, never the value; the account goes
Staff-Auth-only, so the token must be what is stored). Engine branch `jihad/uxp-RB_20261027` at `c2f9aa810c`; **the
gitlink is the owner's to bump**. An early push was made at the owner's request (to store the token); what settled after it goes in this milestone's push.

**Settled (committed):**
- **T-646 done:** first connect 0.46 s against 1.7. **T-633 not adopted** (GCC 12 slower than GCC 9 at -O2). **T-628:**
  GC slices of 40 ms not adopted; CPU count n/a. **T-632:** the first screen-off check was void (USB power keeps the
  display on); the script now turns onWhenConnected off around the window.
- **T-619 not adopted for Jihad Browser** (chain 22, `docs/rounds/warmup-2026-11-11`, 4 runs): the warm-up moves the
  first page's work before "engine up": cold 9.8 s up + 1.4 s card = 11.2 against 8.5; restart 7.7 against 6.3. Kept
  behind `JIHAD_WARMUP=1` for Global Jihad (daemons up before a card). The warm-up page loads but never paints.
- **T-613 passes in all three shells** (chain 23, `docs/rounds/first-launch-2026-11-11`): daemon stopped, card
  launched: connected at +12-14 s, the target page by 12 s after the connect; Mojo no longer sticks on "Reconnecting".
- **T-642 / T-645 pass in all three shells** (chains 24, 24b, `docs/rounds/pagetools-2026-11-11`): Reader View and
  Desktop Site. Mojo's first run looked broken: its self-test routed a bare "D" to the drag step (fixed, IN FLIGHT).
- **Device tools (630995e8):** the card close in scoreboard-device.sh and push-card-js.sh never matched (a processid
  taken with `[0-9]+$` from text ending in a quote): every scoreboard row opened a new card beside the old ones, the
  TouchPad swapped, and the night of 11-11/12 it froze and rebooted itself (~04:32). scoreboard-device.sh also unlinked
  its own log (every row lost its memory growth). close-usb-alert.sh pushes /tmp/finger when a reboot wiped it.
- **The night's "novacomd hang" was the TouchPad** (frozen under swap, rebooted); novacomd 1.2.2 recovered by itself.

**Settled after the early push (all committed; this milestone's push carries them):**
- **T-647 GPU hang (Atlas issue #3's class): DONE.** Engine 0107 (`JIHAD_GPU_TEST_STALL_S`) and 0108
  (`layers::gJihadCompositorAbandoned`, set by `jihad_offscreen_gpu_given_up()`: no synchronous bridge message, no layer
  transaction, a card's bridge left in place on close, new cards on software layers); 0106 the GCC 12 ICU commit. Pin
  `c5cc9dd468`, `patch-queue.sh --check` 108 patches exact; **the gitlink is the owner's to bump**. Daemon: the hang
  watchdog (`JIHAD_HANG_EXIT_S`, 60 s silent + 3 futex checks 5 s apart -> exit 70, upstart respawns). On the TouchPad
  (`docs/rounds/gpu-hang-2026-11-12`): fixed = load, close, new card all through, pages right; unfixed = the watchdog
  exits it after 70 s. How it was found: a ptrace stack grabber (scratch `hang/stackgrab.c`, PDK gcc) + addr2line on
  the unstripped O2 libxul.
- **PGO re-trained on the frozen engine** (the owner: at every milestone, right before it; memory
  `feedback-jihad-pgo-retrain-at-milestones`): gen build 12:30, training 12:41-13:30 (`docs/rounds/pgo-2026-11-12`,
  2078 .gcda), use build clean (mismatch 0, not in profile 0, no data file 8). TRAP met: builds stopped mid-way leave
  objects of the other phase: four `xpcom/base/*.o` carried `__gcov_*` and the use link failed (deleted, relinked).
  Pushed to the three shells (`make-device-bundle.sh` first), Wikipedia right in each by eye
  (`docs/rounds/milestone-2026-11-12`). The shells' JS pushed (`push-card-js.sh`, stamps seen).
- **T-627 KEPT** (jsbench 7-14 % faster, Wikipedia load 11 % faster, pan +14 %). **T-628 NEON scan NOT ADOPTED**
  (1.3-1.7x micro, ~0.4 ms a page). **T-632 DONE** (display off: 0 frames, 0 jobs; 25 fps before). **T-648 DONE** (the
  screen lock mid-right in landscape in the three shells; back on activate with a video playing). **T-643, T-644 DONE**
  (12 finger runs pass; the first run's failures were fingerlib's: the card's scroll is in page units). **T-596 DONE.**
  **T-649 DONE** (Atlas sensord: PR #6, the fixed binary in Atlas on the TouchPad, `atlas-sensord.orig` kept).
- **The Gitea token** is in the libsecret keyring (`.cavekit/handoff-2026-11-08/gitea-token.sh` swapped the password
  push.sh first stored); pushes ask nothing; the server session has the dry-run times for the password's removal.
- **The host:** earlyoom killed cc1plus (and the owner's browser's WebExtensions) under two parallel engine builds:
  engine builds at 4 jobs (`build-goanna-arm.sh build 4 ...`).

**Next, after the milestone pause (in this order):**
1. The scoreboard on real sites (`tools/device/scoreboard.sh`'s new default: Wikipedia, Hacker News, BBC News, a GitHub
   page, an MDN page, Orisinal's Winterbells for Flash), 3 runs, `docs/rounds/scoreboard-2026-11-12`; ~2.5-3 h.
2. The whole finger suite again: fingerlib's unit fix changes every zoomed mapping.
3. T-598: Mojo's scrubber drag still reads no seek (Enyo and Mochi pass).
4. screen-lock.test: a card switch during a video (the activate path's return of the lock).

## 2026-11-11 (late) — chains 13-19 read, Mochi minified, PGO the bundle's default, GCC 12 built, the scoreboard detached (READ FIRST)

**State:** main ahead of Gitea, NOT pushed (the owner: `bash .cavekit/handoff-2026-11-08/push.sh`). Engine branch
`jihad/uxp-RB_20261027` at `c2f9aa810c`; **the gitlink is the owner's to bump**.

**Settled since the section below (build-site has every number):**
- **KEPT: T-618 Mochi minified** (chain 13b, `docs/rounds/mochi-minify-2026-11-11`): cold launch 3.2 s against 4.7,
  frames the same. `build-mochi-ipk.sh` minifies by default (`MOCHI_MINIFY=0` = debug loader). `push-card-js.sh mochi`
  rebuilds and pushes build/app.js; `card-selftest.sh mochi push` puts the debug index in (the hook loads through
  source/package.js) and `restore` puts the minified one back.
- **PGO is the bundle's default:** `build/webos-oe/engine-dist.sh` (`jihad_engine_dist`) picks the PGO dist unless a
  plain libxul is newer (warns); make-device-bundle.sh and push-engine-update.sh source it, and the latter strips with
  `$STRIP -o` straight from the build. The use build was redone on today's engine (18:43).
- NOT ADOPTED: T-638 SetWindow dedup (even), T-634 the kernel's MemAvailable (a constant 50 MB threshold shift),
  T-628 decode 200000. T-635: nothing to adopt (the vm writeback values are already the kernel defaults; chatthreader
  is not running).
- **T-646:** the host sets' tables cached as `.idx` (device: 66-92 ms against 930-1050), then paths.kv / excrules.kv /
  site.kv as KeyedBlob (`.kidx`), meta.json 775 KB to 24 KB; old caches migrate on first read. Desktop xpcshell
  passed; the device connect timings are chain 15b's blocker-load round.
- **T-632:** the daemon subscribes to `palm://com.palm.display/control/status` and stops painting with the screen
  off (chain 17 had shown 25 fps published to a dark screen). Built; chain 15b verifies it.
- **T-613:** adapter log lines carry `[variant]`. Chain 15: the Enyo first launch started the job and connected after
  10 retries (~8 s); Mochi/Mojo inconclusive (a stale log read). If 15b confirms a slow first start, a "starting the
  engine" card state replaces the error panel.
- **T-633 GCC 12:** `build/webos-oe/toolchain/out-toolchain-gcc12` (GCC 12.3.0, glibc 2.23, crosstool-ng 1.26.0;
  build.sh takes CTNG_SRC, DEFCONFIG=jihad-gcc12.defconfig, ALLOW_DOWNLOAD=1, TOOLCHAIN_OUT), engine
  `mozconfig.goanna-arm-gcc12` (-O2). Its first link failed on a hidden `std::type_info::operator==` in ICU; fixed by
  engine `c2f9aa810c`. Stripped libxul 42.2 MB against 42.1; it needs GLIBCXX_3.4.30, so the gcc12 libstdc++.so.6 and
  libgcc_s.so.1 ship with it. Chain 20 compares it with GCC 9 -O2; a win needs its own PGO before it can face the
  shipped PGO build.
- **T-629 scoreboard:** round 1 (chain 19) lost 14 of 18 rows: the novacom session dropped under heavy pages. Now
  `scoreboard.sh` starts `scoreboard-device.sh` detached on the device, polls its `.done` marker (240 s max) and keeps
  each row's device log. Round 1's TSV is `scoreboard-round1.tsv` (Atlas long page: first 8.2 s, settled 21.5 s, pan
  18.9 fps, +216 MB; stock: 3.4 / 10.7 s, 6.6 fps, +36 MB).

**Device chain queue at the time of writing (sequential, background waiters in the session):**
- chain15b: adapters pushed, first launch ×3 shells; the daemon update (T-646 kv + T-632); Wikipedia ×2 for the
  blocker's timings (`blocker-load-2026-11-11`); WebGL screen on/off/on ×2 (`screen-off-2026-11-11/gated-run*.txt`).
- chain18b: T-628 GC slice 40 ms, Wikipedia ×5 (`tff-prefs-2026-11-11`).
- chain20: GCC 12 against GCC 9 -O2 via XULDIR, 4 runs of wiki/jsbench/long/start (`gcc12-2026-11-11`).
- chain19b: the scoreboard, 3 runs.

**Next:** read each chain (faster AND frames right by eye); T-627 (needs an engine without its patch); T-614 awaits the
owner listening; T-612; T-611/T-594 (the device OMX probe); push the card JS and test the T-642/T-645 menus and the
T-643/T-644 zoom pages (jihad-touch.html needs `jihad.zoom.allowEveryPage` false).

## 2026-11-11 (later) — the research picks built as switches (0097-0103), the audio fix, three readback paths measured, Pale Moon's items queued (READ FIRST)

**What changed today (after the early section):**
- **Audio:**
  - 0096 (FFmpegAudioDecoder S16) fixes MP3/FLAC/MP4 audio in the S16 build.
  - T-614: Flash sound turns the speaker amp on, because the plugin is matched by its whole cmdline (its comm is
    `ld-2.23.so`). Numid 87 reads on,on during Flash; the owner has not listened yet.
- **T-609 done:** the three shells were pushed with the strip fix (Enyo ipk 45.9 to 35.9 MB). The jobs carry no
  LD_LIBRARY_PATH; default-check gives 0 faults.
- **Engine queue 0097-0103, each OFF by default:** `JIHAD_JS_COMPRESS=off|nowait|log` (T-620), `JIHAD_GC_TIMERS=tff`
  (T-623), `JIHAD_TEXT_PROPFLAGS=1` (T-624), `JIHAD_JS_INLINE_DOMSTR=1` (T-625), `JIHAD_BIDI_SKIPLTR=1` (T-621), the
  ARM assembler fast paths (T-627, no switch, byte-identical code), `JIHAD_PLUGIN_SETWINDOW_DEDUP=1` (T-638).
  - UXP_PIN = queue head; **the gitlink is the owner's to bump** (check-engine-pins FAILs on it only).
  - The engine compiles at `-j4`. At the default job count earlyoom killed cc1plus on the 31 GB host; that was memory,
    not the code.
- **Daemon:** `JIHAD_CLOCK_HOLD=tickle` (T-630) holds the CPU floor through `/dev/ondemandtcl0` (`_IO('k',4)` hold,
  `_IO('k',5)` release; present on CE) and logs "clock hold: held in N us".
- **Readback, measured with gpu-bench sections 19 and 20 (`docs/rounds/gpu-bench-2026-11-11/`):**
  - lock_surface costs 28.4 ms per 1024x768 and gives ABGR: not adopted (T-610).
  - An RGB565 read takes 6.8 ms against 16.6 + swizzle: built for drags only (T-637, the owner's choice; an agent is
    on it).
  - Palm's libnapp NPixmap is **no readback**: GPU clears never reach its memory. It **is a live texture source**: CPU
    BGRA writes are sampled at once, which gives zero-copy tile uploads (T-636).
- **T-643/T-644** (from Pale Moon for Android): tablet zoom/tap rules and `jihad.zoom.allowEveryPage`, default true,
  with a Settings > Content row. Both adapter and daemon compile; **untested on the device**. Two calls are open for
  the owner: declared zoom ranges are kept, and pinch on a fit-the-card user-scalable=no page now zooms.
- **T-639 first read** (`docs/rounds/levers-2026-11-11/`): a 300 ms initial paint delay loaded Wikipedia in a median
  13.9 s against 16.5 s, with less paint time and about 10 MB less RSS. One 31 s outlier, so 3 more runs are queued.
- **New rows:** T-636..T-645, from the owner's answers on Pale Moon for Android (all 4 speed items, all 4 design
  features, 565 during drags only).

**Settled since (build-site has the numbers):**
- NOT ADOPTED: T-620 compression, T-621 bidi skip, T-623 GC timers, T-630 tickle hold (chain 8), T-637 565 drags
  (engine 0104), T-641 cache cap (chain 9: the engine never stored the 15.6 MB images, so nothing to cut), T-640
  preload, T-622 bwarm2 and ion2000; then (chains 10-12) T-608 `-mtune=cortex-a9` (PGO gives more on every row),
  T-622 ion500 (7 runs: even), T-624 propflags and T-625 inline-domstr (5 runs: no gain), T-626 video queue (up to
  17 MB more RSS for 11 fewer drops in 900), T-639 paint delay 300 (frames match, but pan -10 % and a later first
  frame), T-636 NPixmap tiles (the page never finished, pan stopped after 4 s: each pixmap costs 2.5-49 ms to make
  and none is reused). The switches stay in the engine, off.
- **KEPT: PGO** (T-556, `docs/rounds/pgo-2026-11-11/`): Wikipedia 13.7 s against 17.0, jsbench dom 4.0 s against 6.2,
  the card's frame cold 5.9 s against 7.0 and warm 4.4 against 5.7, RSS -14 MB, pan even, frames at rest identical;
  costs: the daemon's cold start +1.2 s and paint +0.4 s. That build predates 0097-0105, so the use build is redone
  incrementally on today's engine (`in-container.sh --arm build/webos-oe/build-goanna-arm.sh build ""
  mozconfig.goanna-arm-pgo use`, about 10 min; changed functions lose their profile with a warning) to become the
  bundle's default.
- T-646 first fix (commit d0d0c2da): the blocker's three host sets cache their hash tables as `<name>.idx` beside
  the text (chain 12's phases: meta.json 370 ms, host sets 1000 ms, install 175 ms, the sheet 170 ms, all on the first
  card's connect). Measure on the device with the PGO bundle; meta.json's parse is the next piece.
- Built and committed: T-642 Reader View + T-645 Desktop Site (about:reader, about:desktopsite, the three shells'
  menus). The engine's 0105 is on the device (chain 12).

**Trap of 2026-11-11 evening:** the host's /tmp is a 16 GB tmpfs. Research clones in the session scratchpad filled it
and chain 10's copy of the unstripped 1.1 GB PGO libxul ran it out; its strip failed silently and it went on toward
the device. chain10.sh now strips with `-o` from the build and refuses a libxul over 150 MB. Check `df /tmp` before
staging engine copies there.

**Running at the time of writing (chains in order; 10-12 are read above):**
- chain13: T-618 Mochi minified against the debug loader (LunaSysMgr restarted before each cold launch, launch to
  `[JIHAD-START]` timed on the device, 5 runs, screenshots); `docs/rounds/mochi-minify-2026-11-11`.
- chain14: T-638 Flash SetWindow dedup against the control (lowpower-bench's new `flash` measure); `flash-dedup-2026-11-11`.
- chain15: T-613 on the device: the jobs without `start on` and the new adapters laid down, each shell launched with
  its daemon stopped; `first-launch-2026-11-11`.
- chain16: T-634 kernel MemAvailable formula against the sum on memhog 400 MB; `memavail-2026-11-11`.
- chain17: T-632 the WebGL cube with the screen off; T-635's vm values; `screen-off-2026-11-11`.
- chain18: T-628's prefs (decode 200000 bytes, GC slice 40 ms); `tff-prefs-2026-11-11`.
- chain19: T-629 the first scoreboard (Jihad, Atlas, stock); `scoreboard-2026-11-11`.

**Next:**
- Read chains 13-19 the same way (faster AND frames match at rest by eye); make the PGO use build the bundle's default
  and push it with the T-646 blocker change; read its connect timings.
- Push the card JS to the three shells and test the T-642/T-645 menus and the T-643/T-644 zoom pages with the finger
  tool (jihad-touch.html needs `jihad.zoom.allowEveryPage` false).
- T-638 Flash A/B, then the Mochi minify A/B.

## 2026-11-11 (early) — novacomd 1.2.1 on the host and its libusb trap; the PGO use build made; chains 5 and 6 first read (READ FIRST)

**State:** main after this morning's commit, NOT pushed (the owner pushes: `bash .cavekit/handoff-2026-11-08/push.sh`).
UXP gitlink `073c723996` (the owner's `868e823b`), queue 0095.

**The owner's goal (2026-11-11, standing):** "focus not just on performance but also page rendering correctness, our
goal is to beat both webkit and chromium in such a way that users will pick jihad browser and global jihad over atlas
and webkit + chromium". Every change is kept only if it is measured faster AND its frames are verified right. The
head-to-head against Atlas and the stock browser is T-629. The optimisation research of 2026-11-11 (seven agents:
XP forks, Mac/PPC forks, webOS projects with Atlas, codepoet80, Herrie's LuneOS, nizovn, Pale Moon for Android) became
T-608 to T-628: each item built behind a switch, measured, and kept or dropped.

**novacomd (T-607, cavekit-webos-sdk-update.md R4; the owner, 2026-11-11: "use NotAlexNoyle/novacomd 1.2.1"; the fork
itself belongs to the agent on the owner's server, the PC session does not message it):** `tools/host/build-novacom.sh`
builds novacomd from the fork's 1.2.1 tag (checked against `b8c48ef`), novacom from the SDK as before, and refuses the
original libusb 0.1.12. The release's linux-x86_64 binary was installed as `/opt/nova/bin/novacomd` (04:29) and **hung
for good after a USB timeout** under `default-check.sh` (04:36): its built-in libusb 0.1.12 waits for a cancelled
transfer with no timeout (USB thread in `USBDEVFS_REAPURB`, main thread behind it; capture in the kit). The same 1.2.1
built here on Void's libusb-compat runs instead (the owner, tmux, `cd / && doas tools/host/bin/novacomd`, since 04:49):
`default-check.sh enyo` ×3 faults 0 through four USB timeouts. **Left:** the owner's
`doas install -m 0755 tools/host/bin/novacomd /opt/nova/bin/novacomd`. The fork's fix (install script and release
binaries on libusb-compat, `linux-release.sh`, README) is staged in `~/eclipse-workspace/novacomd` for the owner. A
TouchPad USB timeout under load is normal (redux logged six in chain 5); only the daemon's recovery differs.

**PGO (T-556):** the use build needed two fixes before it linked: 67 gen-phase objects survived (make does not track
flags), and `js/src/config.status` kept `-fprofile-generate` (old-configure is autoconf 2.13, so `subconfigure.py`'s
cache check never sees an environment-only CFLAGS change): the whole JS engine was rebuilt instrumented. The third use
build made libxul 30.57 MB stripped (shipped 30.29), no gcov left. A Fable review
(`docs/research/pgo-review-2026-11-11.md`; its procedure fixes to go into lowpower-uxp.md §7) found: the profile is
start-up only (6.1 % of functions ever ran; every page row timed out: the card connected before the 29-51 s
instrumented start); GCC 9 gates every speed transform on `optimize_size`, so **-Os + PGO cannot speed anything**: PGO
is only worth doing at -O2 (untrained code then compiles -Os-like, placed cold); the instrumented engine's 10x comes
from the per-function indirect-call probe through `__tls_get_addr` (`-fno-profile-values` removes it), lost inlining
and atomic counters (`-fprofile-update=single`); UXP's own `MOZ_PROFILE_GENERATE`/`MOZ_PROFILE_USE` route avoids the
stale-object and js-config traps. **The owner, 2026-11-11: "-O2 + PGO, redone"** (settles -O2): built as
`mozconfig.goanna-arm-pgo` + `tools/device/pgo-profile.sh` (lowpower-uxp.md §7, commit `f121212a`); the gen engine
(119 MB stripped, no atomics, no TLS probes) profiled on the TouchPad from 06:13, the use build and the measure next.

**Chain 5 (read):** VP9 on libvpx confirmed (ffvpx at 480p dropped 858 and 889 of 900 frames; libvpx 28 and 64).
Wikipedia medians (3-4 interleaved runs):
- the exact covers stay (16.5 s / 11.9 fps against 17.7 / 8.9 with the bound test);
- jemalloc `nn` alone saved 37 MB PSS at load and 19 MB at 30 s with no slowdown, worth a confirming round;
- `ff`, flush250, decode64k and imgcache8m gave no gain.

**Skia, through the default pref (GPREF), really drew this time:** the frame differs from Cairo's in 21 888 pixels,
anti-aliasing only, and by eye both are right (`docs/rounds/lowpower-2026-11-10/eye-wiki-g-*.png`). It costs +30 %
paint time (4.5 s against 3.4 s) and gains nothing, so Cairo stays. That is a recommendation for the owner, whose
open call it was.

**T-605:** the three verify rounds had 0 structurally wrong of 322 frames, with the new hide and the old alike. The
opacity-group page with sticky content: the verify marks the four group boxes' rows (233-648) wrong in 4 frames and the
bottom 11 rows structurally wrong, yet the screen at +12 s is identical to the plain page's (204 differing pixels: the
clock and the URL). So the GPU frames were wrong for a moment, or the CPU reference draws a sticky opacity group
differently. **Open:** dump both frames of one such slot (`docs/rounds/t505-2026-11-09/opacity-group-sticky-*`).

**Finger and probe rounds:**
- the Settings walk on the three shells: 3 runs, 0 failed, the Page animations row among them. The preflight flagged
  leftovers (an open Enyo card, Mojo hand daemons, `/tmp` scripts and dumps), which were cleaned;
- T-596 (download list on Mojo): pass;
- T-598 (the scrubber drag on Mojo): 1 failed of 5, then 0 failed of 5;
- T-594's OMX probe listed `libOmxVdec.so`, `/dev/msm_vidc_dec` and the components, but the AVC decode results never
  reached the host: `/tmp/omx-360.txt` and `omx-480.txt` may still be on the device. Fetch them after the PGO
  session;
- the Age of War rerun went into T-576's games report (mostly short of the bar, as before).

**Chain 6 (T-592):** none of the four levers (no web fonts, a 192 MB JS heap, a 32 MB GC threshold, parsing on the
main thread) moved YouTube's watch page by more than 3 % (load ~19 s); its load list is nearly all YouTube's own
(15 scripts, images, fonts; only doubleclick refused): the cost is YouTube's JavaScript, i.e. engine speed.

## 2026-11-10 (evening) — chain 4 read clean; VP9 to libvpx (0093); T-605 found and fixed (0094); PGO's two traps (READ FIRST)

**State:** main after `ecdb5379` with the evening's commit, NOT pushed (the owner pushes: `bash .cavekit/handoff-2026-11-08/push.sh`,
the fork branch first). The fork's head `70706643b2`; queue 0094, `UXP_PIN=70706643b2` (patch-queue.sh --check: 94
patches reproduce it). **The gitlinks are committed** (the owner: `5e4ace62` webos-sdk-redux 0.4.1, `4db950ad` uxp at
`70706643b2`). **The SDK is at 0.4.1 everywhere** (T-550: `/opt/PalmSDK/Current -> 0.4.1`, the host's novacomd the 0.4.1
build since 21:27).

**Chain 4 (clean, `docs/research/lowpower-uxp.md` §5 "Chain 4"):** the capped JS helper pool KEPT (two rounds gain; in the
three jobs); omni.ja and the lean engine not taken (any copied directory starts cold +51 %, the confound measured);
reduced motion is a strong case (Wikipedia at rest -65 %, apple.com paint -95 %); lazy images not recommended (the long
page +17 % load); nnff saves 9-12 % PSS but cost Wikipedia's pipeline twice (ff and nn apart next); three memory prefs to
a second round (image cache, decode chunk, the parser's flush timer); the timer clamp dropped. **Skia was never measured**:
a gfx pref in prefs.js is read too late (the eye frames are pixel-identical): it runs again as a default pref (`GPREF=`).

**VP9 (T-558):** clean, at 480p ffvpx drops 855-891 of 900 frames, libvpx 45-87. Patch 0093 adds `media.ffvpx.vpx.enabled`
(false in `jihad-platform-prefs.js`): ffvpx declines VP8/VP9, libvpx takes them, ffvpx keeps FLAC.

**T-605 (the top-of-page frames):** not the subtree (the 9 children lie inside the sidebar). The faulty frame has the article
only in x < 208 and the GL rows 0..787 — the hidden sidebar's intermediate-surface extent: a part hidden at opacity 0 with
several children goes through a surface, and what is drawn after it came out clipped. Patch 0094 hides a part's leaves
instead (`JIHAD_GPU_HIDE_PART=1` restores the old way). Not yet proven on the device; `render/goanna/test/jihad-opacity-group.html`
checks whether an ordinary opacity group does the same.

**PGO's first profiling run wrote nothing:** the instrumented libxul takes libgcov's profilers from the instrumented
libnspr4 and siblings, and only libxul had been deployed; and the daemon's 8 s teardown bailout would drop the counters.
Fixed in the procedure (§7): all instrumented libraries go to `hl-pgo`; the daemon honours `JIHAD_TEARDOWN_SEC` (hand runs).

**Running (scratchpad scripts):** `tier93b.sh` (T-576's Mochi and Mojo game rounds, the report) → `pgo-profile2.sh` (the
daemon with the teardown knob to the three shells, every instrumented library, a smoke run that must write .gcda, two
profiling passes, the pull; then the PGO use build starts on the host) → `chain5.sh` (deploy 0093 + 0094 + the jobs with
the helper pool; T-605's verify rounds new/old/new; the opacity-group page; the decoder A/B on the new pref with FLAC and
MP3; T-598's scrub on Mojo ×2; T-594's OMX probe; T-606's cover-test cost and the parts-off stream round; T-567's fill by
two stream rounds (the table now counts the card's grey apart); ff / nn apart; the three prefs' second rounds; Skia via
GPREF with eye frames).

**Next, in order:** read chain 5 and the PGO use build (measured against a copy of the shipped libxul, §7 step 5); T-605's
verdict (and the opacity-group page's); the Tier 93 report; the owner's calls by the dialog: -O2 (whole / js only), reduced
motion, lazy images, Skia once measured.

## 2026-11-10 (morning) — the pref leak was two bugs; T-605 reproduced on the clean profile; the owner's four calls built (READ FIRST)

**State:** main at `2815f6a7`, NOT pushed (the owner pushes: `bash .cavekit/handoff-2026-11-08/push.sh`, the fork branch
first). The fork's head `4943bcfc47` (T-606's exact cover test); queue 0091, `UXP_PIN=4943bcfc47` (patch-queue.sh --check:
91 patches). **The owner's gitlink bumps:** `third_party/uxp` (to `4943bcfc47`) and `third_party/webos-sdk-redux` (`5349208`).

**The owner's calls of 2026-11-10 (memory `jihad-owner-decisions-2026-11-10`), all built:** autoplay with sound OFF by
default (`jihad-platform-prefs.js`; the media tests that rely on a page's own start turn it on for their runs); T-505's
scaler ON (`JIHAD_GPU_CPU_SCALE=1` in the three generated jobs); T-567 option (b): the daemon puts the page's canvas
background in the frame trailer (`kJihadBgMagic`) and the card fills the rows past the frame with it; PGO TRIED
(`mozconfig.goanna-arm-pgo-{gen,use}`, one objdir, procedure `docs/research/lowpower-uxp.md` §7; the generate build was
running at this writing). Deployed by `tier93b.sh`'s first step (bundle, engine+daemon, the jobs, the adapter).

**The pref leak, both halves (READ):** (1) `gpu-spike-stop.sh` stripped no `PREF=` word: every lever's pref stayed in the
Enyo profile for the controls and every later round (ffvpx off, reduced motion, Skia, script off). (2) The first fix
stripped 2 s after SIGTERM, and the exiting daemon saved its prefs back over it: script stayed OFF from 22:40 to 08:15.
Now the stop waits for the daemon to be gone (as the start always did), says when a stripped pref survives, and chain 4
greps the profile after every lever. Void: the PREF levers of the lever chain, all of "chain 3" and "chain 2" (the night),
T-604's "page of the hour", T-605's DONE, T-606's parts-off finding. Valid: the env levers before 19:43 (-O2, the pool,
nice, nnff, the purge), the stock browser's game round (`docs/rounds/t576-2026-11-10/games/stock.json`), and three
clean rounds of 22:31-22:40.

**What the clean rounds say:** T-605's top-of-page fault IS there on the clean profile (3 and 11 frames at y -141 during
the load, 144-160 rows structurally wrong); at those frames the contents sidebar's sticky layer has 9 children (1 after
the load) — likely the article under it during the load, hidden with the part and not dressed back. T-606: the bound
cover test saw no cover in 149 frames on the clean profile (the evening's covers were the polluted profile's); the exact
test (`JihadLeafDrawsIn`) is on the device and flagged one real cover. T-604: the main thread at rest is 80 % busy with
script (30 % of the samples painting: something animates), 1 % without.

**Running:** `chain4.sh` (the PREF levers on Wikipedia, the decoder A/B, reduced motion, lazy images, Skia's eye frames,
then chain 2 into `docs/rounds/lowpower-2026-11-10/`), then `tier93b.sh` (the deploy, T-596's two runs, T-576's software
path, Enyo, Mochi and Mojo game rounds, the report). Built and waiting for the device: `tools/device/omx-probe/` (T-594).

**Next, in order:** read chain 4 into §5 and T-556…T-559/T-604; the PGO profile run and its use build; T-605's hide log
with each hidden part's children, then its fix; Tier 93's report; T-594's probe on the device; T-606's cost and the
engine-parts band path by eye; T-567's bottom-band count with the fill; the owner's remaining calls (-O2, reduced
motion, lazy images, Skia) once chain 4 has clean numbers.

## 2026-11-09 (evening) — the lever chain read, then HALF VOIDED: the spike stop left every lever's pref in the profile (READ FIRST)

**State:** main after `c875c968` with the evening's commit, NOT pushed (the owner pushes: `bash .cavekit/handoff-2026-11-08/push.sh`,
the fork branch first). The fork gained `45aa2484b0` (T-605's hide-part log, logs only); the queue is at 0090 and
`UXP_PIN=45aa2484b0` (patch-queue.sh --check: 90 patches reproduce it). **The owner's gitlink bumps:** `third_party/uxp`
and `third_party/webos-sdk-redux` (`5349208`).

**Trap found tonight, cost: four void levers and two wrong conclusions.** `tools/device/t502/gpu-spike-stop.sh` stripped
only the viewport pref, never a run's `PREF=` words (its start's comment said it did). So every lever set by a pref stayed in
the Enyo profile: each interleaved control after the lever's first run carried the lever, and every round after carried
them all — ffvpx off (from the decoder A/B), reduced motion, Skia, and at last `javascript.enabled=false` (T-604's no-script
profile), which is how it surfaced (Enyo's media test page drew nothing). Fixed: the start records each name and the line it
replaces, the stop strips the run's lines and puts those back, a start undoes a run never stopped; `GPREF=`'s goanna.js is put
back too. The profile was cleaned by hand. Mochi's and Mojo's profiles were clean (the finger daemon-start copies prefs.js
whole and puts it back). **Rule:** after any hand-daemon round, grep the profile for the round's prefs.

**The lever chain, what stands** (`docs/research/lowpower-uxp.md` §5 with its correction): the env levers — -O2 fast at
script (jsbench strings -55 %, dom -21 %) for +42 % libxul text, its cold start confounded by the alternate directory; the
capped helper pool reversed against its own hour; nice and the purge dropped; `MALLOC_OPTIONS=nnff` -21 MB PSS. The
omni.ja pair stands (both sides on Skia). FLAC needs ffvpx; MSE WebM stays on (YouTube plays H.264 here). **Void, being
re-measured:** the decoder A/B's frames, reduced motion, lazy images, Skia; T-604's "page of the hour" (the rest time fell
from 24 s to 5 s exactly where reduced motion and lazy images stuck); T-605's DONE and T-606's finding (their rounds ran on
Skia with reduced motion). The lean engine (`mozconfig.goanna-arm-lean`, no accessibility, no devtools server) is built:
libxul 419 KB smaller stripped.

**T-606 built, on the device from chain 3:** `JihadLeafDrawsIn` (CompositorBridgeParent.cpp) — a leaf above a part covers it
only where its tiles hold drawn pixels; `JIHAD_GPU_EXACT_COVERS=0` restores the bound test. The daemon's cover count now
resets per document. **T-598:** the video controls' rects: the volume drag works on the three shells, the scrubber's on
Mochi (the test now drags inside the track to its end). **T-596:** Mojo lists the run's own download.

**Also fixed:** `git show … | grep -q` under `pipefail` (update-engine.sh's roots check said "could not fetch");
game-round.py closes the USB alert by looking after every game; rest-profile.sh resolves its samples in the background
(against the unstripped libxul of the engine ON THE DEVICE — rebuild after the push and the names are wrong).

**Running (scratchpad `chain3.sh`, then `tier93.sh`):** the T-606 engine pushed; clean-profile control verify rounds with the
old and the exact cover test; Enyo's scrub test; T-604's rest profiles on the clean profile and each stuck pref alone on
Wikipedia; the void levers again; Skia's eye frames; chain 2 (the alternate-directory control, the lean start, omni.ja back
to back, the pool's third round, nnff with the long page, the six memory prefs, the timer clamp); then T-596's two runs and
T-576's stock, software-path, Enyo, Mochi and Mojo game rounds (`docs/rounds/t576-2026-11-10/games/`).

**Next, in order:** read chain 3 into §5, the T-556…T-559 rows and T-604…T-606; commit; Tier 93's report; Tier 94 (T-592,
T-594); the owner's dialog batch (T-603's default, the scaler's default, T-567 (b)/(c), PGO, -O2 or js-only -O2, reduced
motion, lazy images, Skia once judged by eye).

## 2026-11-09 (afternoon) — T-600 DONE on the three shells; the USB alert closed by LOOKING; the engine queue to 0089; the roots refresh (READ FIRST)

**State:** main at `c21660f6` and after, NOT pushed (the owner pushes: `bash .cavekit/handoff-2026-11-08/push.sh`). Commits
of the afternoon: `2e52de90` T-600, `fcda92af` the alert closer, `4d65112b` the engine queue 0078-0089 + pins
(`UXP_PIN=29595a81f8`, the fork's head; patch-queue.sh --check: 89 patches reproduce it), `c21660f6` the roots refresh.
**The owner's gitlink bumps:** `third_party/uxp` (to `29595a81f8`) and `third_party/webos-sdk-redux` (`5349208`, 0.4.1).
The fork branch `jihad/uxp-RB_20261027` gained six commits today (upstream's lazy images cherry-picked, T-605's stamp, the
T-505 scaler, the helper-thread switches, Jihad's lazy check, T-603's pref) — push the fork with main.

**The owner's rule, asked a FOURTH time: close the USB "Connected" alert every time.** `tools/device/close-usb-alert.sh
[wait-s]` screenshots, finds the alert (both buttons' dark gray + their white labels), taps Close (583,232), proves it
gone; the bench, the scaler rounds, the finger runner, the push scripts and load-error-test.sh call it. Ad-hoc novacom
commands do not: after any EOF/drop, and as the last device step of a turn, run it.

**Trap found today: cards pile up.** Every launch with a `target` opens a NEW Enyo card; a test's close step that never
matched `applicationManager/running` (its reply has a SPACE after the colon: `"processid": "1013"`) left nine Enyo cards.
The daemon held 350 MB, swap was 90 % full, load 10-12, and the USB link dropped on nearly every screenshot. Close the
Jihad cards before a device run (`sed 's/.*"processid": *"\([0-9]*\)".*/\1/'`).

**T-600 DONE** (the card's own page for a failed load, Atlas 0.9.6): by finger on the three shells, an unresolvable host and
a refused port each show the panel; Try Again with the server up loads the page; Wi-Fi Settings opens the Wi-Fi app. Nine
faults fixed on the way (the commit message lists them; the window's failed STOP now counts as a failure in
GoannaRenderPage.cpp, Mochi's retry uses the view's `load()`). Kits: ui-shell R9, mochi-ui R2, mojo-ui R2.

**T-597 DONE, the dev-loop rule for chrome files:** the daemon's startup-cache fingerprint now also covers the files the bundle names in `jihad-watch.list` (the engine's loose files the branch changes, e.g. videocontrols.xml, and Jihad's chrome; 20 files, 35 ms a start), so a binding laid by hand under a running daemon is dropped at the next start even after the old daemon writes its cache back at exit. Still: `push-engine-update.sh --daemon-only` re-lays the BUNDLE's loose chrome, so rebuild the bundle (`make-device-bundle.sh`) after any chrome edit first; a file outside the list (a stock chrome file edited by hand) still needs stop the job, clear `<app>/cache/startupCache*`, start.

**T-505 / T-605 (the eighth scaler build, 17:16-17:38):** the scaler 11.3 fps against the control's 10.5 on desktop Wikipedia (+7 %), no added wrong frames (`docs/rounds/t505-2026-11-09/eighth-build-results.txt`); default is the owner's call (the batch). T-605: both verify rounds read "not comparable: 0", so the frame and its reference shared the tree; the dump shows the frame without the article column at the load's top while the reference has it. Lead: a frame without its parts hides every sticky layer, stuck or not (JihadHideForJob), and the parts list (JihadFixedRectsNow) adds a rect only for a layer with a visible region of its own; a diagnostic (`JIHAD_GPU_DIFFLOG=1`: "hide part …" lines) is in the engine build made during the lever chain, to run after it.

**Certificates:** the forge now answers raw file addresses with a sign-in page; `update-engine.sh` and `audit-roots.py`
read UXP release's `certdata.txt` through git. UXP release = the base, roots identical. Buypass Class 2/3 are on Mozilla's
report for NSS 3.134 (not out; 3.133 newest): printed as scheduled, not a finding; the platform import's list is 108/108.
The device checks re-run (docs/rounds/certs-2026-11-09/): as before.

**Next in order:** the T-505 scaler's eighth build (`VERIFY_FIRST=1 CONTROL_VERIFY=1 rounds-scaler.sh 3`, running at the
time of writing) and T-605's control verify → the lever chain (scratchpad `lever-chain.sh`: -O2, helpers2, nice5,
malloc-nnff, purge5s, the decoder A/B, reduced motion, lazy images, Skia, omni.ja; the -O2 libxul predates T-603/T-605/the
eighth scaler build, all off by default) → T-604's rest profiles (base, nojs) → T-560's record → T-567 → Tier 93 → Tier 94
(T-592, T-594) → Tier 95 → the owner's dialog batch (T-603's default, PGO, reduced motion, lazy images).

## 2026-11-09 — Tier 91 begun: the Atlas references current and weighed, the SDK at 0.4.1 and proven; T-505 at its bound; the low-power baseline script (READ FIRST)

**State:** main at this commit on top of `ed3b5fb6` (pushed by the owner on 2026-11-09 morning with the fork's `91f482f803`;
the `third_party/uxp` gitlink still points before it — the owner's bump). **Two gitlinks are the owner's:** `third_party/uxp`
(the videocontrols commit) and `third_party/webos-sdk-redux` (checked out at `5349208`, release 0.4.1; memory
`feedback-no-submodule-pointer-commits`). **The owner's standing rule of the day:** "whenever you pull in a new dependency
like atlas or uxp, look for things in the new code that we can use to improve jihad browser" — every fetch or pin move is
followed by a reading of the range for Jihad (`docs/REFERENCES.md` for the references, `docs/ENGINE-SOURCE.md` for the
engine, the SDK kit's notes), each item adopt / n/a / owner's call (memory `feedback-weigh-new-dependency-code`).

**T-505 (R3, desktop Wikipedia ≥ 24 fps under a finger) is PARTIAL at its bound:** the Deciding Vote of 2026-11-04 declined
the scaler; the one lever left (the scale choice (a), the tiles at resolution 1 scaled down on the CPU into the bands; T-567
names the same) is asked of the owner in the day's dialog. Everything else in the row is done.

**Tier 91, T-545…T-549 DONE, T-550 READY (the owner's root step).** The Atlas app's origin is webOS-ports' repository
(fast-forwarded `e6cc687` -> `e665566`, tag 0.9.6, 24 commits), BrowserAdapter and BrowserServer carry their 2013 fork parents
as read-only `ancestor` remotes, `tools/host/update-references.sh` fast-forwards every reference checkout and prints what
arrived (refuses on uncommitted changes), `docs/REFERENCES.md` records the heads and weighs the range: **adopt** the
screen-on-while-media-plays hold (Tier 96, T-599: the daemon's audio poll already knows when media plays; the card's
`blockScreenTimeout`); **owner's call** (the dialog): an in-card load-error panel with Retry, BT media keys to page media, the
screen lock during video, BrowserServer's `SetAutoplayWithSound` toggle; the rest n/a (Jihad's IPP print already names the job
and takes the printer's paper; its shells send typed text nowhere; no updater, no Help item; Enyo loaded once). The SDK
submodule is at 0.4.1 (`Current -> ./0.4.1`); `build-novacom.sh` passes `-std=gnu17` (gcc 15's C23 `bool`; the SDK's
`GCC15-C23-BOOL.md`) and built novacom/novacomd into `tools/host/bin/`; on the bench the 0.4.1 client listed, ran, moved a
40 MB file both ways byte-identical, 0.4.1's palm-package built the three .ipks in the container (Enyo 1.0.4 — **the device
now runs the .ipks' payload**, installed by `palm-install` in 161-184 s each, the Enyo one re-laid by a full
`push-variant.sh` with its postinst; `default-check.sh` ×3 faults 0 after), palm-launch launched and closed each card (the
Enyo card seen by eye). **The host's novacomd is still the 0.4 build** (`/opt/nova/bin/novacomd`, root, started
2026-10-15): 0.4.1's Linux code is 0.4's (`WINDOWS-PORT-LINUX-REGRESSION.md`: the libusb-1.0 backend is Windows-only), so the
bench stands; the swap and the `/opt/PalmSDK` refresh are the two root commands handed to the owner (T-550's row).

**2026-11-09, late morning (after the usage-limit reset):** Tier 96 BUILT in all three shells and the daemon, waiting
for the device: T-599 (the screen held on while media plays: the daemon's `media-playing` and `video-playing` notices,
each shell's `blockScreenTimeout`), T-600 (the card's own page for a failed load), T-601 (Bluetooth media keys through
the daemon's new `mediaKey` method), T-602 (the screen lock over a playing video; Mochi gained stage hooks), T-603 (the
engine's `jihad.media.autoplayWithSound`, a Settings row; built ON = today's behaviour, the default is the owner's).
Tests written: `tools/device/finger/screen-hold-test.sh` (turns the display's onWhenConnected off for its run: the card
dev loop sets it on), `tools/device/finger/load-error-test.sh`, `suite/screen-lock.test` (its chrome positions are
estimates: check its shots), `tools/device/rest-profile.sh` (T-604: the stall sampler with timestamps over the rest
window, `stall-resolve.py --from --to --merge`). The scaler's sixth build (NEON per pixel) drew at 211 us a row, no
better; the seventh (two passes: a NEON vertical blend, then a packed-word horizontal lerp) was in its rounds. The -O2
engine (T-556) builds in its own objdir (`mozconfig.goanna-arm-O2`, `build-goanna-arm.sh all 4 mozconfig.goanna-arm-O2`).

**Where the day stopped (2026-11-09, ~10:00, the session's usage limit):** two jobs were still running — the T-505
scaler's SIXTH build (the bilinear sample in NEON) on the device in `docs/rounds/t505-2026-11-09/rounds-scaler.sh`
(verify first, then 3 interleaved control/scaler rounds; its log `scratchpad/scaler-rounds6.log` is gone with the
session: read the round files in the directory root with `wiki-rounds-table.py` and the census lines), and a libxul
build on the host with the lazy-image lever (`jihad.images.lazy`, T-558) — NOT pushed; `make-device-bundle.sh` then
`push-engine-update.sh enyo` when it is wanted. **The engine tree (`third_party/uxp`) holds UNCOMMITTED work on the fork
branch:** the scaler (CompositorBridgeParent.cpp, `JIHAD_GPU_CPU_SCALE=1`, five builds measured — the scalar sample
200 ns a pixel, no gain; the NEON sample unmeasured), the JS helper-thread switches (HelperThreads.cpp, T-556), and
upstream's lazy loading carried scroll-driven behind the pref (HTMLImageElement.cpp/.h, nsGfxScrollFrame.cpp; the
cherry-pick of 7574161abe is staged). Commit them on `jihad/uxp-RB_20261027` once the NEON rounds say what the scaler
is worth (the owner's "kept only if it moves the rate"); the engine branch is then 8 commits past `UXP_PIN` (0077):
`build/engine/patch-queue.sh --add` each and `update-engine.sh --pins` go with the owner's gitlink bump (the pin check
wants both). **Device state:** Enyo runs the fifth scaler build (default off) + the stamped daemon with the purge
switch (`770da53f`); Mochi/Mojo the earlier stamped daemon (`61a71464`) and the .ipks' engine; three USB drops today
under Wikipedia finger rounds (the scripts wait and close the alert). **The owner's two root commands (T-550), not yet
run:** `sudo third_party/webos-sdk-redux/Current/install-sdk-linux.sh` (choice 1) and `sudo install -m755
tools/host/bin/novacomd /opt/nova/bin/novacomd && sudo pkill -x novacomd && sudo -b /opt/nova/bin/novacomd` (with the
device idle). **Next in order:** T-505's NEON verdict → T-556 (the helper levers re-run interleaved, `LEVER_B=baseline`;
then -O2, a full rebuild) → T-557 (`MALLOC_OPTIONS=nnff`, `JIHAD_PURGE_AFTER_LOAD_MS=5000`, each interleaved, ONLY=wiki)
→ T-558 (lazy images measured on `jihad-lazy-images.html` with `GPREF=jihad.images.lazy=true`, reduced motion on two
animated pages via `PAGE=`, the VP9 A/B with `yt-levers.sh`-style prefs) → T-559, T-560, T-604, T-605 → T-567 → Tier 93.

**T-555, the low-power baseline, begun:** `tools/device/lowpower-bench.sh` (RUNS=5; the T-502 spike helpers with
`JIHAD_INJECT=1 JIHAD_GPU_TIMELINE=1`): per run desktop Wikipedia's first content frame to idle with the main thread's
calls (count, ≥100 ms, max, sum), the daemon's RSS/PSS at idle and 30 s later, the scripted pan's rate (gap-trace), the
jsbench page's five timings (from the title the daemon logs), the long page's pan rate, and the daemon's start to first
content frame cold (page cache dropped) and warm — the daemon now stamps the timeline with `daemon main` (Main.cpp) and
`first painted frame` (BrowserPageGoanna.cpp) so start-to-first-frame reads off one clock. Rows in
`docs/rounds/lowpower-2026-11-09/lowpower-bench.tsv`, logs beside them, medians with spread at the end; the numbers go into
`docs/research/lowpower-uxp.md` as R1's baseline (the row's status says where it stands).

**Device state:** the three variants installed from today's .ipks (adapter impls `5a99f5ce`/`c6b677d7`/`b866c7ae`, the
2026-11-08 build), the daemon `61a71464` (the timeline stamps) pushed daemon-only to all three with the bundle's chrome
(videocontrols.xml patched, from the rebuilt bundle `4d2e0c0c`), the upstart jobs running the GPU path; `enableALS=false`
persists; the sensors run. The Enyo app's version on the device is 1.0.4, Mochi/Mojo 1.0.0.

## 2026-11-08 — Tier 94: the stall WITNESSED and held; T-590, T-591 DONE; T-593's gate built (READ FIRST)

**State:** main at this commit on top of `973a2fc1` (the engine unchanged at the fork's `14dc1e2d7a`). **Not pushed**
(the owner's: `bash .cavekit/handoff-2026-11-03/push.sh`, Gitea only). The device: the three daemons of this head
(daemon-only pushes: the daemon, the components, goanna.js; **the .ipks are not rebuilt**), `stopAutoplay` back at its
default on Enyo, no hand daemon, the USB alert closed after each drop.

**The owner's afternoon (2026-11-08), the standing rule from here on:** "instead of asking me about order do things in
chronological order with the purpose of covering all potential bases for issues and enhancements" — the build site's
open rows oldest first, nothing skipped, no "which first" questions; what remains for the owner (defaults, permissions,
facts only they have) goes through the interactive dialog, batched. Answered that way the same day: a **stock 3.0.5
TouchPad is coming** (the stock-only criteria stay open until it is on novacom; then their rows run); the Flash R4
Persona round on Ruffle-forcing sites **may run**; `jihad.youtube.stopAutoplay` ships **ON**; the light sensor's fix is
the `enableALS` pref (below); Tier 53's T-289 — **a single tap is to engage a Flash movie**, not the double tap (a rework
of the adapter's latch, in its turn); T-291 signed off on the suite's evidence; T-310 — the owner's Epson prints
(2026-10-05's evidence; the Print dialog's list by finger joins the suite, no paper per round); T-414 done by the
owner. The queue, chronological: Tier 53's "human at the device" rows (2026-10-01) re-read against the finger suite
and the gaps scripted (download-list, xpi-confirm, media-controls, keyboard-keys, keyboard-arbitration), T-505, Tier
91 (T-545…T-560), T-567, Tier 93 (T-576…T-583, with T-574's Persona round), Tier 94 (T-592, T-594).

**Tier 53 taken by the emulated finger (2026-11-08, evening; the owner's order: chronological, every base).** The
2026-10-01 human-residue rows are closed on the suite's evidence (build-site Tier 53 has a Status column now; T-310, T-317,
T-414 closed too; hearing, a real pinch and a physical turn folded into T-566). What it built: `suite/download-list`,
`xpi-confirm`, `keyboard-keys`, `media-controls`, the `touch SEL` and `measure SEL` verbs, `expect file`, a per-shell step
prefix (`mojo: wait content …`). What it changed: **T-289, the owner's "single tap should engage"** — the first pen down in a
movie sets the latch (`handlePenDown`), the keyboard comes with a double tap on the engaged movie (`startLockKeyboardTimer`,
350 ms), the engaging tap is left unconsumed by `handlePenClick` (a consumed click ends the host's tap sequence and the
double click never comes), the latch's notice to the card waits for the pen up and the Enyo shell's hint is `enyo.jihadToast`
(the framework's modal popup took the engaging tap's release, the non-modal one ate the drag's moves), the double tap's
smart-zoom request still goes out so the daemon's `focusPlugin` moves the movie from under the keyboard — but the daemon
answers no zoom for a point in a movie (`smartZoomRequest`), and the content-scroll window is 12 s (Enyo's keyboard is
late). Enyo's Downloads tab listed nothing: enyo.WebView is a wrapper and its inner BasicWebView is the plugin's listener
(`app/source/JihadWebView.js` binds the four download callbacks onto it; the engine-download list in `BrowserApp.js`).
The daemon's `anon:<host>|<name>` lookup walks native anonymous content and matches a class token too (`FindAnonPart`;
a `<video>`'s bar is NAC under a `<videocontrols>` the XBL accessors never reach), and a bare id is accepted as the host.
`clickAt` sends the pointer's move before its press (hover, mouseover: videocontrols' bar comes back on it). The engine's
`videocontrols.xml` (third_party/uxp, a submodule commit) shows the bar on pause and keeps it while paused. **The dev-loop
trap of the day:** a chrome file pushed under a RUNNING daemon is undone — the engine writes its startup cache (the
compiled binding) back at exit; `stop jihad jihad-mochi jihad-mojo`, clear `<app>/cache/startupCache*`, `start` (T-597) — and `push-engine-update.sh`, `--daemon-only` included, re-lays the
engine's loose chrome bindings from the BUNDLE, so rebuild the bundle before the next daemon push or the hand-pushed
file is gone again (it was).
Kits reworded to the first-tap model: cavekit-flash.md R5, cavekit-addons-extensions.md R7, cavekit-input-bridging.md R7
(three criteria closed). Open from the pass: T-596 (Mojo lists a download one run late), T-597, T-598 (volume and scrubber
drags by finger); T-285 closed 2026-11-09 (media-controls passes on the three shells; the slider drags are T-598, `media-scrub-drag.test` reads `known`). The device runs the new adapters (push-adapter.sh), daemon and binding; the
bundle is rebuilt; **the three .ipks are not** (build-variant-ipk.sh when a package is wanted). `novacom run
file://bin/sh -- -c 'a b'` splits on spaces: feed the script on stdin.

**The stall, named.** Two stresses (the watch page playing in Enyo, Learn to Fly 3 in Mochi) dropped the USB link for
156 and 80 s. The first showed, from the syslog's own gap, that the WHOLE user space got no CPU for 3 minutes while the
kernel ran: syslogd, powerlog, novacomd at nice -4 — so CPU priority between the browser and the UI was never it (the
daemons run at nice 5 now anyway, oom_adj 5, set in Main.cpp before the first thread; the players inherit both).
`tools/device/finger/stallwatch.c` (SCHED_FIFO 60, mlocked, a line a second: lateness, the CPU split per core, swap
in/out, faults, the I2C error interrupt, /proc/diskstats per volume, the named pids' state and wait channel, the
D-state tasks) witnessed the second: **the eMMC's queue** — iowait 85-100 %, swap-OUT 200-1400 pages a second, kswapd0
and pulseaudio in get_request_wait, kjournald committing, syslogd, the daemons, the window server and the FUSE cryptofs
all in sync_page, the second core offline. One card carries the swap partition, /var (ext3 + journal), the cryptofs
(the profiles, the HTTP cache taking the video's segments) and /media/internal; the swap storm plus the write-back
fill its queue and every page fault of every process waits seconds. Enyo (173 MB) and Mochi (176 MB) held the share
TOGETHER while neither daemon did alone, so the guard never shed. Built: the guard sums the browser's processes
(`jihadBrowserTotalKb`) and the largest group sheds when the whole holds the share; it counts swap-outs with the
swap-ins; the thresholds are prefs (`jihad.memory.flushKb/floorKb/swapinPages/shareKb/budgetKb`, environment words
for a run). The third stress held: the player shed at 374 MB together, the watch page at 421 MB at the swap's onset,
then 10 minutes at load 2-4, 73 of 73 USB probes (worst 274 ms), the witness never late. `jihad.cache.noDiskPaths`
(default `googlevideo.com/videoplayback`): a video's segments never written to the disk cache — pushed, not yet
measured by a stress. `docs/rounds/headroom-2026-11-08/notes.txt` has every number.

**The device's own fault, found on the way (the owner's):** the ambient light sensor (I2C 0x44) is not connected;
sensord polls it ten times a second, the controller's error interrupt fires 238 times a second (562 million since
boot), the kernel logs 45 lines a second about it, so `/var/log/messages` rotates every 2-5 minutes and holds ten
minutes; at idle the system time is 12 % and sensord has 25 hours of CPU in 16 days. Memory
`touchpad-dead-light-sensor-i2c-storm`.

**The light sensor, the fix (the owner's ask of the same day, settled 2026-11-08):** webOS 3's own switch,
`luna-send -n 1 palm://com.palm.systemservice/setPreferences '{"enableALS":false}'`. LunaSysMgr's
`DisplayManager::slotAlsEnabled` releases sensord's light-intensity subscription and sensord stops polling the dead
chip; the pref persists in `/var/luna/preferences/systemprefs.db`, `true` reverts it. Measured at idle over 10 s: the
log 1053 → 4 lines, sensord 20.8 → 16.2 % of a core — the same as the Preware patch built first that day (commit
8eb396c1, `packaging/patches/touchpad-light-sensor-off/`, dropped from the tree at the owner's choice: it fitted only
the TouchPad's two `/etc/usd/usd_topaz-*.xml` files at CE 3.1.0's md5s, the pref fits any webOS 3 device). No
community patch ever existed (the 3.0.5 webos-patches feed, webOSArchive/webos-patches, the Internals wiki and the CE
repo checked); on stock 3.0.x this was Screen & Lock's auto-dim toggle, on CE nothing references `enableALS`, so
luna-send only. The ~400 interrupts a second on line 183 stay: the live sensors' transfers, not errors. The device is
left with `enableALS=false` (set 2026-11-08) so the headroom numbers no longer carry the flood.

**T-593:** `jihad.youtube.stopAutoplay` (default on, a settings row): on youtube.com a `play()` is refused
(NotAllowedError) unless a TRUSTED mousedown, click or keydown came within 30 s — the engine's own gate passes any
element a tap has played once, YouTube keeps one video element, and the watch page's own start went through a
scripted `element.click()` until `isTrusted` was required. Measured on the device: a finger tap reaches the page as
pointerdown/mousedown/mouseup/click, all trusted; a pan reaches it as nothing; YouTube's play() comes 1.9 s after the
click. At a video's end YouTube NAVIGATES to the next (a "mix") by its own SPA and nothing in the page's persisted
state stops that (the PREF cookie's f5=30030 is rewritten by YouTube to 20030; no autonav toggle exists in this site's
DOM): the next page loads, its player waits paused. The mobile feed has no video elements at all (no previews). **R4's
drop bar is NOT met:** a 60 s play at 360p drops 22.7 % of its frames (the main thread 35-84 % of a core, the daemon
1.0-1.2 cores); the row cap `jihad.youtube.maxRows` binds at the API (height 360 refused under 240) but YouTube's
mobile player picks its ladder by bandwidth regardless and played 640x360 anyway — the bar waits on T-594's hardware
decoding or the owner's word.
Suite scripts `youtube-no-next` (PASS on the three shells: the tap's play in 1.7-2.0 s, nothing for 70 s after the
end, the URL unchanged — with the gate on YouTube does not even navigate) and `youtube-feed-no-preview` (the mobile
feed has no video elements; its first runs failed because the GUARD stopped the feed page: a feed alone beside two
idle daemons crossed the share while the kernel swapped the idle ones out at 256+ pages per poll — the swap threshold
`jihad.memory.swapinPages` is 1024 now, the storms' size) with the new `probe NAME 'JS'` verb
(`expect probe-has TEXT`) and `wait quiet PATTERN SECS` (the absence of a line); the compat component runs
`jihad.compat.probe` on demand in every live top document when the pref changes (trace mode) — the inject channel's
`jsurl` is refused silently by a page's CSP (YouTube's), `tools/device/finger/README.md`.

**Also built:** `detached-run.sh` (a device test detached from its session, the USB probed every 10 s, the log pulled
after), `player-exit-test.sh` (a player exits 32 s after its card, 0.65 s of CPU), `atlas-probe.sh` (Atlas on the feed:
one to two cores, 395 MB), `yt-levers.sh` (T-592's levers three runs each: fonts, telemetry via
`jihad.blocking.extra`, the heap cap, parallel parsing, Ion, lite off), the memory page's `&swf=` for the players'
step; the home feed's baseline (a full core, 351 MB, 229 MB kept after the card).

**Next (in order):** T-592's levers (`tools/device/finger/yt-levers.sh base fonts telemetry heap parsing ion nolite`,
about 30 minutes of device time, then the kept ones per site and the finger tests of feed/search/watch/play/comments);
T-594 (the OMX probe: a glibc-2.8 helper process, the cross-ABI trap); T-579 (Flash sound behind a card); then T-576's
remaining rounds.

**Traps:** a `-n` after novacom's `--` is taken as its own option (`tail -1`, not `-n 1`); the device has no `base64`
(yt-play.sh's probe is pre-encoded now); `headroom-stress.sh`'s old t= was nominal (each loop 10 s real) — it is real
time now; a heavy test through dev-sh.sh dies with a USB drop — `detached-run.sh`; after any drop or replug tap the
USB alert's Close (583,232) first.

---

## 2026-11-07 — Tier 94: the memory guard, YouTube measured; the README and kits swept

**What started it.** In T-576's games round a tap reached Learn to Fly 3's sponsor link; the Enyo card went on to a
YouTube watch page, the daemon grew to 268 MB, swap filled and the TouchPad dropped off USB until the owner replugged it.
The owner: "make the browser more efficient, especially youtube, so this doesnt happen in the future", then "see if
atlas does any youtube tricks". New kit `cavekit-device-headroom.md`, Tier 94 (T-590..T-595); T-576 paused at its
first full Enyo round. Numbers and tables: `docs/rounds/headroom-2026-11-07/README.md`.

**Built (daemon and components, pushed to all three shells by `push-engine-update.sh --daemon-only`):**
- The memory guard, `EngineHost::CheckMemoryPressure`: past the old 48 MB flush, if this daemon and its players hold
  the larger of 128 MB and 35 % of the RAM and memory stays short (under 24 MB, swapping in over 256 pages per 5 s
  twice running, or past half the RAM with under 96 MB left), it ends its Flash players, then stops its most recently
  navigated page (`BrowserPageGoanna::ShedNewestPage`), which becomes `about:stopped?url=…` (a replacing load, so
  nothing stays in the back-forward cache); `jihad-memory-shed` makes the blocker component collect at 2 and 6 s.
  oom_adj 5. Overrides `JIHAD_MEM_FLOOR_KB`, `_SWAPIN_PAGES`, `_SHARE_KB`, `_BUDGET_KB`. Test:
  `render/goanna/test/jihad-memhog.html?mb=700&rate=10` with `tools/device/finger/headroom-test.sh` (detached).
- `jihad.youtube.lite` (default on, a settings row): on youtube.com the player is offered H.264 only, at most 480
  rows and 30 fps (the h264ify technique, `components/jihadWebCompat.js`). YouTube already picked 144p-360p H.264 here.
- Diagnosis switches, off by default: `jihad.blocking.trace` (every load a page asks for), `jihad.compat.activity`
  (timers, frames, listeners, promises timed per 10 s), `jihad.compat.probeDelay`. Probe: `tools/device/finger/page-probe.sh`.

**Found:** the watch page holds a full core for minutes; its profile (the stall sampler, `JIHAD_STALL_SAMPLER=20`):
its own JavaScript 35 % (compiling 18 %), collection 8 %, paint and style 4 %. Atlas gets the desktop site and does
worse (1.6 cores, 483 MB, still grey). **The stress (`headroom-stress.sh`) froze the screen** at load 14 with memory to
spare, when the trailer ended and YouTube started the next video while Learn to Fly 3 played in Mochi: the daemons run
at nice 0, LunaSysMgr and WebAppMgr at 5. **The owner heard YouTube but not the Flash game behind it** (cavekit-flash R9).

**Next (in order):** the daemons and players at nice 5 and oom_adj set at startup, rebuild, the stress again (T-591);
stop YouTube's next video and previews starting by themselves (T-593); the JIT levers on the watch page (T-592,
e.g. Ion off or a higher warm-up); the Flash sound behind another card (T-579); then back to T-576 (the stock and
software-path rounds, Mochi, Mojo, the soaks).

**Traps:** host `/tmp` is a 16 GB tmpfs, 95 % full of old session scratch (the owner's to clear): the push's libxul
staging failed with "No space left", silently leaving the old daemon; use `TMPDIR=~/.cache/jihad-push-tmp`. The device
has no `base64` (encode on the host). A card opened within 30 s of the last one closing reuses its Flash player
(`dom.ipc.plugins.unloadTimeoutSecs`). A USB replug brings up the "Connected" alert like a LunaSysMgr restart does.

**The sweep (the owner: "do a sweep to remove irrelevant or duplicate information in readme and kits").** The
README is in the owner's voice (direct, 2000s homebrew); `tools/readme-progress.py` now counts all 36 kits (nine were
missing: it said 98 %) and refuses a kit in no area. The kits' evidence notes were compacted; what was cut is verbatim
in `context/kits/archive/<kit>-history.md`. No criterion or checkbox changed.

---

## 2026-11-06 — T-565 DONE: the finger suite whole, on the three shells; eight real defects found and fixed; next Tier 93 (READ FIRST)

**State:** main at this commit on top of `9a8f933d` (the engine unchanged at the fork's `6d621405dd`). **Not pushed**
(the owner's: `bash .cavekit/handoff-2026-11-03/push.sh`, Gitea only). T-566, the owner's comparison round, is
BLOCKED-EXTERNAL and open whenever the owner wants it: the suite's report is
`docs/rounds/finger-2026-11-05/t565/finger-report.md`, the list `docs/FINGER-TESTS.md`.

**The round of record:** 69 scripts, 197 runs, one command (`tools/device/finger/finger-run.py --with internet --round
<dir>`; `--merge` runs some again into a round's report, marked (rerun)). Enyo 55 pass, Mochi 56, Mojo 54; 7 known
(T-567's bands under a flick), 10 a person's, 3 by a tool, 12 not run with the reason; no failure stands. The numbers
per shell for the pans, flicks and pinches are in `cavekit-gpu-rendering.md` R12.

**Found and fixed by the whole runs** (T-585, T-569; `docs/rounds/finger-2026-11-05/notes.txt`): about:addons' search
field dropping the keyboard on a tap again; the tap lost after a long press's popup (all shells); Mochi's page tap
leaving the address's keyboard up; find as you type losing the word at the next letter; Mojo's flick not coasting and
its first flick dead; 60 px at the foot of Mojo's page dead to taps; desktop Wikipedia falling to 768 wide and zoom 1.0
on a repeated size or the keyboard (T-569, not the keyboard's as first read); an emptied number field writing 0.
`browser.sessionhistory.max_entries` was 0 on all three profiles, so Back was off on the bench, source unknown; it
is back at the default and `device-check.sh` fails on a 0.

**The review:** Codex over the product diff, seven findings, all taken (`t565/codex-review.md`, the notes); one left
on purpose: a find match inside a text control keeps its own selection, so the next letter moves on to the next match.

**The device:** daemon `eade9450`, adapters enyo `d2c77393`, mochi `736b1213`, mojo `ba60bfcf`, the Mochi and Mojo card
files and `preferences.js` by novacom; libxul `041a11fd`. **The .ipks are not rebuilt**: the full device build carries
this (`make-device-bundle.sh` first, or `push-engine-update.sh` pushes the bundle's old `preferences.js` back: it reads
the bundle, not the source).

**Traps (not in the source):** never restart LunaSysMgr bare: `tools/device/finger/sysmgr-restart.sh` kills, waits, taps
the USB alert's Close and takes the screenshot in one script (the owner asked twice); fbstream never sees that alert or
the system keyboard. `Mojo.Event.stopListening` with an unset handler throws and takes the rest of a setup function with
it. A page in the profile's cache asks no proxy for anything: a proxy test goes to a path no round has loaded. A network
that fails for a few minutes fails every real site's script: read the frame before the code. The scripts' lessons are
in `tools/device/finger/README.md`.

**Tier 93 begun (T-570, T-571, T-572 DONE, commits after T-565):** the corpus by manifest and tool
(`tools/host/flash-corpus.py`, 61 titles, the cache ~/.cache/jihad-flash), the instrumented movies assembled in the tree
(`make-instrument-swf.py`), the library's plugin checks, each proven against planted movies on the three shells
(`suite/self/flash-*.test`, run with `--self`). They found three more: **the player had no sound since 2026-08-15** (the
bundled Jessie libasound cannot load its pulse plugin; out of the bundle now, `device-check.sh` fails if it returns, **the owner
should hear `jihad-audio-long.swf`**), a dotted focus ring on a tapped movie, a pinch's zoom kept on the next page in every shell.
Measured: a movie's own count is 9.0-9.3 fps for 10, 12.5-13 for 15, about 23 for 30; T-573 says whether the stock browser does
better. Port 8078 on the host is `jihad-identity-server.py`, not free: the corpus is served on 8097 by hand so far (T-574's).

**T-573, T-574 DONE, T-576's rate work done (2026-11-06).** The first comparison had many games at half the stock browser's rate; now most match it or beat it (Bloxorz 27 against 31.8, Bubble Tanks 37.6 against a stock reading of 9.9 to 32, Helicopter 28 against 30, Duck Life 26 against 1). What it took, in the order of cost, all in `memory: jihad-flash-frame-budget`:
- the sync `Show` waited 14-17 ms on the daemon's main thread: `JihadShow`/`JihadShowDone`;
- the child's glib pump posted its next run 16 ms after a frame's work ended, capping a movie at 27/s, and ran frames with no draw between: 4 ms while playing, and it stops at a posted draw;
- **the plugin lane** (`BrowserPageGoanna::pluginLaneFrame`): the plugin the only change, zoom 1, nothing over it by a display-list proof: the child's surface goes straight into the slot, one copy, no paint, no compositor, and the answer that frees the surface is what paces the player. The daemon went from 84 % of a core to 23 %.
- `gconv/` in the bundle, `GCONV_PATH` from the daemon: SWFs older than 6 convert their text with iconv, which loaded the device's glibc-2.8 module into a 2.23 process and jumped into nowhere (Helicopter, Virtual Piano killed the player).
- `fbstream -C` read a quarter of the pixels twice per flip, 25 % of a core: one pass over a sixteenth; **all rates before d98a45b5 are with the heavy sampler and are not comparable.**

Traps: on the GPU path widget damage is NOT the page's change signal: the page paints its layers itself at the refresh and the daemon sees only `CompositorSeq`; a DOM change gives no `TakeDirty`. The plugin's invalidation moves that count too, so the lane stops it (`jihad_plugin_lane_set`). **Flash's full screen turns the whole system to landscape and leaving it does not turn it back, in the stock browser as well**: only the accelerometer does, so on a bench every later script fails until a system manager restart (`suite/fixtures/portrait-after.sh`). A tap on website-viewer raises a confirm dialog; closing the card under it leaves the daemon opening no plugin until it restarts (T-580's first item; the stock browser does the same). flash-corpus.json's `no_tap` keeps the round off it. The stock numbers of the blank tail in that round want taking again (`title-round.py stock --only ...`, after `stock-bench.sh up`).

**The owner's:** whether a round may try a changed browser identity on the sites that turn this browser away (cavekit-flash R4's last item): this session's permission system refused it as getting past a site's check. Real sites as they stand: `docs/rounds/finger-2026-11-06/t574/flash-sites.md`: Orisinal and BubbleBox play on real Flash in all three shells.

**T-575 DONE.** A double tap on a movie engages it (hold, drag and keys go to it, the keyboard comes up); a tap outside releases it. **None of that had ever worked**: the adapter validated the rect message against `InteractiveWidgetRect.schema`, which it could not find, and dropped every rect without a word. The schema is in the adapter now. **`JihadFlashKeysPatched` patches libflashplayer.so in memory**: its handler (0x44970) takes `chr` or else the raw code, refuses anything over 254, and treats the rest as text, so no code reaches ActionScript's 37-40, in the stock browser either; its key constructor's table (0x192468) has them, and the patch routes 0x91-0xA1 there, every instruction checked first. webOS's 0xE0A0-3 go through that. The keyboard's joystick (at 702,757) is the arrows.
Traps: **a run killed by `timeout` leaves its card open with its movie playing**, and every later number is wrong (load 10, a movie at half rate) until `daemon-stop.sh` for each shell: never put a time limit on finger-run. A scroll of the page's own within 1.5 s of the card's last position is taken for its echo and never reaches the card. This embedding's window takes a new size with no `resize` event. `win.setInterval` from the chrome script does nothing: an nsITimer. A window.resize-less card; the card is deaf after a lost touch-end. novacom now and then answers `unable to find device` for a few seconds with the device up.

**Next:** T-576's per-game scripts (the bindings now exist); Mojo runs some 15 % below Enyo and Mochi on the same title, unexplained; the player's full-screen hint (T-581); T-580's confirm-dialog defect. T-567's structural choice (the owner's), the full device build, Tier 91's kits. **The adapters changed: the .ipks must be rebuilt to carry them, and to carry `gconv/`.**

## 2026-11-05 — T-564 DONE: the script form and the runner of the finger suite; next T-565

**State:** main at this commit on top of `ff13d911` (the engine unchanged at the fork's `6d621405dd`). **Not pushed**
(the owner's: `bash .cavekit/handoff-2026-11-03/push.sh`, Gitea only): this commit (and `ff13d911` if not yet).

**Built (`tools/device/finger/`, the README's "The suite" section):** `finger-run.py` — the lint over
`suite/*.test`, the owner's lock (`touch /tmp/jihad-owner-testing` on the device before testing by hand; the runner
refuses and says so), one device session a script (daemon-start.sh on the script's page with prefs.js copied first,
the steps compiled onto fingerlib.sh, one dev-sh.sh call), the failed checks' frames as JPEGs under `<round>/kept/`,
daemon-stop.sh after every script (the hand daemon gone, prefs.js put back whole, the dumps and scratch removed, a
leftover device script killed and removed, the job back), `device-check.sh` at the end (jobs, no hand daemon, no
hook, no gate, no /tmp leftovers, no scratch, Default look by getTheme, No proxy by network.proxy.type), the report
`<round>/finger-report.md` + `.json`. The script form: header lines (id, shells, page, prefs, kit, person), then
launch / wait <mark> [bound] / calibrate / gestures / expect <check> / sample / shoot; no sleep (the lint refuses it, a
plain expect after chrome/hold/dtap/pinch with no wait, a tap at a coordinate, a wrong arity).

**Measured (`docs/rounds/finger-2026-11-05/notes.txt`):** 13 runs in 11 minutes — 9 passes (pan-long-drag, keyboard-address and settings-tabs on each of Enyo, Mochi and Mojo), 3 a person's (the accelerometer), 1 failure (the deliberate one of suite/self, its frame kept as kept/enyo-deliberate-fail-7-text_.jpg) — and the device check 26 of 26 ok at the end. The lock: refused, exit 3.

**Next:** T-565 (the suite: every reachable item of `docs/FINGER-TESTS.md` as a script with an id in each shell it
names; the slow-human variants — the dialog answered at 8 s, the job stopped before a persistence check; the pan at
three speeds, the jittered and the paused drag as gestures of the library; the list regenerated from the report; the
kits' citations by script id), then T-566 (the owner's comparison round). Then the full device build when the GPU
fixes settle; Tier 91's kits.

**New kit (the owner, 2026-11-05):** `context/kits/cavekit-flash.md`, "comprehensive testing and completion of flash support, with
autonomous finger tests, on a variety of flash games, apps, and videos": a declared corpus (24+ games, 8+ apps, 8+ videos, kept
out of the repository), instrumented movies, the stock browser on the same files as the bar, three shells. Tier 93, T-570 to
T-584, stands on T-565; it takes over the open Flash criteria of addons R7, input-bridging and offscreen-rendering. Its bars
are first numbers, to be revised by T-573's stock round.

**Traps:** write a selector with spaces in single quotes in a script (`tap 'sel:#content p'`); the first round's
calibration tapped the whole content block from an unquoted one and scrolled the card 10 000 px. `expect
region-changed REGION [SAMPLE]` — the name is automatic, not the walk's first argument. A card launched while another
shell's job daemon is coming up loads slowly: daemon-start.sh waits for the page's load done (60 s).

**Device state:** the three variants on their upstart jobs (device-check.sh clean at the suite's end: 26 of 26 ok, 09:03);
the default engine (libxul `041a11fd`) and daemon `22b50854`; `/tmp/finger` and `/tmp/fbstream` on the device; no
lock file, no round scratch.

## 2026-11-04 (afternoon) — T-563 DONE: the check library and the geometry of the finger rounds; next T-564

**State:** main at this commit on top of `0179c052` (the engine unchanged at the fork's `6d621405dd`). **Not pushed**
(the owner's: `bash .cavekit/handoff-2026-11-03/push.sh`, Gitea only): this commit.

**Built (`tools/device/finger/`, the README's "fingerlib" section):** `fingerlib.sh`, the device-side check library
(busybox sh; a test's host wrapper puts it ahead of the test's body and runs the whole as one script in one novacom
session): the oracles (the inject channel's `rect`/`gettext`/`getpref`, the daemon log's clickAt, load done, painted,
setZoomAndScroll, dialog lines; the window server's `IME: … focused: N` line for the keyboard), the frame checks
through `fbstream -Q X0,Y0,X1,Y1` (distinct colours, an order-sensitive hash, one-colour rows — no brightness
anywhere), waits on marks with bounds (fl_wait, fl_wait_pref, fl_wait_rect, fl_wait_settled), the geometry (a tap
names an element: its rect × the zoom − the card's scroll + the calibrated top − Mojo's bar while it is away;
`fl_calibrate` stops the round when the table's page-top constant is off by more than 10 px; `fl_chrome` the per-shell
table; `fl_pick` the picker rule), the verdict lines `CHECK ok|FAIL NAME: evidence` (a failure keeps the shown page
under `/media/internal/jihad-finger/`, pulled by the wrapper). `daemon-start.sh <shell> <url>` / `daemon-stop.sh` run
the shell's daemon by hand as the job does plus the inject channel and the GPU log (the card launched once the daemon
serves YAP). `fingerlib-check.sh [shell] [plant]` is the library's own round; `prefs-finger-walk.sh [shell]` the
settings walk on the library, one pane a session, all three shells.

**Measured (`docs/rounds/finger-2026-11-04/notes.txt` "T-563"):** the library's round Enyo 15 of 16, Mochi 14 of 16,
Mojo 16 of 17 (the one failure each is the deliberate one, its frame kept and looked at); the plant: "off by
20 px — the round stops", exit 3; Wikipedia at 0.6882 measures the same page top as the long page at 1 (the zoom in
the geometry right); Mojo's header rule measured by taps: the bar (45 px) goes with the page's first move — a drag,
a flick, a cardscroll that moves the view — and stays away (cardscroll 0 leaves the top at 28) until a load or a
drag down at the top (73); the library keeps that state. The walks: Enyo 62 of 62, Mochi 62 of 62, Mojo 62 of 62 (the five tabs and the 57 rows each, every pref changed and put back by the finger on its own control, no pref left changed; 13-15 minutes a shell).

**Found:** T-569 (Mochi): after the keyboard is dropped by a page tap the next page loads in a keyboard-sized window
(768x655) and ends at zoom 1.0 where Enyo and Mojo show 0.6882. **A trap of mine:** busybox sh functions share one
namespace — the library's wait reset the walk's backspace counter and the walk sent backspaces forever; it looked
like a novacom stall for an hour (the memory note corrected). Every function now declares `local`; a test body must
too. `gettext` takes a bare selector (the `sel:` form is `rect`'s). The syslog rotates under a round (the keyboard
check falls back to the daemon's editorFocused line while it is away). A still region ends at column 756 (the scroll
indicator) and an element's region drops one row at each edge (the edge's shade). A finger's tap on a field raises
the keyboard, which covers the lower 290 rows: a tap aimed there reaches no clickAt — the library reads the keyboard's
state (fl_kb) and keeps taps above row 700 while it is up.

**Next:** T-564 (the script form and the runner: launch / wait-for / gesture / expect / shoot-on-fail, one device
session per script, the owner's lock file, the restore after every script, the report, the end-of-suite device check,
the no-bare-sleep lint), then T-565, T-566; then the full device build (daemon + three adapters + .ipks) when the GPU
fixes settle; Tier 91's kits.

**Device state:** the three variants run the default engine (libxul `041a11fd`) and the daemon `22b50854` on their
upstart jobs (daemon-stop.sh after every round; the `.ipk`s NOT rebuilt). `/tmp/finger` and `/tmp/fbstream` (the -Q
build, pushed by every fingerlib-check run) on the device; no round scratch left (`/media/internal/jihad-finger`
removed by the wrappers).

## 2026-11-04 (midday) — the Deciding Vote: the CPU bands the GPU path's DEFAULT, the resolution switch off, no scaler; next T-563

**State:** main at this commit (the engine gitlink at the fork's `6d621405dd`, patch 0077, the pins moved) on top of
`73a33761`. **Not pushed** (the owner's: `bash .cavekit/handoff-2026-11-03/push.sh`, the fork branch first, Gitea
only): main `fdc7e73d`, `76b4de8d`, `25eee48f`, `70d3af44`, `345f1deb`, `16b2ec6d`, `73a33761` and this commit; the
fork `3b2c3fdf`, `928649199e`, `88a1b3eaaf`, `6d621405dd`.

**The call:** the owner had the next step put to Codex as a cavekit Deciding Vote (`docs/rounds/finger-2026-11-04/
codex-deciding-vote.md`, its prompt beside it; `context/impl/impl-review-findings-t505-cpubands.md` records it). Of
the morning's four options Codex picked **2** — the engine's switch on, the daemon's off, no scaler, on to T-563
(second choice 1, the scaler) — with a condition: the kept tile locks' memory measured before the default ships. Done
(`docs/rounds/finger-2026-11-04/notes.txt`, "The default"): the daemon's RSS after 16 drags +19 MB on the long page
(156 -> 175), +27-34 MB on Wikipedia (304-307 -> 335-337; the peaks +24-45), the rate unchanged; the price of each
repainted tile's second buffer on the device's 1 GB. The default is in the engine (`JihadCpuBandsWanted` and
TextureHost's kept lock follow `JIHAD_GPU_COMPOSITOR`, as the pull mode does; `JIHAD_GPU_CPU_BANDS=0` turns it off; the
hand-daemon scripts need no word), pushed to the three variants, default-check.sh enyo clean on the shipped job (faults
0; its log carries no compositor timing), the verify round with no switch word 0 wrong of 132 (60 of 60 band frames on
the CPU). The round's device script now reads each daemon's VmHWM / VmRSS / VmData before and after the drags
(`fp-<name>-cpu.txt`, "daemon memory").

**Next:** T-563 to T-566 (`context/plans/build-site.md`), then the full device build (daemon + three adapters + .ipks)
when the GPU fixes settle, Tier 91's kits. The scaler (scale choice (a)) stays an option on the owner's word (Codex's
tie-breaker: interleaved Wikipedia rounds at resolution 1 with a gated scaler improving the delivered fps, the express
p90 and the bottom band at a measured cost, no seams or shimmer). Wikipedia's 24 fps (R3) stays open.

**Device state:** the three variants run the default engine (libxul md5 `041a11fd`, stripped from `6d621405dd`) and the daemon
`22b50854` (push-engine-update.sh enyo mochi mojo, md5-verified; the `.ipk`s NOT rebuilt; the adapters as before: Enyo
`4e6f50f3`, Mochi `86f4ac0f`, Mojo `45d32c37`). default-check ran on Enyo (its LunaSysMgr restart's USB alert closed
by the script). No dev copies, gate files or adapter gates; the round scratch removed; `/tmp/finger` and `/tmp/fbstream`
on the device.

## 2026-11-04 (morning) — T-505 item 4 BUILT: the band frames composed on the CPU from the tiles; the resolution choice (b) measured a loss; the defaults the owner's

**State:** main at this commit (the engine gitlink at the fork's `88a1b3eaaf`, patch 0076, the pins moved) on top of
`16b2ec6d`. **Not pushed** (the owner's: `bash .cavekit/handoff-2026-11-03/push.sh`, the fork branch first, Gitea
only): main `fdc7e73d`, `76b4de8d`, `25eee48f`, `70d3af44`, `345f1deb`, `16b2ec6d` and this commit; the fork
`3b2c3fdf`, `928649199e`, `88a1b3eaaf`.

**The owner's "3"** (2026-11-04, to T-567's structural fix): T-505 item 4 with the layers painted at the zoom's
resolution — the item-4 scale choice (b). Built as two switches, off by default:
- Engine `JIHAD_GPU_CPU_BANDS=1` (CompositorBridgeParent.cpp `JihadCpuBands`; TiledContentHost.h; TextureHost.cpp):
  a band frame whose rows are covered by tiled painted and colour layers alone — "over", full opacity, no mask, no
  container composed apart, a 2D effective transform of scale 1 with a whole-pixel translation, every tile a
  shared-memory B8G8R8A8/X8 buffer whose read lock the host holds — is composed by the compositor thread copying the
  tiles' pixels into the slot's band rows after the kept rows are shifted: no GL composite, no glReadPixels, no
  upload. The tree is prepared as a composite prepares it (shadow properties, async transforms at the frame's
  scroll, the parts hidden, THE DIFF TAKEN AND DROPPED so its baseline is this frame's — the first build skipped
  that and the verify found 22 wrong frames in both lanes: the next diff-first frame measured several frames'
  scroll as its shift) and the composite's bookkeeping follows (the scheduler's compose time, the next frame for an
  animation or a composite-until time, DidComposite). Under the switch a tile's read lock stays after its immediate
  upload (the content side double-buffers the tile) — the review's F1: TileClient re-uses an unlocked front buffer
  in place, and the compositor thread was copying a buffer the main thread painted. The log: "cpu bands:" every 20
  band frames (how many on the CPU and why not), "compositor thread: cpu band frame" (prep, shift, draw ms).
- Daemon `JIHAD_GPU_RES_ZOOM=1` (GoannaRenderPage.cpp `GpuResolutionFor`): the pres shell's resolution follows the
  zoom below 1.1 too (within 1 % of 1: 1; at least 0.1), so the tiles land one to one on the frame at every settled
  zoom. Known gaps (the review's F5, F6; tools/device/t502/README.md): a pinch below 1.1 repaints at every step a
  frame gets out of; T-527's zoom-back and overview gates still read "a resolution above 1" as the zoom in's sign.

**Measured by finger** (`docs/rounds/finger-2026-11-04/notes.txt`; stream-pan.sh, 16 drags, the sampler on; the
rounds of the first two builds under `first-build/` and `second-build/`): the long page 18.2 -> 19.5 fps flowing,
the band frame 22.0 -> 4.7 ms on the compositor thread (the 13.6 ms read gone), the express frames made in 14 ms
median against 31 (p90 41 against 57), the stream's worst lag 294 -> 131 ms and worst error 169 -> 52 px, the
verify 0 wrong of 121. Desktop Wikipedia with both switches: 105 of 160 band frames on the CPU (the band frame
27.8-31.0 -> 20.5 ms, of which 15 ms the job's entry and parts prep), the verify 1 wrong of 66 (outside the bands),
BUT the main thread's layer paints at 0.6882 sum 5.1-5.3 s over the drags against 3.2-3.9 s at 1 (median 102-114
against 77-84 ms, p90 508-605 against 227-246): T-504's round 183 stands — the fit zoom's paint resamples every
glyph and image on the CPU — and the recommendation's premise ("halves the paint pixels") was wrong in effect. The
express lane then waits for a slot behind main-lane jobs (the "no slot" ticks 166-232 against 78-105), the grey
band at the bottom (T-567) shows in 21-35 samples against 14, the express p90 198-285 against 177-187; the rate
flowing 9.6 / 10.2 / 10.4 / 9.8 (control / CPU bands / resolution / both) is noise around 10. **The resolution
choice (b) loses on Wikipedia; the CPU bands are a pure gain where the scale is 1.**

**Reviewed** (Codex, `context/impl/impl-review-findings-t505-cpubands.md`): ten findings, seven fixed in the final
build (the read lock, intermediate surfaces refused, the clear white as the window target's, the animations'
clock, tolerances at float noise, MayResample from the layer, the band clip before the tiles, image/canvas trees
refused, the composite-until renewal), one a guard, two open in the daemon's switch (above).

**Next, the owner's (numbered in the report):** the defaults (recommended: the engine's switch ON — inert where the
scale is not 1 but for the tiles' double-buffering, a gain where it is; the daemon's OFF), and whether to build the
scale choice (a): the tiles at resolution 1 scaled down on the CPU into the bands (a bilinear downscale of ~80k
output pixels a frame, NEON; the paints as they are) for Wikipedia's gain without the paints' price. Then T-563 to
T-566, the full device build (daemon + three adapters + .ipks), Tier 91's kits.

**Traps from this session (not in the source):** the daemon build fails to link (`cannot find -lplc4`) while an
engine build runs — the NSPR libs it links are the engine objdir's, rewritten mid-build: one at a time. A header
change in gfx/layers (CompositorBridgeParent.h) rebuilds ~30 files, ~10 min at 2 jobs. `finger-stream.py` has no
`--help` (it takes the first argument as the stream). The long page's stream reads with `--rows 138-1024 --still
82-138` (the fixed header), Wikipedia's with `83-1024` / `29-83`; the wrong spec reads hundreds of false stale
bands. Codex is back (0.166.0). The host still has 12 GB of closed sessions' scratch under `/tmp/claude-1000` (the
owner's `rm -rf /tmp/claude-1000/-home-*`) and 3 GB available: engine builds at 2 jobs.

**Device state:** the three variants run the final engine (libxul md5 `0cc123e1`, stripped from `88a1b3eaaf`) and
daemon (`22b50854`) by `push-engine-update.sh enyo` then `mochi mojo` (md5-verified; the `.ipk`s NOT rebuilt; the
adapters as before: Enyo `4e6f50f3`, Mochi `86f4ac0f`, Mojo `45d32c37`). default-check not run this session (the
switches are off by default; the Enyo variant ran six rounds and two screenshot sessions on the final engine). No
dev copies, gate files or adapter gates; the round scratch removed by the stop script; `/tmp/finger` and
`/tmp/fbstream` on the device.

## 2026-11-03 (late night) — T-568 FIXED (the beneath area), the finger kit's R2 met; T-567 INVESTIGATED to its sources, the structural fix the owner's choice; every push to Gitea; the USB alert (READ FIRST)

**State:** main at this commit, after `345f1deb` (T-568) and `70d3af44` (the diagnoses); the engine fork at `928649199e`
(the BGRA read switch, on `3b2c3fdf`; its `fork` remote now Gitea). **The owner's push is owed since `e3e3a68c`**
(`bash .cavekit/handoff-2026-11-03/push.sh`, the fork branch first): `fdc7e73d`, `76b4de8d`, `25eee48f`, `70d3af44`,
`345f1deb`, this commit, and the fork's `3b2c3fdf` + `928649199e`. **Every push goes to Gitea from now on** (the owner,
2026-11-03: "everything should be pushed to gitea and not github from now on, github will automatically mirror gitea on
its own"): `origin` and the fork's `fork` remote are `git.trueog.net`, `.gitmodules` points the engine submodule there,
nothing is ever pushed to GitHub. The owner's "proceed" took the recommendation for T-568 (the exact fix, not the 20 ms
stopgap); their "4" for T-567 asked for faster express frames beside the main thread's paints, which was investigated
to its sources the same night (below) — the structural fix is now their choice.

**T-567 investigated (notes.txt "T-567 INVESTIGATED"; the tools `tools/device/t502/threadstat.c`, `tools/host/threadstat-read.py`,
`tools/host/wiki-rounds-table.py`; `THREADSTAT=1` and `RENICE_MAIN=<n>` on `stream-pan.sh`):** a thread sampler on the device
read what the daemon's threads did through every slow express frame. Both cores are 94-95 % busy under the drags (the
daemon's main thread 40 % of a core, half of it desktop Wikipedia's JavaScript; the Compositor 20 %; LunaSysMgr's card
paints 25-45 %; sensord 15 %). The slow express frames (150-730 ms) are all the first three drags' whole reads after the
page's own changes (18 whole-frame jobs in 8 s; from the fourth drag the frames are own-slot bands and the page is
quiet), and the compositor's biggest cost is glReadPixels at 90 us a row (35 MB/s: 7.7 s of a 35 s round, 22 % of its
time) plus the CPU swizzle (1.2 s). The driver's read format is RGBA and `GL_EXT_read_format_bgra` is not offered (the
engine's new `JIHAD_GPU_READ_BGRA=1` switch logs "read format: ..." and reads RGBA here); the GPU swizzle pass
(`JIHAD_GPU_PASS=1`) costs more than it saves. Measured and not kept: half the displayport (`JIHAD_GPU_DP_Y=0.25`,
worse), the main thread at nice +5 (worse), `layout.frame_rate=20` (no change); JavaScript off halves the main thread
and is the one mover. Kept: the fling lead's speed over the last 40..250 ms of positions (the card's positions arrive
in bursts after a long pump and read as 10-16 px/ms, the lead flapped on and off two or three times a drag: 107 -> 40
events, the speeds sane; the load unchanged). The bottom band's count is noisy (5-17 samples of ~520 a round); the
express frames' p90 in the first drags (210-470 ms) is the figure to move. **The owner's choice next:** (1) a finer
diff for a changed tree (the invalidation region's rows, not the tiled layer's whole area) — a `JIHAD_GPU_REQLOG=1`
round first says whether Wikipedia's first-drag changes are local; (2) a CPU-readable render target (an EGL image or
pixmap) in place of glReadPixels — research, the device's EGL extensions are in no log yet; (3) T-505 item 4 with the
layers painted at the zoom's resolution (the agent's recommendation: the paints at 0.47 of the pixels and the band
frames with no GPU read) — their item-4 scale choice (b); (4) the symptom's mitigations, declined by "4".

**T-568 fixed (the band under a held rect):** the card's hold (T-544) filled the rows a held rect's moved copy covers
outside its place in one colour because the frame has no pixels for what lies under the rect; now the daemon ships them.
The express frames are composed without their parts and dressed on the CPU (T-505), so the dress's record
(`SlotParts.beneath`) holds the content under each part; `publishWindow` writes it into a 512 KB area before the stuck
block (`JihadFrameWindow.h`: `kJihadBeneathBytes`, `kJihadReservedBytes`; the block's spare words `beneathMagic`
"JBNT", `beneathBase`, `beneathRows[k]` = the first and last rows kept of rect k — the whole of a rect of up to twice
the overscan, else the overscan's count at each end, nothing for a rect as tall as the view), and the card's hold
(`jihadHoldStuck`, `BrowserOffscreen::stuckBeneath`) blits those rows where the fill went, filling only when they are
not there. `JIHAD_GPU_NO_BENEATH=1` ships none. Old and new builds of either side stay compatible. THE TRAP: the hold
list's rect and the parts pass's rect differ by a pixel of rounding (the long page's header is held as
0,141..764,197 and read as the part 0,140..765,198), so the match is the part that CONTAINS the hold rect, not
equality — the first build shipped nothing and the stream said so. Verified by the stream (`docs/rounds/finger-2026-11-03/notes.txt`,
"THE FIX OF T-568"): the long page over 16 drags reads 0 stale, 0 uniform, the header still (long-b2; the shipped
build 245 bands in 156 samples; the same build with the switch off 132 bands again), the adapter's log "beneath drawn
for 1" on every hold including the frames that lead the card by 2..38 rows, the hold 0.59 -> 1.17 ms a repaint, the
daemon's rate inside the rounds' 1 fps spread. The prediction stays at 80 ms. The finger kit's R2 is met by it (the
known-good round). Wikipedia is unchanged: T-567's bottom bands (27 in 11 of 518 samples, the first drags).

**Device state:** all three variants run libxul `f08a1109` (engine `928649199e`) and the daemon `4da38e05` (the beneath
area and the lead fix) by `push-engine-update.sh` (md5-verified, each job restarted; default-check NOT run on them);
the Enyo variant the new PDK adapter `4e6f50f3` (`adapter-install.sh`), Mochi (`86f4ac0f`) and Mojo (`45d32c37`) the
packages' old ones (compatible: an old adapter ignores the beneath words). The .ipks are NOT rebuilt for this head.
The three jobs on their upstart daemons, no hand daemon, no gate or marker file, the adapter log removed, the test
card closed, the round dumps removed, `/tmp` 38 %, `/var` 31 %, `/tmp/finger`, `/tmp/fbstream` and `/tmp/threadstat`
present (a reboot wipes them), the host serving the long page on `:8077`.

**Traps of the night:** a `killall LunaSysMgr` with the USB cable in re-shows the system's "Connected / USB Drive" alert
in the upper right; `/tmp/finger tap 583 232` taps its Close after the 45 s (the owner's ask; the restart helpers do
it). `finger-stream.py --json` takes a FILE argument. The shell's cwd resets between commands: absolute paths.

**Next:** T-567's structural fix on the owner's number (above); then T-563 (the check library and geometry), T-564,
T-565, T-566; the full device build (daemon + three adapters + .ipks) when the GPU fixes settle; Tier 91's kits after;
T-505 item 4 with the owner's scale choice (which option 3 above would decide).

## 2026-11-03 (night) — Tier 92 begun: the frame sampler and the stream tool (T-561, T-562 DONE); the stream's two catches (T-567, T-568)

**State:** main at this commit (on `fdc7e73d`, the census); the engine fork unchanged (`3b2c3fdf`). **The owner's push is owed
since `e3e3a68c`** (`bash .cavekit/handoff-2026-11-03/push.sh`, the fork branch first). The owner's order (2026-11-03
evening, "2"): Tier 92 before T-505 item 4; item 4's scale choice (a CPU downscale of the tiles, or layers painted at
the zoom's resolution below 1.1 once a pinch settles) is still theirs when item 4 starts.

**Built (cavekit-finger-testing.md R2):**
- `tools/device/finger/fbstream.c` — the sampler. `/dev/fb1` is the card's content in the panel's landscape frame
  (1024 × 768 × 32, three pages, the shown one by the pan offset, a flip per frame presented); a PORTRAIT ROW IS A
  FRAMEBUFFER COLUMN (portrait y = fb x, as the finger's frame). It reads every 8th fb row of the shown page and folds
  each pixel into its column's signatures: an exact hash, a profile (the sum of r+g+b), the first pixel, one-colour;
  2-5 ms a read, 15 samples/s, 6-7 % of a core, the daemon's rate 1 % apart with it. Between samples it polls the pan
  offset and records every flip (the frame shown, to the ms). `-c X0-X1` the content columns (a fixed sidebar or the
  card's scroll indicator at column 767 would make blank rows look stuck: the long page `-c 0-756`, Wikipedia
  `-c 170-600`; the columns outside get `sig2`); `-U ROWS` shoots the whole page when a one-colour run appears where
  content was (re-read after a flip, since 19:06: the first shots were torn down the middle — the copy walks fb rows,
  i.e. portrait columns); `-f` joins the finger's trace (`FINGER_TRACE` in finger.c, the same gettimeofday clock as the
  daemon's `[jihad-tl]`). GLIBC_2.4 symbols only: no clock_gettime, no sscanf (the device's libc is 2.8).
- `tools/host/finger-stream.py` — the stream tool (`--trace`, `--daemon`, `--rows lo-hi` the content rows, `--still`
  the chrome and the fixed header, `--dump`). The shift per sample by the exact signatures' vote, else by the profiles'
  correlation (a frame composed afresh at the fit zoom has every pixel a little different: only copied rows match
  exactly; the tolerance 200 measured); the flips' spacing; the tracking error per gesture; backwards scrolls; stale
  bands (what was there before, not what belongs); uniform bands (one colour where content belongs, or where the
  next sample shows the content that came late); the still rows; the publish-to-flip delay from the daemon's log
  (empty-diff publishes left out). `tools/host/test-finger-stream.py` plants three faults in a clean stream: PASS ×3
  on both pages. `tools/device/finger/stream-pan.sh` runs a finger-pan round with the sampler (the stream under
  `/media/internal/jihad-stream`, pulled to `$ROUND_DIR/fs-<name>.*`).
- The verify agreement: the long page 131 / 112 verified, 0 wrong, 0 stale; Wikipedia's 3-8 "wrong" are the verify's
  tile-arrival class. `docs/rounds/finger-2026-11-03/notes.txt` has every number.

**The catches (the stream's first readings of the shipped build, judged by eye on the shots):** T-567 — under a drag
on desktop Wikipedia a solid grey band (`d8d8d8`, 48-186 rows) across the bottom of the screen for a frame or a few,
where the article continues (`wiki-v-sample25-grey-band-at-the-bottom.jpg`); the long page shows its background the
same way. T-568 — on the long page a band one shift tall (19-26 rows) directly under the fixed header shows the
previous frame's rows unshifted (75 of 524 samples; the header still, the rows below shifted right). Both are the GPU
domain's (cavekit-gpu-rendering.md R3/R12); neither is diagnosed. The finger-testing kit's "0 stale, 0 uniform on a
known-good round" stays open until a round is.

**The owner's "1" (2026-11-03 night): T-567/T-568 before T-563. Both DIAGNOSED the same night** (`docs/rounds/
finger-2026-11-03/notes.txt`, "THE DIAGNOSES"): T-568 is the card's hold fill (`jihadHoldStuck`, T-544) painting ONE
colour over the rows a held rect's moved copy covers, and the frame leads the card's displayed scroll by 17-45 rows
(the adapter's own `[hold] moved 0,22..0,45` lines) because T-527's express prediction composes it velocity x 80 ms
ahead while the stream measures the frame's age at the card's flip at 14-18 ms today. T-567 is the card drawn past
the frame's 141 rows of slack below the view (its Onyx `#d8d8d8` shows) when Wikipedia's first three drags after a
load get express frames 150-480 ms late beside the main thread's paints. The fixes are the owner's choice (the build
site's T-567/T-568 rows list them; the notes weigh them). T-568 sized by the stream: the prediction at 20 ms leaves
30 of 524 samples with an 8-row band (from 156 of 14.5 rows) and the best worst-case tracking; off, none but a worse
worst case; the hold off, the header slides in 298 samples. **Then T-563** the check library and the geometry, T-564
the runner, T-565 the suite.

**Traps of the diagnosis:** the adapter's paint log gate (`<state>/adapterlog`) is read ONCE per web app manager
process (`jihadPaintLog`'s static): touch it, `killall LunaSysMgr`, wait 45 s, round, remove it, `killall LunaSysMgr`
again or the log grows for the process's life (it filled `/var` once). `[hold]` lines stop at 60 a process.

**Traps from this session (not in the source):** `/tmp` on the device is a 40 MB tmpfs: `JIHAD_GPU_VERIFY_DUMP_WRONG=1`
dumps 3.7 MB a wrong frame and filled it (the first verify round's stream came back short — the sampler now fails loud
on a short write; the round scripts write under `/media/internal`). A whole-page copy takes ~30 ms and the card flips
every ~28 ms under a finger: any page read must check the pan offset after and read again. Wikipedia's fixed sidebars
and the card's scroll indicator stand in COLUMNS: row signatures over all columns see them as rows that never move.
The verify mode halves the rate (4.4-5.4 fps: the reference doubles the work) — its rounds are not rate rounds.
The daemon's main lane publishes empty-diff frames after a drag settles ("changed since N: x 0..0 rows 0..0"): the
card presents nothing for them, rightly.

**Device state:** unchanged from the evening (engine 0073+0074, daemon `ba9bd159`, the jobs on their upstart daemons,
default-check ×3 passed earlier); `/tmp/finger` and `/tmp/fbstream` on the device; `/tmp` cleared of the verify dumps
(38 %); `/media/internal/jihad-stream` removed after each pull; the hand daemon stopped and the Enyo job restored by
`gpu-spike-collect-stop.sh` after every round. A quick `tools/device/t502/default-check.sh enyo` before the next
device work is cheap insurance.

## 2026-11-03 (evening) — T-505 item 3 DONE: the parts' pictures by part, the express second frame back; item 4 next (READ FIRST)

**State:** main `e3e3a68c` (two commits on the owner's `ffd6aae2`: item 3, then its defaults) plus this docs commit;
the engine fork `jihad/uxp-RB_20261027` at `3b2c3fdf` (patches 0073 and 0074, the census; `patch-queue.sh --check`
and `check-engine-pins.sh` pass). **Pushed by the owner on 2026-11-03 evening up to `e3e3a68c` / the fork's
`adfaa7ff30`** (read back, GitHub's mirror following, every pin public); owed since: the docs commits, the finger-testing
kit and the census (the fork's branch too): `bash .cavekit/handoff-2026-11-03/push.sh`.
Codex was out of credits until Nov 4th, 01:42: the review gate was ONE ck:inspector.

**Item 3 (the owner's "cheaper part pictures"), built, reviewed, measured, verified:**
- Engine 0073: each rect of a frame's parts list carries a signature of its own (its outermost fixed or sticky layer's
  subtree; every subtree layer's last paint as the stamp of one counter that only goes up — every compositable update
  stamps its layer, part or not; the part's scale, quarter-pixel phase, place inside its rect and size);
  `jihad_offscreen_compose_post3`/`start3` (`overview_ok` 4) take the signatures the daemon holds and the pass reads
  only the rects not in the list; the poll's 54 ints carry each rect's signature and the rects read.
- Daemon: eight part pictures by signature; the list sent by default (`JIHAD_GPU_PARTS_PER=0` or `<state>/no-parts-per`:
  E2's rule, every part when the whole signature moved, the pictures still by part). `PartsReady()` needs an
  engine that answers 4 (a level-3 libxul puts the parts back on the GPU).
- The express lane's second frame on the first in flight is back when both are without their parts
  (`JIHAD_GPU_EXPRESS_SECOND_PARTS=1` or `<state>/express-second-parts`): the second's dress puts back what lay beneath
  the first's parts AND beneath the first's base's parts (slot records keep their base's serial and the rows read; a
  slot's previous record kept aside), never on a first that is itself two deep. `JIHAD_GPU_VERIFY=1` now verifies the
  express lane's frames (the reference composed BEFORE the job), and `JIHAD_GPU_TEST_DRESS_HOLD=<pre|mid>:<ms>` holds
  a first frame's dress so the second's copy really catches it.
- By finger (fps while frames flow): desktop Wikipedia 10.8 (whole) → 11.4 (per part) → 11.4 (+ the second frame); the
  long page 19.2 / 19.4 / 18.1. Wikipedia's parts are its two sidebars and the one that changes (the contents panel's
  highlight) is 310 of the 340 KB: the lever is bounded by the changing part's size; the passes are ~5 % of the time
  either way; the compositor job and the card's own redraw bound the rate. Verify after the pan mark: 0 wrong rows in
  every run, 142 two-deep frames among them, 55-80 with the first's dress held. `docs/rounds/t505-2026-11-03/notes.txt`.
- The inspector (review 3, `context/impl/impl-review-findings-t505-cpuparts.md`): REVISE, 3 P1 / 1 P2 / 3 P3, all fixed
  (a third frame on a two-deep first; a paint count that could return to an old value; the signature blind to a part's
  place and phase; the verify hiding the copy-vs-dress race; a store evicting this frame's picture; equal fallback
  signatures; a leaked verify buffer). The verify then found a LATENT main-lane fault from review 2's F4 (2026-11-02):
  a second job whose in-flight base the parts rule refused built on the newest finished frame but told the engine it
  was the previous composite, so the frame was recorded 316 rows off and the next own-slot frames copied wrong rows
  (5 wrong frames in one run) — fixed (`srcInFlight` in gpuJobStart; 0 wrong in three runs after).
- Desktop: the engine built clean, the adapter round-trip and headless-daemon tests pass; `check-engine-api.py` 0
  FAIL; `check-engine-calls.sh` ok.

**The owner's decisions (2026-11-03 evening, "choose based on performance"):** (1) the parts by part ON by default
(`JIHAD_GPU_PARTS_PER=0` or `<state>/no-parts-per` turns it off) — 11.4 against 10.8 fps on Wikipedia, 19.4 against
19.2 on the long page; (2) the express second frame stays OFF (`JIHAD_GPU_EXPRESS_SECOND_PARTS=1` turns it on) — 11.4
against 11.4, 18.1 against 19.4; (3) item 4 next, not the damaged-rows read (the passes are ~5 % of the time; the GPU
readback bounds the rate). Shipped so: daemon rebuilt, pushed to the three variants, default-check ×3.

**Open, in order:** item 4 — the scroll-only bands composed on the CPU from the tiles' CPU-side pixels, the GPU only for
tree changes (the owner's step 2 of "both, parts first"); then the Tier 91 kits (the webOS SDK T-548..T-550 with its
sudo step for the owner, the Atlas references T-545..T-547, the low-power levers T-555..T-560).

**Item 4, where to start (read on 2026-11-03 evening, nothing built):**
- The tiles: 256 px (`layers.tile-width/height`, `gfxVars::TileSize()`), `BufferTextureHost`s (Shmem/Memory:
  `CreateBackendIndependentTextureHost`) whose CPU pixels the compositor side reads with `GetBuffer()` under
  `AutoLockTextureHost`; drawn by `TiledContentHost::RenderLayerBuffer` → `RenderTile` (each tile's screen rects,
  `aTextureOffset`, the buffer's `GetFrameResolution()`; T-517's cull at TiledContentHost.cpp:597 is ours).
- The frames: by finger on desktop Wikipedia a round has ~90 express frames, 27-35 of them band frames, only 6-7
  "scroll only" by the engine's word (no tree change at all): the rest carry the displayport's paints — tiles, which
  the CPU copy serves as well. So the CPU band condition is "every layer under the bands is a tiled painted layer
  or a colour layer, drawn with 'over', no mask, a translation-only effective transform", not "scroll only".
- The catch — scale: Wikipedia pans at the fit zoom 0.6882 with the layers painted at resolution 1
  (`GpuResolutionFor`: 1.0 up to zoom 1.1), so a CPU band is a bilinear DOWNSCALE of the tiles (768 x ~50 rows, on
  one core, NEON or not), while the long page at zoom 1 is a pure copy. Either a CPU scaler, or the layers painted
  at the zoom's resolution below 1.1 too once a pinch settles (smaller tiles: cheaper paints and a pure copy; a full
  repaint at each settled zoom; T-504's 1.1 threshold was chosen for the zoom-in's sharp frame). A decision for the
  owner, by multiple choice, before the build. **Measured (engine 0074, the census under `JIHAD_GPU_LOG`, 16 drags
  each):** the long page 420 of 420 band frames could be composed from the tiles, all at scale 1; desktop Wikipedia
  291 of 360, none at scale 1 (0.6882 everywhere), the rest a masked translucent layer under the bands in the
  first two drags. So the long page is a pure copy and Wikipedia a downscale (or a repaint at the zoom's
  resolution): the owner's choice is the one open question.
- The design then: `JIHAD_GPU_CPU_BANDS=1` — in `JihadComposeAndRead`, a job without its parts whose bands qualify has
  the compositor thread copy (or scale) the tiles' CPU pixels into `aReq->dest`'s band rows, the diff still taken for
  the tree change and the fixed rects/hold set still reported, no GL composite and no read for that frame (the band
  read's wait for the GPU — 11-36 ms under a finger — is what this removes); anything else in a band (canvas, video,
  a mask, a blend, a 3D transform) takes the GPU path as now. Behind the switch, measured by finger, verify 0 wrong
  rows, a review gate.

**Traps from this session (not in the source):** the host had 4 GB available of 32 with the zram swap 97 % full — 12 GB of
closed Claude sessions' scratch in `/tmp/claude-1000` (the permission classifier refused deleting it: the owner's
`rm -rf /tmp/claude-1000/-home-*`), and earlyoom's daemon is not running (only its runsv): engine builds ran at 2 jobs
(`build-goanna-arm.sh build 2`; `build/desktop/build-goanna.sh build 2` takes the argument since today). The desktop
README's podman line lacks the `/jihad` mount the components step needs: `-v "$PWD:/jihad"` (DESKTOP-POC.md has it). A
backgrounded build command once ran with its relative log path lost: use absolute paths. A verify round is judged by
the lines after the `inject pan` mark (memory `verify-counts-after-the-pan-mark`): Wikipedia's load gives 14 "wrong"
frames before it (tiles arriving between the job and its reference). `pan-run.sh` leaves the hand daemon running and
the Enyo job stopped: `gpu-spike-collect-stop.sh` after the last run. `finger-pan-device.sh`'s CPU ticks do not catch
the daemon (its command line is cut before its name).

**Device state:** the three variants run engine 0073+0074 (libxul md5 `aa84e482`, stripped from `3b2c3fdf`) and the daemon
(`ba9bd159`, the parts by part on by default) by `push-engine-update.sh enyo mochi mojo` (md5-verified, each job restarted; the `.ipk`s NOT rebuilt for
this head; the adapters still the packages of `62af6e82`). default-check passes in all three (the GPU path with the
express lane; faults 0, GPU off 0, express off 0; the Enyo screenshot looked at). No dev copies, `.orig`, gate files
(`parts-per`, `express-second-parts`, `no-cpu-parts`) or adapter gates; Default look, No proxy; the sensors running;
`/tmp/finger` on the device; the round dumps removed; `/var` 28 %.

## 2026-11-03 (later) — the engine on UXP `RB_20261027` (T-551..T-554 DONE); the device on it; the owner's push owed (READ FIRST)

**State:** main `62af6e82` + this PICKUP commit; the engine fork's NEW branch `jihad/uxp-RB_20261027` at `52ad9ab66e`
(72 patches, the queue renumbered from 0060 — the old 0061 is 0060 now; 0031's file name changed), and the old branch
`jihad/uxp-RB_20261006` at `1f54df3762` (0073). **Not pushed:** GitHub main is `1a0026e9`, the fork has neither branch
head. The owner's push: `bash .cavekit/handoff-2026-11-03/push.sh` (both engine branches first — the gitlinks of main's
commits must resolve — then main; all three read back), then `git ls-remote` over https. `.cavekit/handoff-2026-10-24/push.sh`
names only the old branch: do not use it. Codex is out of credits until Nov 4th, 01:42.

**The update (the owner, 2026-11-02: now; 0060 dropped; the certificate/HTTPS changes with special attention).**
`update-engine.sh RB_20261027` put the 73 patches on the tag in a worktree (0060 "already applied", byte-identical
certdata, fell away by itself), `--finish` checked the branch out, rewrote the queue and every pin (UXP/6b18be9 in the
UA and the three start pages, the recipe's SRCREV, `.gitmodules`), `JIHAD_APP_BUILD_ID` 20261103000000;
`patch-queue.sh --check`, `check-engine-pins.sh` and `check-engine-api.py` (its baseline rewritten, unchanged) agree.
`docs/ENGINE-SOURCE.md` has the base, the drop, the renumbering and the range's 12 commits each with its disposition:
the two NSS certificate commits were on the device since the roots of 2026-10-25 and are the base's now (`audit-roots.py`
against the fetched release certdata and the CCADB report: identical, none removed, `docs/rounds/certs-2026-11-03`); no
PSM/TLS/HSTS/UI change in the range; the memory-safety fixes (the JS OOB array copy, the `jar:` flag, feTile, the layout
frame table, the mutation observer's strong ref, SQLite 3.54.1) came with the base.

**Verified.** Desktop: the full build clean; the test harness had rotted since T-515/T-517 (five scripts could not
compile or link: GDK, the stall sampler, JihadFrameWindow.h, the Luna service — fixed, commit `6c0a12ca`); 14 of 18 pass,
the four left (zoom, input, dialog, settings2's popup half) are the desktop GTK path's known read-back limit (PICKUP
2026-10-14), covered on the device. ARM: libxul (the -j8 build beside the desktop one was killed by earlyoom —
`build-goanna-arm.sh build 4`, one engine build at a time), the daemon, the bundle, the three `.ipk`s, FULL pushes to all
three variants, default-check ×3 faults 0 / GPU off 0 / express off 0, the daemon's start line 28 of 29 optional exports
as before (the v1 displayport export its v2 replaced). The touched areas (`tools/device/engine-checks.sh`, new, with
pictures looked at): about:settings, about:personas, about:addons through `jar:` under the flag change; a cookie set and
counted through SQLite 3.54.1; `render/goanna/test/jihad-svg-filter.html` (new: feTile and the 1x1-tile-over-4000x4000
case) painted whole; a long press selects and raises the context menu; faults 0. The certificate kit's checks
(`tools/device/cert-checks.sh`, new): the TLS 1.0 refusal, TLS 1.2 / sha256 / Wikipedia clean, expired / wrong.host /
self-signed / untrusted-root with the SSL confirm's right flags, OCSP revocation enforced (grc.com, ssl.com, DigiCert),
revoked.badssl.com's CRL-only case loaded as on 2026-10-25 — nothing changed with the base. Records:
`docs/rounds/engine-rb27-2026-11-03/notes.txt`.

**Device state:** the three variants from the packages of `62af6e82` by `push-variant.sh` (payloads: enyo 44991 KiB md5=ab05250c; mochi 45571 KiB md5=d465badb; mojo 44321 KiB md5=1e993050; ; the
bundle's stripped libxul md5 `85d24822`); the jobs running; default-check passes in all three; no dev copies, `.orig` or adapter gates; Default
look, No proxy; the sensors running; `/tmp/finger` (the emulated finger, cross-built) left on the device; the round dumps
removed. The old ARM object directory's rollback copy was deleted once the device checked out.

**Open, in order (the owner's 2026-10-26 and 2026-11-02 words):**
1. T-505's items 3 and 4: cheaper part pictures (a per-part signature, only the changed part read, the express lane's
   second frame back under C1's condition), then the scroll-only bands composed on the CPU from the tiles — each behind a
   switch, measured by finger on desktop Wikipedia and the long page, a review gate (Codex from Nov 4th; the inspector
   until then).
2. The other Tier 91 kits: the webOS SDK (T-548 the Redux 0.4.1 submodule, T-549 novacom rebuilt, T-550 `/opt/PalmSDK`
   refreshed — a sudo step the owner runs), the Atlas references (T-545..T-547), the low-power levers (T-555..T-560).

**Traps from this session (not in the source):** the daemon's inject and load lines are stdout (buffered when redirected
to the log), its dialog lines stderr: a per-URL tail of a hand daemon's log mixes old and new lines — send the URLs with
fixed waits and read the whole log after the daemon exits (`cert-checks.sh` does). `JIHAD_DIALOG_MS=4000` makes an
unanswered alert take its default in 4 s instead of 60. Two engine builds at once get cc1plus killed by earlyoom (the ZFS
cache counts as used): one at a time, `build 4` when `free -g` shows under ~10 GB available; "Terminated" in a build log
is earlyoom, rerun the stage. `push-engine-update.sh` refuses a push until `make-device-bundle.sh` has run after a libxul
rebuild. ugrep prints nothing for `-c` on a binary (`strings | grep -c`). The desktop test scripts are named
`build-<t>-test.sh` except embed-smoke, embed-load, headless-daemon, adapter-roundtrip, page-driver.

## 2026-11-03 — T-505: the review gate passed, the long page's wrong verify frame fixed (engine 0073); `RB_20261027` found; the owner: the engine update next (READ FIRST)

**State:** main `c29f396c` + this PICKUP commit; the engine fork `1f54df3762` (patches through 0073; `patch-queue.sh --check`
and `check-engine-pins.sh` pass). **Not pushed:** GitHub main is `1a0026e9` and the fork's branch `446b22790a` — the
owner's push: `bash .cavekit/handoff-2026-10-24/push.sh` (the engine branch first, then main, both read back), then
`git ls-remote` over https. Codex is out of credits until Nov 4th, 01:42 (both `gpt-5.6-sol` and `-terra`): the review
gate owed on `81f56bef` + `446b22790a` was ONE ck:inspector (Cavekit 3.1's backup) — REVISE, six findings, all fixed
(`context/impl/impl-review-findings-t505-cpuparts.md`, review 2). CPU parts stay on by default (the owner's word).

**The long page's one wrong verify frame (PICKUP 2026-10-26's item 2) — found and fixed.** Reproduced with the verify
dumps (`JIHAD_GPU_VERIFY_DUMP_WRONG=1`) and a dress diagnostic (the daemon now logs each dress: the base record, its rect,
a pixel of it, d, the rows read, the rows put back; rate-limited): the restore ran right, but the base's record of what
lay beneath its header HELD THE HEADER. Its job was the load's tree change, a 4 px strip at x 764..768, composed by the
engine as a partial composite clipped and cleared to those columns (LayerManagerComposite::UpdateAndRender) while a
frame without its parts reads the changed rows WHOLE (0072's review fix D4 turned its column read off): the other
columns were the window target's last composite, in a verify run the whole reference with the parts. The verify
mode cannot see it (the CPU header is drawn over the GPU one); the first shift lands the old header where nothing
covers it. Engine 0073 (`LayerManagerComposite::JihadWholeRows`, set by the job's content-only scope): such a job's
partial composite covers the changed rows across the frame's width and reports them so. Verified: the long page's
scripted pan under `JIHAD_GPU_VERIFY=1`, 85 frames, 78 shifted, 0 wrong rows (2 wrong in each of the two rounds before),
every base record's probe the page's pixels; frames looked at. Records: `docs/rounds/t505-2026-11-02/notes.txt`. The
inspector reached the same cause from the code (its F1) and found: F2 one sample time per job (the test API's
`mTestTime`), F3 overlapping part rects (re-merged in the engine; the daemon records every beneath before drawing any,
restores in reverse), F4 the main lane's second job only on a base of its kind, F5 signature misses (a cut part's
slice, every clip rect, the mask's identity, blend modes as covered), F6 the parts pass under the cancel flag — all in
0073 / the daemon. Kit: R4's CPU-parts criterion [x]; R2 gains the read-width criterion.

**`RB_20261027` is on upstream** (T-551's each-session check; fetched into `third_party/uxp` as a tag, nothing checked
out): 12 commits over RB_20261006, 11 files. `[NSS] Remove emSign roots (eMudhra compromise)` 037cc5f614 and `[NSS]
Update certdata to Sept 2026` 4a68bbbd53 are the certificate commits and are ALREADY on the device (the
certificate-trust kit shipped certdata from 037cc5f614 on 2026-10-25, `ROOTS_SOURCE`); no PSM/TLS protocol change in
the range. NOT on the device: `[js] Avoid OOB array copy` 6b18be917d, the `jar:` protocol's `URI_LOADABLE_BY_ANYONE`
flag removed d42616bb12 (Jihad's own `jar:` pages must be checked), feTile overflow bae7a6ec8f, the layout frame table
8fea2ad823, the animation observer's strong ref c4339b14dc, SQLite 3.54.1. Only `certdata.txt` overlaps the queue (patch
0060, byte-identical). **The owner (2026-11-02, by multiple choice): the engine update NOW, before T-505's items 3 and
4; patch 0060 DROPPED; and "pay special attention to the certificate / https updates — pushed upstream in response to
recent exploits"** (kit `cavekit-engine-release-2026-10.md` R1's new criterion; memory
`engine-update-certificate-https-first`).

**Open, in order:**
1. **T-552:** `build/engine/update-engine.sh RB_20261027` (the queue on the tag in a worktree beside the repo; 0060 skipped
   at the `git am` stop with `git am --skip`), `--finish` (the branch, the queue written again, every pin), the
   `JIHAD_APP_BUILD_ID` bump, `docs/ENGINE-SOURCE.md` (the new base; 0060's drop and why; the range's commits with each
   one's disposition — the certificate ones first).
2. **T-553:** `tools/host/audit-roots.py` 0 findings on the new base.
3. **T-554:** the desktop engine build and tests (`docs/ENGINE.md` §7); the ARM engine + daemon + three packages by full
   `push-variant.sh` runs; default-check ×3; the areas the commits touch: Jihad's own pages through `jar:` and
   `resource:` (about:settings, about:personas, the start pages — the `jar:` flag change), cookies and history across
   the SQLite update, selection (the frame table), an SVG filter page; and the certificate kit's device checks (the TLS
   floor, a revoked/expired/mismatched host, the Trust dialog). Then the owner's push.
4. T-505's items 3 and 4 (cheaper part pictures: a per-part signature, only the changed part read; then the
   scroll-only bands composed on the CPU), each measured by finger; then the other Tier 91 kits.

**Traps from this session (not in the source):** a partial composite's clip is the invalid region's BOUNDS and whatever
is read beyond them is the previous composite — the verify's own reference in verify runs; compare the engine's read
extents (rows AND columns) with what it composed whenever either changes. `push-engine-update.sh` refuses a push until
`make-device-bundle.sh` has rebuilt the bundle after a libxul rebuild. The daemon-only push (`--daemon-only`) needs no
bundle. `JIHAD_GPU_VERIFY_DUMP_WRONG=1` dumps the first frame with > 50 wrong rows (`/tmp/vw-*.raw`) and the first
structurally wrong one (`/tmp/vs-*.raw`); fetch and remove them (`/tmp` is 40 MB). ugrep prints nothing for `-c` on a
binary: use `strings | grep -c`.

**Device state:** the three variants run engine 0073 (libxul md5 `673bb742`, stripped from `1f54df3762`) and the daemon
(`3eb1e911`) by `push-engine-update.sh` (md5-verified, each job restarted; the `.ipk`s NOT rebuilt for this head); the
adapters are still the packages of `554ed514`. default-check passes in all three (the GPU path with the express lane;
faults 0, GPU off 0, express off 0; screenshots looked at). No dev copies, `.orig` or adapter gates; Default look, No
proxy; the sensors running; `/tmp` dumps removed; `/var` 27 %.

## 2026-10-26 (night) — T-505: the parts on the CPU, exact (engine 0070-0072); four new kits; paused for a fresh agent (READ FIRST)

**Stopped here by the owner ("stop here and prepare the directory / cavekit 3.1 files for a fresh agent").** Nothing is
mid-edit: every change is committed (main `81f56bef` + this PICKUP commit; engine fork `446b22790a`, patches through
0072, `patch-queue.sh --check` and `check-engine-pins.sh` pass). **Not pushed:** GitHub main is still `d9816d2f` and the
fork's branch `078a0942` (read back over https at the stop) — the owner's push: `bash .cavekit/handoff-2026-10-24/push.sh`
(engine branch first, then main, both read back), then confirm with `git ls-remote` over https.

**Four kits from the owner (Tier 91, T-545..T-560), queued behind T-505 by the owner's word:** the low-power levers of the
UXP stack (`context/kits/cavekit-lowpower-uxp.md`, the scan in `docs/research/lowpower-uxp.md`; nothing measured yet);
the engine on UXP's next release (`cavekit-engine-release-2026-10.md`: the owner WAITS for the next `RB_` tag — none newer
than RB_20261006 on 2026-10-26; RC_20261026 on the release branch, 12 small commits, only patch 0060's roots overlap);
the webOS SDK (`cavekit-webos-sdk-update.md`: Redux 0.4 -> 0.4.1 AND `/opt/PalmSDK` refreshed — a sudo step the owner
runs; HP's PDK is final); the Atlas references (`cavekit-atlas-references.md`: the app moved to
`webOS-ports/org.webosports.app.atlas`).

**T-505 (R3), the owner's "both, parts first" — where it stands.** Every GPU frame is composed WITHOUT the page's fixed
and sticky parts (engine flag 128) and the daemon draws them over it on the CPU. The parts' picture is read **in the
frame's own job** (engine 0072, the inspector's design "E2") whenever the parts' signature (their layers' content,
attributes, structure, sizes) is not one the daemon holds; the daemon keeps three pictures by signature and dresses
each frame with its own, rect by rect — exact. Faults found on the way, all fixed: the picture never matching (keep
split), the lanes' two kinds, own-slot frames diffed without the scroll (engine 0071, on for every build), T-511's rule
taking a slot stale whole (fixed for every build), and the two reviews' findings (`context/impl/impl-review-findings-t505-cpuparts.md`,
every row's status filled). Measured: scripted pan with the card moving, desktop Wikipedia 9.4 -> 12.8 fps, the long
page 18.8 -> 23.6; **by finger Wikipedia 9.5 -> 12.3, the long page 15.7 -> 18.3**. Verify (main lane only): Wikipedia
0 wrong rows in 27 shifted frames (the engine's parts: 2 wrong frames in the same run). Records:
`docs/rounds/t505-2026-10-26/notes.txt` (the last sections). CPU parts are ON in the code (`JIHAD_GPU_CPU_PARTS=0` or
`<state>/no-cpu-parts` turns them off); the owner chose on by default once the findings are fixed — they are, but the
re-review below is owed first.

**Open, in order (T-505):**
1. **The review gate on `81f56bef` + engine `446b22790a`:** Codex (Cavekit 3.1's reviewer; `codex exec -m gpt-5.6-sol -s
   read-only -C <repo> -o <out> - < prompt`) was out of credits until 14:59 and the run was cancelled at the stop; the
   prompt is in `.cavekit/handoff-2026-10-26/codex-e2.prompt`. Inspector as backup. Fix what it finds.
2. **The long page's verify:** one frame of 58 (scroll-only, shift 184, built on its own slot, parts on the CPU) had 13
   wrong rows at frame rows 0..13 — where the base's fixed header lands after the shift (the restore of what lay beneath
   it, or the header's inflated rect edge, are the suspects). Find it (`pan-run.sh` with `JIHAD_GPU_VERIFY=1` and no
   `JIHAD_GPU_EXPRESS`, `docs/rounds/t505-2026-10-26/pan-v1-long-daemon-gpu.log`); compare with `JIHAD_GPU_CPU_PARTS=0`.
3. **The owner's "cheaper part pictures first":** E2 made a picture cost one parts pass in the frame's own job (7-78 ms
   compose, 7-66 ms read, 340 KB on Wikipedia, about one a drag). Next lever: read only the part whose layers changed
   (a per-part signature), and give back the express lane's second frame on the first (lost to review C1: allowed again
   only if the second frame's restore also covers the first frame's base's parts).
4. Then the owner's step 2: scroll-only bands composed on the CPU from the tiles. Then the four kits.
- Cover detection (a content layer drawn above a part) fires twice on desktop Wikipedia during the load (the sidebars
  not yet stuck): harmless (2 dropped frames, the engine's parts for 2 s), not during pans.

**Device state at the stop:** the three variants run this head's engine (libxul md5 `46a3b63e`, stripped from engine
`446b22790a`) and daemon (`f25ef5ba`) by `push-engine-update.sh enyo mochi mojo` (md5-verified, each job restarted); the
adapters are the packages of `554ed514` (the opaque wrap; unchanged since). The `.ipk`s were NOT rebuilt for this head
(build-variant-ipk.sh before a release). default-check passes in all three (the GPU path with the express lane; faults 0, GPU off 0, express off 0; screenshots looked at: desktop Wikipedia after the check's pinch, the sidebars in place). No adapter gates; Default look, No proxy; sensors running.

## 2026-10-26 (evening) — T-504 DONE: the bounded overview; T-505 measured read-only (READ FIRST)

**T-504 DONE (the owner's design; engine 0069).** A double tap out after a pan while zoomed in used to show nothing
until the paint at the old zoom (294-614 ms): the frame kept at the zoom in covers only the view as it was. Now,
right after a zoom in that raises the resolution, the express thread posts, all at once, two or three "windows"
(composites of a frame's rows each at the kept frame's scroll and a frame below and above it, at half the zoom,
overlapping by 32 rows) and one "parts" job (the page's fixed and stuck layers alone, at the kept frame's scroll and
its own zoom), while the tree still holds the tiles at a resolution of 1 (the paint at the new resolution can land
~350 ms after the zoom; posted one at a time the windows lost that race, r8). Engine flags 32 (a window: the
scrolled content alone) and 64 (the parts alone): both cleared transparent and read WITH their alpha (every other
read forces it), so rows no tile covered are left out and the parts keep their own alpha. At the zoom back (only
the "under half" case: a double tap to 2.33 and back; from 1.26 the express lane composes from the zoomed tiles as
before) the frame is the picture at twice its size with the parts drawn over it where they sit at the new position
(held where the neighbouring windows have them, moving with the page, or a sticky top; anything else makes no frame).
By finger: desktop Wikipedia 40-56 ms; the frames looked at against the painted ones, also on
`render/goanna/test/jihad-overview-alpha.html` (a see-through fixed header and sticky sidebar); a pan past the picture
is refused and waits for the paint (no black frame). An inspector review found six defects (the readback's forced
alpha among them: rows past the displayport would have shown black); all fixed and re-measured. Cost: the zoom
in's sharp frame later (682-779 ms against 519-545). Memory per zoomed card: the picture 1.8-2.8 MB and ~0.5 MB of
parts beside the kept frame's 3.7 MB; 7.5-9.4 MB of scratch for ~0.5 s. `JIHAD_GPU_NO_OVERVIEW=1` turns it off;
`JIHAD_GPU_OVERVIEW_DUMP=<path>` dumps the picture. R6's first-frame criterion is [x] and R6 gained the overview's
own criterion. Round tools: `tools/device/t502/zoom-pan.sh` (`PRE=<n>` drags at the fit zoom first). Records:
`docs/rounds/t504-2026-10-26/notes.txt`.

**T-505 measured, read only (the owner's "measure first, read-only" of today).** Eight finger drags,
`tools/device/t502/finger-pan.sh` + `tools/host/express-jobs.py`: while frames flow desktop Wikipedia 9.5 fps, the
long page 16.6. A frame is bound by the readback path on the GPU shared with LunaSysMgr's redraw: Wikipedia's band
frames 64 ms median (the read's GPU wait 36, the copy from the base 16, the compose 14; its sticky sidebars read as
columns double the read), the long page's 30 (11 / 13 / 3); the long gaps are the job's GPU waits. Records:
`docs/rounds/t505-2026-10-26/notes.txt`. Then, the owner's choices in turn: a Codex adversarial review
(`context/impl/impl-review-findings-t505-codex.md`: the copy-free path is refused whenever fixed/sticky content
exists; the GPU-contention claim unproven) -> **the cause proven** with a diagnostic switch (`JIHAD_GPU_NO_PUBLISH=1`:
frames made and read but never handed to the card): the same daemon work makes desktop Wikipedia 32 fps and the long
page 53 while LunaSysMgr draws nothing, 8.6 / 13.6 while the card moves — the card's redraw on the shared GPU and
memory makes every daemon stage ~3x slower -> **the card measured** (the adapter's paint timed, `[paint-stat]` lines
under its paint log): a ~10 ms SOFTWARE blit (Piranha's PSoftContext2D) of the whole view ~20 times a second, mostly
repaints of the frame it has; keeping the wrapped surface per frame changed nothing (not kept); a retained-scroll card
is impossible (a software buffer LunaSysMgr re-uploads); **the frame wrapped without alpha** (opaque: every path
writes alpha 255) halves the blit and cuts LunaSysMgr's CPU 15 % while panning, the picture the same — shipped as the
default (`<state>/alphawrap` reverts), the pan rate unchanged. **The plan (the owner, after "consider sharing tasks
across the CPU and GPU"):** (1) pan frames composed on the GPU as the scrolled content alone (T-504's flag 32 idea) and
the fixed/sticky parts blended on the CPU from a parts image, the pixels beneath them restored per slot; then (2)
scroll-only bands composed on the CPU from the tiles' CPU-side pixels — each behind a switch, measured by finger.

**Observed, not changed:** a main-lane republish of an unchanged frame writes no stuck block (T-544's rects), so the
card's hold has nothing for that frame; harmless at rest (the next pan's frames carry them), noted because the
overview could not take the kept frame's rects from it (it takes them from its own windows).

**Device state:** the three packages of this head (daemon `3c116fb2`, libxul `065b4273` stripped from engine
`c05685f4`, adapters with the opaque wrap and the paint timing: Enyo `3e4d0d31`, Mochi `86f4ac0f`, Mojo `45d32c37`); no
dev copies or `.orig`; no adapter gates (`adapterlog`, `opaque`, `pgcache`, `alphawrap`) left in `/var/palm/jihad/enyo`;
Default look, No proxy; the sensors running; default-check passes in all three (faults 0), screenshots looked at.

**Pushes:** the owner's — `bash .cavekit/handoff-2026-10-24/push.sh` (the engine fork's branch now `c05685f4`, patches
through 0069, and main).

## 2026-10-26 (later) — the scripted pan moves the card; R3 re-opened; sticky sidebars held still (T-544) (READ FIRST)

**The scripted pan never moved the card.** The owner, watching: the column stood still while frames changed. The
inject pan sent the card's scroll commands to the daemon; the card's own view stayed put, so every pan figure up to
T-527 (R3's "24 fps") left out the card's redraw. It now tells the card to scroll and the card reports its scroll,
as under a finger (`JIHAD_INJECT_PAN_NOCARD=1`: the old test). With the card moving: desktop Wikipedia ~7 fps (the
scripted pan and eight real finger drags agree), the long page ~19. Under a finger the readback waits behind
LunaSysMgr's redraw of the card on the same Adreno (a 15-row read 30-164 ms). **R3's first criterion is re-opened
against the corrected test** (the owner's choice); T-505 stays open with it. Measured and not kept: the express
thread's copy from the base (T-505's daemon-side prototype) and the card's redraw coalesced to 33/50 ms (the owner's
pick of lever): neither moved the rate.

**T-544 DONE (engine 0068):** the owner: "the center column is scrolling/panning smoothly but the sidebars are not".
Between frames the card moved the whole frame it holds, Wikipedia's sticky sidebars with it, and each frame put them
back. Now the engine returns each frame's fixed and stuck rects, the daemon writes them into the 192 bytes before
the segment trailer (`JihadStuckBlock`, `render/browserserver/Src/JihadFrameWindow.h`; `JIHAD_GPU_NO_HOLD=1` off),
and the adapter draws them where the frame drew them. Mid-drag screenshots: sidebars still in 4/4 (the column moved up
to 150 px), displaced 11-12 px in 2/4 without; no cost to the frame rate. Records: `docs/rounds/t527-2026-10-25/notes.txt`.

**Open:** T-504 (the owner's bounded overview, not started), T-505/R3 (Wikipedia ~7 fps under a finger: what is left
is structural — the readback on the GPU LunaSysMgr draws the card with; the CE presentation route the owner set aside
on 2026-10-24 is the lever that removes the readback; on stock 3.0.5 it stays), T-414's Pale Moon Persona step (owner).

**Device state:** the three packages of this head (daemon `6fbedc7b`, libxul `543e431b` stripped from engine
`078a0942`, adapters Enyo `044445d7`, Mochi `0ad03744`, Mojo `2b400757`); no dev copies or `.orig`; Default look, No
proxy; the sensors running; default-check passes in all three (faults 0).

**Pushes:** the owner's — `bash .cavekit/handoff-2026-10-24/push.sh` (engine fork branch now `078a0942`, patches
through 0068, and main).

## 2026-10-26 (end) — T-527 DONE; three decisions for the owner; the device on the packaged head (READ FIRST)

**T-527 is done** (and T-515, T-517 with it): the sensor bench (R3's 24 fps met with sensord/atlas-sensord stopped:
desktop Wikipedia 24.6/24.2, the long page 34.2; with them 22.7-23.6), engine 0062-0066, R8 met, the zoom's frames
(first frames 52-108 ms in, 0-3 ms out), and two inspector reviews of the work, every finding fixed (the second:
`31fce614` and engine 0066 `2f7898f0` — the zoom-back frame kept by whichever lane sees the zoom first and published
clear of reads in flight, about:addons repainted at its resolution after a zoom, the search filter re-measured).
Records: `docs/rounds/t527-2026-10-25/notes.txt` (its last sections).

**Three tasks wait on the owner** (build site Status says why):
- **T-504**: a double tap out after a pan while zoomed in has no early frame (the kept frame no longer covers the
  view). Covering it means keeping a picture of the whole page at the fit zoom — memory per card; your call.
- **T-505**: the pan's remaining 56 ms+ gaps are the compositor job itself (copy from the base 10-14 ms, read 7-12,
  compose ~8, on one thread). The next lever is the card composing the new band over the frame it holds (no copy a
  frame): an adapter change and a new meaning for the frame trailer; your call.
- **T-516**: one double tap in ten takes 251-276 ms — the GPU's clock ramp after an idle pause (a 230 ms composite
  with both CPUs at full clock). A GPU clock floor (kgsl) would remove it; a device power lever you have not
  authorized.

**Device state:** the three packages of this head (daemon `cbf72474`, libxul `420e0d27` stripped from engine
`2f7898f0`, adapters unchanged), no dev copies or `.orig`; Palefill only, Default look, No proxy in every profile;
the sensors running; default-check passes in all three. (A Mochi install dropped the USB link once mid-transfer —
the known long-transfer drop — and went through on the retry.)

**Pushes:** the owner's — `bash .cavekit/handoff-2026-10-24/push.sh` pushes the engine fork's branch (now `2f7898f0`,
patches through 0066) and main.

## 2026-10-26 — T-527: the review's fixes, engine 0064/0065, a double tap out's frame at once; about:settings and about:addons by finger

Records: `docs/rounds/t527-2026-10-25/notes.txt` (its last five sections), `docs/FINGER-TESTS.md`.

- **The flick no longer shows grey while the card coasts** (`0481ca94`): the express lane composes each frame where the
  card will be when it is shown (its speed × 80 ms, `JIHAD_GPU_EXPRESS_PREDICT_MS`); after the review the speed is
  measured over 30 ms at least and the lead is at most the overscan rows, not past the page's end. Still open: the
  fixed header slides for the coast's first ~250 ms (an adapter-side header band was considered and not built).
- **about:addons' long lists pan** (T-543, `a597e4a6`; Mochi and Mojo by finger today with the packages): the list's
  length on the root (`jihad-content-height`, jihadPersonas.js), the window made that tall, a XUL page moved by the
  compositor's world offset. An add-on's details longer than the card pan too (review #13, `180c8f07`: what overflows
  them at the card's height, kept while the same view is shown); the search results too (`45a63a92`, their rows
  now say Uninstall like the others). chrome-look R2 ticked.
- **An inspector review of the night's GPU-path changes**: fifteen findings, fourteen fixed (`623dc1ac`, engine
  0064/0065 `247e10f4`/`f4fefca0`): a XUL page's tall layout viewport no longer leaks to the next document; no more
  frameless pans under a zoom of 0.5; the rootless offset per document; the adoption of a main-lane frame keeps the
  main lane's bookkeeping; the lock, the dirty key, the displayport at a new window size; a failed band surface not
  retried every frame. Engine 0064 also skips a layer paint with nothing pending (`JIHAD_GPU_PAINT_ALWAYS=1` paints).
- **A double tap out shows a frame at once** (`286a9265`): the frame the card showed when a zoom in raised the
  resolution is kept and published again the moment the card comes back to that exact zoom (0 ms; the painted frame
  ~750 ms; `JIHAD_GPU_NO_ZOOM_BACK=1`, `JIHAD_GPU_ZOOM_BACK_DUMP=<path>`). R6's first frames by finger on desktop
  Wikipedia: double tap in 59-120 ms, out 0, pinch in 57-233, pinch out 75-237. Open: a double tap out after a pan
  while zoomed in (the kept frame no longer covers the view).
- **Measured, not kept**: a region-based read of the tree's change (the change is its hull in all but one of a
  Wikipedia pan's tree changes) and the slot's own frame as the base with stuck layers (verified correct, 0 rows
  wrong on three pages, but desktop Wikipedia 21.9-22.9 fps with more gaps). R3's open part is the compositor job
  itself: per express frame the copy from the base 10-14 ms, the read 7-12, the compose ~8 on the one thread;
  desktop Wikipedia 23.6 fps, the long page 33.1, verify 0 rows wrong. **On the owner's bench (sensord and
  atlas-sensord stopped, choice (b)) R3's 24 fps is met**: desktop Wikipedia 24.6 and 24.2 fps, the long page 34.2;
  the sensors restarted after.
- **about:settings by finger** (`f43a0165`, `tools/device/finger/prefs-finger-walk.sh`): in Enyo all 57 rows of the
  page's table changed and put back by a tap on their own control (the pickers' items tapped in the card's list),
  the Browser pane's controls (opened from the app menu so the card's own values travel), Clear Cancel/Clear, a
  pane reset; later the Fonts box, Forget (the list put back), Update, the go buttons; in Mochi and Mojo (a hand-started
  daemon with the inject channel) every tab and one control of each kind. FINGER-TESTS' item and preferences-ui R6's
  first criterion ticked. Not tapped: the certificates' Remove buttons (the owner's trust). Trap for the next walk:
  Mojo's card header (45 px) scrolls away with the page, so the page's top on the screen moves once it is scrolled.

**Device state (2026-10-26):** the three packages built from this head are installed (daemon `9257befc`, libxul
`707d9e76` stripped from engine `f4fefca0`, adapters `4f603df3`/`c93bbf54`/`ff4644d7`, impls `b79f1c1f`/`ee838ee6`/
`94f96c00`); no dev copies or `.orig` leftovers (the about:addons component and JihadEngine.jsm of `45a63a92` and the settings page of
`4b055141` put into all three, identical to what a package of this head carries); Luna restarted; default-check passes in all three (GPU path, express
lane, 0 faults). Every profile: Palefill only (the twelve test pads removed), Default look, No proxy — Mochi's and
Mojo's manual proxy to `192.168.1.245:3129` left by the 2026-10-25 proxy round was put back (nothing listened there).

**Pushes:** superseded by the delta above (the branch is now `2f7898f0`).

**Next:** T-527's open criteria (R3: the gaps' floor in the compositor job; R6: the
double tap out after a pan); WebOne needs a machine (the owner).

## 2026-10-25 (night) — T-527: the zoom's sharp frame 3-4x sooner (engine 0062); WebGL at 24+ fps (engine 0063) (READ FIRST)

**Measured by the emulated finger on desktop Wikipedia, sensors running** (`docs/rounds/t527-2026-10-25/notes.txt`,
`tools/device/t502/finger-zoom.sh`): the first frame painted at a new zoom's resolution now comes 593 ms after a
double tap in (was 2212), 669 after a double tap out (1890), 513 after a pinch in (1660), 551 after a pinch out (746);
the first frame at the new zoom (old tiles scaled) stays 58-105 ms. What it took:
- **The critical displayport** (daemon): a zoom that changes the resolution paints what the card shows first, no
  margins; the margins once a frame of that paint is out (`gpuCriticalEnd`, 2 s at most; `JIHAD_GPU_NO_CRITICAL=1`).
- **The express lane publishes the main lane's frame** when it was composed while the main thread is away in the
  engine (40 ms, `JIHAD_GPU_EXPRESS_TAKEOVER_MS`): a double tap's repaint sat composed for 845 ms behind a 1.1 s pump
  of the page's script. The main lane kicks the express thread when it posts (the thread slept up to a second).
- **The hold ends when the express frame is posted**, not published, so the paint runs while it is composed; a zoom
  out past half the painted resolution makes no frame from the old tiles (471 ms of minified tile draws on the
  Adreno for a mostly blank frame, holding the paint's transaction); the card scales its last frame meanwhile.
- **Engine patch 0062 (engine `63c20e39`)**: `nsLayoutUtils::PaintFrame` asks the root's `DecideScrollableLayer`
  with `aAllowCreateDisplayPort`, which REPLACED the root's displayport base with the composition size at the origin
  (CSS px) on every paint — the base `jihad_layout_set_displayport2` sets (0059: what the card shows at the shift,
  times the resolution) never reached a paint. Zoomed in, coverage came only from the margins and the clamp; with no
  margins the critical frame painted 660 of the 861 CSS px shown. Now the paint keeps the daemon's base
  (`nsLayoutUtils::JihadKeepsDisplayPortBase`). Probably also behind T-524's "clip above ~2.9" — not re-tested yet.

Checked: pans on the new engine 29.5-35.4 fps (long page) and 22.3-28.5 (desktop Wikipedia) with the sensors running,
mid-pan dumps looked at; verify without the express lane 0 rows wrong / 0 structurally wrong (59 + 69 frames). The
long page's frames differ below the threshold in most frames where T-519 found none — the head binaries do the same,
not this change. Measured, not changed: `JIHAD_GPU_TEX_POOL=160` cut a zoom's transaction 70-110 ms (+28 MB GPU at most).

**Pushes:** the owner's; `push.sh` pushes the engine fork's branch (now at `bda31412`) and main.

**Later the same night — R8 met, T-511 DONE.** The 480 px WebGL cube 25.3-28.0 fps on the card with the sensors
running (was 16.6-22.0; 360 px 28.9-29.9, 240 px 29.4-30 — the page's own ~30): (1) the daemon writes the rect that
changed since the frame before into the segment's trailer (`JihadFrameWindow.h` dirty words, with both frames' numbers)
and the adapter redraws only that rect when it shows that frame at the same geometry, zoom and scroll
(`BrowserAdapter::msgPainted`; `JIHAD_GPU_NO_DIRTY=1` off); (2) engine **0063** (`bda31412`): a change too tall for the
256-row band surface takes a 512-row band surface instead of the frame-sized target (`JIHAD_GPU_BAND_TALL`). Verify 0
rows wrong, the cube and a ticker drawn right; Wikipedia's pan unchanged. **The PDK adapter had not built since T-540**
(`YapProxy.h`'s member initializer; PDK gcc 4.3.3): fixed — a package build from c0aee8d0/ef9691ec would have failed.
The pan's ≥56 ms gaps are traced (`tools/host/gap-trace.py`, the express lane's `express idle:` notes): 24 in a 10 s
Wikipedia pan, all the compositor job's (a 50-100 ms whole read after a tree change, the copy from the base, a job
queued behind the page's tile uploads), none the main thread's. `docs/IPC-CONTRACT.md` now describes the trailer.

**Device state (end of the night):** Enyo runs DEV COPIES — daemon `b79f1c1f`, libxul `d69e0fd0` (bda31412 stripped),
the adapter `d4325248` in `/usr/lib/jihad/enyo/` (rootfs; LunaSysMgr restarted) — originals as `.orig` (47a68434,
161d7a88, a312e864). Mochi and Mojo: the packages (their adapters the old ones). The upstart Enyo job runs; the Enyo
default check passes. A packaged build of all three after the commits ships the adapters together (`build-all-device.sh`).

**Next (T-527):** the compositor job's floor behind the pan's gaps (the read, the copy from the base), desktop Wikipedia
≥ 24 fps with the sensors (R3), the double tap out's first frame (R6), the tile texture pool size.

## 2026-10-25 — the certificate-trust kit (Tier 90) done on the device; a TLS floor and a tighter Trust dialog (READ FIRST)

The owner's direction of 2026-10-25: audit the roots for exploited or abandoned CAs, drop what should not be
there, match what Pale Moon and Basilisk ship, pull in what was missing. Kit: `context/kits/cavekit-certificate-trust.md`
(R1–R7, all ticked); the how-to: `docs/CERTIFICATE-TRUST.md`; the record: `docs/rounds/certs-2026-10-25/`.

**What was found and done**
- The engine (RB_20261006, certdata of 2025-06-23) shipped **24 roots Mozilla has removed** (Entrust + AffirmTrust ×4,
  GLOBALTRUST 2020, CommScope ×4, Trustwave ×3 / SecureTrust / Secure Global / XRamp, TeliaSonera v1, certSIGN, ePKI,
  SecureSign CA12, FIRMAPROFESIONAL ROOT-A WEB, **emSign ×3 — removed upstream the day before after the eMudhra
  compromise**) and lacked 19 current ones (10 TLS). `tools/host/audit-roots.py` measures this (engine certdata vs UXP
  `release` and the CCADB removed report, by SHA-256; exit 1 on findings).
- **Rolled to UXP release's certdata.txt** (commit 037cc5f6, 2026-10-24 = Mozilla central's, what Pale Moon and
  Basilisk ship): engine patch **0060**, engine fork head `2212143d`, `engine-version.env` ROOTS_SHA256/SOURCE/DATE,
  `check-engine-pins.sh` checks the shipped file ("all agree"). 169 certificates, 118 trusted for sites, 0 on the
  removed report (the daemon's start line, `components/jihadCerts.js _logBuiltins`). The audit after: 0 findings.
- The platform import's list rebuilt from today's report (106 removed roots; `make-cert-lists.py` no longer needs HP's
  image for a refresh); with the Security setting on it now trusts **0** webOS roots (the five it used to add are built
  in). `update-engine.sh --pins` fetches release's certdata and warns when the roots moved.
- Device checks (`device-checks.txt`): the ten new TLS roots' CCADB test sites load with the import OFF; badssl's
  untrusted-root / self-signed / expired / wrong.host / sha1-intermediate get the dialog, rc4 / dh480 / null / 3des the
  engine's alert, sha256 and tls-v1-2 load; `revoked.badssl.com` LOADS (Let's Encrypt is CRL-only since 2025; UXP has
  no CRL fetch and no CRLite — recorded, same as Pale Moon); OCSP revocation IS enforced (ssl.com's and DigiCert's
  revoked demos refused). The padlock's View Certificate names DigiCert's issuer and dates.
- **Two findings fixed:** (1) **TLS 1.0/1.1 were accepted** (the engine's default min = 1): `jihad-platform-prefs.js`
  sets `security.tls.version.min` 3 — tls-v1-0/1-1 now refused (`SSL_ERROR_UNSUPPORTED_VERSION`), the Settings row
  can lower it (R6). (2) **A revoked certificate got Trust Once / Trust Always** (every security-module failure was a
  "certificate question"; the engine ignores an override for a non-overridable error, so accepting reloaded into the
  same failure): `GoannaRenderPage.cpp` now asks only for the engine's overridable set (`JihadOverridableCertError`,
  the cases of UXP's `DetermineCertOverrideErrors`) and reports the rest as a failed load with the engine's alert (R7;
  daemon build needs `-I$DIST/include/nss`, added to the ARM and desktop build scripts).
- Open: **T-534** — over TLS 1.3 this NSS (3.90.14) labels a revoked refusal `SSL_ERROR_RX_MALFORMED_SERVER_HELLO`
  (over TLS 1.2: `SEC_ERROR_REVOKED_CERTIFICATE`); the security info's errorCode was 0 on the measured case. Cosmetic
  (refused either way) but the alert misleads: find the mapping in the async auth-certificate completion.

**T-535 DONE — one tap, one click (all three shells).** Found while driving about:addons' row buttons by finger: the
adapter sent TWO clickAt per tap — the pen path's (handlePenClick → 400 ms double-click timer → "click" hit test →
the card may claim it in eventFired → clickAt, isis's contract) AND one from `npPalmGestureSingleTapEvent`, added
2026-07-07 when the daemon answered no hit test. A checkbox toggled twice per tap (`cb change=2 checked=0`), Disable
disabled and re-enabled, Preferences opened one run in five (the second click raced the view switch). The gesture's
clickAt is gone (`render/adapter/BrowserAdapter.cpp`); the three adapters rebuilt (`build-adapter-pdk.sh`: enyo
`a312e864`, mochi `72104039`, mojo `55d15ec5`), verified by finger in each shell (one clickAt, `checked=1` then `0`;
about:addons Disable/Enable/Preferences act). A tap's click now lands after the 400 ms timer, as on the stock browser;
if that feels slow, `kDoubleClickInterval` is the knob (the system's single-tap gesture could replace the timer, but
the double tap's zoom rides on that timer — measure before touching it). Probe recipe: a hand-started daemon with
`JIHAD_INJECT=1` (the packaged job has none), `rect anon:#addon-list > richlistitem|preferences-btn` for the row's
anonymous buttons (`anon:richlistitem|…` resolves the CATEGORY list's first item — icon/name/badge only), `gettext #e1`
on jihad-input-sweep.html, and the daemon's `clickAt (` lines counted per tap. `jsurl` does not run in a chrome
document (about:addons) — known, GoannaRenderPage.cpp says so.

**Personas by finger (after T-535):** Wear / Take off / Undo / Remove (two taps) / Install from file / a wear from
the add-on site / the addons.mozilla.org question — all act on one tap (docs/FINGER-TESTS.md, personas-ui R6). The
2026-10-24 oddities were the double click and the list putting the worn Persona first. Aurora Silk was removed and
re-installed from the site; Carbon Light re-installed from its .xpi; the Default look restored.

**about:addons, the three findings — DONE 2026-10-25 (afternoon).** (1) The tools menu's pixels stayed on the card after
"Check for Updates" ran: the composited popup's pixels sat in the frame slots and the GPU path's next frame built on the
slot that still had them. Fixed in the daemon: the popup-close transition voids every slot — the software path's `valid`
AND the GPU path's `gpuSlotsReset()` (the first try reset only the former and nothing changed); verified by finger, gone
after the item and after a dismiss. An engine-side content invalidation (tried as patch 0062) changed nothing and was
dropped — the engine stays at `ec8f0ed7` (patches through 0061). (2) The row after Undo on an uninstall read "Remove" —
a MutationObserver relabels it (`jihadPersonas.js`), verified. (3) The tools menu was pale on pale — `#utils-menu` styled
in `addons.css`, verified readable. Probe notes: the daemon's `painted … rows new=` counts only software-rendered rows
(0 on a GPU frame says nothing); a popup's close is seen at `PopupsOpen()`'s transition in the tick.

**Cavekit 3.1 — the owner's question of 2026-10-25 ("ensure jihad browser is managed with cavekit v3.1 not 2.0, and that
the cavekit files are aligned"):** what the session runs IS the 3.1 plugin — `claude plugin list` reads `ck@cavekit-local`
from `~/.claude/plugins/local/cavekit-marketplace/ck` (16 commands, 21 skills, 12 agents, the `ck:team` of 3.x); a stale
registry entry said 2.0.0 and was refreshed with `claude plugin update ck@cavekit-local` (it now reports **3.0.0**, because
the plugin's `.claude-plugin/plugin.json` in the Cavekit checkout says 3.0.0 while its `plugin.json` and the marketplace
say 3.1.0 — a version bump the Cavekit repo owes itself). The CLI's Go binary (`cavekit version`, `cavekit team`) does
not build on Linux from that checkout (`internal/tmux/terminal.go: undefined: unix.TIOCGETA` — Darwin ioctl names); the
node tools the loop uses are unaffected. **The files:** `.cavekit/tasks.json` held 171 tasks while the site had 327 (the
hand-added tiers 84–90 never reached it); `tools/host/cavekit-sync.py` now regenerates `tasks.json` and reconciles
`task-status.json` from every tier table of `context/plans/build-site.md` (run it after editing the site by hand; both
files are gitignored runtime state). In doing so the old registry was overwritten before its statuses were carried over,
so the states of tiers 0–83 are taken from the site's own words (DONE/BUILT/…, a Reason column = blocked) — 304 complete,
16 blocked (a person, a printer, hardware), 7 in progress (the GPU floor's T-504/505/511/515/516/517 and T-527).
`cavekit-overview.md`'s Status column is now counted from each kit's criteria (met / partial / open, with the latest
entry's date; the Finger Emulation row added); `plan-overview.md` and `impl-overview.md` point at the current sources.

**Device state (2026-10-25, night):** all three variants installed as PACKAGES through `push-variant.sh` from the packages
built at commit c0aee8d0 — `build/webos-oe/out-ipk/net.riverstonerelay.jihad-browser_1.0.4_all.ipk` `050c7b39`, `-mochi_1.0.0`
`8887d2f8`, `-mojo_1.0.0` `a0877cfe`; in each `deviceroot/hl`: libxul `161d7a88` (engine `ec8f0ed7`, patches through 0061),
daemon `47a68434` (T-536 … T-541, the 180 s login deadline, the fling lead and the one-height displayport),
`prefsui/content/preferences.js` `310b2098`, `libnssckbi.so` `f8e9ebea`, `goanna.js` with the TLS floor, the 2026-10-25 cert
lists; the adapters `a312e864` / `72104039` / `55d15ec5`. The Enyo card's test hook was pushed for the rotation scenario and
RESTORED (`card-selftest.sh enyo restore`, LunaSysMgr restarted). **The device IS the repository head.** Root filesystem
read-only; every variant's proxy prefs at the defaults; Palefill active; the Default look; no card open.

**T-534 DONE (engine patch 0061):** PSM's `retryDueToTLSIntolerance` remembered a certificate error as TLS-version
intolerance and retried at TLS 1.2, which trips a TLS 1.3 server's downgrade sentinel — so every certificate failure
against a TLS 1.3 server read "SSL_ERROR_RX_MALFORMED_SERVER_HELLO" (badssl.com is a TLS 1.2 server, which is why
its cases were right). Now a SEC_ERROR_* / pkix / bad-cert-domain failure never retries lower; verified on the
packaged build: ssl.com's and DigiCert's revoked hosts say "Peer's Certificate has been revoked".

**To push (the owner):** `bash .cavekit/handoff-2026-10-24/push.sh` — the engine fork `jihad/uxp-RB_20261006` now at
`ec8f0ed7` (patches 0060 and 0061) and Jihad-Browser main through this round's commits.

**Done since (2026-10-25, the afternoon and evening sessions), all by finger on the packaged build:** T-536 (about:addons:
the closed menu's stale pixels, the Undo row's label, the menu's look), T-537 (Enter in a textarea reaches the page first —
DuckDuckGo searches), T-538 (a field in a frame; the followed layout width survives the keyboard), T-539 (the slow-script
dialog names its buttons; Cancel stops the script), T-540 (a dialog whose card closed no longer holds the daemon for a
minute), T-541 (a fling no longer lands on grey: a height of displayport each way, a lead in the fling's direction), T-542
(no defect), the Personas items (Wear/Take off/Undo/Remove/from file/from the site/AMO's question, Remove while the picture
is made, no card flashes), everyday browsing and a login-asking proxy in all three shells, My own proxy typed on the
keyboard, the Relay when chosen — and the owner's rule: **the Riverstone Relay is never a default** (a fallback for webOS
older than 3.0 only; the shipped defaults audited; the settings page says so; a login dialog waits 180 s).

**Next, toward a shippable build:** FINGER-TESTS.md's remaining open items — rotate (needs the accelerometer or a person),
about:addons' list panning (needs more add-ons installed), about:personas' flashes and Remove-while-the-picture-is-made,
about:settings' every control, the proxy items (My own proxy, WebOne, a login proxy, the Relay for everyday browsing),
Flash/audio heard (a person); then T-527's compositor-thread work; the owner's push.

---

## 2026-10-24 (evening) — the owner's two new directives; the emulated finger, where it stands (READ FIRST)

**Later the same evening — the round's part 1 run and its findings fixed (READ THIS FIRST):** T-523 and T-524 are
DONE (T-514 with them). `tools/device/finger/` has tap, dtap, hold, drag, drag2, flick, pinch, sleep, raw; the kit's
R2 is all ticked. The round's scrolling and gesture items are run in all three interfaces (`docs/FINGER-TESTS.md`
carries each result; `docs/rounds/finger-2026-10-24/zoom-grey.txt` the data). **The owner's "areas turn grey" was
found and fixed:** (1) the smart zoom fitted a 104 px cell (6.2x) and the engine's default maximum-scale of 10 passed
the adapter — the block rule (a third of the card) and a 4.0 default (daemon); (2) at rest the zoomed frame lost its
right third from 2.0 and everything from 2.98: the ROOT'S DISPLAYPORT BASE AND CLIP ARE IN LAYOUT DEVICE PX once the
pres shell has a resolution (Gecko divides them by it) — `jihad_layout_set_displayport2` (the card's shift, base and
margins times the resolution) and the root's clip no longer divided (engine c79d16f8 = patch 0059, UXP_PIN moved;
memory `compositor-scroll-traps` 6 and 7); (3) the second double tap and any tap on a zoomed page found nothing — the
GPU path keeps the position in the engine's scroll, not the render pan (`docOffset`/`gpuAlignForHitTest`), and a
zoomed-in page with no block answers the page's width (back to the fit); (4) the resolution is set BEFORE the
displayport and the displayport re-set at every zoom (a pinch from 2.33 to 2.8 clipped again; the zoom-out painted
160 tiles). **Still open, dispositioned to T-527:** the flick's coast gap (the engine paints only at the coast's end:
~0.5 s of blank lower card and no fixed header), the first frame at a new zoom (1.6-2.9 s on desktop Wikipedia, R6),
the clip above ~2.9 on a page laid out 1116x1374 (closed for now by a GPU maximum-scale of 4000 / the declared
viewport's larger side; a page with no viewport tag keeps the adapter's 4.0 and will clip above ~3.3).
**Device state:** DEV COPIES on all three variants — libxul 4d753b8f (c79d16f8 stripped) and daemon 7c29035a in each
`deviceroot/hl`, the originals kept as `libxul.so.orig` / `jihad-browserserver.orig` (c66cd841 / 350c83ed); the
upstart jobs run them. A packaged build and install (the three ipks) is the clean way to ship them: `build-all-device.sh`
after the commit. **T-525 begun (part 2):** the chrome buttons of all three shells act, Mojo's back and forward included (the hour spent on a "dead back" was a tap on the disabled forward box: Mojo's bar boxes are back 197-247, forward 251-301, home 305-355 … in card px, not where the icons seem to be). TWO TRAPS from it: (1) the card's WebKit serves an app's JS from its memory cache across relaunches — a shell file edited on the device runs only after `build/webos-oe/luna-restart.sh` (every probe before that restart was a no-op); (2) palm-log and syslog carry none of a Mojo card's Mojo.Log lines on this build — report through the daemon instead (navigate to a URL with the data in its query; the load line carries it). Enyo's long-press on text and on a field done. The Mojo daemon runs a0e151e1 (7c29035a plus the pageBackward/pageForward log lines; Enyo and Mochi still 7c29035a); the Mojo shell file on the device is its original. **Later still — T-525 DONE, T-526 mostly:** every item of parts 2 and 3 that a finger can reach is run (see `docs/FINGER-TESTS.md`, each item dated 2026-10-24). Found open: Mojo's link hold shows the text commands only (the shell's hold menu never sees the hit test's link facts — Mochi claims them in JihadWebView.eventFired; mojo-ui R6); the about:addons extension ROW's buttons do not act on a tap at the 0.78 fit zoom (the hit test answers the `richlistitem`; the detail view's buttons do act — Palefill was disabled that way and put back by editing `userDisabled`/`active` in extensions.json with the daemon stopped); Mochi's Paste from the field sheet lands nothing (the card's clipboard write or read; JihadBrowser.js pagePaste). The device: Palefill enabled, the Default look on, the Mojo prefs restored, fonts restored. **And later:** the T-526 leftovers done (the caret and the Backspace repeat, Copy from the address and Paste into a field, two downloads — the CE bench has no handler app to open either type); two of the three opens FIXED and verified by finger — Mojo's link/image hold gets Open in New Card / Share Link / Copy URL (the shell claims those holds through the widget assistant's `eventFired`), Mochi's Paste lands (pagePaste clicks the held point before inserting: the sheet had blurred the field). Still open: the about:addons extension ROW's buttons at the fit zoom (the detail view's buttons act). Shell dev copies on the device match the repo (originals kept as .orig beside them). **T-527 begun — the sensor bench done:** desktop Wikipedia's scripted pan 21-22 fps with the sensors, 25-27.5 with `sensord` and `atlas-sensord` stopped (the long page 30-35 / 33-37); sensord alone is ~30% of a core at idle. The sensors are running again. **Next:** the compositor-thread floor in the engine (the frames composed off the main thread so the engine's paints and script do not gate them; T-505/T-511/T-517's items are its parts), measured by the same pan-run against these numbers; and the one finger open left, the about:addons extension row's buttons at the fit zoom. Not pushed: this session's commits — Jihad-Browser de4fb43c..64413a73 (12 commits) and the engine fork 7a872e8f..c79d16f8 (patch 0059; the main repo's gitlink points at it). `bash .cavekit/handoff-2026-10-24/push.sh` pushes both, reads them back and checks the pins (the owner's, GitHub key passphrase).

**The owner:** (1) "proceed with everything blocked by the finger tests, not by assuming it works, but by driving your
own tests by emulating a finger and addressing any issues that crop up. if youre not sure how best to emulate a finger
on the touchpad consult codex"; (3b) the GPU floor levers are authorized: the bench without `sensord`/`atlas-sensord`
and compositor-thread work in the engine (memory `gpu-floor-levers-authorized`; T-504/505/511/517 re-opened in the
registry). Also: "remember to use cavekit 3.1 and clear screenshots when you no longer need them" (memory
`clear-screenshots-when-done`; the 807 untracked dumps were deleted). **Not yet done:** a kit and Tier 89 tasks for the
finger emulation and the re-opened GPU work — write them first (Cavekit 3.1: sketch, map, make).

**The input path, established from the device and the binaries (context in `.cavekit/handoff-2026-10-24/finger-context/`,
git-ignored):** the Cypress panel is read by `hidd` (`/dev/ctp_uart`, plugin `libhidtouchpanel.so`, config
`/etc/hidd/HidTouchpanel_evt1.xml`), not evdev; `/proc/bus/input/devices` has only keys. hidd SENDS each scan as a
datagram of 16-byte Linux `input_event`s to the AF_UNIX **datagram** socket that the CONSUMER binds at
`/var/run/hidd/TouchpanelEventSocket` — LunaSysMgr (pid of the window server) holds it (fd 18; `KeypadEventSocket` fd 19),
through `libhal.so` + `/lib/hal/modules/halTouchpanelMain.module` (`HidInitPluginTransport` binds; `hal_hidd_read_events`
recv()s into a 4 KB buffer), then the Qt QPA plugin `/usr/plugins/platforms/libqpalm.so` (`QPAHiddTpHandler::readHiddData`
→ `qt_translateRawTouchEvent`). The module's parser (`touchpanel_get_event`, decompiled): per finger `EV_FINGERID` (type 7)
opens a touch item (id = value*1000 + code, the timestamp), `EV_ABS` code 0/1 = x/y, `EV_KEY BTN_TOUCH` 1 = down, 0 = up
(QPA: a "down" adds a finger, so send it on the first scan only; the up on the last), `EV_GESTURE` (type 6) = gesture code
then x and y velocity in two events (FLICK = 6), one `EV_SYN` ends the scan, 20 fingers at most; an empty scan is dropped.
Public source of the later Nyx version of the QPA plugin: github.com/openwebos/qt
`src/plugins/platforms/palm/hiddtp_qpa.cpp` (states, addNewTouch/updateOldTouch, mouse emulation, FlickGesture).

**The tool:** `tools/device/finger/finger.c` (builds with the toolchain line in its header; tap, dtap, hold, drag, flick,
pinch, raw) sends such datagrams to the socket as root, taking PORTRAIT screenshot coordinates (raw x = portrait y,
raw y = 767 − portrait x: a tap at raw (10, 737) opened the app menu at portrait (30, 10)). **Proven 14:06:** libhal
logs "Unexpected code 0x5" for a bad datagram (the parser runs on ours); a 500 px drag on `jihad-long-static.html`
scrolled the top from paragraph 1 to 8, a 160 ms flick coasted to 33, a pinch out zoomed in, a long press opened the
context menu. NB `jihad-touch.html` is no oracle: a page's DOM touch listeners are not fed by the card's pan path.
Still to tune: the double tap (two 70 ms taps 120 ms apart changed nothing on a zoomed page) and the tap on the address
field (no keyboard). The kit `cavekit-finger-emulation.md` and Tier 89 (T-523…T-527) carry the work. The old next
experiments, now moot: (a) confirm the datagram is read at all — `strace -p <LunaSysMgr> -e recv` is not on the device,
so instead send `finger raw` events and watch `/var/log/messages` for libhal's `_hal_log__` lines ("Unexpected code",
"No touch items") with HAL_LOG_LEVEL raised, or use `hidd`'s own `CreateFingerUpEvent` Luna method to see a real
datagram's effect; (b) the id scheme (try code 0 / value 1 as hidd may), the `BTN_TOUCH` code (0x14a) and whether hidd
sends `EV_KEY` at all for touch on this build; (c) whether the QPA delivers to the card only after a HAL "touchpanel
mode" or when the card has focus; (d) the coordinate frame (landscape 1024x768 vs portrait). Codex: out of usage until
18:30 after 468k tokens of grepping, no report; the inspector is the backup.

## 2026-10-24 delta — Tier 88: the kits' open criteria closed on the current build; the commits chained for the owner's passphrase (READ FIRST)

**The owner:** "Continue the implementation of Jihad Browser using Cavekit version 3.1." The registry had no
unblocked task (the finger rounds, the tabs tier and T-504/505/511/517 are the owner's), so Tier 88 was added
to the site (T-518…T-521): the acceptance criteria no task covered any more, and the engine's staged review
fixes (0058) not yet in the patch queue.

**T-518 (records) done.** Seven criteria met by earlier tasks ticked with their evidence (gpu R11's review,
content-blocking R7's three, modern-web R1's two and T-500's two); T-501's criterion kept `[~]` until T-520's
MSE probe; the template placeholders never filled (`T500_KIT`, `T501_KIT`, `T501_DEVICE_RESULT`,
`DEVICE_STATE_EVENING`, `TRACE_PICKUP`) filled; a stray JSON blob reverted out of `.cavekit/config` (the owner's
one-line file); the README's "Where it stands" regenerated.

**T-519 (the GPU sweep) done.** On engine 0058, the 10 s scripted pan on six pages under `JIHAD_GPU_VERIFY=1`
(`docs/rounds/t519-2026-10-24/`): 0 rows structurally wrong on all; 0 rows differ at all on the long page, the
new `jihad-fixed-both.html` (an opaque header AND footer, nothing else), sticky-mix, scroll-js and Hacker News;
Wikipedia 3 of 70 frames resampling-class. The animation page differs only inside its animated block (the
verify reference samples the CSS animation at its own compose time): R2's first criterion is `[~]` with the
engine fix named (pin the reference's animation time to its job's). R4's four ticked on the compositor's lines
(two bands with both kept on the fixed-both page, Wikipedia's panels as 2 columns in 3-5 chunks; sticky-mix takes
the whole path as in T-503's rounds). R3's table, the GPU path against `NOGPU=1` on every page, is in
`docs/RENDERING-OPTIONS.md`: ahead everywhere (long 30-33 against 11-12.5 fps, Wikipedia 18.5-26 against
2.7-2.9, Hacker News 37-48 against 6-10).

**T-520 (the blocker's device criteria) done, one criterion failed and fixed by T-522.** On the Enyo card through the
inject channel (`url`, `setpref`, `gettext`, `rect`, `click`, `jsurl`), with `123count.com`, `ad.doubleclick.net`, a neutral
`jihad.test` and the 200-image page's twenty hosts mapped to the host PC in `/etc/hosts` for the run: a listed host
opens top-level; a `$third-party` host loads first-party and is refused third-party; an `@@||host^` exception (a list
copy with one added) loads the host; the master switch and hiding flip live; the settings line shows the versions and
a counter that rose 10 → 16; "Update the lists now" moved the lists three times (1105 → 1606 → 1630 → 1635/1641);
`shouldLoad` on 200 refused images is within 10 % of blocking off; MSE reports H.264 and AAC (T-501's criterion
ticked). **R4's sheet cost was not met**: hiding on cost the MDN page about 4 s a load (its copy: off 2.6-3.0 s, on
3.7-7.5; the real page off 11 s, on 15) and 8-12 s on a daemon's first load. Four variants of the cached sheet named
the cause: the 268 `@-moz-document regexp` groups (one per site-excepted generic selector, each repeating the 160
generic-hide hosts' 2.4 KB regexp), not the 13,079 keyed selectors — the same sheet under `url-prefix` scopes or with
no wrapper costs nothing. T-522 moves those selectors into the per-document sheet (`excSel`, compiler 11) and leaves
the global sheet one regexp group: the MDN copy now loads in 2.9-3.1 s with hiding on against 2.6-2.8 off (+8.7 %), a daemon's first load 3.7 s where it took 8-12; `jihad-hiding.html` still hidden, the site-excepted `#ad-carousel` hidden on `jihad.test` (`t522-run2-host.log`). The bench's three variants run the new component (a dev copy, md5 e8f6c123; the packages carry it at the next bundle build). On a `$generichide` host (jetzt.de mapped to the PC) generic hiding does not apply and the excepted selectors are not added (`t522-generichide-host.log`; the compile line: 268 excepted selectors per document, 154 generic-hide sites and 4 address prefixes). NB two earlier runs of that check timed out and looked like a 25 s stall: the host was not mapped (a `sed` on the prep script had rewritten its own guard) and the load's error alert waited 60 s for a card to answer. Ledger: `docs/MODERN-WEB.md`, T-520; logs `docs/rounds/t520-2026-10-24/`.
New pages: `jihad-tp-first.html`, `jihad-tp-third.html`, `jihad-exception.html`, `jihad-hiding.html`, `jihad-excsel.html`,
`jihad-mse-probe.html`, `jihad-plain-ok.png`.

**Traps found today.** (1) A verify run's frame rate is not the path's: `JIHAD_GPU_VERIFY=1` composes and reads
a whole reference per job (5-6 fps on a 30 fps page); the first sweep had to be run again without it
(memory `verify-runs-are-not-measurements`). (2) The device's `/etc/hosts` ends without a newline: a line
appended with `>>` glues onto `palm-webos`, the mapping fails, and the card then sits under a "connection was
refused" dialog while the daemon takes no inject for a while — append with a leading `\n` and check with
`ping -c 1 <name>`. (3) EasyList carries `@@://192.168.$generichide`: a test page served from the host PC's
address gets no generic hiding; serve it under a host name mapped in `/etc/hosts` (`jihad.test`). (4) The inject
channel's `gettext` passes its argument straight to `querySelector` (no `sel:` prefix, unlike `rect`), and a
`jsurl javascript:` whose completion value is a string replaces the document — wrap it in `void(...)`. (5) The
lists load on the first card connect (the cache in about a second): a page launched with the card has its
requests judged before they are ready, so a blocking test waits for the `blocker: cache:`/`compiled:` line first.
(6) Mojo launched with `target: about:preferences#pane=privacy` shows an empty card; the pane is reached through
its test hook's `U` step.

**Commits — MADE (T-521, 2026-10-24 13:49) AND PUSHED by the owner (13:5x, `.cavekit/handoff-2026-10-24/push.sh`: engine fork `706d4782..7a872e8f`, Jihad-Browser `62df604c..de4fb43c`, both read back equal, the pin public).** The owner's rule, 2026-10-24: the Gitea token and the
`id_ed25519_gitea_signing` key serve `git.trueog.net` / `git.true-og.net` only (memory `gitea-credentials-are-gitea-only`);
the two GitHub repos commit unsigned (`commit.gpgsign false` per repo in Jihad-Browser and `third_party/uxp`), so
no prompt. Engine fork `7a872e8f` (patch 0058: the review fixes), Jihad-Browser `506c4114` (A: T-487), `3f4e1a27` (B:
T-513/T-499 with the fold, the pins and the gitlink; `check-engine-pins.sh` all agree, the 58 patches reproduce the
pin), `318869f2` (C: Tier 88) and the records commit after it. The chain and its message files stay in
`.cavekit/handoff-2026-10-24/` (git-ignored). The push was the owner's (the engine fork's remote is `fork`; GitHub access is the `id_optiplex_new` key, a passphrase per connection): `push.sh` pushes the engine first, then main, reads both back, runs `check-pins.sh`.
The 807 untracked jpg/log/png dumps of the 2026-10-19 rounds (42 MB, none cited by a doc) were deleted on 2026-10-24 at the owner's word: clear screenshots when they are no longer needed.

## 2026-10-19 (night) delta — T-513, T-487, T-499 done; the verify mode's reference; the layout viewport per document (READ FIRST)

**2026-10-24 (the session resumed after the weekly limit).** Codex reviewed the whole of it and found nine
more problems, all fixed (`context/impl/impl-review-findings-gpu-2.md`, C1-C9): late writes on the
engine's opt-in read paths, the previously shown buffer reclaimable by the 2 s valve, the verify pool,
the document key (now the inner window's id), the adapter's window bound, the inject threads, and the
spike scripts' daemon waits and restore order. The bench runs that build: engine (patch 0058), daemon and
the three rebuilt adapters (installed in /usr/lib/jihad/<v>, LunaSysMgr restarted). Re-run on it: two
cards 22 frames and six flicks 40 frames, 0 rows wrong; the probe page's rotation and navigation; the
three default checks. **Commits:** the owner turned on SSH commit signing on 2026-10-21 (memory
`commits-are-ssh-signed`); the engine commit waited on the passphrase prompt, and the two Jihad-Browser
commits (T-487; T-513/T-499) are written up in the session, not yet made. The registry has no unblocked
task left: the finger rounds, the tabs tier (set aside by the owner) and T-504/505/511/517 (the circuit
breaker) are the owner's.

**T-513 (the review of Tier 87) done.** Codex was out of credits; two inspectors reviewed the tier and found
12 problems, all fixed (`context/impl/impl-review-findings-gpu-2.md`; the worst: every card close left ~16 MB of
GPU memory in the share group, and the express lane could compose into the buffer the card shows). Twenty card
open/close cycles add 76 KB (R10). R2's new criterion, a fast flick and two cards panned in turn under
`JIHAD_GPU_VERIFY=1`, passes: 40 flick frames with shifts to 1200 rows and 26 two-card frames, 0 rows wrong.
It first "failed" by 744 rows: the verify mode composed its reference at the job's poll, after the flick had
moved the displayport on, so the reference lacked tiles the published frame had (the frame was right, by eye).
The reference is now posted right behind its job on the same layer tree (`gpuJobStart`, a static pool of four
buffers never freed, because a given-up compose can still be read into its buffer late). New round tools:
`tools/device/t502/two-cards.sh`, the inject channel's `target focus|last` (`JihadBrowserServer.cpp`), the Enyo
hook's `A` step (bring the other card to the front). Notes `docs/rounds/t513-2026-10-19/`.

**T-487 (the blocklist updater) done** on the Enyo card: a forced update (EasyList and EasyPrivacy 2026-10-19 over
HTTPS; a rule only in the new EasyPrivacy blocked the next page's image), the network off (two "no download"
lines, nothing changed, no dialog), no repeat within 4 days or within a day of a failure across restarts. Two
bugs found and fixed in `jihadContentBlocker.js`: EasyPrivacy was refused as "truncated" on every update (held
against both lists' rule count), and a due update skipped at the timer's one early look waited six hours.

**T-499 (the layout viewport) done.** Three changes on top of daemon 17's rule: the card's own size resent (every
NPAPI SetWindow) keeps a followed layout viewport (it used to shrink to 768 and grow back each time); the layout
viewport is the document's (`GoannaRenderPage::DocumentKey`/`ResetLayoutSize`: a new document starts at the
card's size, so a device-width page after a followed one is no longer laid out at 1000 and shown at 0.77); and
the rule waits for `readyState` past "loading" and never follows about:blank (mid-parse the engine lays a page
out at 980 as if it had no meta viewport, and a device-width page was followed to 980). Probe page with rotation
and navigation, BBC, YouTube mobile, Wikipedia, DuckDuckGo: `docs/rounds/t499-2026-10-19/`. NB DuckDuckGo now
declares `width=device-width` and its menu no longer shows, so the rule (no meta viewport only) does not apply
to it any more; the probe page keeps the original geometry.

**Traps found tonight.** (1) The bench's Wi-Fi flapped for an hour (link up for seconds, gateway unreachable,
"could not be found" and one `SSL_ERROR_RX_MALFORMED_SERVER_HELLO` from DuckDuckGo that a retry cleared); a
`palm://com.palm.wifi/setstate` off/on brought it back for a while, and it settled by itself later. Check
`ping -c 1 duckduckgo.com` on the device before reading a failed load as ours. A daemon that met the outage kept
failing loads to the LAN ("connection refused") until the network was steady again. (2) A spike's
`jihad.viewport.followOverflow=false` stayed in the shipped Enyo profile for hours: a daemon still exiting saves
its prefs over an edit. `gpu-spike-start.sh`, `gpu-spike-collect-stop.sh` and `set-prefs.sh` now wait for the
daemon to be gone before they touch `prefs.js`. (3) Several cards from successive test launches each connect to
the daemon (a launch into the running app opens a new card); a "page init FAILED ... shm resolve" line is a card
already gone. Close the cards between runs.

## 2026-10-19 (evening) delta — T-505/T-511/T-517 blocked by the circuit breaker; T-512 diagnostics gated (READ FIRST)

**Where the frame floor stands.** Desktop Wikipedia's 10 s scripted pan runs 23.2-24.1 fps since engine
0055/0056 (rounds 346-357). Tried tonight and not kept, each measured on the same pan: deferring the
page's tile uploads to the composite (a new texture's conversion then costs 11 ms inside the render
pass), a texture pool topped up ahead (6-7 ms a conversion), partial tile uploads as sub-images
(`gpu-bench.c` section 18: cheap with the GPU idle, but only 38 of a pan's 167 uploads are small), the
express lane on its own slot for every frame. `JIHAD_GPU_READ_FINISH=1` shows why the copy cuts do not
pay: after the 12 ms base copy the GPU still has 5.3 ms of the band frame's compose left (~17 ms of GPU
work a frame), with both cores full (the bench's `sensord` at ~18 % of a core, from the Atlas browser's
`atlas-sensord`). The 480 px WebGL cube reaches the card at 19.5-20.9 fps against the page's own
23.8-25.1 (round 358). T-505, T-511 and T-517 are `blocked` in the registry under Cavekit's circuit
breaker: the owner's finger round (T-514) judges smoothness, and running the bench without
`atlas-sensord` is the owner's call. Notes: `docs/rounds/t502-2026-10-17/floor-r314-320.txt` (rounds
349-357), `webgl-r281-313.txt` (358), `bench18-r355.txt`; `context/impl/dead-ends.md`.

**T-512 (part, `e8b0e425`).** The `[jihad-gpu]` lines print only with `JIHAD_GPU_LOG=1` or a device
round's `JIHAD_GPU_TIMELINE`/`VERIFY`/`DUMP_EVERY` (engine 0057, `mozilla/gfx/JihadGpuLog.h`; the daemon's
`render/goanna/JihadGpuLog.h`): a shipped daemon logs three engine startup lines. `default-check.sh` counts
the express lane's frames from the `page closed: <n> frames` line; all three interfaces pass on the bench
(bundle 49ad5cf7). `gpu-spike-start.sh` sets `JIHAD_GPU_LOG=1` (`NOLOG=1` not). The bench's three variants
run this build.

**Registry.** T-517 added; T-512 no longer waits on T-504/T-505/T-511/T-517 (T-504 -> T-514 -> T-513 ->
T-512 was a cycle). Next: T-513, Tier 87's review (Codex by direct invocation, the inspector as backup).
The session that ran rounds 349-354 died mid-build: a build started from a session must be detached
(`setsid nohup`), or it dies with the session.

## 2026-10-19 delta — T-515: frames made off the main thread, the express lane; T-516, T-510, T-511 (READ FIRST)

**What it is.** With `JIHAD_GPU_EXPRESS=1` (and the GPU path) each card's YAP commands are read on a
thread of the proxy's own (`render/browserserver/Yap/YapProxy.cpp`), and the daemon's frame
bookkeeping is under one frame lock (`render/goanna/JihadFrameLock.h` explains it) that the main
thread lets go of only in the engine's pump and in a frame's layer paint. An express thread
(`BrowserPageGoanna.cpp`, `expressStep`) composes the layer tree as it stands at the card's newest
scroll and zoom and publishes the frame itself: while the card moves it makes every frame (the main
lane paints layers and moves the anchor), and otherwise it fills the main thread's stalls. Engine
patch 0048 splits the frame's paint from its compose post and lets any thread post and poll jobs.
It is ON by default since T-510 (same day), with the GPU path: the three upstart jobs set
`JIHAD_GPU_COMPOSITOR=1 JIHAD_GPU_EXPRESS=1`; `JIHAD_GPU_COMPOSITOR=0` or `user_pref("jihad.gpu.enabled",
false)` in a variant's profile give the software path (the daemon reads them before the engine starts and
logs "rendering: ..."). The bench's /etc/event.d jobs were replaced in a remount window (/ back to ro).

**What it did (rounds 240-267, `docs/rounds/t502-2026-10-17/express-r240-267.txt`).** A zoom while the
page's script holds the main thread: Wikipedia after its load 10/10 within 160-225 ms (without the
lane: median 681 ms, max 1116, three zooms never framed); a page holding the main thread 600 ms in
every 700 (`render/goanna/test/jihad-script-hold.html`) within 45-91 ms (without: median 450). That
page pans at 26-32 fps (2.4-3.8). Desktop Wikipedia pans at 19-21 fps: the page's 2.2 s restyle now
runs under frames every ~45 ms, and the floor is the compositor thread's ~45 ms a Wikipedia frame
whichever lane asks (T-517). Card double taps 40-449 ms: the slow ones are GPU draws of the other
resolution's tiles after a zoom in (T-516). No regression with it off; clean daemon exit.

**Traps.** (1) Two locks: the frame lock (the main thread, the express thread, the inject threads)
and the want lock (the reader thread's scroll and zoom; never held while waiting). The reader
thread never waits for the frame lock: a proxy's teardown joins it (a returned buffer tries for 4 ms
and is left to the main loop). (2) With the lane on, the inject channel's `pan` and `zoom` go
through the card's own path on a thread (`zoom <z> <x> <y> [delay ms]`), so they arrive while the
main thread is busy; without it they are applied in the tick as before. The inject file itself is
read only when the main thread is free. (3) "Served" is by command, not by position: commands are
tagged in arrival order by the proxy and the main lane serves the card once its frame took up the
newest (the engine clamps and rounds positions; comparing them made the lane redraw every frame).
(4) A main-lane frame posted before an express publish is dropped at its poll; one at a zoom the
main loop has not taken up yet is held (300 ms at most). (5) `JIHAD_GPU_ZOOM_DUMP=<path>` frames are
3-4 MB each on a 40 MB `/tmp`: use `JIHAD_GPU_ZOOM_DUMP=log` for timelines, delete files at once.
(6) A scripted pan's screenshot is meaningless (the card's own scroll does not move); judge by the
dumps, `JIHAD_GPU_TIMELINE=1` and the paint pipeline lines.

**T-516 (same day, partial).** The double taps' slow first frames were not draws: the first readback
after a pause ran 100-390 ms and the CPU swizzle 20-122 ms (the clocks after two idle seconds and
the engine's other threads). The YAP reader now raises the clock hold on a scroll, zoom or smart-zoom
request, and the Compositor and JihadExpress threads run at nice -6: double taps over 250 ms went from
4-8 of 12 to 0-2 (median 158). Left: the GPU's ramp after a pause. A warm-up frame was tried and
made it worse (dropped). Engine 0050: the timeline logs every job, compose and read.

**T-510 done (same day).** The default as above; `tools/device/t502/default-check.sh <variant>` loads,
pans, pinches and closes Wikipedia through each card's self-test hook on its own upstart daemon: all
three pass. NB: the shipped jobs carry no `JIHAD_INJECT`; inject-driven rounds use the hand-started
daemons (`gpu-spike-start.sh`), as before.

**T-511 (same day, partial): WebGL.** On the GPU path `getContext("webgl")` gets a context on the
Adreno through EGL (engine 0051); on the software path it stays null. Every pbuffer context on the GPU
path is in one share group, so a canvas's texture is composited with no copy (the driver has no
EGLImage from a GL texture). The spinning cube (`render/goanna/test/jihad-webgl-cube.html`) renders
right; 8 card open/close cycles and a context lose/restore without a fault (the fault before: a
destroyed context left current; released first now). Card rates: 240 px cube 26.5-27 fps, 360 px
21.5-23, 480 px 18-20.5 (the page draws 21.5-25): the compositor job's ~45 ms for a 482-row change,
the same floor as Wikipedia's frames, carried by T-517. Engine 0052 reads a narrow change's bands as
one column (44 against 47 ms a job); an adapter that invalidates only the changed strip measured +12 %
(not kept: it needs a side channel for the rect). Rounds in `docs/rounds/t502-2026-10-17/webgl-r281-313.txt`.

**Traps found 2026-10-19.** (1) `/var` full: the adapter's paint log gate (`/var/palm/jihad/enyo/adapterlog`,
set by `adapter-install.sh` on 10-17) grew the log to 46.7 MB of /var's 62; the daemon's main thread then
sat in `log_wait_commit` after its first frame (no frames, cards that would not close, loads aborted
0x804b0002) and a day of WebGL teardown runs looked like engine faults. The script no longer sets the
gate; when a run turns strange, `df -h /var` and the D-state threads' `wchan` first. (2) The adapter
(PDK gcc 4.3.3) had not built since T-515 (`<mutex>`/`<atomic>` in `YapProxy.h`): pthread locks now; the
three adapters build, the bench's Enyo one is the new build. (3) On the bench `sensord` runs at 15-23 %
CPU and `atlas-sensord` at ~3 % all the time (sensord has 389 CPU minutes): not ours, and it is a core's
fifth during every measurement.

**T-517 (same day, investigated).** A Wikipedia pan frame with the sticky panels' column chunks takes
40-46 ms on the compositor thread, one without 18-27: the two pinned panels are see-through sticky layers,
composed again every frame in 3-4 chunks of the 256-row band surface, and every pass costs ~5 ms of CPU
whatever its area. Both cores are full during a pan (the daemon ~1.5 cores, WebAppMgr ~18 %, and sensord
~18 % beside the Atlas browser's `atlas-sensord`, all the time). Tried and reverted: the shift on a worker,
the whole path, one main-thread notification a frame. `pan-run.sh` takes `PAN_TOP=1` for the CPU split.
Notes in `docs/rounds/t502-2026-10-17/floor-r314-320.txt`.

**T-517 (later the same day, partial).** Two cuts kept. The frame rows' cache clean is skipped where
the segments are mapped write-through (they are; the clean was 4 ms a frame). Frame windows: a frame may
start further into its shared segment (`render/browserserver/Src/JihadFrameWindow.h`: a 64-byte trailer
at the segment's end, written by the daemon before each publish, read by the adapter's
`BrowserOffscreen::rasterBuffer()`; only an adapter that marked the segment it made gets non-zero windows),
so a scrolled slot's frame is its window moved, not 3.7 MB of rows moved (engine 0053). Both lanes now keep
every slot's stale rows (the express lane used to drop them on each publish), and the express lane builds
on its own slot's frame when that measures faster. Long test page 30.5-36.4 fps (median gap 29 -> 26 ms);
Wikipedia still 19-21. **The bench's three adapters are the window-aware build** (installed by hand from
`build/webos-oe/adapter-deps/build-pdk/<v>/`); a package built before this commit would carry old ones and
the daemon would keep windows at 0 (correct, just slower).

**Review and T-504 (later the same day).** An inspector review of the day's work found six real problems
(the express lane's own-slot base racing unpolled main-lane jobs, the kept rects' copy, older bases with
sticky layers, failed jobs' records, a recentring before a failed post, WebGL after a GPU give-up); all
fixed (`context/impl/impl-review-findings-gpu.md`, engine 0054). Scripted double taps: 2 of 18 first
frames over 250 ms (286, 367), with the second core unplugged after a pause; the scripted tap skips the
touch path's governor ramp, so a finger's tap goes to the finger round. T-504's own token budget (the
plugin's 45k default) is spent: raise it in `.cavekit/token-ledger.json` to continue it. Failed approaches
of the day: `context/impl/dead-ends.md`.

**T-517 (evening).** Engine 0055 composes a band frame's regions (its bands and the sticky columns'
chunks) in one composite instead of one each, and 0056 skips tiles that miss the clip before locking them:
chunked Wikipedia frames compose in 10.6 ms where they took 22.5. The 10 s scripted pan runs 23.4-23.9 fps
(20.0-21.7 before); the remaining long gaps are the page's own work (tile uploads queued ahead of the
express frame on the compositor thread, its script on the other core). The README now has a "Where it
stands" section generated by `tools/readme-progress.py` from the kits: run it after a criterion is met.
T-504 is marked blocked in the registry (`.cavekit/task-status.json`) on the finger round.

**Next.** T-517: Wikipedia's sticky columns. A rule that kept see-through sticky columns once proven still
was tried and reverted (round 333: the contents panel's highlight follows the reading position, so it does
change during a pan); what is left is fewer passes (one tree traversal for all of a frame's regions). Then T-512 (fit to
keep), T-513 (review). Knobs in `tools/device/t502/README.md` (the T-515, T-516, T-511 and T-517 paragraphs).

## 2026-10-18 (night) delta — T-385…T-387 done, T-504 (zoom) mostly done (READ FIRST)

**Engine-update readiness (T-385…T-387) done** and reviewed (the inspector, Tier 74: APPROVE, the
four P2s and the cheap P3s fixed, `context/impl/impl-review-findings-6.md`). The desktop engine
builds on RB_20261006 again (patch 0043); desktop tests `personas` 7/7, `media` 18/18, `prefsui`
38/38.

**T-504, zoom (rounds 162-186), the owner's "areas turn grey and zoom rendering lags":**
- *The zoom hold:* on a zoom only the compositor's world transform and scroll change; the
  displayport and the engine's anchor follow once a frame at the new zoom is out (or 800 ms). On a
  settled page the first frame at a new zoom now comes 52-217 ms after the command (was 1.2-1.75 s).
- *A grey strip, zoomed in:* the pan's settle moved the engine to the card's x, which a page whose
  scroll port does not scroll sideways cannot reach (desktop Wikipedia at 1.23: x 245 CSS px), and
  published frames at x 0 under a card at x 302. The compositor keeps the scroll the engine cannot
  reach now.
- *Tile uploads (engine 0044):* the "upload waits behind the GPU" of T-502 was wrong. On the Adreno
  220 the **first write into a texture after its first draw** costs ~18 ms per 256x256 (proportional
  to the size: 75 ms at 512, 285 at 1024), any format, once per texture; later writes cost ~1 ms,
  under a queued draw too; a regenerated name pays again; the conversion survives a re-specification
  at another size; a clear of the texture through a framebuffer triggers it without a wait
  (`tools/device/gpu-bench.c` sections 11-16, `BENCH_ONLY=<n>`). New tile textures are converted at
  1x1 (1-2 ms) and textures are pooled (`JIHAD_GPU_TEX_POOL`, 48). Wikipedia: 55-59 slow re-uploads
  a zoom run (24-37 ms average) down to one. The pans gained too: desktop Wikipedia at its fit zoom
  19-25 fps (T-503 left it at 16.4-18.5).
- *Sharp zoomed text:* above a zoom of 1.1 the pres shell's resolution follows the zoom (no
  scale-to: layout adds a post-scale, the geometry is unchanged), so tiles land one to one on the
  card; below 1.1 the 1x paint stays (a fit zoom's resolution paints fewer pixels but resamples
  every image and glyph on the CPU: the Wikipedia pan lost 3-5 fps). `JIHAD_GPU_NO_RES=1`.
- *DEAA (engine 0045):* Gecko's edge antialiasing is on for any non-integer transform, a scale too;
  its shader variants compile on first use, ~150 ms each on this GPU, and the first frame of a zoom
  compiled two. No DEAA for axis-aligned scales on the GPU path (`JIHAD_GPU_DEAA=1` restores it).
- *Tools:* the Enyo test hook's `t<x>,<y>` is a double tap (the adapter's smartZoom);
  `JIHAD_GPU_ZOOM_DUMP=<path>` keeps the frame the card shows after each zoom; `JIHAD_GPU_PHASES`
  logs slow composites and draws.

**Open on T-504 (with T-505):** while the page's own script holds the main thread (desktop Wikipedia
runs its modules for ~10 s after the load event) the daemon cannot read the zoom command at all:
the first frame then takes 0.8-1.7 s, and pans stall the same way. The fix is frames made off the
main thread (the compositor thread composes with the card's scroll and zoom and publishes itself);
that is T-505's work, and it closes T-504's criterion.

**T-505 (rounds 187-201):** the per-page table (the GPU path ahead everywhere: the test page 30-35
fps against 2.7-3.2, sticky-mix 17-19 against 2.4-3.1, desktop Wikipedia 19-26 against 2.7-2.9,
Hacker News 31-37 against 6.4-10.4). The 56 ms+ gaps are the page's own restyle on the first scroll
(Wikipedia's sticky header, 955 ms), the paints of the displayport moves (58-121 ms) and short page
events; the compositor itself floors at ~30 ms a frame on Wikipedia (one composite per band and per
sticky column chunk, the row shift, the read). **Overscan** (engine 0046): the GPU frame carries 0.15
of the card's height above and below the view, so a pan or a busy main thread shows the page past
the view's edges, not grey; verify is clean on four pages; it costs ~10% of the rate. The frame is
capped at 1400 rows (the compositor's first pbuffer: a taller frame read its top rows from the
bottom ones, flipped). Wikipedia at 24 fps needs **frames made off the main thread** (T-515, new):
an IPC thread reads the card's scroll and zoom, the compositor composes and the frame is published
while the main thread runs the page's script or a paint (the YAP proxy's sends then need a lock,
the job state too, and the adapter's buffer returns must reach that thread).

Traps found: the card's flick step (`f`) does not move a page (only a finger pans; the injected
`pan` does); the device's `/tmp` filled with stale `.raw` dumps from earlier rounds and every
`dev-sh.sh` then failed with "No space left on device" (remove them with `novacom run
file:///bin/rm -- -f <each file>`; a `-c` string is split by novacom); a zoom injected through
`inject.cmd` is not seen by the card (its frames are scaled to the card's own zoom).

## 2026-10-18 (evening) delta — the GPU path under Cavekit: Tier 87, T-503 done (READ FIRST)

**The owner:** after a finger test on the GPU path (*"areas turn grey and zoom rendering of page
content lags behind actual page zoom state"*; it ran on a hand-started diagnostic daemon while a
scripted pan was going, see the memory `owner-tests-clash-with-pan-runs`), *"continue using cavekit
3.1 to finish the implementation"*. The GPU work is now a kit (`context/kits/cavekit-gpu-rendering.md`,
R1-R12), Tier 87 of the build site (T-502…T-514) and the registry (`.cavekit/task-status.json`:
Tier 87 added; T-363 closed because the owner moved Codex's owed reviews to the inspector on
2026-10-13; T-366/369/370 closed as the site records; the tabs groundwork T-347…T-353 set
`blocked` by the owner's 2026-10-06 word). Order of the loop: T-385…T-387 (engine-update
readiness), then Tier 87.

**T-503 done (rounds 138-150):** fixed and sticky content at minimum cost, and frames that verify.
- Opaque fixed/stuck layers (the layer or its opaque children cover every pixel it covers) keep
  their pixels from the base frame, per covered rect; only the rows the shift uncovers beside them
  are read. A sliver under 32 rows and every non-opaque one are read as their columns, cut into
  chunks packed side by side on the band surface. `JIHAD_GPU_NO_KEEP=1`, `JIHAD_GPU_NO_FIXED_COLS=1`.
- The draw culling never culled: a quad the clip leaves nothing of became a 2x2 rect at the origin
  (60 draws per band pass on Wikipedia). `JIHAD_GPU_NO_CULL=1`.
- A sticky layer the engine already laid out stuck (an anchor move zeroes the async offset) counts
  as stuck: its sticky ranges are probed with a step both ways (a stuck sidebar slid with the
  content for a frame after every anchor move).
- The root composition on the GPU path covers what the card shows (a page laid out wider than its
  window, Hacker News at 0.955: the card shows 804x986 CSS px of a 764x942 scroll port, and the
  bottom 42 rows and right 38 columns were clipped blank, then carried up by every pan), and the
  page gets a displayport of what the card shows from the start and at every zoom (the pan slack
  only from the first pan).
- `JIHAD_GPU_VERIFY=1` is trustworthy now: its whole composite changes nothing the next frame reads
  (it consumed anchor moves' changes and the next frames kept stale rows), it skips frames made at
  another zoom, and it reports rows **structurally wrong** (16-row blocks that sit better at another
  row offset or differ heavily at every offset) apart from sub-pixel resampling (a fractional
  scroll resamples sharp text by a few levels; a tile seam by one pixel). 0 structurally wrong rows
  on `jihad-long-static.html`, the new `jihad-sticky-mix.html` (opaque header and footer, a
  transparent sticky sidebar over stripes), desktop Wikipedia and Hacker News.
- `JIHAD_GPU_PHASES=1` times a composite's phases; `JIHAD_GPU_BAND_ROWS=<n>` sizes the band surface;
  `tools/device/gpu-bench.c` section 10 (column reads cost by the pixel).

| Page (scripted pan, `pan-run.sh`) | GPU path | Software path |
| --- | --- | --- |
| `jihad-long-static.html` | 27-34 fps | — |
| `jihad-sticky-mix.html` | 15-17.5 fps | 0.9-3.1 fps |
| desktop en.wikipedia.org (`PAN_DELAY=12`) | 16.4-18.5 fps (was 13-14) | 9-12.4 fps |
| news.ycombinator.com | 34-37.5 fps | — |
| `jihad-anim-css.html` (no pan) | 24-32 fps | — |

**Next (the loop's order):** T-385…T-387, then T-504 (zoom: the owner's finger test; a zoom-in's
first frame took 1.2 s and later ones 1.7 s, each 256x256 tile upload 12-63 ms behind the GPU's
queue), T-505 (Wikipedia to 24 fps), T-506…T-514.

## 2026-10-17 delta — the rendering pick: 2 + 4, a one-week spike first (READ FIRST)

**End of session 2026-10-17 (rounds 11-86), the state to pick up:** the compositor path draws
correct frames on the card and runs the animation page at **21-27 fps** (the chart's 24 fps row,
the GPU's floor for a four-layer composite plus a readback) and the scroll page at **12-17 fps**
(the chart's row not reached: the daemon scrolls the engine per step, so every frame repaints and
re-uploads content; the designed remedy is a compositor-side scroll inside the painted
displayport). The whole account, the measured table, what is in and what was tried and dropped:
`docs/RENDERING-OPTIONS.md` "T-502, the spike" (rewritten; the round 6-10 frame rates further
down this file were measured on black frames and are superseded). The device scripts:
`tools/device/t502/`. Traps: `docs/RENDERING-OPTIONS.md` (same section) and the memory
`gpu-wedge-needs-a-reboot`.

**Done on 2026-10-18 morning:** the engine's temporary commit is folded into patches 0040 (the
compositor) and 0041 (the Adreno 220's GL), the diagnostics-only files restored; the patch queue
reproduces the pin (`e0c04228`), `check-engine-pins.sh` says all agree; the device's Enyo card runs
the bundle built from that tree (`116788fa`: animation page 21-26 fps, scroll page 13-15); the
branch was fast-forwarded into `main` (the only permanent branch). The owner pushes `main` and
force-pushes the engine fork's `jihad/uxp-RB_20261006` (its history was rewritten by the fold).

**2026-10-18, later (corrected):** the compositor-side scroll is in (engine patch 0042 with the
two-band reads, the band-sized target and the displayport/metadata/surface fixes;
`gpuScrollTo` in the daemon with an anchor; `JIHAD_GPU_ENGINE_SCROLL` restores the per-step
engine scroll). The 17-25 fps pans reported earlier that day were frames whose content moved
only at engine anchor moves; `docs/RENDERING-OPTIONS.md` "T-502" has the corrected account and
the three causes. Verify a pan ONLY with `tools/device/t502/pan-run.sh` (mid-pan frame dumps)
and `JIHAD_GPU_VERIFY=1`; never with a screenshot (the adapter's view does not move in a
scripted pan). The numbers after the surface fix (rounds 95-100, bundle `574ff024`+glFinish): band target
21-25 fps, whole reads 19 fps, header still and at rows 0..44, the compositor's whole frames at a
pinned scroll correct (`verify2b-*.jpg`).

**Rounds 99-112 (2026-10-18, later): the white rows found and the pan made fast.** The "one
composite in five white below row 484" was the Adreno 220 driver binning an FBO render by the
EGL SURFACE's size: the frame (942 rows) composed into an FBO while the 1100x1400 pbuffer was
current lost its bottom 1400-942 = 458 GL rows in some composites (every quad drawn, raw scissor
and viewport correct, `glFinish` and a second read no help; a magenta clear proved those rows were
never rasterized). The context's pbuffer is now the frame's size (`JihadUsePBufferOfSize`), and the
rule is: every render target and viewport the same size as the current surface. Scroll-only
frames compose their bands stacked on their own 768x256 pbuffer and FBO (`JihadBeginBandPass`;
the switch INTO that surface costs 11-13 ms, so it stays current between band frames and a whole
composite switches back), the 2.9 MB row shift runs while the GPU works, the compositor wakes the
daemon's loop through a pipe the moment a job finishes (`jihad_offscreen_set_done_fd`), and the
displayport is set from a page's first pan only (a still or animated page paid for 3.5 viewports
of painting). The compositor-side scroll is engaged by a card-driven pan only and settles 300 ms
after it (the engine scrolled to the card's position, the async scroll off); a scroll the page
makes itself is followed as before. Also fixed: two reads of a job after its hand-off (a
use-after-free race the wake pipe made frequent), and round 91's "a tree change makes the other
slots stale whole" (an animated page read whole frames every frame).

Measured on the bench (CE 3.1.0), frames verified by the dumps and by eye:

| Page | Frame rate | Note |
| --- | --- | --- |
| `jihad-long-static.html`, scripted pan 0 → 3000 card px in 10 s | **27-32 fps** | frame gaps mostly 24-31 ms; header still; no white or repeated rows |
| `jihad-anim-css.html` | **26-31 fps** | the diff first, then only the changed rows composed on the band surface (round 119) |
| `jihad-scroll-js.html` (the page scrolls itself) | 13.5-17.4 fps | the shift from the diff, the displayport from its first scroll, small steps on the band surface; the card lags the page's scroll (pre-existing) |
| news.ycombinator.com (1249 CSS px tall: the scripted pan overshoots its end; the real card clamps) | 36-37 fps | frames right up to the page's end |
| www.bbc.com/news, github.com | 0.2-2.4 fps, and 0.1-1.7 on the software path | the page itself (script, layout) holds the main thread on this CPU; not the compositor |
| **en.m.wikipedia.org/wiki/HP_TouchPad** (redirects to the desktop site), the same pan after 12 s of loading | **13-14 fps** (software path: 9-12.4) | correct only since round 132-134 (before, the right third and the bottom were never painted and a sticky header doubled); stuck sticky sidebars are ~540 fixed rows re-read every step |

Rounds 129-134 (the real page, correctness): on a page laid out wider than the card (the desktop
Wikipedia at a fit zoom of 0.69: a 1116x1374 CSS px scroll port) the root scroll frame clipped to
the COMPOSITION size, the engine window (764x942): the GPU path never showed the right third or
the bottom. The root's composition is its scroll port on the GPU path now
(`CalculateCompositionSizeForFrame`); the displayport base is set to the scroll port every time and
its margins cover what the card shows plus the anchor slack; the fixed rows read again are widened
by the shift (the base frame's fixed pixels land just above them on a scroll down: a sticky
header showed twice); a second job builds on the job in flight (exact while scrolling, round 130).
The dump counter restarts with a scripted pan, so `pan-run.sh`'s dumps are mid-pan.

Rounds 126-128 (a real page): the displayport is 0.5 heights up and down and none sideways unless
zoomed in (`JIHAD_GPU_DP_Y`, `JIHAD_GPU_DP_X`); the 1.25-height one painted ~95 tiles on an
image-heavy page at a fit zoom of 0.69 and every tile upload waits behind the GPU on this chip
(one composite 300 ms, a job 3 s). The anchor is 0.25 heights. Only sticky layers the compositor
holds in place count as fixed rows, and band frames recompute the fixed rows at their end. **Test
every GPU change on a real page against `NOGPU=1` on the same pan** (`PAN_DELAY=12`).

Rounds 118-119: a page that scrolls itself gets the displayport too; a frame whose tree changed
takes the layer diff first, without a render (`JihadDiffNow`: the composite's own steps up to the
diff, the stored tree refreshed), and when the changed rows, the asked bands, the entering band and
the fixed rows fit 256 rows it is composed on the band surface like a scroll-only frame. Also
fixed: the round-115 shift was cleared before the bridge could read it (the daemon's own estimate
had been carrying it). Open: an engine anchor move during a pan still diffs as every row changed.

Rounds 115-117: the layer-tree diff treats the root-content layer's pure vertical translation
as a scroll (`JihadDiffScrollBegin`/`JihadDiffScrollShift`, LayerTreeInvalidation): the engine
shifts the kept rows by it and reports the frame's position back, so a page's own scroll reads
the entering band, not the frame. The diff region is now scaled by the world transform (it was
in the root layer's CSS px: on a fit-zoomed page an animation's changed rows were composed and
read at the wrong rows). The two-deep queue reads the composed job's changed rows (it lost them
before) and is used only when nothing scrolls.

Round 113 builds each new frame from the NEWEST finished slot (copied with the scroll since it,
only the entering band read; the fixed rows only when the scroll moved), unless the slot's own frame
is at the same scroll with little stale (an animated page). Measure a still or animated page with
`tools/device/t502/pan-run.sh <name> <url> "<words>" none` (12 s, no inject).


**Left, in order:** (1) the owner's finger test of a real pan and flick (the entry is in
`docs/FINGER-TESTS.md`); (2) the pan's remaining long gaps (56 ms+, 2-8 per 2 s window): not the
anchor moves any more (round 124: the painted region reaches the compositor as the region, not
its bounds, and changed regions are clipped to the frame before their bounds, so an anchor move is
a 46-72-row band frame) and not the anchor size (0.15/0.3/0.6 heights alike, round 125); one tick
showed a 101 ms gap between ticks with no pump or paint, i.e. another main-loop source: trace the
loop uncapped (the tick log stops at 120); (3) fixed rows as two intervals (a page with a fixed
header AND a fixed footer reads the whole frame on every pan step); (3) a fourth shared buffer for the
two-deep frame queue; (4) a damage rectangle in the frame header so the adapter invalidates and
LunaSysMgr uploads only the band; (5) option 2 (WebGL through EGL); (6) prune the `[jihad-gpu]`
diagnostics that remain in the engine and the daemon (bounded, cheap; the verify mode and the
dumps stay, they are the test). The device: the Enyo card carries the probing adapter (stock as
`BrowserAdapterImpl.so.orig`); Mochi and Mojo untouched; host servers 8077/8078 still running.


**The owner, this morning:** the rendering report (the Claude doc "Jihad rendering options: speed
comparison", https://claude.ai/code/artifact/6436a954-170a-48b2-8b35-e87dc4b3fbf5; the same tables
in `docs/RENDERING-OPTIONS.md`) was cut down step by step: dominated combinations out, 6 (CE-only
LunaSysMgr change) and 2-without-4 (11 fps WebGL) advised against, rows under 24 fps scroll out,
rows without WebGL out; a Flash games column (Flash's own 27 / 22 fps bounds every row; the
movie-sized GPU readback and upload were measured for it: `tools/device/gpu-bench.c`, 4.9–6.3 /
1.9–2.3 ms and 1.8 / 0.55 ms), a webOS column (every survivor runs on 3.0.5 and CE 3.1.0), colour
chips, a compare-and-contrast of the last two. Then the owner's answers to the choosing questions:
video sometimes, 24 fps video acceptable, styled video matters (fades, rounded corners, video under
a modal: the overlay cannot do these), no date, spike first. **The pick: 2 + 4** (GPU compositor
with readback, then WebGL through EGL). 5 is held back as a full-screen-only overlay if 24 fps
full-screen displeases by eye.

**T-502, the spike (week 1):** the OpenGL compositor up in the headless daemon on the device, one
real frame of a page read back into the YAP buffer and shown on the card, timed against the 42 ms
model. Everything it needs is upstream code; the entry points, all verified in `third_party/uxp`:
- OMTC on: drop `JIHAD_DISABLE_OMTC=1` from `packaging/event.d/{jihad,jihad-mochi,jihad-mojo}`
  (the override in `gfxPlatform::UsesOffMainThreadCompositing`, patch 0003, then does nothing).
- The widget: `PuppetWidget::GetLayerManager` (patch 0005, `widget/PuppetWidget.cpp:635`) takes the
  BasicLayerManager branch under `JihadOffscreen()`; the spike adds a branch that calls
  `nsBaseWidget::CreateCompositor(w, h)` (`widget/nsBaseWidget.cpp:1292`, in-process through
  `GPUProcessManager::CreateTopLevelCompositor`, a `ClientLayerManager`).
- Acceleration: `AccelerateLayersByDefault()` is false in this build (`gfx/thebes/gfxPlatform.cpp:2126`,
  no `MOZ_GL_PROVIDER`); `layers.acceleration.force-enabled` or `--with-gl-provider=EGL`; and
  `gfxPlatformHeadless` must list `LAYERS_OPENGL` among its compositor backends (check
  `GetAcceleratedCompositorBackends`). The headless `GfxInfo` answers UNKNOWN, blocks nothing.
- The GL context: `CompositorOGL::CreateContext` (`gfx/layers/opengl/CompositorOGL.cpp:106`) with
  `MOZ_LAYERS_PREFER_OFFSCREEN=1` calls `GLContextProvider::CreateOffscreen` = an EGL pbuffer
  through `GLContextProviderEGL` (the headless build's default provider, `gfx/gl/GLContextProvider.h`;
  `GLLibraryEGL` loads `libEGL.so` by name, the vendor library `gpu-bench` already drove).
- The readback: `CompositorOGL::EndFrame` copies to `mTarget` when one is set (`CopyToTarget`, the
  measured `glReadPixels`); `CompositorBridgeParent::ForceComposeToTarget(DrawTarget*)`
  (`gfx/layers/ipc/CompositorBridgeParent.cpp:1267`) is the entry; from the main thread the upstream
  road is `ClientLayerManager::BeginTransactionWithTarget` → `MakeSnapshotIfRequired` →
  `SendMakeSnapshot` (sync) → `RecvMakeSnapshot` → `ForceComposeToTarget` into a shmem surface the
  client copies to the target: i.e. a `jihad_offscreen_render_region` that paints with a target
  instead of `RenderDocument`.
- Measure: the daemon's existing paint timing lines, per frame, on the device; compare with 42 ms
  (composite 12.9 + readback 12.3 + copy 5.1 + scale 8.2 + Luna 3.8).
What the pick does to the 39 engine patches (0020 and 0035 no-ops, 0003 and 0005 half, 0006 and
0021 change, the rest untouched): `docs/RENDERING-OPTIONS.md`, "The pick".

**T-502 RESULT (the same day, five rounds):** the compositor runs on the Adreno 220 (EGL pbuffer,
`CompositorOGL`, patch 0040 behind `JIHAD_GPU_COMPOSITOR`), composites four layers in 1–5 ms and
animates a CSS transform without main-thread paints; the frame on the device is 54–96 ms against
the 42 ms model because the readback is clock-bound (22–60 ms in the daemon, 12–21 in the bench),
the snapshot road adds 12–18 ms and the swizzle 7–16. THE TRAPS: (1) the bundle's goanna.js
carries `layers.offmainthreadcomposition.force-disabled=true` (the env now wins over it); (2) a
child PuppetWidget's Destroy() tore down the SHARED ClientLayerManager (crash in
BeginTransactionWithTarget; the child only drops its reference now); (3) a glReadPixels from a
TEXTURE-backed FBO costs 370–640 ms on this driver — the stock offscreen GLScreenBuffer is one —
so the spike draws into a plain pbuffer context (no screen buffer; a renderbuffer FBO reads even
faster, 12 ms); (4) `CopyToTarget` flips unconditionally and an offscreen context has no view
flip, so the frame was upside down: the direct read copies row 0 to row 0; (5) the content upload
takes the tiled `glTexSubImage2D` path (180–240 ms a change) — must become whole-texture; (6) the
compositor animates without dirtying the widget, so the daemon needs the compositor's own
"composite due" signal (`JIHAD_GPU_FORCE_FPS` stands in). Numbers, table and verdict:
`docs/RENDERING-OPTIONS.md` "T-502, the spike"; logs and screenshots `docs/rounds/t502-2026-10-17/`.
**Round 6 (the owner said "continue"):** the read on the compositor thread straight into the
YAP buffer (`CompositorBridgeParent::JihadComposeAndRead`, a task posted to the compositor loop,
the main thread waits on a Monitor), a renderbuffer FBO as the window target, PULL MODE
(`CompositorVsyncScheduler::ScheduleComposition` only counts under the env; the daemon pulls a
frame when `jihad_offscreen_compositor_seq` moves — an animation keeps asking after each
composite), and the clock-floor leak (a daemon that dies holding the floor left scaling_min_freq
at 1188000; the probe now takes cpuinfo_min_freq when it finds the floor at the top). Measured:
compose 1.4–4.6 ms, read 7–17 ms, **17–24 fps on the animation page** (`spike-run6-*`).
**Rounds 7–10 (the owner: the chart's numbers are the floor, keep going):** patch 0041 (the Adreno
220 takes whole-texture uploads: `GLRenderer::AdrenoTM220`, `CanUploadSubTextures` false), the
read forces alpha and the daemon samples the nonblank count; 20–31 fps on the animation page. The
compositor path now scrolls through the ENGINE at every zoom (`setZoomAndScroll` /
`setScrollPosition` GPU branches, no render pan) meant to run inside a displayport of a viewport up and
down (`SetGpuViewport`) — found on 2026-10-18 to have failed on every round (`rv 0x80004005`), so
the engine painted the viewport only; the 21–24 fps on `jihad-scroll-js.html` were per-step engine
scrolls with viewport-sized paints. THE TRAP: `nsIDOMWindowUtils::setResolutionAndScaleTo` and
`setScrollPositionClampingScrollPortSize` each black the whole frame on this path (bisected with
`JIHAD_GPU_NO_RESOLUTION` / `JIHAD_GPU_NO_CLAMP`; the displayport was in truth never set, see
2026-10-18; the resolution route is untested since the y-flip and surface fixes), so the zoom is a
WORLD TRANSFORM on the compositor's tree (`jihad_offscreen_set_view(widget, scale, offX, offY)` →
`LayerManagerComposite::JihadSetWorldTransform`, applied in `ComputeEffectiveTransforms`). The
residual visual offset (a pinch-in pan past the layout viewport) is passed as 0 until wired; the
33 ms frame-gap floor seen in the pipeline stats is the adapter's ack cadence (one buffer in
flight), the next thing to look at. The first content frame costs 125–131 ms once (shader
programs linking), not per change as first written.
**Next:** the world-transform zoom verified on the device (the colours page at the card's 0.7837),
the residual offset for pinch-in, the adapter cadence / a second buffer in flight, the GPU clock
(`/sys/devices/platform/kgsl/msm_kgsl/kgsl-3d0/io_fraction`), the daemon's own per-frame work (T-499's layout viewport and the
fit zoom today crop the frame), the plugin and video layers through the ImageBridge; then 2.

**Carried over, unchanged:** daemon 18 (the hold's release fix) built, NOT deployed; FFmpeg libs on
Mochi only; T-499's paint path restoring the card size; the placeholders in the evening delta below.
**Device:** CE 3.1.0, the three daemons as the evening delta left them; `gpu-bench` ran twice more
from `/tmp` and was removed. Host servers on 8077/8078 may still be running.

---

## 2026-10-16 (evening) delta — the README's caveats worked: the stall, H.264, the viewport (READ FIRST)

**The owner:** "fix the stall"; then "move all caveats in the readme into a dedicated caveats section
at the bottom. also change the language to be less corporate advertisement like while still being
2011 era appropriate" (done, `4a76dbae`); then "work to address all of the caveats in the README.md
which can reasonably be classified as solvable problems". The ledger (`docs/MODERN-WEB.md`) has
T-499 (the viewport, built), T-500 (the stall) and T-501 (H.264/AAC) with the numbers.

**T-500, the stall:** the daemon has a stall sampler (`$JIHAD_STALL_SAMPLER=<ms>`,
`GoannaRenderPage.cpp`; resolve with `tools/host/stall-resolve.py` against the unstripped libxul in
the obj dir — addr2line over ten thousand addresses takes ~10 min on the host). 33 stalls resolved:
the pages' own JavaScript (JIT code + the runtime) two thirds, compile (baseline, Ion, regular
expressions) and GC/CC the rest; two 5-s stalls are cycle collections. The clock: Palm's
`ondemandtcl` governor (up_threshold 95, sampling 200 ms, max_tickle_window 3 s) kept the CPU at
192–384 MHz through a page load. **The clock hold** (`JihadBrowserServer.cpp` tick loop, daemon 16/17,
pref `jihad.cpu.hold`): the frequency floor (`scaling_min_freq`, both cores; cpu1 is hot-plugged)
goes to the top while the engine has work, back after 2 s of idle ticks. **THE TRAP OF THE DAY** (a
reboot): writing `scaling_governor` wedged the kernel's cpufreq lock — every cpufreq read and
every `luna-send` hung, `reboot` hung, only `novacom run file://sbin/reboot -- -f` got out; memory
`cpufreq-governor-switch-wedges-the-touchpad`. A floor write is safe (tested with capped reads).
Status: DONE (the build site's T-500 row).

**T-501, H.264/AAC:** `build/webos-oe/fetch-ffmpeg.sh` (host, sha256 pinned) then
`in-container.sh --arm build/webos-oe/build-ffmpeg-arm.sh` → `out-arm/ffmpeg-arm/lib/libavcodec.so.58`
+ `libavutil.so.56` (FFmpeg 4.4.5, H.264/AAC/MP3 decoders and parsers only, LGPL v2.1+, linked
against the toolchain's own sysroot — the Debian one has no crt1.o). The bundle ships them when
built; NOTICE and `licenses/runtime/ffmpeg-COPYING.LGPLv2.1`. Patents on H.264/AAC: the owner's
call, noted in NOTICE. Status: DONE; on 2026-10-19 a device updated only by `push-engine-update.sh` had lost the libraries (every MP4 refused) and the push now carries them: H.264, AAC and MP3 play to the end again.

**T-499, the viewport:** `GoannaRenderPage::SetLayoutSize` + the once-per-page rule in
`emitGeometry` (content wider than the card by 8 px, ≤ 1100 px, no meta viewport; pref
`jihad.viewport.followOverflow`); reset on navigation and on `setWindowSize`. Status: PARTIAL, open: the engine window resizes but the page still reads innerWidth 768 (the paint path restores the card's size).

**Not solvable from here (the README's Caveats say so):** the device scope; the system's own TLS;
WebGL (no GPU driver); Flash's availability; `palm-install`; Akamai's and Reddit's gates;
GitHub's empty parts — its page uses an import map (120 module preloads under it), which the
engine lacks, and GitHub's script policy allows only its asset host, so an import-map shim (which
loads modules from blob URLs) cannot run there: engine work. Mastodon's timeline: not looked at
again (needs a console-on visit). The double-tap/pinch sharpness: PICKUP's 2026-10 note stands
(cause not found).

**Device state (2026-10-16 evening):** superseded — the state the device was left in is in the newest delta at the top of this file.

---

## 2026-10-16 (afternoon) delta — the harness, the second signature, YouTube's mobile site, the web-compat shims (READ FIRST)

**The owner:** "continue" (the open items of the morning), then "fix the regular duckduckgo, and
speed up youtube". Everything below is in `docs/MODERN-WEB.md` T-496…T-498 with the numbers and
shots (`docs/rounds/t496-2026-10-16/`).

**T-496 — the identity read on the wire.** `render/goanna/test/jihad-identity-server.py` (host,
port 8078) fakes `cf-mitigated: challenge` and Startpage's `/sp/captcha-block` redirect, logs every
request's User-Agent header and takes each page's `navigator.userAgent` back. On Enyo: the no-loop
branch held (two loads one second apart, the second challenge shown; a new card made one load);
a learned site's top document, same-site frame, image, script, XHR AND a third-party frame
(httpbin.org) all carried the current identity, script agreeing. `_challengeOf` in
`components/jihadUserAgent.js` now has a second signature — a top-level 3xx to `/sp/captcha-block`
— measured on the harness and on the real Startpage: home renders; the search then meets Anubis's
proof of work, which finished in ~4 minutes and rendered the results (a cookie keeps the pass).
**eBay and old Reddit are not the identity's**: curl from the host gets the same Akamai 403 /
login redirect with either token (rows 9 and 11).

**T-497 — YouTube sped up.** Measured: the desktop watch page is 13.7 MB of script decompressed
(3.6 MB on the wire), the mobile site 3.0 MB; on the device the desktop page stalls the main
thread for 24 s and is still grey skeletons after a minute (274 MB), the mobile site's worst stall
is 5 s (162 MB) and its home feed renders in 18 s. So `jihad.ua.sites` (platform prefs) gives
youtube.com a **mobile Firefox identity**, applied by the identity component to the header AND
`navigator.userAgent` (frames and subresources too); the daemon's youtube.com row is OUT of
`EngineHost.cpp` (daemon 14). Settings → General → "Sites with a set identity" says so. The tap
on the mobile player is a finger test.

**T-498 — the web compatibility shims.** `render/goanna/components/jihadWebCompat.js` (contract
`@riverstonerelay.net/jihad/web-compat;1`, classID `{5a1c7e2d-…}`, manifest
`components/jihad-web-compat.manifest`, in REQUIRED, created at daemon start): at
`document-element-inserted` a sandbox with the page's principal and window defines on the page's
own prototypes what the engine lacks — `CSSStyleSheet.prototype.replace` (Etsy's 47 TypeErrors:
Lit tests `replace`, the engine has only `replaceSync`), `reportError`, `Intl.ListFormat`,
`Element.checkVisibility`, `AbortSignal.any`, `URLSearchParams.size`, `Array.fromAsync`, `inert`,
and the popover attribute with its methods and events — plus ONE agent sheet for the two
attributes' UA rules. The regular DuckDuckGo page already renders its results (zero script
errors, 39–42 s, a 13 s stall); the popover gap is what made its menu stand open. Prefs
`jihad.compat.enabled` (on) and `jihad.compat.trace` (off): the trace mode wraps the engine calls
that can throw an XPCOM result to a page and logs which one threw, with the page's own stack —
the bridge sees such throws only as "NS_ERROR_NOT_INITIALIZED: " at column 0 (the engine's
Exception object has no column; the daemon's console line now carries `source:line:column`
anyway, since daemon 12). Engine facts checked in `third_party/uxp` (what it has and lacks) are in
the ledger's T-498. The API probe page `render/goanna/test/jihad-apis.html` has a second list
(169 probes; it posts its full list to the harness server). Three trace rounds: the shims'
test page 16/16, Etsy's errors gone, Bluesky's NetworkErrors are the blocker's (telemetry
hosts). TWO TRAPS in the component: (1) with `sandboxPrototype: win`, a method taken from `window`
inside the sandbox comes bound to the prototype proxy and refuses the page's window as receiver
("'matchMedia' called on an object that does not implement interface Window") — the shims now
take the page's own window (`win.wrappedJSObject`) as an argument and the sandbox has NO
prototype (the probe keeps one, for bare names); (2) a wrapper of a window function must give
`this` back when the page called it bare. Both fixed in the final component (strict sources; the page's
iterator prototype through the page's `Array`); `docs/rounds/t496-2026-10-16/` has the three
trace logs, the harness server's log, the probe list and the shots.

**T-499 — found, OPEN:** DuckDuckGo's menu panel stands open because the page is 1000 px wide,
the engine's viewport is the 768 window, and the card fit-zooms the whole width: what a page
parks just past `innerWidth` is on screen. The ledger's T-499 has the design (an offscreen engine
window as wide as the overflow); the daemon's zoom/rotation history makes it a task of its own.

**THE TRAP of the day:** `build/webos-oe/build-daemon-arm.sh` runs with `set -o pipefail`, and
its export check used `grep -q`, which leaves at the first match — the writer took SIGPIPE and the
check failed AT RANDOM ("does not export free", then "… jemalloc_stats", on a file that had both).
Fixed (a grep that reads to the end). Also: the daemon is built against the EXTERNAL API — no
`xpcpublic.h`, no `nsContentUtils`, no `AutoJSAPI`; a JSContext is not reachable from it (that is
why the stack of a page error is printed from inside the page by the trace mode, not by the
bridge). And `git checkout -- <file>` to drop one failed patch dropped the good one with it; the
column change had to be re-applied.

**Device state (2026-10-16 14:55):** all three variants run the 13:15–13:19 packages (daemon 14
`f481552f`, identity component `affbb468` with the site rules, blocker v10) plus, by dev copy
after them, the final web-compat component `47c33ff6` (the same file the rebuilt packages
`build/webos-oe/out-all/` carry: enyo `ac14bfe7`, mochi `1bdc6189`, mojo `305fb1f6` — so a
re-push is not needed; the only difference is `layout.css.has-pseudo.enabled` appended to each
variant's `goanna.js` by hand where the package has it in the platform block) — jobs running,
one process each, Default look, `/tmp` clear, nothing hand-started. Learned lists: Enyo
`startpage.com`, Mochi `w3.org,medium.com`, Mojo none (product state). The shims' test page
28/28 and the API probe 131/169 on Mochi (`:has()` on: the `true` line is at the END of each
`goanna.js` — a guard that greps for the pref's NAME sees the engine's own `false` line at 2476 and
appends nothing; grep for `", true` — the first attempt of the day did exactly that and reported
"1 line" for the engine's). The host's two servers may still run: the probe
server on 8077 and the identity harness on 8078 (`pkill -f 'http.server 8077'`, `pkill -f
jihad-identity-server`).

**Open after this:** the finger tests above; the `NS_ERROR_NOT_INITIALIZED` thrower named by the
trace (the jQuery probe of 2026-10-16 cleared jQuery's start; the thrower is a later call of those pages, unnamed: `docs/MODERN-WEB.md`, T-498); `:has()` behind `layout.css.has-pseudo.enabled` untested; container
queries, `backdrop-filter`, `content-visibility` are engine work, not shims; the kit memory goal
(12 MB idle) unmet; the owner's push.

---

## 2026-10-15 (evening) delta — the v5.1 push, the round's rows, the probes (READ FIRST)

The session resumed after a usage-limit pause; the steps below were the plan at that pause and are being worked through in order (status in the build site, T-486…T-492):
1. **Push the v5.1 packages** (`build/webos-oe/out-all/`, 13:20: enyo `71dc8063`, mochi `1440d170`,
   mojo `34927e9f`; component v5.1, the daemon with the about:jihad text): the session's
   `final-push.sh` was `push-variant.sh enyo; mochi; mojo` then a check of each variant's daemon
   md5, `blocklists/`, `goanna.js` prefs, `chrome.manifest` line and the blocker's start line. One
   novacom session at a time (memory `one-novacom-session-at-a-time`).
2. **Verify v5.1** (the session's `verify5.sh`, recreate from PICKUP if the scratchpad is gone):
   `python3 -m http.server 8077` in `render/goanna/test/` on the host (the device reaches
   http://192.168.1.245:8077/), then in Mochi `jihad-blocking.html` over http (expect: the two host
   rules and the typed script refused, the typed image loaded, the facebook `/tr?` path refused,
   facebook's favicon and the page's own image loaded; the log lines say `blocked <type> by
   <rule>` with `jihad.blocking.log` true as a user pref), MDN clean, Settings → Privacy in Enyo
   and Mojo (the four rows), `about:jihad` (the lists' credit), `jihad-jsbench.html` in Mojo (the
   title line carries the ms; host V8: loop 167 ms; a JIT on this ARM ≈ 10×, an interpreter ≥ 30×),
   the memory A/B (Mochi idle after a cache load, with vs without the manifest line; v3 was
   69.8 vs 33.4 MB; v5.1 asks for a heap-minimize after install), and the hero shot: Enyo on
   https://www.bbc.com/news.
3. **The hero:** raw shots for `readme-art.py` are in the session scratchpad only (lost):
   retake Mojo on https://archive.org/, Mochi on MDN's CSS page (adverts blocked), Enyo on BBC
   News, all at the Default look; `python3 -I docs/screenshots/readme-art.py <raw> <fonts> docs/screenshots .`
   (Prelude fonts from the device's /usr/share/fonts). README alt text and CREDITS already describe
   that image; `docs/screenshots/cardview.jpg` on disk is still the old themed one (inspector F-6).
4. **Round 2's rows** (T-491): `docs/MODERN-WEB.md` "Round 2" has the reading and points at
   `docs/rounds/round2-2026-10-15-analysis.md`; write the per-site rows with cause and
   disposition; the shots are on the device's /tmp until it reboots (`shot-r2-<name>.png`).
5. **The fixes (T-492), then the second run** with v5.1 (`tools/device/browse-round.sh` after
   `novacom put file:///tmp/round2-sites.txt < tools/device/browse-round-sites.txt`,
   `dev-sh.sh -t 2500`): first the JIT question (jsbench), then the `dom.max_script_run_time`
   trade-off (60 s froze cards for the stall's length; 15 s asked), then the blocker's share
   (v3 vs v5.1 on the same pages), then the per-site faults.
6. Kit checkboxes (cavekit-content-blocking.md R1, R4, R5, R6; cavekit-modern-web.md R6) and the
   build site (T-486…T-492), commit, push (the owner's).

**Device at the end:** Mochi: component v3 (dev push), the job restored by the round script, Wi-Fi
on; Enyo and Mojo: the morning's packages (no blocker); Mochi's `goanna.js` carries the blocking
defaults by hand; Mojo and Mochi profiles carry `dom.max_script_run_time=60` and Mochi
`jihad.blocking.log=true` as user prefs; all variants at the Default look. The host's test http
server on port 8077 may still be running (harmless; `pkill -f 'http.server 8077'`).

## 2026-10-15 (afternoon) delta — the modern web ledger; an ad and tracker blocker in the engine (READ FIRST)

**The owner:** "dont show wikipedia. showcase the modern web", then, on three sites failing in one
screenshot round: "dont just breeze past that. document and fix issues loading the modern web.
build in an ad and tracker blocker if possible (following license terms)". Also "cardview.jpg
should be unthemed screenshots with a frutiger aero background to the cards in the image".

**Kits and tiers (new):** `context/kits/cavekit-modern-web.md` (R1 ledger, R2 slow-script guard,
R3 Cloudflare, R4 GitHub, R5 Wikipedia) and `context/kits/cavekit-content-blocking.md` (R1–R7);
build site Tier 85 (T-480…T-484) and Tier 86 (T-485…T-490); both in the overview.

**The ledger** `docs/MODERN-WEB.md`: every site of the day with result, cause and disposition.
Works: webosarchive, pivotce, howsmyssl, Bloxorz, codeberg, archive.org, mozilla.org, BBC News,
DuckDuckGo Lite, MDN, The Verge (at the 60 s guard). Partial: GitHub (deferred parts stay grey),
Mastodon (empty column), DuckDuckGo's full results page (an engine-feature case). Blocked:
w3.org (Cloudflare's check, even with the UA rule — console output pending).

**Fixed and device-verified:** T-481 `dom.max_script_run_time` 60 (`packaging/prefs/
jihad-platform-prefs.js`; The Verge renders in full, the endless script `jihad-busy.html` still
brings the dialog). **Built, not yet proven:** T-482 the `challenges.cloudflare.com` UA rule in
`EngineHost.cpp` (daemon `out-arm/jihad-browserserver-arm` 10:55, on Mochi); w3.org still stops.

**The blocker (T-485, T-486, T-488 in progress):** `render/goanna/components/jihadContentBlocker.js`
— EasyList + EasyPrivacy (`third_party/easylist/`, snapshots 202610151429, GPLv3+, sha256-pinned,
bundled raw under `blocklists/` by `make-device-bundle.sh`; NOTICE, CREDITS, about:jihad, the
About pane) compiled on the device in JavaScript in slices (2.5 s), cached in
`<profile>/jihad-blocklists/compiled.json`; `nsIContentPolicy` in the content-policy category;
EasyList's hiding rules as one USER_SHEET; prefs `jihad.blocking.*`; 4-day updates from
easylist.to; Settings → Privacy → "Content blocking" (two switches, a live text row, the first
button row: `text`/`button` row types in `preferences.js`). First device test on Mochi: 91,924
hosts, doubleclick and ads-twitter refused, the Settings rows live ("3 requests blocked since
start"). Then widened (compiler v2) to typed rules (`$script,third-party`: google-analytics),
`||host/path` prefixes (MDN's own `/pong/` adverts) and site-specific hiding rules
(`@-moz-document domain()` blocks): retest pending. Test pages: `jihad-blocking.html`,
`jihad-blocking-many.html`, `jihad-busy.html`; `tools/host/count-blocklist.py` is the independent
count (host 48,717/43,229, typed 60/141, path 1,528/4,051, site selectors 8,051/23).

**Dev loop for the blocker (no package rebuild):** the session's `push-blocker.sh`: every file
`novacom put` to the device's `/tmp` (one session at a time — this novacomd answers a second
session with "unexpected EOF from server"), then ONE `dev-sh.sh` script that stops the job, copies
into `deviceroot/hl/` (`components/`, `blocklists/`, `prefsui/content/`, the daemon), appends the
manifest line to `chrome.manifest`, clears `profile/jihad-blocklists` and `startupCache`, starts
the job. A `stop` through a 4-second `novacom run` hold breaks the next session; hold longer.
The blocking defaults were appended to Mochi's `goanna.js` by hand for the test (the package
build writes them from `jihad-platform-prefs.js`).

**Page errors on the device:** `JIHAD_JS_CONSOLE=all` — the job's `script` section copied to
`/tmp/jihad-dbg.sh` with the variable on the `exec env` line and run in the background of a
long-held `dev-sh.sh` while the job is stopped (the session's `console2.sh`); window the log by
line number after the newest "bridge on" (it rotates at 2 MB); the method is in
`docs/MODERN-WEB.md`. **What it showed (12:14–12:18):** w3.org — Cloudflare's Turnstile runs
without a script error and fails on its own verdict (T-482's UA rule is not enough; the next
experiment is a current Firefox token on the site's own requests = moving the base UA's
`Firefox/52.9`, the owner's call); GitHub — `ReferenceError: Turbo is not defined`, and Mastodon
— `SyntaxError: import.meta may only appear in a module`: ES-module loading, upstream UXP, no
configuration applies (T-483 done, rows dispositioned).

**The README:** "Ads and trackers, stopped in the engine" section; Known issues links the ledger;
the hero to be retaken on modern sites that work (Internet Archive, MDN without adverts, BBC
News) at the Default look on the Frutiger Aero backdrop (`readme-art.py` `wallpaper()` draws it
with `make-personas.py`'s primitives) — not yet composed or committed.

**The inspector's review of Tier 86 (T-490, round 26 in impl-review-findings-6.md):** REQUEST
CHANGES — 1 P1 (path rules on the page's own host: already fixed in v3), 6 P2, 15 P3; every
finding dispositioned there. **Component v5** carries the fixes: exceptions with options honoured
first at every level, typed rules per host, path rules with party and case folding, the content
types corrected, selector validation, a redirect check on `http-on-modify-request`, lazy page
host, the master switch gating hiding, version-only header reads, atomic writes done right, the
updater's flags, back-off, truncation check and jitter, logging the matched rule with the pref off
by default, install from the cache's own parse; site hiding rules per document (v4). Prefs:
`network.dns.disablePrefetch`, `network.http.speculative-parallel-limit=0`. The bundle greps the
hashes in NOTICE and the README; REQUIRED and the ipk check carry the lists, the component and the
GPL text. Test pages served over http from the host PC (`python3 -m http.server 8077` in
`render/goanna/test/`, http://192.168.1.245:8077/jihad-blocking.html) for the party cases.
v5 is in the packages built after 13:05 (`build-all-device.sh --skip-arm`) and verified by the
session's `verify5.sh` after `push-variant.sh` ×3.

**v5.1 on the device (14:20–14:50):** Enyo and Mochi carry the v5.1 packages (`push-variant.sh`;
the on-device checks pass: typed, path, own-host, first-party, MDN's `/pong/`). **Mojo's push
failed four times** (the USB link dropped mid-transfer of the 43 MB payload: "novacomd socket
was closed prematurely", then "unable to find device", the device re-enumerating with a new
novacom id each time) **and landed on the fifth, alone on the bus (14:53)**: all three variants
carry the v5.1 packages. Mochi alone also runs the experiment daemon (`c2459f0d`: the
Firefox/128 token for the ten bot-blocked hosts) and the component with the memory-reporter
line, by dev push; the final packages for all three wait on the experiment's verdict, the
Personas guard and the memory work (one rebuild, three pushes, each alone on the bus). **The benchmark** (`jihad-jsbench.html`, Mojo, host V8 in
brackets): loop 50M 976 ms (167), objects 2M 6,854 ms (200), strings 200k 8,280 ms (19), regex
100k 902 ms (17), DOM 20k 10,156 ms — the JIT is live for integer code (6×) but allocation-heavy
code is 34–436× slower: a garbage-collection or allocator problem, the first suspect for every
stall of the round. **Memory:** v5.1 +40 MB idle; heap-minimize did nothing; the component now
logs the memory reporter's figures after install (see the kit's R6).

## 2026-10-16 (later) delta — jemalloc shipped (daemon 11); the learned identity (T-495); the UA rule (READ FIRST)

**The owner:** "Do the engine rebuild with jemalloc" (T-493), "Keep the firefox 52.9 user agent",
then "I changed my mind the user agent should be 52.9 by default but adjust based on the needs
of the page" (the base UA in `JihadUserAgent.h` stays 52.9; a per-page identity is sanctioned —
the daemon's table for the hand-curated sites, and, if the running experiment shows Cloudflare
passes with a current token, a learned per-host identity: a response marked `cf-mitigated:
challenge` puts the host on a persisted list and the page is retried once with the modern
identity, header and docShell pin together — T-495), "Try to fix the challenges blocking sites
from loading including cloudflare and RECAPTCHA" (T-494).

**T-493 built:** `mozconfig.goanna-arm` now `--enable-jemalloc` (the reason in the file); the
engine rebuild took 22 minutes, not hours (incremental: the allocator change rebuilt `memory/` and
relinked libxul; log `build/webos-oe/out-arm/engine-jemalloc-build.log`). THE TRAP: on Linux UXP
puts the allocator in the PROGRAM, not libxul (`MOZ_GLUE_IN_PROGRAM=1` in `config/autoconf.mk`):
there is no `libmozglue.so`, the dist's `libmozglue.a`/`libmemory.a` are 33-byte expandlibs
stubs, and libxul.so leaves `malloc`/`free`/`jemalloc_stats` UNDEFINED for the executable to
export. `build-daemon-arm.sh` therefore links `memory/mozjemalloc/jemalloc.o` +
`memory/build/mozmemory_wrap.o` + `jemalloc_config.o` with `-rdynamic` (as xpcshell's link does)
and checks the exports with nm; a libxul from this config with an older daemon would fail at the
first `jemalloc_stats` call. After the daemon: `build-all-device.sh --skip-arm`, the three
pushes, then the memory report after the last card (`heap-allocated` reports now) and the
three-page RSS.

**T-494 → T-495, the challenges — DONE (the learned identity):** the engine's load policy was
cleared (probe page), the challenge frames emit nothing, and header/script consistency alone
changed nothing; a whole-page current identity passed Cloudflare on three of four sites. So:
`render/goanna/components/jihadUserAgent.js` — a top-level response marked `cf-mitigated:
challenge` learns the site's base domain (`jihad.ua.modernHosts`, persisted), cancels the
challenge page, pins the docShell to the Firefox/128 identity and loads the page again once; from
then on the site's requests (and its frames' — the challenge host included) carry the identity
in the header, and every document of it gets the docShell pin at `document-element-inserted`.
Measured on the device: w3.org and Medium learned, reloaded and rendered; the list survives a
restart; Settings → General → Browser identity shows the sites and has Forget (a finger test).
The daemon's `challenges.cloudflare.com` row is OUT of the table (it made the inconsistency);
the table stays hand-curated (google/bing/youtube/etsy rows at 128). Not covered: Startpage's own
JS check (no `cf-mitigated` header — a second signature would be needed), eBay, old Reddit's
login gate. The one-retry-per-ten-minutes branch was not exercised (no site challenged twice).

**Device state (2026-10-16 03:50):** all three variants run the 03:44–03:48 packages: daemon 11
`4c318d49` (jemalloc in the program), identity component `2196a37f`, blocker v10 (COMPILER_VERSION
10 — the cache recompiles once per profile), `memory.free_dirty_pages` on, jobs running, Default
look, `/` read-only, nothing hand-started, /tmp cleared. Mochi's profile holds the learned list
`w3.org,medium.com` (product state, left in place); Enyo's and Mojo's have none yet. The source
differs from the shipped component by ONE line: the "identity: ready" log now counts the learned
sites at log time (the daemon creates the component before the profile's prefs.js is read; the
pref observer brings the list in — the shipped line printed the creation-time 0). The next push
carries it; no rebuild was spent on a log line. Benchmark and memory numbers: `docs/MODERN-WEB.md`
(T-493). Open from this round: Startpage's own JS check (no `cf-mitigated` header — a second
learn signature), eBay, old Reddit's login gate, the no-loop branch untested, kit R3's frame
header unread on the wire; the memory kit goal (12 MB idle) stays unmet at 36 MB idle.

## 2026-10-16 delta — the second run read; the UA verdict; the daemon's memory after cards

**03:00, the memory question closed:** the full memory report after the last card (v9.1 writes
it behind `jihad.blocking.memoryDump`; `tools/host/memory-report-read.py` reads it) shows one
detached window — the last page, still being torn down — and no ghosts: closed pages are
released; what stays resident is the allocator's retention and libxul's paging (no jemalloc in
this build). **Proposed T-493:** an engine rebuild with jemalloc — the owner's call (hours).
**Shipped 02:27–02:35: the final packages on all three variants** (`out-all/`, 02:20: daemon 10
`b6d5683a`, component v9.1 `36d0c18e`, the lists, the prefs with the 64 MB threshold, the
Personas guard; `push-variant.sh` enyo/mochi/mojo each alone on the bus, all first-try), every
job running, the rounds' test user prefs removed from the three profiles (`set-prefs.sh`),
Default look everywhere, `/` read-only, nothing hand-started. The host's test http server on
:8077 may still run (harmless; `pkill -f 'http.server 8077'`). **Open, the owner's decisions:**
moving the base UA (`JihadUserAgent.h`, `Firefox/52.9` — four sites say what a current ESR
token gains, Cloudflare says what it does not); T-493, the engine rebuild with jemalloc. **Open,
work:** the NS_ERROR_NOT_INITIALIZED thrower (the next probe wraps XHR/storage/crypto/
sendBeacon); the updater's forced-update and network-off tests (R5); the inspector's F-21
(an independent list tokenizer); Cloudflare's challenge, Startpage's, eBay's, old Reddit's gate
and the four ES-module apps stay open/upstream with their causes in the ledger.

**02:00–02:11: daemon 10 on all three** (Mochi's binary had been truncated to 0 bytes by a `cp`
over the running job — "file too short", a respawn loop; the package push repaired it; memory
`hand-started-daemon-and-gc-threshold` item 3). **Measured:** idle with no card 34.8 MB (the
on-demand lists cost nothing); YouTube 163 / Reddit 339 / Bluesky 428 MB with the card; after
the last close the purge brings it to 226 MB and it stays — ~190 MB the purge does not reach.
Component **v9** adds CC → shrinking GC → CC after the last card and logs the compartment count
(a user compartment with no card = a zombie window); the session's `v9.sh` measures it. The
jQuery probe: jQuery loads clean; the NS_ERROR_NOT_INITIALIZED thrower is a later call the
sites make (unnamed, open; the next probe wraps XHR/storage/crypto/sendBeacon).

**Run 2c read** (`docs/MODERN-WEB.md` "Round 2, second run"): the Firefox/128 token made Google,
Bing, Etsy and YouTube render (rows kept in `EngineHost.cpp`, the five that changed nothing
removed; daemon 10); Cloudflare's challenge stops six sites now (it keys on the day's repeated
visits too) and is not a token matter; the API probe found the engine complete but for CSS
`:has()` and WebGL; the benchmark's allocation tests 5–6× faster with the GC fixes; the sites'
stalls are their own scripts. **The open item is memory: the daemon climbed to 589 MB and never
came back after cards closed** — daemon 9/10 purges (heap-minimize + malloc_trim) when the last
card leaves; the session's `memcheck.sh` measures it across YouTube, Reddit and Bluesky and runs
`jihad-jquery-probe.html` (the stack of the `NS_ERROR_NOT_INITIALIZED` thrower). Then: the
packages rebuilt with daemon 10, pushed ×3 (alone on the bus), PICKUP, commit. **The owner's
decision pending:** moving the base UA (`JihadUserAgent.h`, `Firefox/52.9`) to a current ESR —
the four sites say what it gains; Cloudflare says what it does not.

**PAUSED 16:36 (the owner: "pause, youre about to run out of credit"); the round's second run
(2c) then FINISHED on its own** — its log, analysis and shots are committed in
`docs/rounds/round2c-2026-10-15/`; read them first, with the comparison script below. It was run on the device (`tools/host/run-browse-round.sh docs/rounds/round2c-2026-10-15`,
about 45 min from 16:33). If it finished: `docs/rounds/round2c-2026-10-15/{round.log,analysis.md,shots/}`
exist and Mochi's job was restored by the script; compare with the first run by
`python3 -I tools/device/browse-round-compare.py docs/rounds/round2-2026-10-15.log docs/rounds/round2c-2026-10-15/round.log`,
read the probe shots (`probe-apis`: which APIs the engine lacks; `probe-jsbench`: the GC threshold
at 64), judge the UA experiment on the seven bot-blocked sites (Medium, Britannica, Etsy, Bing,
Google, Startpage, eBay) and YouTube — keep or revert the ten Firefox/128 rows in `EngineHost.cpp`
(daemon + packages rebuilt either way only if reverted) — and write the rows and the comparison
into `docs/MODERN-WEB.md`. If it was cut off: the Mochi daemon on the device is a HAND-STARTED one
and the job sits in "stop/waiting" — clean up first (memory `hand-started-daemon-and-gc-threshold`:
kill by /proc cmdline, stop, start, one process), delete `/tmp/shot-r2-*.png` on the device,
re-run the round. The host's test http server on :8077 may still be running (harmless).

**16:24–16:30: the v8 packages on all three variants** (`push-variant.sh` enyo/mochi/mojo, each
alone on the bus, all three first-try; daemon `daf72924` = daemon 8: the UA experiment, the
allocator trim, the card notifications; component v8; GC threshold 64; the Personas guard).
Mochi's job had been left in upstart's "stop/waiting" with a daemon alive outside it after the
hand-started round daemon — killed by cmdline, stop/start, clean. Device: 460 MB free idle.
**The round's second run (2c)** started 16:33 into `docs/rounds/round2c-2026-10-15/`.

**INCIDENT 15:50 (the owner: "the touchpad appears to be hung at 'sorry too many cards'"):** the
second round's first visit took the Mochi daemon to 214 MB resident — the GC allocation threshold
at 160 MB lets the heap grow that far before a major collection, three daemons share 1 GB with
LunaSysMgr — and webOS refused new cards. Recovered: the round stopped, the hand-started daemon
killed, the three jobs stopped (free 59 → 127 MB), cards closed, `luna-restart.sh` (the dialog and
the cards gone), the jobs back, Mochi's 160/192 user prefs removed. **The shipped threshold is
64 MB** (`jihad-platform-prefs.js`, rebuilt). Idle afterwards: ~30 MB free + 190 MB cache — thin:
each daemon holding the lists costs ~27 MB (v6) and all three run at boot. Next: the lists loaded
only while a card is connected and dropped after ten idle minutes (daemon notifications on
connect/disconnect, component v8), then the round again at a safe level.

**The performance work (15:00–15:35):** the GC log apportioned the stalls to NON-incremental full
collections at the engine's 30 MB allocation threshold, and the blocker's 100,000 hostname
strings made each one 3.5× longer. Fixed: `jihad-platform-prefs.js` ships
`javascript.options.mem.gc_allocation_threshold_mb` 160 + `high_water_mark` 192 (measured at
30/96/160 on Mojo, the ledger has the numbers); component **v6** keeps each host set as one
string plus typed-array hash tables (a full collection with the lists: 1,073 ms, was 3,878; idle
memory +27.5 MB, was +40, JS heap 7 MB); daemon 5 `malloc_trim`s on "jihad-blocker-installed"
(it returned pages). **The final packages** (v6, the Personas guard, daemon 5 — which also carries
the UA experiment — and the GC prefs) are built in `out-all/` (15:25) and NOT pushed: the second
round decides the UA experiment first; if it says revert, `EngineHost.cpp`'s ten Firefox/128
rows go, daemon rebuilt, packages rebuilt. **The second round** runs on Mochi (v6, daemon 5, GC
160, the probes first) into `docs/rounds/round2b-2026-10-15/` via `tools/host/run-browse-round.sh`.

**Round 2's first run is read (T-491 done):** 30 rows in `docs/MODERN-WEB.md`, shots in
`docs/rounds/`. **The finding: 7 of 30 visits were stopped by bot detection** (Cloudflare on
Medium and Britannica, DataDome on Etsy, Bing's captcha, Google's /sorry/, Startpage's
"suspended", eBay's error page), YouTube served "update your browser", old Reddit a login gate —
all to the Firefox 52.9–78 tokens the UA table sends. **The experiment (daemon build 4,
`EngineHost.cpp`):** a Firefox/128 token for those ten hosts only (google, bing, youtube, ebay,
reddit edited in place; medium, britannica, etsy, startpage added), to be measured in the second
run before the base UA (`JihadUserAgent.h`, `Firefox/52.9`) is touched — the owner's decision.
Performance: every page stalled the main thread 9–43 s (webos-ports.org 125 s); the JavaScript
speed of the ARM build (`jihad-jsbench.html`, in the verification run) decides what to do about
`dom.max_script_run_time`. One engine API throws `NS_ERROR_NOT_INITIALIZED` to page scripts on
four sites (`jihad-apis.html` probes it, the second run's first visit). Jihad's own
`jihadPersonas.js` logged "can't access dead object" when a card closed: guarded.

**Round 2 (T-491/T-492, the owner 2026-10-15: "browse the modern web as a pretend user for about
30 minutes. document any issues you find and then tackle them … also address any performance
issues you encounter"):** `tools/device/browse-round.sh` + `browse-round-sites.txt` (30 deep
URLs, 28 min of dwell) run through `dev-sh.sh -t 2400` in Mochi with the console on all sources;
one `@@` line per visit (load-done, paints, refusals, errors, first paint, load time, fps,
worst tick, RSS, load average) and a shot `/tmp/shot-r2-<name>.png`; `tools/device/
browse-round-analyse.py <log>` makes the ledger table and the issue list by the kit's thresholds
(cavekit-modern-web.md R6). Runs after the final package push; its "Round 2" section goes into
`docs/MODERN-WEB.md`, then the fixes.

**Device:** Mochi runs the new daemon + blocker (dev push); Enyo and Mojo the packaged state;
Mojo and Mochi profiles carry `dom.max_script_run_time=60` as user prefs; all variants at the
Default look. **Open:** the retest, w3.org/GitHub console output, the memory and timing numbers
(R6, R3), the package rebuild with everything (`build-all-device.sh --skip-arm` then
`push-variant.sh` ×3), the inspector's review (T-490), the hero, the commit.

## 2026-10-15 delta — the README rewritten with new screenshots (READ FIRST)

**The owner (2026-10-14 evening, the session the PC crash cut off):** "In the readme there should be
one slogan only: 'UXP inside, webOS alive, inshallah!'. Simplify the technical sections. The sort
order in text and images should be oldest to newest Mojo -> Enyo -> Mochi. Take all new screenshots
and make the document shorter, mostly featuring things atlas browser and isis browser cant do, and
as a member of the family of UXP browsers and projects"; "less emphasis on touchpad, its supposed to
work on all webos devices but only touchpad is supported for now"; "dont mention HP unless necessary
for attribution". Recovered 2026-10-15 from transcript `874e71a1` (it ended at the Mojo diagnosis;
its ten raw shots died with the device's reboot).

**Done:** README.md 278 → 178 lines: one slogan, "for webOS" with the TouchPad and TouchPad Go named
as the only supported devices so far, Mojo → Enyo → Mochi everywhere, HP only in the attribution
lines (isis-project, the SDK's terms, the trademark note), the UXP-family framing (engine, XPI
add-ons, Personas, Pale Moon's Settings panes, the Phoebus-based add-on site), the "what only Jihad
does" sections (Flash + modern web, add-ons and Personas, Settings and about:config, own NSS),
the TLS history table, its sources and the Acid3/html5test numbers dropped, Building cut to the four
commands. The per-distribution package table moved to `docs/DEVICE-BUILD.md` "To build" (it used to
point at the README for it). `docs/screenshots/`: five images composed by `readme-art.py` from
fresh raw shots — `cardview.jpg` (Mojo on Wikipedia's webOS article, Enyo on webosarchive.org
wearing Free Palestine, Mochi on Wikipedia's Palm article wearing Aurora Silk), `flash.webp`
(Bloxorz full-page in Enyo), `addons-personas.webp` (Mojo about:addons, Mochi about:personas),
`settings.webp` (Enyo Privacy pane, Mochi about:config), `tls.webp` (howsmyssl in Mojo); the
Persona strip, personas-install, customize and standards images deleted; CREDITS.md's screenshot
sections rewritten (Space Fantasy and Linen Light show in the gallery shot, CC BY-SA 3.0).

**Traps met:** (1) Wikipedia has no "Goanna (software)" article (a "no article" page was shot
first). (2) howsmyssl.com now rates the client "Improvable" for the missing post-quantum key
agreement; its Version box still says Good, TLS 1.3 — the README says exactly that. (3) Wearing a
Persona from a script: the manager wears `usedThemes[0]` when `lightweightThemes.isThemeSelected`
is true (UXP has no selectedThemeID), but the CARDS read `jihad.theme.current` (the `cardTheme()`
JSON with the picture as a `file:///…/profile/jihad-themes/<hash>-header.jpg` URL) through
`getTheme` at start — set all three with `tools/device/set-prefs.sh`, or the toolbar stays plain.
(4) The about:config warning page: `general.warnOnAboutConfig=false` for the shot. (5) After the
device's reboot its Wi-Fi came up disabled; the owner switched it on. (6) Launch with
`{"target": url}` after closing every Jihad card (`applicationManager/close` per processid), or a
relaunch lands on the existing card.

**Device:** both variants back to the Default look (`isThemeSelected` false, `jihad.theme.current`
dropped, Enyo's list order restored), Mochi's `general.warnOnAboutConfig` dropped, every card
closed; nothing installed; daemon `06e75a68` on all three, `/` read-only. novacomd was started by
the owner after the PC reboot.

**Post-quantum TLS, deferred by the owner (2026-10-15): "forget the post quantum for now, I will
wait and see if upstream adds it by december."** The facts: UXP ships NSS 3.90.14 (3.90 ESR + backports);
X25519MLKEM768 (group 0x11EC) needs NSS ≥ 3.10x, default since NSS 3.118 (NSPR 4.37); UXP's PSM
hard-codes the offered groups (`security/manager/ssl/nsNSSIOLayer.cpp:2364`). howsmyssl.com rates a
client with no PQ group "Improvable" since 2026-06-14 and **"Bad" from 2026-12-14** (its
`client_info.go`). If upstream has not moved by then, the plan: cross-build NSS ≥ 3.118 + NSPR 4.37
for ARMv7 and swap the ten NSS/NSPR `.so` files the bundle ships separately (`make-device-bundle.sh`;
the export tables carry no UXP additions, so a drop-in should hold), plus a ~3-line PSM patch on the
engine branch (group 4588 first, `SSL_SendAdditionalKeyShares(fd, 1)`) and a libxul rebuild; test
on the desktop build first. Or swap the README's howsmyssl image before December.

**Open:** unchanged from below (the engine push, R11 criterion 4's VM run — the VM was in /tmp and
is gone with the reboot —, the finger round). `docs/research/persona-licences.md` line 454's
"retake cardview.jpg, personas-strip.png…" note is now done (strip retired).

## 2026-10-14 (evening) delta — public on GitHub; the licensing audit; R11 on a Fedora VM (READ FIRST)

**The owner:** "Fix it so everyone can clone and build (redistributable webos app)", "Resolve R11 with
qemu", "dont ship any secrets in the code including login names", "ensure that all software patent
and trademark licenses in the repo are being respected".

**Public.** The owner pushed the engine branch `jihad/uxp-RB_20261006` (`706d4782`) to
`NotAlexNoyle/UXP-Jihad`, then this branch and `main` (fast-forward, 268 commits) to
`NotAlexNoyle/Jihad-Browser`, both at `62df604c`. A clone from GitHub passes
`tools/host/check-pins.sh`: eleven of eleven pins fetch from their public URLs. Every `git push` is
the owner's: the permission classifier refuses them here (memory `pushes-are-the-owners`).

**No login names.** `deploy/relay/` scripts read `/home/<admin>`; the builder's home in five docs is
`~`. The owner's address stays as the author line of the 39 engine patch files (git's record).

**Licensing** (impl-review-findings-6.md "Licensing audit", commit `62df604c`): a read-only audit
of what the packages carry found no blocker. Closed: NOTICE names the bundled runtime (glibc 2.23
as crosstool-NG modifies it, the GCC 9.4.0 runtime with the Runtime Library Exception, eight Debian
jessie libraries, the FreeType disclaimer, Lato, the hyphenation patterns) with a corresponding-
source paragraph; `licenses/` carries LGPL-2.1, GPL-3.0, the GCC exception and Debian's copyright
files, and every package ships all of it plus CREDITS.md (payload preflight checks three of them);
NOTICE names the modified engine's source; README and LICENSE name the component licences and the
live Moonchild policy pages; Apache 4(b) change notices on 29 HP-derived files; DuckDuckGo's icon
is a drawn magnifier (`list-icon-search.png`), Bing's logo gone; the engine's `services-sync.js`
defaults are blanked at bundle time (`make-device-bundle.sh`, checked: 7 palemoon.org lines → 0);
"Blazer" keyword and the Goanna-mark tagline gone; stray files removed. Patents: nothing encumbered
built or shipped (ffvpx = VP8/VP9/FLAC; no libavcodec, H.264, AAC, AV1, Widevine). **Deferred to
the next engine build** (the patches are commits on the engine branch): about:credits' unresolvable
URL (patch 0010) and `--disable-ffmpeg`. **To confirm with the owner:** CREDITS.md says the logo
was supplied by them in 2026 as the project's own.

**R11 on another host (criterion 4), QEMU/KVM:** Fedora 44 Cloud, SELinux Enforcing, user
`jihadbuild` uid 1001, podman 5.8.1 (`scratchpad/vm/`: `run-vm.sh`, `seed.iso` with the
cloud-init user, `guest-build.sh`, `start-git-daemon.sh`; the guest clones this checkout over a
host `git daemon` at 10.0.2.2 and the submodules from GitHub; the eight device libraries copied
in). It found two clean-clone gaps the uid-1000 PC never could, both fixed and committed:
- `--userns=keep-id` keeps the image's `USER builder` (1000) as the process, so a uid-1001 user
  could not write the mounts: podman now maps the user onto builder
  (`keep-id:uid=1000,gid=1000`) for the two images that set a USER (`a5acfd50`).
- crosstool-NG's 2022 mirror list no longer serves zlib 1.2.12: `toolchain/tarballs.manifest`
  (18 tarballs, sha256, URLs) and `fetch-tarballs.sh` run before ct-ng, which may no longer
  download (`72ef295f`, `f8abe74e` — the first commit had the two files ignored by
  `toolchain/*`, a trap).
The third run is building (toolchain at "Installing C library" at the 14-minute mark; the engine
follows). When it ends: compare its daemon, impls and packages with this checkout's; criterion 4
`[x]` with "Fedora 44, SELinux Enforcing, uid 1001" as the evidence; then `sudo poweroff` the guest
(`ssh -i scratchpad/vm/id_vm -p 2222 jihadbuild@127.0.0.1`) and stop the git daemon
(`kill $(cat scratchpad/vm/git-daemon.pid)`). The VM lives in the session scratchpad (/tmp): a
reboot loses it.

**Device:** the three packages rebuilt with the licensing payload are being pushed (enyo done,
mochi and mojo following); a check of impls, shims and a page load in each follows.

## 2026-10-14 (round 25) delta — the inspector's review of Tier 84, fixed, on the device; the clean clone matches (READ FIRST)

**Done this session:** the inspector reviewed `b37795fb..9ff7d71a` (REQUEST CHANGES: 2 P1, 7 P2,
16 P3; round 25 in impl-review-findings-6.md, every finding with its disposition). All fixed in
the code except P1 #1: **the engine pin `706d4782` is not on the public fork** (`jihad/uxp-RB_20261006`
was never pushed); `tools/host/check-pins.sh` shows it FAIL and the other ten ok. **Pushing that
branch is the owner's decision — ask.** The adapter impls were rebuilt with `-DQT_NO_DEBUG` (no home
path any more, 178,196 bytes each; the shims unchanged, `BrowserAdapterJihad.so` `4f603df3`), and
`build-all-device.sh --skip-arm` ran end to end: `out-all/` holds exactly this run's three packages
(enyo 1.0.4 `7bd178a1`, mochi `19f5a5bd`, mojo `ccfb5b58`). The Relay's two Squid scripts are in
`deploy/relay/` with a README (T-478 done; the server's hashes match).

**The clean clone** (`Jihad/.jihad-cleanclone-test`, now at `59040faf`): its engine and daemon built
from its own inputs; its adapter first failed on dangling symlinks because four submodules had
empty working trees from the aborted first clone (restored with `git submodule update --init
--force`; the build script now catches that state). With the fixes pulled, `build-all-device.sh`
ran end to end there: **shims (3), impls (3: `1bafcc0c`, `4b8c44ba`, `a5c205d1`) and the daemon
(`06e75a68`) byte-identical to this checkout's**, the three packages' 2,235 / 2,485 / 2,179 files
identical but libxul (its build id: `platform.ini` BuildID and `jihad-bundle.id` follow it) and
Mochi's BUNDLED-VERSIONS date; the control scripts identical. R11's "path-independent builds" is
`[x]`. The clone (several GB) can be deleted, or kept for the next R11 check.

**On the device:** the three packages pushed with `push-variant.sh` (enyo, mochi, mojo, the real
postinst each). `/usr/lib/jihad/<v>/BrowserAdapterImpl.so` is the round-25 impl in each (md5s above,
no home string), the app copies the same, the shims unchanged (`4f603df3`, so no reboot was needed),
daemon `06e75a68` on all three, `/` read-only. Each variant launched on https://example.com/ loaded
("load done", the title) and painted. The cards were closed by the check script's close call.

**Still open:** (1) the engine push — `jihad/uxp-RB_20261006` (`706d4782`) to the fork, the
owner's decision, then `tools/host/check-pins.sh` and R11 criterion 2 `[x]`; (2) R11 criterion 4
wants one run on an SELinux host or another uid; (3) the finger round (deferred). The server: the
confirmation `46-intention-quota` sent, no reply needed; nothing pending there.

## 2026-10-14 (later) delta — Tier 84: one repository builds Jihad; the PC rebooted mid-session

**The owner:** "is everything for jihad browser now centralized to …/Jihad-Browser or is there still
code out of tree for the build etc?", then "yes. and try to integrate some of the host tools into the
readme instructions for building jihad. it should be as self contained to its own repo as possible
while running on a wide variety of linux distros", and "use git submodules for build dependencies
for automation". Kit: cavekit-device-build.md R11; build site Tier 84 (T-471…T-479).

**Built** (`045c0fef` … `9ff7d71a`, nothing pushed):
- T-471 `045c0fef`: the build scripts read only the repository (the `../toolchains`,
  `../mochi-sampler`, `../../webos-stacks` fallbacks and the checkout-folder paths are gone;
  `build-webos` lives inside, git-ignored). Mochi's BUNDLED-VERSIONS names repository-relative
  paths, not the builder's home.
- T-472 `61fe5974`, `f94af9c9`, `9ff7d71a`: submodules `third_party/{crosstool-ng, libpbnjson, yajl,
  npapi-headers, webos-sdk-redux (shallow), pulseaudio (shallow)}` and `build/webos-oe/build-webos`
  (update=none); Jihad's own headers in `build/webos-oe/adapter-include/`; `host-path.sh` puts the
  SDK submodule's `palm-*` and `tools/host/bin` first on PATH; `gen-adapter-deps-manifest.sh
  --fetch-qt4 / --fetch-device-libs`; `gen-sysroot-manifest.sh --fetch-device-libs / --assemble`
  applying `arm-sysroot.recipe` (glibc 2.19 removed, `/lib` copied into `/usr/lib`, six symlinks,
  PulseAudio 0.9.22's headers) and refusing a tree whose digest differs; `toolchain/build.sh` builds
  crosstool-NG from the submodule.
- T-473 `e1ae67c0`: `fetch-pdk.sh` downloads HP's `palm-sdk_3.0.5-svn528736-pho676_i386.deb` from
  the Internet Archive (item `webOSLegacySDK`) and checks its sha256.
- T-474 `00a82f35`: `host-tools/Dockerfile` (32-bit libc, Java, binutils), `in-container.sh` (the
  repository mounted at its own path; `--arm` for the engine/daemon container), `build-all-device.sh`
  as the single entry point that fetches what is missing.
- T-475 `e3a5f4fc`: `tools/host/build-novacom.sh`. T-476 `e0f38f07`: `tools/device/`,
  `tools/test-servers/`, `tools/review/`. T-477 `5cace42e`: README "Building", DEVICE-BUILD.md,
  TOOLCHAIN.md.

**Verified, byte for byte:** the adapter (gcc 4.3.3, and the gcc 9 alternate) from the submodules,
in the container too; the three packages identical in content, host and container; the daemon
`06e75a68` through `in-container.sh --arm`; the Qt4 headers and the seven device libraries equal to
their pins; the sysroot assembled by the recipe digest-identical to the tree every build used; the
PDK from the Internet Archive identical to the copy in use; the toolchain rebuilt from the submodule:
same version string, identical compiler output, byte-identical `libc-2.23.so`, `ld-2.23.so` and
`libstdc++`, 24 of 5,652 files differ (timestamps, generated headers, logs).

**The clean-clone run** (`git clone --recurse-submodules` of this repository into
`Jihad/.jihad-cleanclone-test`, then `build-all-device.sh`; logs `Jihad/.jihad-cleanclone-build*.log`):
- The device phase matched all eight libraries. Then 32 of the 187 sysroot packages answered 404:
  archive.debian.org's CDN serves cached 404s for files the pool lists (trap below). `9ff7d71a`
  retries with a cache-buster; all 187 then came and `--check` passed.
- The engine build (hours) had run seven minutes when the PC went down (08:06 local). **Resumed at
  09:45 local, detached** (`setsid nohup bash build/webos-oe/build-all-device.sh`, log
  `.jihad-cleanclone-build3.log`); `mach build` continues from the object directory. When it ends,
  compare the clone's daemon, adapter and packages with the ones here (daemon `06e75a68`, adapter
  `4f603df3`, `build/webos-oe/out-all/`) and record the result under T-474 and R11. libxul need not
  match byte for byte (build paths); the daemon and the adapter must.

**The reboot (between 08:02 and 09:22 local) killed** the clean-clone build (resumed), the
inspector's Tier 84 review (its transcript stops mid-read, no verdict; relaunched at 09:46 on
`b37795fb..9ff7d71a`, T-479), and the `wormhole-rs send` of the Relay-scripts request (code
`76-almighty-briefcase` is dead; **resent as `11-informant-upshot`**;
`~/Documents/jihad-request-2026-10-14.tar` is the copy). T-478 asks the server agent for
`~/squid-hardening/jihad-splice.sh` and `hide-client-addresses.sh` unchanged, with sha256s, for
`deploy/relay/` with a README.

**Device:** read-only gets over novacom only (the eight libraries, twice); nothing installed; all
three variants on daemon `06e75a68`, `/` read-only, as the night delta left it. After the reboot
novacomd runs from `/usr/local/bin` (the repository's `tools/host/bin` one is the same source).

**Not committed, on purpose:** `.cavekit/config` carries a JSON block (session_budget) the owner
added; left alone.

**Open:** the clean-clone build's end (T-474's last box); the inspector's verdict and fixes (T-479);
the server's reply (T-478); the finger round (deferred, by the owner's word).

## 2026-10-14 delta — the site's round-24 update is live; T-470 done

**The server's reply** (`4-souvenir-bluebird`, kept as `~/Documents/jihad-reply-2026-10-14.tar`,
with the full deploy log): `f9bcb79` went live 2026-10-14 10:26 UTC through deploy-site.sh;
`www.prev` is `d9359ea`.
- install.sh: `… addons.riverstonerelay.org.conf is already the repository's; its hash is kept in
  /var/lib/riverstone-addons/site-block.sha256`. No `.new` or `.prev` written.
- The import: the five MPL Personas `updated (1.0), its pictures as they were`; the other 34
  unchanged.
- Smoke test on the server (`RS_SMOKE_CONNECT=127.0.0.1:443`): 43/43, exit 0. 39 Personas listed,
  0 hidden; the fail2ban jail empty.
- The feed check: `39 of 39`; Aurora Silk `https://mozilla.org/MPL/2.0/
  https://addons.riverstonerelay.org/credits/personas.txt 1.0`.
- Not tested on the server: the panel redirect and login timing (the panel's allowlist answers
  403 first) and the 503 (the live database was not stopped). The PC's PHP 8.4 tests stand.

**Checked from the PC** (through Cloudflare, no `RS_SMOKE_CONNECT`):
- The smoke test: 43/43, exit 0.
- The feed: 39 of 39, and every Persona's `homepageURL` equals its `sourceURL` (by design in
  classPersona.php). The server thought the other 34 had an empty one; the live feed shows none
  empty.

**Recorded:** T-470 DONE in build-site.md; cavekit-addons-site.md R5, R6 and R10 evidence and
changelog. R10's smoke criterion stays [~]: a colour Persona worn in Pale Moon and on the TouchPad
from the live site is still the owner's.

**To the server:** `jihad-confirm-2026-10-14` (CONFIRM.md: confirmed, homepageURL is meant, delete
this round's incoming and outgoing folders, keep `www.prev`). Wormhole code **6-resistor-dragnet**,
received 10:42 UTC; no reply needed. Copy in `~/Documents/jihad-confirm-2026-10-14.tar`.

**Device:** not touched today; as the night delta below left it.

**Open:** the finger round (docs/FINGER-TESTS.md; deferred, by the owner's word). Nothing is
pending on the server. Codex owes no review.

## 2026-10-13 (night) delta — review round 24: the inspector does Codex's owed review

**The owner:** "do the codex review with the cavekit 3.1 backup inspector agent instead. defer all
finger tests. remove leftover mojo file." Codex is no longer owed anything: T-456 and T-466 are
done by the inspector.

**Reviewed** (five inspectors in parallel, read-only):
- Jihad: `4e480610..6e7b31a0` (Tier 78), `6e7b31a0..5db7860c` (round 22), `5db7860c..9a38a708`
  (Tier 83).
- The site: `9e5521b..d9359ea` (deploy kit and credits) and `upstream/TRUNK..d9359ea` (the PHP fork).

**Results.** Tier 83: REQUEST CHANGES (1 P1, 1 P2, 5 P3). Everything else: APPROVE with P3s. All
fixed:
- **Jihad, `cfbfbcf2` (T-469).** Details in impl-review-findings-6.md, round 24.
  - **P1:** a router's certificate accepted with Trust Always lands in Certificate Manager's store
    and says cA=TRUE. R4 would have made it a root for every site at the next start. Now R4 takes
    only roots: self-issued, keyCertSign, no subjectAltName or extendedKeyUsage. It also never takes
    a certificate the daemon's SSL dialog installed: the daemon raises `jihad-platform-cert`, and
    the SHA-256 goes into `jihad.security.webos_certs.accepted`.
  - **P2:** a blob: frame raised the CA question. The question now needs a one-use offer from a CA
    certificate opened as the page itself.
  - **Also:** the proxy-login marker is now "[proxy] ". webOS's proxy setting keeps its last plan
    when a read fails. The gallery offers the bundled set. Link buttons are 44 px. The kits are
    brought up to date.
  - **Rejected:** matching removed roots by subject and key would refuse GTS R1–R4, GlobalSign and
    Firmaprofesional (in dead-ends.md).
- **The site, `71dd173` and `f9bcb79` (T-470).**
  - install.sh keeps an owner's edited site block. DEPLOY.md step 11 is corrected.
  - The MPL Personas have their licence and source links.
  - The panel's open redirect is closed, and a database outage answers 503.
  - The feed's order and per_page are fixed, and login timing no longer reveals user names.
  - Local copy: smoke test 43/43, and each fix checked.

**On the device** (CE 3.1.0; all three on daemon `06e75a68`, `jihadCerts.js` `7ee7ae12`):
- R4 still trusts the same 5 roots.
- Three certificates placed in Certificate Manager's store:
  - a router's with an IP SAN: skipped as siteLike;
  - one without keyUsage: skipped as noCertSign;
  - a CA with keyCertSign: trusted. Removed again afterwards.
- Trust Once on a router-certificate site logged the marker, and the session serial was swept.
- A blob: CA frame: refused, no dialog.
- The test CA as an HTTP link: asks ("Offered by 192.168.1.245:8896").
- A router certificate as a link: refused.
- Proxy logins read "The proxy …" in Enyo and Mochi; Mojo's sheet reads "[proxy] …".
- The Enyo hook gained `D` (report open dialogs) and `VN` (answer the SSL dialog).

**Not shown on the device:**
- The gallery's bundled offer: every profile already has edition 8, so only a fresh profile shows
  it.
- jihadProxy's keep-last: a failed read cannot be brought about on demand.
- The 44 px buttons: in the finger round.

**The server:** the site update is sent as `jihad-site-2026-10-13c` (SITE.md plus
`riverstone-addons-f9bcb79.tar.gz`, sha256 `13b43fe2…`), wormhole code **5-stupendous-solo**,
received 15:36. The
reply should give install.sh's site-block line, the import of the five MPL Personas (updated at
1.0), the smoke test, and the feed check (`39 of 39`, Aurora Silk's links).

**Device state as left**
- All three on daemon `06e75a68`, no proxy, no hooks, `/` read-only.
- Mojo's leftover `app/assistants/JihadSelfTest.js` (evening delta) is removed: no `*SelfTest*`
  file in any of the three.
- Certificate Manager's store as before: 0 files in /var/ssl/certs, 190 links.
- The test fingerprint pref is cleared, and the device's /tmp test files are deleted.
- LunaSysMgr restarted.

**Open:** the server's reply to `5-stupendous-solo` (T-470), then the finger round (deferred, by the
owner's word).

## 2026-10-13 (evening) delta — the Relay hides users' addresses; T-465 withdrawn

**The owner:** "I do want the relay to hide users addresses, and I want T-465 fixed."

**The Relay and users' addresses (T-468, waiting on the server):**
- Measured earlier today: through the Relay, http://httpbin.org/ip showed the user's home address
  ahead of the server's. Squid's `forwarded_for` is at its default, so `X-Forwarded-For` names the user
  on plain http, and on every https request it re-signs for other webOS clients. Jihad's spliced
  https was never affected.
- Sent as `jihad-relay-2026-10-13b` (RELAY2.md plus `riverstone-addons-d9359ea.tar.gz`, sha256
  `ca773d7a…`), wormhole code **18-hazardous-classroom**, received 13:35. It asks for
  `forwarded_for delete`, with `curl` checks before and after (from the server the client is
  127.0.0.1). It also asks whether the archive peer on :3130 uses the header, and what Squid's access
  log keeps about clients (report only; the owner decides). The site update (`d9359ea`, install.sh's
  site-block line) rides along.
- **The reply** (`~/Documents/jihad-reply-2026-10-13c.tar`, code 7-repellent-eyeglass):
  - `forwarded_for delete` is live since 18:12 UTC (`squid.conf` line 103, above `cache deny all`).
    Parse was clean, and Squid was reconfigured in place.
  - From 127.0.0.1, plain http and bumped https went from `127.0.0.1,116.202.108.111` to
    `116.202.108.111`; spliced (Jihad's UA) was unchanged.
  - Rollback: `doas bash ~/squid-hardening/hide-client-addresses.sh --undo`, or the backup
    `squid.conf.bak.2026-10-13-xff`.
  - The archive (:3130) and setup (:3129) servers never read the header and log nothing.
  - `d9359ea` is live (18:13), with install.sh's new line printed; smoke 43/43. `www.prev` is
    `68caed1`.
- **On the device (Enyo, the Relay chosen):** http://httpbin.org/ip shows only `116.202.108.111`, and
  httpbin still sees Squid's `Cache-Control` (so the page went through the Relay). R2's criterion
  and T-468 are closed. Enyo is back on no proxy.
- **The access log: the owner chose to keep it as it is** (option 1, 2026-10-13). Nothing goes to
  the server. What it holds: Squid's default `access_log` records
  every client's address (field 3) with time, URL (a bumped https request's full URL; a spliced one
  only `CONNECT host:443`), status and bytes. `cache.log` names addresses in some errors.
  - Rotation is by size: logrotate hourly, `size 4500M`, `rotate 2`. That keeps roughly a week to
    ten days on disk (~2 GB a day).
  - The server's abuse handling runs on those addresses: the bans of 06-08, 07-18 and 08-24 came
    from them.
  - Options:
    - keep as is;
    - shorten it, e.g. rotate daily and keep 1–2 days;
    - Squid's `client_netmask 255.255.255.0`, which logs only each client's /24 (abuse handling by
      network, not by address);
    - no address at all.

**T-465 withdrawn: not a redraw bug.**
- Both "old picture" sightings were screenshots taken before the pick ran. `card-selftest.sh run`
  shoots `seconds` after the launch: `page:w10;587,595;w2;s2;w6` with 30 s put the pick at about 30 s.
- Replayed exactly on today's build: the 30 s shot shows the old state, and the pick is logged after
  it; the same steps with 40 s show the new one.
- 15 of 15 picks given time redrew within a second: Enyo and Mochi; No proxy ↔ Relay, My own proxy →
  Relay, and the original Mochi case (own proxy saved, page scrolled deep, shrinks on the pick). The
  adapter's paint log showed every `msgPainted` followed by a paint.
- **`card-selftest.sh run` now prints the shot's UTC time and marks hook lines logged after it**
  (`(after the screenshot)`). If the step a picture should show is marked, the picture is from before
  it. Trap recorded in `context/impl/dead-ends.md`.

**Device state as left**
- All three on the same build (daemon `1a831adc`). No proxy, the adapter paint logs off (gates and
  logs removed), `/` read-only.
- Enyo and Mochi hooks restored (LunaSysMgr restarted).
- **Mojo still has `app/assistants/JihadSelfTest.js` on the device**, from the 2026-10-13 morning
  login test. It is not loaded (its `sources.json` names no hook). The earlier "no test hooks" check
  missed it: BusyBox `find -name '*selftest*'` is case-sensitive. My `rm` was refused by the
  permission classifier; it goes with the next Mojo install, or `card-selftest.sh mojo restore`, or
  the owner removes it.

**Open:** Codex on Tier 83 after Oct 18th, 11:59
AM (T-466, now including `card-selftest.sh` and the site to `d9359ea`); the finger round.

## 2026-10-13 (later) delta — Tier 83: proxies and webOS's certificates

**The owner:** "add support for riverstone relay proxy, and webone, and self hosted proxies in jihad.
also add support for system certificates including community patches if installed." Their answers:
- webOS's certificates: "Added + patched" (not HP's stock roots, not Mozilla-removed ones).
- The Relay: HTTPS passes through untouched. Later the same day: "make using riverstone relay ca an
  option if riverstone relay proxy is installed but off by default".
- The Relay is open (no login).
- A proxy's CA: ask when it is opened.
- Default: No proxy.

The kit is `context/kits/cavekit-proxies-certs.md`; build site Tier 83 (T-457..T-467).

**Built** (Jihad `e223591f`, `9394c08b`, records `b33d5524`; nothing pushed)
- **Settings → Advanced → Proxy:** No proxy (now the engine default too), Use webOS's proxy setting,
  Riverstone Relay, WebOne, My own proxy (HTTP/HTTPS/SOCKS, a direct list), Automatic configuration
  URL.
  - The engine's "system proxy" (type 5) does nothing in the headless build and is gone.
  - webOS's setting: the daemon reads `com.palm.connectionmanager/getNwProxiesConfig` on its own Luna
    connection at start, at every card connect, and when the section is shown.
    `components/jihadProxy.js` applies it.
- **Settings → Security → Certificates** (`components/jihadCerts.js`): at the first page the daemon
  raises `jihad-nss-ready`, and the v3 CAs (basicConstraints cA=TRUE) in webOS's stores are trusted in
  memory, except:
  - HP's 3.0.5 roots;
  - roots Mozilla removed;
  - roots Jihad already has;
  - expired ones;
  - any squid-for-webos CA.

  The lists come from HP's doctor and CCADB (`render/goanna/certs/make-cert-lists.py`). On the CE 3.1.0
  TouchPad it trusts the 5 roots newer than Jihad's NSS (TrustAsia ×2, OISTE ×2, SwissSign 2022-1).
- **The Relay's CA:** pinned in the component; trusted only with the switch on and the Relay in use.
- **Opening a CA certificate asks on the card** (a JS `nsICertificateDialogs`). The question names who
  offered it and only appears for the page itself, never a frame. WebOne's download-marked CA opens
  too. Added CAs are listed with Remove.
- **A 407 names the proxy** (Enyo and Mochi say "The proxy …"; Mojo's webOS sheet is titled "proxy …").
- **Test tools:** `render/goanna/test/jihad-test-proxy.py` (logging proxy; `--auth`; `--mitm` with a
  test CA, serving `/test-ca.crt` and `/proxy.pac`). The Enyo hook gained `W<user>:<pass>` (answer the
  login dialog).

**Verified on the device** (CE 3.1.0; Enyo throughout, Mochi and Mojo for the import, the sections
and a login proxy; kit evidence per criterion):
- **Certificates:** the five roots trusted; nothing written to cert9.db; the SwissSign 2022-1 test site
  loads with the switch on and fails off (TLS sessions cleared through the daemon); a CA in
  Certificate Manager's store trusted after a start and gone after removal; a v1 self-signed
  certificate skipped.
- **Proxies:** manual, PAC, webOS's setting (set with `configureNwProxies`, then cleared), a login
  proxy, WebOne 0.18.3 (PC container; its CA from its link, then https through it), and the Relay
  (re-signing; fails with its CA off, loads on).
- **Refusals:** the Relay's CA from a link, a v1 certificate, certificate frames; "Offered by" shown.

**Review round 23** (inspector; Codex out until Oct 18th): REQUEST CHANGES, with 1 P1 (v1 self-signed
taken as a root), 4 P2 and 10 P3; all fixed or noted in `9394c08b`, and device-checked. The site's 3
P3s are fixed in `68caed1`. Details in impl-review-findings-6.md, round 23.

**Found on the way**
- JS components are read as **Latin-1**: non-ASCII in their strings came out garbled (the print
  status's "…", the Persona importer's BOM strip). They are escaped now. **Use `\u` escapes in
  components.**
- Reinstalling over an adapter LunaSysMgr had mapped left `/` read-write (a deleted file still open).
  The install scripts now leave a byte-identical adapter alone; Mochi, Mojo and Enyo pushes all left
  `/` read-only.
- **Open, T-465:** after picking Riverstone Relay in a card's drop-down (the page grows), the card
  keeps its old picture, its own list included, until the next touch (Enyo, Mochi). The daemon did
  paint. A page growing by itself redraws fine (`/media/internal/jihad-grow.html`, kept for this).

**Server** (Riverstone-Addons `c322904`, `68caed1` on `jihad`, not pushed)
- The server's round-22 reply (`~/Documents/jihad-reply-2026-10-13.tar`): `057dbad` live, smoke 43/43,
  migrate silent. Its two suggestions are done:
  - install.sh replaces an untouched site block in place (a stamped hash), `.new` only for an edited
    one;
  - DEPLOY.md notes `default_server`.
- Sent as `jihad-relay-2026-10-13` (RELAY.md plus `riverstone-addons-68caed1.tar.gz`, sha256
  `df511346…`), wormhole code **7-consensus-backward**; received 12:52 (the sender exited 0 after
  connecting directly to the server). It holds:
  - the Squid rule `acl jihad_browser browser JihadBrowser/` + `ssl_bump splice jihad_browser`
    above the bump rules, with checks;
  - the site update.
- **The reply** (`~/Documents/jihad-reply-2026-10-13b.tar`, code 7-performance-bedlamp):
  - The Relay rule is live since 17:07 UTC: `squid.conf` lines 31–33, above `ssl_bump peek step1`.
    `squid -k parse` is clean, and Squid was reconfigured in place (pid 2631). Through the Relay,
    example.com's issuer is Cloudflare TLS Issuing ECC CA 3 for `JihadBrowser/1.0` and `squid-proxy`
    for any other agent. Rollback: `~/squid-hardening/jihad-splice.sh --undo`, or either
    `squid.conf.bak.2026-10-13-jihad*`.
  - Note for later checks: `curl -v` prints `issuer:` only after a good handshake, so the
    bumped case needs `-k`.
  - `68caed1` is live (17:06), smoke 43/43, the catalogue unchanged. `site-block.sha256` was
    written, equal to the live block. `www.prev` is `057dbad`.
  - Its suggestion, a line when the block is already the repository's, is done in Riverstone-Addons
    `d9359ea`, not deployed: it rides the next site update.
- **On the device (Enyo, the Relay chosen, its CA off):**
  - https://example.com/ loads, and its padlock names Cloudflare TLS Issuing ECC CA 3 (TLS 1.3).
  - http://httpbin.org/ip shows `108.52.189.109, 116.202.108.111`; https shows only the Relay's
    address, with no Squid header.
  - R2 is met. Squid forwards the client's address on plain http (`forwarded_for` at its
    default): the server's business, noted for the owner.

**Device state as left**
- All three pushed from the same build: daemon `1a831adc`, `jihadCerts.js` `cfb5cda3`, engine
  unchanged. Daemons running, `/` read-only, no test hooks; LunaSysMgr restarted.
- No proxy in all three, no Jihad-added CAs; the webOS-certificates switch at its default (on).
  webOS's own proxy setting empty.
- Default look in all three.
- Test assets on `/media/internal`: `jihad-modern-web.html`, `jihad-blur-order.html`,
  `jihad-grow.html` (T-465).

**Open** (superseded by the evening delta above: T-465 withdrawn)
- Codex on Tier 83 and round 22 after Oct 18th, 11:59 AM (T-456, T-466).
- The finger round (`docs/FINGER-TESTS.md`, a proxies section added).
- The desktop build on the new engine.

## 2026-10-13 delta — Tier 82: review round 22 (the inspector; Codex out until Oct 18th, 11:59 AM)

**Codex** ran out at 22:32 on all four ranges of `scratchpad/codex/r22.sh` (146k tokens on the first,
nothing written). Next retry: **Oct 18th, 2026 11:59 AM**, then run the same four ranges
(T-456). The inspector reviewed what no one had: Jihad `a90b7fe3..0821484f`, Jihad `23ffd9af` (the
engine update) and Riverstone-Addons `d66fbc5..jihad`. All three APPROVE; every finding was checked
against the code and fixed or noted (context/impl/impl-review-findings-6.md, round 22).

**Fixed and verified on the device**
- **Keyboard-down blur:** `change` now fires before `blur`. Enyo: a test page's title read
  `order:focus,input,change,blur` after the system put the keyboard away (`enyo.keyboard.forceHide`);
  the daemon's window went 942 → 651 → 942.
- **Settings fonts:**
  - Names are stored as Unicode (`nsISupportsString`). Georgia was written to the profile, and
    Restore left no `font.` pref.
  - The 2 px minimum size is sorted into the list.
  - "Noto Sans Thai" is not a phantom: `/usr/share/fonts/HeiT_nb.ttf` is that font, so the filter
    was right and the kit's note was wrong.
- **Deep links and anchors at load:** the daemon sent a page-made scroll before the page's new
  size, so the card clamped it to the top. The size now goes first. Enyo and Mochi open
  `about:settings#pane=content&section=fonts` on Fonts & Colors.
- **about:addons:** only the setting types the manager knows are laid out. The device check caught
  the first version breaking Palefill's checkbox row, which is now fixed.
- **Card pictures:**
  - The gallery swaps only the pictures that changed, so no card is redrawn.
  - The queue restarts itself.
  - Small headers get a `.small` mark, and failed decodes are not retried until restart.
  - Checked by deleting one picture: it was made again, with no error.
- **Mojo:**
  - The keyboard-away mark is tied to the page `openUrl` opened.
  - **New:** a card opened on a page no longer comes up with the keyboard over it. The start page
    still focuses the address.
- **Engine tooling:**
  - `update-engine.sh` refuses to start unless the branch is at `UXP_PIN` and the queue matches it.
  - `--finish` checks first and can be re-run; `--abort` cannot delete the branch once finishing.
  - `pins()` checks every file before writing; `.gitmodules`' branch is now a pin.
  - The checker covers `loadURI`, `ResizeReflowIgnoreOverride` and 60 app units, and reads ICU from
    the pins. `LoadURIPlain` wraps the last positional call.
  - Checks: 0 FAIL, 0 WARN; pins agree; the start path stopped at "already on RB_20261006".
- **R8's missing device checks:**
  - Mochi and Mojo: howsmyssl TLS 1.3 "Good", Palefill 1.30 enabled, about:config, about:settings,
    and a Persona worn and taken off.
  - Enyo: about:addons and about:settings.
- **Install scripts:** one push left `/` rw ("Device or resource busy" right after ls-hubd and db8;
  the later pushes then kept it rw). The restore is now retried for about 10 s; tested on BusyBox.
  All three were pushed again from a read-only `/` and came back read-only.

**Site (Riverstone-Addons `057dbad`, branch jihad, not pushed):**
- Migration 002's key is retried until it holds.
- The importer updates a Persona whose id is taken.
- The smoke test runs end to end on the server and is stricter on the feed.
- :443 answers only `addons.riverstonerelay.org`.
- Tested on the local copy and a throwaway nginx.
- Sent to the server agent as `jihad-followup-2026-10-13` (FOLLOWUP.md, package sha256 `a5097cde…`)
  and **received at 08:02** with code `4-revenue-transit` (direct connection, wormhole-rs exit 0).
  Earlier codes all lapsed unreceived: the public rendezvous server answered 502 and reset
  `9-determine-algol` and `16-hazardous-suspense`; `597-sympathy-checkup` hit its time limit;
  `4-october-fallout` was replaced at the owner's request. Its `install.sh` keeps the server's site
  block, so the host check is merged there by hand (the steps say how).

**Not fixed, noted:**
- Following the same settings deep link again while it is the address does nothing. An about: page
  cannot `replaceState` (UXP's docshell), and replacing the fragment would scroll.
- A desktop test of the fonts section waits for the desktop build on RB_20261006.

**Device state as left:**
- All three pushed from the same build: daemon `7b02e00b`, engine `jihad/uxp-RB_20261006`.
- Daemons running, `/` read-only, no test hooks; LunaSysMgr restarted after the last push.
- Default look in all three; no `font.` prefs; `:has()` off.
- Test assets on `/media/internal`: `jihad-modern-web.html`, `jihad-blur-order.html`.

**The server's reply** (`~/Documents/jihad-reply-2026-10-13.tar`: REPLY.md and the deploy log): `057dbad`
live 2026-10-13 13:10 UTC; smoke test 43/43 twice; the feed 39 of 39; `migrate.sh` silent (the
`uq_browserId` key is there); the host check merged (helper `merge-site-block.sh`, the old block kept
as `.conf.prev`). Step 4 printed 0, but another site's page answered: nginx there has an explicit
`default_server` on :443 (`share.riverstonerelay.org`), so the host check is defence in depth and
never fires. Its two suggestions for the next site package (T-463):
1. install.sh should replace an unedited site block in place (compare with the previous copy's
   version or a stamped hash) and write `.new` only for an edited one.
2. DEPLOY.md should tell the reader to check `nginx -T | grep default_server` on :443.

**Open:**
- Codex on round 22's ranges after Oct 18th, 11:59 AM.
- T-463: the server's two suggestions, in the next site package.
- The finger round (`docs/FINGER-TESTS.md`, three tests added).
- The desktop build on the new engine.

## 2026-10-12 (night, later) delta — Tier 81: the engine on UXP RB_20261006

**The owner:** "Proceed with the UXP update, with a focus on making future updates easier, and
optimizing the code where possible, while supporting modern web standards. target the latest
release".

**Done** (docs/ENGINE.md has the whole story)
- **Engine:** on UXP release `RB_20261006` (was master `b2594a4`, 2026-06-30). Our 39 commits came
  across with no conflict, one commit per patch now (the squash of 0001–0031 was split). The six
  files both sides changed were read; only `--disable-npapi-gtk2` had to go from the mozconfigs.
  `check-engine-api.py`: 0 FAIL, and the baseline was re-written with no signature changes. The
  branch is `jihad/uxp-RB_20261006` at `706d4782ba`, not pushed.
- **Future updates are two commands:**
  - `build/engine/update-engine.sh [TAG]`: puts the queue on the release with a three-way merge,
    lists the overlapping files and runs the API check.
  - `--finish`: writes the queue again, checks out the new branch and rewrites every pin (the user
    agent, start pages and OE recipe; the bundler reads the ICU name from `engine-version.env`).
  - `UXP_TAG` is now in the pins.
  - `render/goanna/EngineCalls.h` puts the 15 fragile positional engine calls behind named
    wrappers.
- **Optimised:** a release build (dead-code removal, identical-code folding) in Thumb-2.
  - libxul, stripped: 46.2 → 30.2 MB (−35%); its code −43%.
  - Payload: 80 → 73 MB per variant.
  - Idle daemon: 33.8 MB resident, against 36 MB on the old engine.
- **Modern web, measured with `render/goanna/test/modern-web.html`:** `adoptedStyleSheets`,
  `replaceSync`, `URL.parse()` and `revert-layer` now work. `:has()` works with its new Settings
  switch, and is off by default as in upstream releases, because it is slow on some pages. TLS 1.3
  confirmed on howsmyssl.com.
- **Fixed on the way:** `postinst`/`prerm` took the initramfs `rootfs` line for a read-write `/`,
  never remounted it, and failed on a read-only root. The generator now reads the real root
  mount. The daemon includes `nsIDocument.h`, which the new `StyleSheet.h` needs.

**Verified on the device** (a full `push-variant.sh` to each)
- All three: "11 of 11 optional jihad_* exports present".
- Enyo: the feature page before and after; `:has()` switched on, then back off; TLS 1.3; a Persona
  worn and taken off; Palefill enabled; about:config; Flash at 23–25 fps.
- Mochi: the feature page. Mojo: Wikipedia.

**Device state as left:**
- All three on the new engine (bundle `71cef1fd…`; libxul from `jihad/uxp-RB_20261006`), daemons
  running, `/` read-only, no test hooks.
- Default look in all three; `:has()` off.
- `/media/internal/jihad-modern-web.html` is left in place as a test asset.

**Rollback:** the old engine build is `build/webos-oe/out-arm/obj-jihad-goanna-arm.RB-b2594a4` (with
`jihad-browserserver-arm.RB-b2594a4`). Put it back as `obj-jihad-goanna-arm`, rebundle,
`build-variant-ipk.sh`, then `push-variant.sh` each variant.

**Open:**
- Codex round 22 at 22:31 (session cron; the queue is kept out of its diff).
- The finger round (`docs/FINGER-TESTS.md`, engine section added).
- The desktop test build is not rebuilt on the new engine yet (docs/ENGINE.md §7).

## 2026-10-12 (late night) delta — Tier 80: fonts in Settings; no Persona by default; card pictures in the background

**The owner's rules this evening (both in auto-memory):**
- All finger tests wait for one round at the end, collected in `docs/FINGER-TESTS.md`.
- No Persona is worn by default in any variant. Tests may wear one, but put every variant back to
  the Default look afterwards.

**Done:**
- **Fonts (T-438, `11f09e07`, preferences-ui R9).** Settings → Content → Fonts & Colors has fonts per
  script, as Pale Moon's and Basilisk's Fonts & Colors and Advanced fonts dialog offer them: the
  engine's own list of installed fonts, a sample line under each, and Restore default fonts. The
  page link `about:settings#pane=content&section=fonts` opens the section.
  - Licensing: no font is shipped. The device's fonts are used in place: HP's Prelude family, the
    Microsoft core fonts, and the CJK fonts webOS carries. The code is our own MPL-2.0.
  - Device, Enyo: Georgia was picked for Serif and the serif text was drawn in it; Restore default
    fonts brought back Times New Roman. The section draws correctly in all three variants.
- **Default look (T-440, `97f5e871`).** The test Personas were taken off in all three variants.
  Fresh profiles already wore none: nothing sets `isThemeSelected`.
- **Card pictures (T-441, `97f5e871`).**
  - The cause: making pictures inside the gallery's own request held it 200–600 ms a card, the
    budget ran out by the eighth, and decodes failed under image-cache pressure. Carbon Light kept
    its full header, the one the owner saw flashing.
  - The fix: a background queue makes them one at a time, takes the size from the decode, writes
    natively and discards each decode.
  - Device, Mojo: all 16 made in one opening; every card drawn.
  - Mojo ignores `palm-launch`'s target parameter, so open its pages through the test hook.
- **Server.** It replied (`41-savagery-shamrock`, kept in `scratchpad/server-reply/`): package
  `5c1d54c` is live, migrations 001 and 002 are in, 24 Personas were imported (39 listed), the
  smoke test passes, and the credits are served. Its notes:
  - the Persona list's column drift: fixed (Riverstone-Addons `f148f1e`, which also records the
    deploy in DEPLOY.md);
  - Free Palestine's `license` stays a sentence, because the site's card shows that field as its
    credit;
  - Free Palestine's id matches in both repositories.
  - Nothing more for the server until Codex round 22.

**Device state as left:**
- All three variants have the same `deviceroot/hl` contents (the chrome scripts are those of
  `11f09e07`; `push-engine-update.sh` prints the id); daemon `644eba8a…`; libxul unchanged.
- No test hooks.
- Default look in all three (no Persona worn).
- Enyo's Western font settings are at their defaults (Restore default fonts was run after the
  Georgia test).

**Open:** Codex round 22 at 22:31 (session cron), then the finger round when the owner calls it.

## 2026-10-12 (night) delta — Tier 79: the owner's evening list; review rounds 20–21

**The owner's list**
- Select All in the URL bar's Cut/Copy bubble.
- Momentum on Settings and about:personas.
- Personas flashing (Carbon Light 2.0).
- The keyboard down when Settings or about:personas opens.
- Extension settings cut off.
- A caret left in about:addons' search field after the keyboard closes.
- Typing in text boxes works (the owner's finger).

**Done (Jihad `272ce0cd`)**
- **Keyboard down on Jihad's pages:** opening about:settings, about:preferences, about:personas or
  about:addons from the address field or the app menu takes the focus off the address field.
  - Enyo blurs in `Browser.urlChanged`.
  - Mochi blurs in `keyboardAwayFor`, from `openUrl` and `urlChanged`.
  - Mojo blurs in `keyboardAwayFor`, from `openUrl` and on arriving by a link.
- **No caret left behind:** the daemon clears the page's focus when the window grows back by 120 px
  or more at the same width while a field is focused (`BlurFocusedEditable`). The engine's blur
  then reaches the shell as editor-unfocused.
- **Card pictures:** an installed Persona's card draws an 800 px copy of its picture
  (`<24 hex>-thumb.jpg` in `jihad-themes`), made at most 1.2 s' worth per opening and pruned.
- **Add-on preferences:** each preference is its own block, text fields are dark, and the
  desktop margins are trimmed.
- **Mochi flicks:** Mochi now defines `Mojo.handleGesture`, LunaSysMgr's callback for a card's
  gestures. Enyo 1 has it and Enyo 2 lacks it, so the earlier DOM `flick` listener could never fire.
  Flicks are passed in whole numbers.
- **Inspector round 20, fixed:**
  - about:addons measures only the view it shows;
  - a page's own scroll jump within 300 ms of a pan is now applied instead of lost;
  - CREDITS covers the README strip's CC pictures;
  - AMO card state, https-only redirects, and a full /tmp are handled;
  - formerly bundled Personas keep their licence lines;
  - the README is up to date;
  - dead code removed.
- **Site agent:** fixed the site's round-20 findings (`6845226`..`d66fbc5`). Colour Personas' ids
  now come from their colours (kits updated). There is a Cloudflare real-IP conf, and the smoke
  test checks the feed contract (37/37 locally).

**Verified on the device** (bundle `219f12cd…` plus the project-drawn licence line; daemon rebuilt
with the focus and echo changes; all three variants)
- **Focus, all three:** after focusing the address field, opening a Jihad page left the focus on
  BODY; example.org left it on INPUT. In Mochi and Mojo the window grew from 705 to 996 px, so the
  keyboard went down.
- **Card pictures, Enyo:** 2, then 9 copies were made over three openings. They are real
  800x53 / 800x80 pictures, the cards draw them, and each shows its licence.
- **Preferences, Mochi (Palefill):**
  - Before: the controls ran past the right edge and the page zoomed out to 0.78.
  - After: everything is inside the page, with no sideways scrollbar.
  - The manager still scrolls its detail box down to the preferences, so the add-on's name sits
    above, in a box the card cannot pan.

**Needs a finger (the owner)**
- Flicks coast in Mochi, Enyo and Mojo on Settings and about:personas.
- Closing the keyboard over about:addons' search field leaves no caret. A scripted tap focuses the
  field but raises no keyboard.
- The flashing is gone.

**Select All (T-436, `a90b7fe3`):** it can't be added to the URL bar's Cut/Copy bubble, because
the system draws that bubble (none of the shells, Enyo 1 or LunaSysMgr's sources do). The owner
chose select-on-tap for all three:
- Enyo: `selectAllOnFocus`, already there.
- Mochi: Enyo 2's `selectOnFocus`, new.
- Mojo: `focusSelectMode`, already there.

Verified on the device with hook steps `K` (focus), `S` (selection) and `RF` (refocus with a caret
at 3, against a bare input):
- Enyo and Mochi select 0–20 of 20 while the bare input keeps its caret.
- Mojo, blurred (`B`) then focused, selects 0–20 of 20.
- Don't use `RF` on Mojo: its widget swaps the input for a div and the address empties. It was
  removed from that hook.

**Reviews:** Codex ran out again at 17:3x after 389k tokens, before writing its findings; retry
**10:29 PM**. Its notes named the focus-clearing path and the AMO install flow as the riskiest. The
inspector is reviewing in its place (round 21): Jihad `6e7b31a0..a90b7fe3`, site `26a9fdf..d66fbc5`.

**Round 21 fixed (`5ccc75a5`; site `2923301`..`5c1d54c`):**
- **Daemon:** the keyboard-down blur moved into the guarded pump (it ran page script inside a
  socket callback). A field in a frame is cleared and reported by the daemon itself.
- **Card pictures:** PNG kept PNG, 1400 px, all pruned on each opening. Device, Enyo: the 800 px
  ones are gone, the 14 Persona pictures intact, the cards drawn.
- **about:addons:** hidden settings stay hidden; checkbox titles wrap. Device, Mochi: Palefill
  still fits.
- **Shells:** Mochi's blur no longer submits a half-typed address; Mojo no longer blurs twice.
- **Site:**
  - real IP in our own server block;
  - UXP's colour grammar;
  - migration 002 (unique `browserId`);
  - smoke test 43/43 with `RS_SMOKE_CONNECT`;
  - credits served at `/credits/*.txt`.
- Free Palestine's licence line reads "based on "Village of Battir" by Labour Palestine, CC BY
  2.0" in both repos.

**Sent to the server agent:** folder `jihad-reply-2026-10-12`, holding `REPLY.md` and
`riverstone-addons-5c1d54c.tar.gz` (sha256 `40a2dd4c147a899c…`). It went over wormhole-rs with
code **46-determine-drunken**, for the owner to relay. REPLY.md has the owner's overrides, what
was done per section, the feed contract, the deploy steps, and the memory-note changes.

**Device state as left:**
- All three variants on bundle `37c3757ca422b7bfddc35373b24b98fe`, daemon `644eba8a…`; libxul
  unchanged (`ddf8cc70…`); daemons running.
- Card scripts: Mochi `JihadBrowser.js`/`JihadWebView.js` and Mojo `main-assistant.js` as in
  `5ccc75a5`; Enyo `Browser.js` as in `272ce0cd`.
- No test hooks, no user.js, no test CA; `/tmp` 1% used.
- Enyo wears Space Fantasy, and its `jihad-themes` now holds 11 card pictures beside the 14
  Persona files. Mochi wears Aurora Silk, Mojo Lime Fizz.

**Open, in order**
1. **Codex round 22 at 10:29 PM.** A session cron (one-shot, 22:31) runs
   `scratchpad/codex/r22.sh` in four slices, newest first:
   - Jihad `6e7b31a0..HEAD`;
   - site deploy;
   - Jihad `4e480610..6e7b31a0`;
   - site PHP.

   A single run burned out at 389k tokens, so the range is split. If this session has ended, run
   them by hand with `run.sh`; it now takes `HEADREF` for an end commit.
2. **Finger tests: deferred, all of them, to one round at the end** (the owner, 2026-10-12). They
   are collected in `docs/FINGER-TESTS.md`. Add new ones there; don't ask the owner piecemeal.
3. **Server:** the server agent deploys per REPLY.md.
4. **Known gaps:**
   - the same palette from AMO and from the site is two Personas;
   - a layered Persona's id comes from the merged header;
   - in about:addons, a Preferences tap scrolls the detail box past the add-on's name, which the
     card cannot pan back to.

## 2026-10-12 (evening) delta — Tier 78: the server agent's work order, the gallery, each shell's look

**The inputs**
- The owner's asks: the gallery's load flicker; each shell's own buttons; a Free Palestine Persona,
  then "an artistic depiction of palestinian land", then "photo realistic".
- The server agent's work order, `~/Documents/PROMPT-PC.md`: the gallery showing
  the site, bundling two, more catalogue formats, momentum, and about:addons in the webOS style.
- The owner's answers along the way:
  - bundle Free Palestine + Aurora Silk;
  - MIT colour palettes allowed, credited;
  - the gallery shows two previews per source, a full search of each and links to the websites,
    with the site's whole list staying on its own page;
  - addons.mozilla.org searched through its API, since its pages show this engine a robot check;
  - Personas managed in the gallery, because the card cannot scroll about:addons' lists;
  - about:addons dark, like Jihad's other pages: the light webOS look clashed.

**Done (Jihad `89571fb6`, `6128e29b`; Riverstone-Addons `b939443`..`26a9fdf`, built by a subagent to a fixed feed contract)**
- **about:personas:**
  - opens at once, and nothing moves or redraws while it loads;
  - Your Personas: wear, take off, remove (asks again), Undo in the toast, Default look, Install
    from file;
  - the bundled ones that aren't installed;
  - the site and AMO, two previews each, searched in place, each with a link to its website;
  - AMO Install fetches the theme from AMO's hosts only;
  - `#site-q=WORDS` links to a site search.
- **Bundle:** Free Palestine (from the CC BY 2.0 photo "Village of Battir" by Labour Palestine,
  credited) and Aurora Silk, edition 8. The rest are in the site's `catalogue/`, and a push now
  removes no-longer-bundled pictures from the device.
- **Look:** each shell's buttons on Settings, about:personas and about:addons (`shell.js`/`shell.css`,
  from `JIHAD_BS_NAME`). The settings tabs wrap. about:addons is dark with light text, the shell's
  buttons, toolbar buttons and dropdowns, and links drawn as links. Its Personas category is the worn
  one, Default look and a link to the gallery. The site's new discover pane is darkened inside it.
- **Scrolling:**
  - the daemon echoes no scroll while the card streams positions (an echo reset coasts on
    zoom-1 pages);
  - Mochi forwards flicks;
  - about:addons' root grows to the length of the list it shows, so the card can pan it.
- **Mojo:** the lost-connection panel floats under the bar instead of moving it.
- **Site:**
  - migration 001 (kind, colors);
  - the importer's three kinds (a colour theme gets a drawn header, layered ones are merged);
  - the feed's `kind`/`colors` strings;
  - 23 MIT palettes;
  - the discover pane in the Jihad skin;
  - the panel's text;
  - fail2ban's include;
  - DEPLOY.md's "The update of 2026-10-12".

**Verified on the device** (bundles up to `cddf3ea3…`, daemon `d200a97f…`, all three)
- **Gallery, Enyo:** the gallery against the live site and AMO; an AMO install through the confirm;
  Catppuccin Mocha from the local copy colouring the toolbar. Both profile tests were put back
  md5-identical.
- **Buttons and about:addons:** in all three.
- **Mojo:** the bar holds still during a lost connection.

**Needs a finger (the owner):** flicks coast on about:personas and Settings (Enyo, Mochi, Mojo); a
long about:addons list pans; typing a search.

**Device state as left:** all three on bundle `cddf3ea3941af6d8c055d7490c76d56e`, daemon
`d200a97f…` (libxul unchanged), daemons running; no test hooks, no user.js, no test CA; `/tmp` holds
nothing of ours; Enyo wears Space Fantasy (profile md5-identical to before the tests), Mochi Aurora
Silk, Mojo Lime Fizz; each profile has Free Palestine added (not worn). Local copy running with the
catalogue imported (40 Personas).

**Open, in order**
1. The inspector on both ranges (running), then Codex at 5:29 PM on the same ranges. Fix, record.
2. Pack the site (the catalogue travels inside it), write the reply to the server agent, send both
   with one wormhole code for the owner to relay.

## 2026-10-12 (later) delta — Settings: Personas, Extensions and Plugins, one button each

**Done** (`7cd6a158` and the round-19 fixes after it; `cavekit-preferences-ui.md` R8, build site
Tier 77, all criteria met). The owner asked for:
- a clear route to about:personas and extensions in Settings on all three variants;
- the extension not named as the row's subheading;
- plugins with the Flash Player's details;
- one button per row.

The Browser pane of about:settings now starts with a "Personas, Extensions and Plugins" group (blue
buttons). It replaces the old Appearance group:
- **Personas:** what is worn and how many are installed. **Browse Personas** opens about:personas,
  whose "Personas manager" link opens about:addons on its Personas list (take off, remove, Undo).
- **Extensions:** "Add features to web pages and to the browser. N installed" (and how many are
  off). **Manage Extensions** opens about:addons on its Extensions list.
- **Plugins:** "Adobe Flash Player 10.3 d185, on. From the HP Flash plugin installed on this
  device." **Manage Plugins** opens about:addons on its Plugins list.

**The inspector (round 19):** APPROVE, with 1 P2 and 4 P3, all fixed.
- Flash on "Ask to Activate" never plays here. The row now says so; the Content pane's Flash row shows
  it instead of a blank list; and the daemon's `getFlash` reports only state 2 as on, which needed a
  daemon rebuild.
- About reads the plugin host, so a Flash that is off no longer reads "not installed".
- The kits were updated for the new route.
- `render/goanna/test/prefs-addons-rows.test.js` covers the wordings (8 cases).
- The buttons are no longer the red of a confirming Clear.

**Verified on the device**
- All three variants: the group renders, on a page opened through each shell's own Settings entry,
  and each button lands on its page. The taps came from the hooks, not a finger; the pages were read
  back and photographed. The final bundle was re-checked on all three.
- Enyo, with `prefs.js` edited while the daemon was stopped (then put back md5-identical): state 1
  and state 0 each read the same in all four places. The manager link lands on the Personas list.

**Open**
1. Codex on `7cd6a158` and its fixes, when credits return (5:29 PM), together with the site's PHP
   part (afternoon delta, item 1).
2. The afternoon delta's other items are unchanged.

**Device state as left**
- All three variants on bundle `23953a34e209e90c358275c5e89c0dde`, daemon `4d8502ab…` (libxul
  unchanged); daemons running.
- No test hooks (the shipped manifests were checked by md5). No user.js, no test CA.
- Enyo's `prefs.js` is as before the test; Flash is on everywhere.
- Personas as below. `/tmp` holds nothing of ours. The test hooks gained Mojo's `t` (a tap).

## 2026-10-12 (afternoon) delta — round 17 verified on the device; Codex round 18 on the deploy kit fixed

**Verified on the device** (the TouchPad connected at 12:28; one task at a time)
- Bundle `eaa828a1877aa3b441213d51b6c2524e` on all three variants (the id read back from each).
  Enyo's `BrowserApp.js` and Mojo's `main-assistant.js` (round 17's UI fixes) were pushed with
  `push-card-js.sh`, and each card's boot stamp showed in the log.
- `test-site-profile.sh` under the device's BusyBox 1.17, on a scratch app
  (`JIHAD_TEST_APP=/tmp/fakeapp`, a copy of Enyo's profile):
  - setup, a test's changes, then restore → md5-identical;
  - a stray file planted in the backup → restore refused, profile untouched;
  - a restore cut off between its moves → finished.
  Then real cycles on Enyo and Mojo: both profiles md5-identical afterwards, with no CA, no user.js
  and no backup left.
- about:personas update check (local copy): the test Persona installed at 1.0.3. The site at 1.0.2
  → "Your Personas are up to date."; at 1.0.4 → an Update card for 1.0.4.
- Enyo, on a card started on the start page with a light-field theme: the reload and stop glyphs are
  drawn ink.
- Mojo share menu: a highlighted row's label takes `popup_highlight_text`. This was read from the
  stylesheet, with the row's `selected` class set by the hook, not under a finger.
- about:personas shows "Licence: MPL-2.0" on the five project-drawn Personas.
- Test tooling, now committed:
  - Enyo hook step `G` (the glyphs; it runs on the start page);
  - Mojo hook step `H` (a submenu's colours);
  - `card-selftest.sh … run <scenario> -` launches with no address.

**Codex round 18** (credits back at 12:28). The site range was split, because it never fits in one
window:
- **`deploy/`: done.** 2 P1, 5 P2, 1 P3, all fixed in site `9e5521b` and tested on the local copy
  and scratch directories (`impl-review-findings-6.md`, round 18):
  - php-cli installed by name;
  - both nightly archives watched;
  - a Persona import changes the files and the row together or not at all;
  - the smoke test accepts the allowlist's 403;
  - the owner account change is logged;
  - the local copy imports the Personas at every start;
  - unknown install.sh arguments are refused;
  - swap-in also refuses empty directories and special files.
- **The PHP part: ran out again.** Retry at **5:29 PM, 2026-10-12**.

**Open, in order**
1. Codex on the PHP part of the site. The prompt now tells it to stay off the web:
   `DIFFOPTS=--diff-filter=d EXTRA="This part is the PHP site (everything outside deploy/, which was
   reviewed separately)." scratchpad/codex/run.sh ../Riverstone-Addons upstream/TRUNK OUT LOG . ':!deploy'
   ':!libraries' ':!*.png' ':!*.jpg' ':!*.gif' ':!*.ico'`. Then fix, record, and stop the local
   copy (`deploy/local/down.sh`, no wipe).
2. The deploy guide: the copy sent with round 17 (`41-confidence-breakup`) timed out unreceived.
   DEPLOY.md is unchanged since `b9810ad`. Send it with wormhole-rs when the owner asks for a code.
3. The owner's items from the 2026-10-11 delta (deploy, typed search, landscape) are unchanged. The
   root-on-Devuan parts of the deploy kit (OpenRC, cron, nginx, the login message) are checked only
   by reading the code.

**Device state as left**
- All three variants on bundle `eaa828a1…` (daemon `5183c623…`, libxul unchanged `ddf8cc70…`),
  daemons running. Enyo's and Mojo's app sources are as committed, plus dev stamps from the pushes.
- No test hooks: the shipped manifests are back, checked by md5. No user.js, no test CA.
- Enyo wears Space Fantasy and Mojo Lime Fizz; both profiles md5-identical to before the tests.
  Mochi was untouched and wears Aurora Silk.
- `/tmp` holds nothing of ours (YAP sockets only). No Jihad card is open (the last LunaSysMgr restart
  closed them).
- Local copy `riverstone-local` running (PHP 8.4), 16 Personas; the test Persona is back at 1.0.3.

---

## 2026-10-12 delta — Codex round 17 on the Jihad range fixed; the site range still owed

**Done**
- The updated deploy guide reached the owner's desktop over wormhole-rs (the first send waited out
  its two hours unreceived; a fresh code worked).
- **Codex finished the Jihad range** `69c44675..83f0e817`: 1 P1, 5 P2, 4 P3, all fixed in
  `df590b3b` except one kept by design (`impl-review-findings-6.md`, round 17):
  - `test-site-profile.sh` judges every copy by md5, never by `cp`'s status (the device's BusyBox
    `cp` can report EBADF for a copy that landed). The backup records each folder's entry count
    (hidden and nested entries too) and every file's md5; restore refuses a backup that does not
    match, before touching anything. `extensions.ini` and `addons.json` are backed up too. A restore
    that does not finish leaves the daemon **stopped** and the backup kept: run restore again.
  - about:personas offers only a higher version as an update; an answer that is not about the
    Persona counts as not checked.
  - A colour-only Persona's drawn picture keeps translucent colours translucent (opaque ones are
    byte-identical to before, so their ids do not change); a multi-picture theme failing part-way
    removes the pictures it put in place.
  - Enyo: the ink reload/stop glyphs on a light field no longer need the browser view to exist.
    Mojo: highlighted menu labels take the theme's highlight text colour.
  - By design: updating or re-installing the worn Persona has no Undo (`cavekit-personas-ui.md` R3).
- Verified here: `test-site-profile.sh` in a local simulation (dash, a fake novacom and upstart, the
  engine's certutil): a full cycle left the profile identical; a `cp` that copies and then reports
  EBADF → setup and restore still succeed; a folder copy really cut short → daemon stopped, backup
  kept, the second restore finished identical; a changed nested file, an added hidden file, a
  changed backed-up file and an old-format backup are each refused with nothing touched. The
  gradient: opaque output identical to the old code's, the translucent one decodes as RGBA.

- **The inspector on the round-16 deploy fixes** (`cdaed4c`): REVISE, 1 P1 + 3 P2 + 9 P3, all fixed
  in site `b9810ad` (round 17 in the findings file). install.sh puts back nginx rules this server's
  nginx rejects and stops (the P1: `nginx -t && …` never stopped it), clears its stamp while it
  runs, runs only as the copy in place and needs cron. The new `migrate.sh` brings the database up
  to a copy BEFORE `swap-in.sh` puts it live (dump first; a migration only adds and runs twice
  harmlessly; a rollback names what it lacks). The new `watch.sh` (cron.daily) puts certificate and
  backup trouble on the panel's front page and in the login message. `swap-in.sh` refuses three
  more ways of losing the way back; `pack.sh` sends only `jihad`; the local copy re-issues its
  certificates and applies migrations. Tested on a throwaway MariaDB 10.11, scratch copies and the
  local copy (34/34); the root-on-Devuan parts are code only.

**Open, in order**
1. **Codex on the site range** `upstream/TRUNK..jihad` (now through `b9810ad`): it ran out again at
   ~150k tokens; retry **12:28 PM, 2026-10-12**. The owner's deploy guide changed with `b9810ad`:
   send it to the desktop again.
2. **When the TouchPad is connected** (one task at a time):
   - push bundle `eaa828a1877aa3b441213d51b6c2524e` (it also carries the plain `MPL-2.0` licence
     line) with `build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo`;
   - reinstall the Enyo and Mojo app packages (the glyph and menu fixes are UI code);
   - run `test-site-profile.sh` on a scratch app directory first (`JIHAD_TEST_APP=/tmp/fakeapp`,
     under the device's BusyBox 1.17; the simulation used dash), then a real cycle on Enyo;
   - then check the about:personas update check against the local copy, the Enyo glyphs on a light
     field, the Mojo highlighted menu text, and an about:personas card's "Licence: MPL-2.0".
3. The owner's items from the 2026-10-11 delta (deploy, typed search, landscape) are unchanged.

**Device state as left:** unchanged since 2026-10-11 (below); the TouchPad was not connected at
00:32 or at 07:48 (`novacom -l` empty). Nothing was pushed.

---

## 2026-10-11 delta — Jihad's add-on site (built and tested locally, not deployed), three more Persona formats, review round 14 (READ FIRST)

**The owner's choices** (the Persona-index options, 2026-10-11): a Phoebus add-on site at
`addons.riverstonerelay.org`; colour-only themes, layered pictures and more colour slots; "Originals +
vetted CC"; build it locally first, with nothing published; their Devuan + nginx + OpenRC server;
the full Phoebus feature set, with Personas the only content for now; about:personas as a native
gallery plus the site; a Palm-era skin; submissions from the owner only; updates only when asked.
Kits: `cavekit-persona-formats.md`, `cavekit-addons-site.md`; build site Tiers 75–76 (T-390–T-414).

**Built**
- **Jihad** (`9e104699`, `7bf951a1`, `efa6844a`, `948e1c88`):
  - Colour-only and layered theme packages install as Personas. Extras live beside the Persona in
    `profile/jihad-themes/extras-<sha24>.json`.
  - A theme's other colours reach the address field, the menus, Mojo's command row and the start
    page.
  - Prefs point at the site: getAddons, discover, update, `galleryURL`/`siteURL`, and the install
    permission.
  - about:personas pages through and searches the site's Personas, and has "Check for updates".
  - No background update checks.
- **The site** is in `../Riverstone-Addons`, branch `jihad`. **Its only remote is `upstream`, which
  is Moonchild's Phoebus: never push there.** The owner creates the project's repository and adds
  it as `origin`. What it has:
  - the fork's hygiene, with licences and NOTICE;
  - PHP 8.2/8.4;
  - hardening;
  - Personas with an importer from `render/goanna/personas/personas.json`;
  - a JSON feed;
  - the Jihad skin;
  - a rootless local copy (`deploy/local/up.sh` / `down.sh`);
  - the deploy kit (`deploy/DEPLOY.md`, `deploy/server/*.sh`).

**Verified on the device** (against the local copy over the LAN, with its test CA in a test profile)
- Colour-only and four-layer Personas in all three shells. The colour-only bar is now stretched:
  Enyo measured #3e2164 at the top and #7c3aa8 at the bottom.
- The colour slots in all three shells. A classic Persona puts every slot back.
- Uninstall leaves nothing behind (Enyo).
- Re-installing the worn Persona with new colours repaints it (#cc2222).
- `hsl()` arrives as `rgb()`; a value carrying a shadow is dropped.
- An SVG-only theme: its picture is left out, and the Persona is offered and worn on its colours.
- The site's feed in about:personas. Its pager goes from page 1 of 2 to 2 of 2; "More on the web"
  opens `/personas/`.
- Install from the feed. Check for updates → Update (the picture's md5 changed).
- Wear on the site's page. The discover pane.
- about:addons Check for Updates, 1.0 → 1.1.
- Offline, about:personas says the site cannot be reached.
- Screenshots in Enyo: the front page, `/personas/`, an add-on page and a 404 in the skin.

**Verified on the local copy**
- Smoke test 31/31 on PHP 8.4 and on 8.2, with every page type and the panel's pages; the PHP log
  stayed empty.
- A POST without the token, or from another origin, gets 403.
- A hostile Persona name shows as text in the page, in the `data-browsertheme` JSON and in the feed.
- An unreviewed add-on is 404 publicly and still served by the panel.
- `persona-admin.php` hide, show and delete work; the delete leaves symlink targets alone.

**Reviews**
- Codex r13 (Jihad, morning): fixed.
- Inspector round 14, standing in for Codex, on both repos: one P1 (the panel path) and the
  P2/P3s, all fixed. See `context/impl/impl-review-findings-6.md`.
- Inspector round 15, on the round-14 fixes: APPROVE for both. The P2 (picture sizes could be
  under-read) and eighteen P3s are all fixed, and the dangerous ones were checked on the device.
- **Codex owes a review** of Jihad `69c44675..HEAD` and of the site's `upstream/TRUNK..jihad`.
  It ran out of credits again at 17:00, and again at 22:10 (after ~216k/243k tokens, before writing
  a finding); retry at **3:07 AM, 2026-10-12**. The site range now includes the wormhole-rs deploy
  (`8535d3b`..`cdaed4c`). The inspector reviewed it as round 16 (APPROVE, 2 P2 + 12 P3, all fixed in
  `cdaed4c`: copies checked against a manifest before going live, `www.prev` as the way back, an
  install stamp deciding when install.sh must run, `deploy/migrations/`, the certificate warned of
  by the smoke test; `impl-review-findings-6.md`).
  The wrapper is `codex exec -m gpt-5.6-sol -s read-only` with Cavekit's prompt and the diff (see
  the codex-gate memory); give the site diff `--diff-filter=d` and leave out `libraries/`.

**TRAP — it did real damage.** The TouchPad's BusyBox 1.17 `grep` has **no `-x`**.
`test-site-profile.sh restore` tested membership with `grep -qxF … || rm`. Every test errored, so
both of the day's Enyo restores deleted *everything* in `profile/jihad-themes/` and
`profile/extensions/`.
- Fixed, and then redesigned in round 15: restore no longer decides what to delete by matching
  names. Setup copies the whole of `jihad-themes/` and `extensions/` (and every profile file a test
  touches) into a backup that is written as `$BAK.tmp` and renamed only when complete. Restore
  refuses an incomplete backup or a short folder copy, and otherwise swaps the folders back.
- Tested on a scratch profile on the device (`JIHAD_TEST_APP=/tmp/fakeapp`): a test's added,
  deleted and rewritten files all came back md5-identical; the refusals changed nothing; an
  interrupted restore finished on a second run. Then two real cycles on Enyo were md5-identical.
- Enyo repaired:
  - its 13 pictures copied from Mochi under the same names (Mochi's and Mojo's copies are
    md5-identical);
  - Palefill re-offered by deleting `jihad.bundled-addons.palefill@addons.martoks-place.de.offered`,
    which reinstalled 1.30, active.
- The jihad-site-test add-on (a test file) went with it.
- **After any device-side clean-up, count what is left, not only what was meant to go.**

**Open, in order**
1. **Codex re-review** of both ranges (above). Fix the findings, then re-test on the local copy and
   on the device.
2. **[OWNER] Deploy**, following `../Riverstone-Addons/deploy/DEPLOY.md`, which is now numbered
   steps in the order they happen. **Every file goes over magic-wormhole-rs** (`wormhole-rs`; the
   owner's rule, 2026-10-11: no other wormhole may be installed, not the Python `magic-wormhole`
   that apt and xbps offer). `deploy/server/pack.sh` sends the last commit, and `swap-in.sh` puts it
   in place on the server; the Personas and the backups go the same way (a folder arrives as
   `<name>.tar`). `sync.sh` (rsync) is gone (site `8535d3b`, `fd41f7e`). In short:
   1. wormhole-rs is already on the PC (`~/.cargo/bin`) and on the server.
   2. Point DNS for `addons.riverstonerelay.org` at the server.
   3. Send the site and put it in place with `swap-in.sh`.
   4. On the server, as root, run `install.sh`, then `make-owner.php` (it asks for the password).
   5. Send the Personas and import them.
   6. Run `smoke-test.sh`.
   7. Install a Persona from a desktop Pale Moon or Basilisk, and from Jihad (R10).

   A repository of the site's own is optional (hosting doesn't need one); its only remote is still
   Moonchild's `upstream`, which is never pushed to.

   Until then, Jihad points at a site that does not exist. That is by design: about:personas says it
   cannot be reached, and the discover pane shows its offline message.
3. **[OWNER, finger]** Typed search in about:personas (the on-screen keyboard).
4. **[OWNER, hands]** The site in landscape on the TouchPad itself (R7). A desktop, a phone and
   1024×768 were checked in headless Firefox; they read well.
5. Undo, Default look and editions with the new formats have been checked in code only.

**Testing against the local site**
1. Run `../Riverstone-Addons/deploy/local/up.sh` (`PHP=8.2` for 8.2). The CA is at
   `deploy/local/state/tls/ca.crt` and the owner password at `state/owner-password`, both
   git-ignored.
2. Run `build/webos-oe/test-site-profile.sh setup <variant>`, test, then `restore <variant>`.
3. Run `status`, and count `jihad-themes/` and `extensions/`.

Click coordinates: Enyo's and Mochi's `clickAt` take view pixels (device y − 82); Mojo's are
card-relative (device y − 28). Only a finger pans, so jump with anchors (`about:personas#online-page`,
`#check-updates`), and use a `U<url>` step to re-jump after a tap. Phoebus refuses curl's user agent;
pass `-A JihadBrowser/1.0`.

**Device state as left**
- **Not yet on the device:** bundle `b3476e74b62eb6202250da58e0020bc6` (the five project-drawn
  Personas' licence reads plain `MPL-2.0`, without "(drawn for Jihad Browser)"; the owner's ask,
  2026-10-11). The TouchPad was not connected (`novacom -l` empty); push it with
  `build/webos-oe/push-engine-update.sh --daemon-only enyo mochi mojo` and check an about:personas card.
- All three variants on bundle `e6f75a783e82e5717c7b1b9e8d487008` (daemon-only pushes, round-15
  component), daemons running.
- No test hooks, no user.js, no test CA.
- Enyo wears Space Fantasy, with 13 pictures and Palefill 1.30 active. Mochi wears Aurora Silk and
  Mojo Lime Fizz.
- Test Personas removed from all three. Carbon Light's bundled details restored in Enyo.
- `/tmp` holds nothing of ours. The 18 stale YAP sockets of dead daemons were removed; the live
  ones were kept.

## 2026-10-08 (night) delta — complete themes, the Persona gallery, a licensed bundle, engine-update groundwork (READ FIRST)

**The owner's eight asks and what came of each:**
1. **Complete themes** — investigated (`docs/research/complete-themes.md`): they skin XUL chrome,
   and Jihad's look lives in the cards, which only Personas reach; wearing one would switch the
   Persona off, needs a restart path this embedding lacks, and a skin missing a required file can
   stop the engine at start-up. Decision: not supported. `jihadInstallPrompt.js` explains and
   points to Personas; a toolkit-targeted one that would install is taken straight back out.
   **Device (Enyo):** a Pale Moon complete theme → refused with the message; a toolkit one →
   installed then removed, nothing left in the profile.
2. **"Get Personas" repository** — `about:personas` (packaging/prefsui/content/personas.*), Jihad's
   own gallery (Pale Moon/Basilisk use their Phoebus sites; Basilisk's `lightweightThemes.getMoreURL`
   is honoured). Cards with picture, author, licence, Wear; an online https index
   (`jihad.personas.galleryURL`, empty by default) installs through the usual confirm — **the owner
   decides whether and where to publish one.** **Device:** Wear from the gallery works.
3. **Licences** — survey `docs/research/persona-licences.md`. Bundled: our five + ten CC BY / BY-SA
   Firefox-era Personas (pinned sha256, `import-third-party.py`; credits `CREDITS.md`, `NOTICE`,
   cards). Removed: Water-Like test assets (ARR; tests use Carbon Light), every README picture with
   an unlicensed Persona (retaken), and those Personas from the device profiles (Running Foxes,
   Aurora Borealis Delights, Blue Nebula, Dark Fox, Purple Night, Water-Like, test Personas).
4. **Names** — Bubble Lagoon, Cloud Nine, Meadow Morning, Aurora Silk, Lime Fizz (formerly Aero
   Aqua/Sky/Meadow/Ribbons/Orbs; renamed in place on every profile, uninstalled ones stay so).
5. **Clean-up** — see "Device state" below; scratch files deleted at the end of the session.
6. **README** — 333 → 201 lines (features that matter; no long-press notes; dev notes → pointers).
7. **Finger tests** — deferred by the owner; every `[human at the device]` box in the kits says so.
8. **Engine-update groundwork** — `docs/ENGINE.md` (read it before touching the engine);
   `build/engine/`: `engine-version.env` + `check-engine-pins.sh` (all pins agree),
   `patch-queue.sh --check` (the 39-patch queue reproduces `UXP_PIN` exactly — it had drifted:
   0031–0039 added, obsolete files removed), `check-engine-api.py` (0 FAIL on today's engine);
   `render/goanna/EngineCompat.h` declares every `jihad_*` export; the daemon logs
   "engine: 11 of 11 optional jihad_* exports present" at start-up. `docs/ENGINE-SOURCE.md` (the MPL
   record) lists all 39 changes. Kit `cavekit-engine-update.md`, Tier 74 (next steps T-385…T-387).

**Note:** the five renamed picture files landed in the engine-groundwork commit `30a4970b`
(staged renames rode along); the content is right, the commit boundary is not.

**Reviews:** the inspector's round 12 over `2cc01662..392c39e3`: ten P3s, all fixed (see
`impl-review-findings-6.md`). Found while verifying: removing a complete theme left its skin selected
and the Persona queued off for the next start — fixed (prompt clears both), Enyo's profile repaired.
**Codex owes a pass over `9e08c610..HEAD`** (out of credits until 10:07 PM 2026-10-08).

**Device state left:** all three variants on bundle 143 (daemon with `EngineCompat.h`, the
gallery, 15 bundled Personas, the complete-theme fix); Personas worn: Enyo Space Fantasy, Mochi
Aurora Silk, Mojo Lime Fizz; profiles hold only licensed Personas; test hooks restored to the shipped
manifests (Luna restarted); the device's `/tmp` test pages and scripts removed, and 76 stale
`/tmp/yapserver.jihad-browser*<pid>-<n>` sockets of dead processes removed (see below); host test
servers stopped; session scratch (~900 MB) and `~/.cache/jihad-personas` deleted —
`import-third-party.py` re-downloads and re-checks the pinned packages when run.

**Minor, open:** each card connection creates `/tmp/yapserver.<app><pid>-<n>`; `YapClient`'s
destructor unlinks it, but killing LunaSysMgr (every `luna-restart.sh`) skips that, so they pile up
until a reboot (0-byte files on the 40 MB tmpfs). A daemon-side sweep of dead-pid sockets at start-up
would fix it without touching the wire contract.

---

## 2026-10-08 delta — taps land where drawn, long-press menus back, the Personas manager, a Frutiger Aero set, the README (READ FIRST)

**Owner's reports this day and what came of each** (all device-verified unless marked):
- **"mojo tap targets seem inaccurate … I get duckduckgo when I click wikipedia"** — FIXED, three
  causes: the daemon divided adapter coordinates by the zoom a second time (since 2026-08-02; every
  shell, any zoom ≠ 1); Mojo's widget single-tap handler clicked a second time; the device's
  PGContext blit ignored the header strip, so the page was drawn one strip higher than taps were
  mapped. Mojo start page: one `clickAt` on the drawn Wikipedia link, opens it.
- **"using the url bar to search the web is slow"** — the first-paint hold is at most 1 s per
  document (it waited for load end, 12 s on Wikipedia). Owner's finger check pending.
- **Long-press link/image menus never appeared (found while taking screenshots)** — FIXED: the
  device's stock `/etc/palm/browser/HitTest.schema` does not compile in the pbnjson the adapter
  links (rejects even `{}`), and a rejected parse left the hit-test object empty. The adapter now
  validates against its own embedded schema. Enyo: link → Open In New Card / Share Link / Copy URL;
  image → Copy To Photos / Share Image / Set Wallpaper; Mochi's link sheet opens.
- **"make it user friendly to manage and install personas, using about:addons as a base"** — new kit
  `cavekit-personas-ui.md`, built (Tier 73, T-365…T-371). `components/jihadPersonas.js` decorates
  the engine's own about:addons (no engine change): category "Personas"; rows with the Persona's
  picture, author, version (1.0 default), In use first; Wear / Take off / Uninstall (44 px);
  Default look; an Undo bar for 30 s; Get Personas (AMO); Install from file (`.xpi` in
  `/media/internal/downloads` or `/media/internal`). Settings → Appearance is a summary with
  Manage Personas. Verified in Enyo, Mochi and Mojo. Owner direction folded in the same day: Try
  dropped for Wear + Undo, author and version on all rows, "Persona" everywhere (confirm, toasts,
  Settings, README), "Uninstall" not "Remove".
- **"add fruiter aero style themes"** — five original Frutiger Aero Personas
  (`render/goanna/personas/make-aero-personas.py` draws them; bundled under `personas/`), added once
  to each profile's list (not worn); an edition bump replaces the set's older pictures.
- **"blue nebula looks like it isnt working properly"** — wallpaper-sized pictures (AMO's
  3840×2160) exceed the 32 MB image cache and never drew in the engine: kept 1600 px wide at
  install, and the cards fit them to the bar (`headerFit`). Already-installed big ones need a
  reinstall.
- **"dark fox preview … not working"** — a row added while the pane is open is redecorated once its
  XBL binding attaches.
- **README** — rewritten as a webOS-era product page (card view, Personas strip, framed shots, the
  sourced HTTPS-on-webOS history). Art rebuilt by `docs/screenshots/readme-art.py` from raw device
  captures (Prelude fonts from the device, not in the repo). howsmyssl.com reports TLS 1.3.

**Found on the way, fixed:** the `resource://jihad-themes` mapping was never made after a daemon
restart (the constructor runs before the profile is known) — converted Personas lost their
pictures; the pane's `window.setTimeout` from the component never fires — the component uses its
own nsITimer; the daemon re-drove a page's load of an about: page by its resolved file address
(about:addons → `file:///…/extensions.xul`, refused as XUL from a file) — now by the original.

**Reviews:** Codex r9 (taps/first paint/hit-test, 4 findings, all dispositioned); the inspector r10
on the owed range `20310b3e..e7b9aa7d` (Codex ran out mid-run; P1 Mojo widget restoring zoom 1.0
on Back/reload, pinch drift, header after a link, stale meta viewport, setHeaderHeight — all fixed,
Back verified); the inspector r11 on the Personas work (8 findings, all fixed or already fixed) in
`context/impl/impl-review-findings-6.md`. **Codex owes a pass over `9e08c610..HEAD` when its credits
return (it said 10:07 PM on 2026-10-08).**

**Get Personas verified against the live AMO:** its Persona pages' **Download file** link installs
through the usual confirm (the big button only offers Firefox). **Still open:** the empty
state (needs every Persona uninstalled); double-tap speed and block choice; Mochi text soft at
~1.43; the owner's finger pass over all of the above; coordmap_test (fixed to the contract, not run
— no desktop engine build on this host).

**Device state left:** daemons, components, settings page and the Aero set (edition 3) deployed
to all three (bundle 137); adapters in `/usr/lib/jihad/<variant>/` with md5 enyo a952549dafab,
mochi 819269398a78, mojo 76f9d6979c55 (rootfs ro). Personas worn: Enyo Aero Ribbons (its Aero Sky
uninstalled for the edition test), Mochi Aero Ribbons, Mojo Aero Orbs. Test hooks restored to the
shipped manifests in all three (Luna restarted). The host's theme test server (8091) and http.server
(8092) are stopped. `/media/internal/downloads/dark_fox-2.0.xpi` is left there from the
Install-from-file test. Reviews: the inspector's round 11 on the Personas work is in
`impl-review-findings-6.md` (8 findings, all dispositioned).

---

## 2026-10-07 delta — owner's finger test: Mojo width loop fixed, menus polished, About page, README, Flash games (READ FIRST)

**The owner's finger-test report (2026-10-07) and what came of each item:**
- **Mojo "Wikipedia glitches, jumps, a stripe at the left"** — FIXED (daemon): the meta viewport was
  re-sent whenever its computed initial scale changed; Mojo sizes its node from that scale, so the
  page shrank each round (768 → 526 → … → 76 px). Re-sent now only when the page's declaration
  changes. Verified on en.m.wikipedia.org.
- **Long-press "not working on anything", all three** — NOT REPRODUCED. The owner's holds DID reach
  the engine (`hold at …`, `page-hold … (pushed)` in all three logs). A finger-like scripted
  press → hold → lift (new hook steps: Enyo/Mochi `J[ms]`, Mojo `Z0`) opens and keeps the menu in
  all three, whether it opens before or after the lift. The engine's answer takes ~1 s from
  finger-down. **Needs the owner:** does nothing appear at all, or does something flash and vanish,
  and how long was the finger held?
- **Mojo circles not themed** — FIXED: accent-colour fill, glyph set by text colour, bookmark glyph
  included.
- **Mochi dropdowns** — rounded corners; the app menu now flush with the left edge.
- **Mochi pinch makes text blurry** — OPEN, partly characterised: the daemon re-renders at the new
  zoom (frames at `contentZoom` = zoom, 1:1), unpinched text is equally sharp in Mochi and Enyo
  (edge metric 34.2 / 34.5), Mochi at 1.25 and Enyo at 1.28, 1.35 and 1.87 are crisp, Mochi at
  1.43 is soft. Not a stretched bitmap (the card's scaler is nearest-neighbour). Cause not found.
- **Home button default** — DuckDuckGo Lite in all three and on the settings page; a stored old
  default (`start.duckduckgo.com`) moves once, a home the user set is kept.
- **Enyo refresh icon** — 2 px higher (measured: field rows 38–66, glyph 47–59).
- **Flash test bookmark** — the page lives at `/media/internal/jihad-flash-test/` (survives reboots
  and reinstalls; a copy is in `render/goanna/test/flash-test-page/`), bookmarked in all three
  through each shell's own Add Bookmark. It now also links five real games on archive.org (direct
  SWFs: Helicopter, Bloxorz, Motherload, QWOP, Alien Hominid). **Bloxorz verified running** as a
  full-page plugin document. Enyo's address bar sent a typed `file:///` address to search — fixed.
- **Flash games / Bluetooth** — research in the session scratch (`flash-research.md`): Armor Games
  embeds the real SWF (should run natively), Y8 needs a UA tweak, Kongregate/CrazyGames/Newgrounds/
  archive.org item pages force Ruffle, archive.org DIRECT downloads work. webOS 3 pairs Bluetooth
  KEYBOARDS natively (keys reach the card and the adapter forwards them to the page) but has NO
  Bluetooth mouse support at all (pairing refused for non-keyboard HID) — a mouse is not feasible
  without OS changes; the touchscreen is Flash's mouse (double-tap for gesture lock). Keyboard +
  Flash still needs a real keyboard to verify (`key.html` on the test page).
- **About page** — Settings → About: interface, version, app id, engine and build, Flash version,
  user agent, licences and credits, read at run time. Verified (Mochi).
- **README** — rewritten around what only Jihad does on webOS, with screenshots in
  `docs/screenshots/`.

**Review:** Codex ran out of credits mid-review again (retry 12:41 PM) → inspector on the round-8
fixes (round 8b in `impl-review-findings-6.md`): one P1 — URLs still unbounded on other messages,
and an oversized YAP string reached the adapter as NULL → `strlen(NULL)` in the card host; fixed in
the daemon and in the shared YAP codec — plus five P3s, all fixed.

**Still open:** Mojo pinch (pinch in then out → grey; structural — see mojo-ui R6; proposed:
viewport-sized node in Mojo with the adapter owning pan/zoom, as in Enyo/Mochi); Mochi blur at
~1.43; long-press by finger (needs the owner's detail); slow pages can paint unstyled while their
stylesheets load (the offscreen renderer does not honour paint suppression); Mojo focuses the
address field (keyboard up) when launched with a URL; the Mochi profile carries test personas in
its used-themes list (Forget them in Settings → Appearance).

**Later the same day (owner: "long press works", "proceed with mojo pinch fix", "mojo themed
buttons are still broken", "the buttons and virtual keyboard should not be touching"):** Mojo's
WebView is now a screen-sized view with the adapter owning pan and zoom (mojo-ui R6 — verified pinch
in/out by script; **panning needs the owner's finger**); the themed circles keep the framework's
25 px borders so glyphs stay centred; the command row sits 23 px above the keyboard. Adapter: one
gesture path for every shell, pinch centre in window pixels. Long-press: confirmed working by the
owner.

**Second Mojo pass (2026-10-07/08, owner: scrolling dead, double tap dead, circles flash at
load, Wikipedia unstyled until touched, "I want mojo's toolbar to scroll off"):** all addressed —
see mojo-ui R6. Two of them were not Mojo's: the daemon's double-tap (smart zoom) request had
always been a stub (every shell), and the offscreen renderer ignored the engine's first-paint
gate (every shell; now held up to 5 s and fully repainted on release). Panning by finger in the
new Mojo model, and double tap in Enyo/Mochi, still want the owner's hands.

**Device state:** all three daemons on this round's build; adapter on the rootfs for all three
(md5 enyo `83e2b9f0…`, mochi `5851cff3…`, mojo `77d28024…`); rootfs ro; test hooks restored on all
three (shipped manifests); Flash test page + bookmarks
as above; theme Water-Like on all three.

## 2026-10-06 (night) delta — Codex r7 fixed; menus match on all three; Flash regression fixed and drivers off; Mojo pinch fixed (READ FIRST)

**Owner's asks this session:** "continue implementing everything you can using cavekit 3.1 with
codex adversarial review" plus: the upper-right menu the same on all three (Atlas as reference);
"optimize flash player for gaming performance"; DuckDuckGo Lite/HTML as search options, Lite the
default. Mid-session: "mojo should have no top toolbar icons next to url. bottom circular buttons
only"; "put the mojo refresh icon embedded in the right of the urlbar instead of the bottom as a
circular button"; "pinch to zoom is broken. the page turns grey and I get the copy/select
all/reload/find on page menu instead". The (evening) delta below is superseded: personas are done
and committed (`20310b3e`), and all three shells were device-verified with Water-Like.

**Verified on the device (TouchPad 3.0.5, one task at a time):**
- **Codex round 7 (12 findings) fixed** — table and device evidence in
  `context/impl/impl-review-findings-6.md` (round 7): referrer/policy carried on re-driven
  navigations (6 cases on the echo server's `/ref?v=`), title flood bounded and coalesced
  (`/titleflood`: 12 sends in ~6 s, ≤1024 bytes), theme preview only from https+"install"
  (http preview ignored), static-theme package limits/pending file/hash id, theme origin taken at
  the event, Enyo theme on the lazily created views (start page and browser bars both painted).
- **Menus:** Mochi's upper-right is now Share ▾ / New Card / Bookmarks ▾ and its title-bar app
  menu (Find on Page · Settings · Print) opens from a real sysmgr relaunch. Mojo has NO icons by
  the URL (owner) — Share ▸ and Bookmarks ▸ are submenus on the bottom circles (History circle
  became Bookmarks), reload/stop sits inside the address field, the app menu is Find · Settings ·
  Print; new Bookmarks / Downloads / Print scenes. Enyo was already the reference.
- **Flash, gaming:** a regression from `debd1934` made every frame a full paint (15-16 fps,
  ~25 ms paints); fixed (34 fps paints, 4-5 ms, all partial). The child's own timer is now off by
  default and the daemon only pulls after 150 ms of plugin silence: one producer, histogram at
  32-39 ms, a third less tick work — and the CONTENT rate (what a game's speed is), measured with
  a grid SWF and two timed screenshots, is the same as with the old drivers (22.5 vs 22.1 fps):
  they only re-drew frames. Knobs: `JIHAD_PLUGIN_SELF_DRIVE=1`, `JIHAD_PLUGIN_QUIET_MS=0` restore
  the old behaviour for an A/B. Shorter plugin ticks (10/12 ms) changed nothing.
- **Mojo pinch:** two adapter defects on the path only the Mojo widget uses (JS `gestureStart`):
  the first finger's hold timer was never cancelled (→ the long-press menu with Mojo's grey scrim),
  and the adapter zoomed/scrolled itself on top of the widget's own pinch (→ grey page). Fixed in
  `BrowserAdapter.cpp` (`widgetGestureStart`, hold dropped if a gesture began since). Verified with
  the hook's finger-like `Z` step (a held-still control does raise the menu; the pinch does not;
  engine zoom tracks the widget 1.01 → 1.20; page drawn in and back out). **A real finger pinch by
  the owner is still the final word.**
- DuckDuckGo Lite default (Mochi reads `duckduckgo-lite`), HTML listed, one-time migration.

**Not done / open:**
- **Codex is out of credits until Oct 7 1:53 AM** — round 8 (all of the above) was reviewed by the
  `ck:inspector` backup: 1 P1 (a re-drive without a referrer ran as the SYSTEM principal — could
  reach `file:` / top-level `data:`), 1 P2 (static-theme zip sizes trusted), 5 P3; all fixed and
  the P1/P2 verified on the device (round 8 in the findings file). **Owed: Codex on this
  session's commit (`20310b3e..HEAD`) once its credits are back** — the memory note
  `codex-gate-needs-direct-invocation.md` has the invocation.
- Flash's own rate on this CPU (~27 fps for a 30 fps 320x240 SWF, ~22 at 640x480) is the limit
  now; `sensord` takes ~15-20 % CPU on the test device at all times (not ours). Whether evenly
  paced 27 fps reads well in a real game is an eye test for the owner.
- One unexplained miss: a static theme's live notification did not paint Mochi's bar once (two
  later runs did). Tabs: groundwork only, as asked.
- Finger tests remain the owner's: pinch on Mojo, the menus by touch, the in-field reload.

**Device state as left:** all three daemons run the same hand-pushed build (this session's final
bundle; the packages under `build/webos-oe/out-ipk/` are built from the night commit, the same
tree, but NOT installed as packages — the device has the pushed files). Adapter on the rootfs for all three
(`/usr/lib/jihad/<V>/BrowserAdapterImpl.so`, md5 enyo `d9144bc4…`, mochi `831549b7…`, mojo
`8f1a90bd…`; Mojo-only widget pinch), rootfs **ro** (checked). Test hooks **restored** on all three
(shipped manifests, no hook files). No Jihad card open; no plugin-container. Host echo server
stopped.
`/tmp` holds `jihad-anim.*`, `jihad-grid.*`, `jihad-plain.html` (small). Mochi's current theme is
the static Water-Like (`static-theme:0dff6242…`), Enyo and Mojo Water-Like. The Enyo daemon is
on its job again (it was hand-started for the A/B runs).

## 2026-10-06 (evening) delta — personas IN PROGRESS, stopped at the usage limit (superseded by the night delta above)

**Owner's asks this session, in order:** fix the slow add-on manager (DONE, see commit `fb8d2cfc`);
"ensure all options in about:config that are relevant are working" (DONE: effect audit, same
commit); tabs decisions (DONE in the kit/design: `window.open` → new tab, strip invisible with
one tab, no cap — responsive scrolling strip, Atlas `TabLayer.js` as the UI reference, "buttons
and tabs should also be themed" added to R1); **personas** — "support firefox 52 personas, pale
moon personas, and basilisk personas", then "use the persona water-like by stick177 to test all
3 variants. buttons and tabs should also be themed" — IN PROGRESS, uncommitted parts committed
as they stand in the commit after this one.

**What is built and device-verified (Mochi only):**
- Engine/daemon: `GoannaRenderPage` catches the theme sites' `InstallBrowserTheme` /
  `PreviewBrowserTheme` / `ResetBrowserThemePreview` events on the content document; the pump
  hands them to `components/jihadPersonas.js` (new) as page command `theme`; the component asks
  the user through the existing `jihad-xpi-confirm` door (wording "Allow <host> to change the
  browser's look to the theme: <name>"), applies through the engine's `LightweightThemeManager`
  (which persists the header image into the profile), records the theme in pref
  `jihad.theme.current` and pushes category `theme` on the notification channel; Luna
  `getTheme` (new, both buses) answers a starting card. The notification door now lets `theme`
  JSON through whole (it was cut at 200 chars — the card parsed nothing; the first bug found).
- Mochi card: the toolbar is painted (accent + persisted header file, `rgb(92,30,47) url(file:///…/profile/lightweighttheme-header…)`) both at start (getTheme) and live on install. Test site:
  scratch `echo-server.py` `/persona?v=N` (and `?v=water` = Water-Like by stick177, from AMO's
  converted static theme: `theme_frame` jpg, frame `#00ccff`, text `#000000`); hook steps `T`
  (toolbar style), `Z` (clear card-side), `Y`/`a` (confirm answers).
- Settings page: an "Appearance" section (current theme + Remove; used themes with Use/Forget)
  in the Browser pane — CODE ONLY, not yet seen on the device.
- Static-theme XPIs (what AMO serves every former persona as): `jihadInstallPrompt.js` hands a
  -207 corrupt install's file to `jihadPersonas.js`, which reads a theme-only `manifest.json`,
  unpacks the image under `<profile>/jihad-themes/` (served as `resource://jihad-themes/…`),
  and applies it as a lightweight theme with the user's yes — CODE ONLY, untested. Test link on
  the site: "Install the AMO static-theme XPI" (`/water-like.xpi`, sha256 `c6b8b50d…`).
- Button tinting in all three shells (`-webkit-mask-image` of the glyph + textcolor; Enyo
  `.enyo-button-icon`, Mochi `img.jihad-nav-img` with a transparent src, Mojo the command row's
  sprites, re-applied after the row's model changes) — CODE ONLY, untested on the device
  (whether this WebKit honours `-webkit-mask-image` is the first thing to check: hook `T` reports
  the first icon's mask/background).
- Enyo and Mojo `applyTheme` + `getTheme` + `theme` routing — CODE ONLY, untested.

**Next steps, in order:** `card-selftest.sh {enyo,mochi,mojo} push`; per shell run
`page:w6;Z;T;107,146;w3;a;w3;T;w5;T;w1` on `http://192.168.1.245:8091/persona?v=water` (the
echo server must be running on the host: `python3 <scratch>/echo-server.py 8091`; the Water-Like
header jpg and xpi live in the scratch dir — copy them somewhere durable, e.g.
`render/goanna/test/personas/`, before the scratch dir is lost); screenshots of the themed bar
and buttons on each shell; the Mochi click coordinates differ per shell (Enyo/Mojo: read the
page's button position from a screenshot: image (80,168) at 576x768 → view x = 107, y =
168·1.333 − view top); then the AMO XPI link; then `about:preferences` Appearance section;
then `restore` all three hooks, rebuild bundle + packages (`build-variant-ipk.sh`), install
as upgrades, remount ro; kit cavekit-addons-extensions.md gains **R10 (lightweight themes)**
with these criteria (not yet written); PARITY rows; Codex/inspector review of the persona code
(`jihadPersonas.js`, `jihadInstallPrompt.js` hook, `GoannaRenderPage` theme events, the three
`applyTheme`s); PICKUP.

**Device state as left (NOT clean):** all three daemons run the hand-pushed bundle
`9feea335…` (daemon with idle drain, referrer, title, DNT, theme-door; components incl.
`jihadPersonas.js`), NOT the installed packages (those are at `3bafb9bb…`). **The Mochi test
hook is LOADED** (`card-selftest.sh mochi restore` before anything else); Enyo and Mojo shells
on the device are the OLD ones (no `applyTheme`). Mochi's profile holds test personas
`jihad-test-persona-1/2/3` as used themes and persona 3 as current — remove via the Appearance
section or `LightweightThemeManager.currentTheme = null`. Mochi's `prefs.js` is back to its
20 user prefs (the effect-audit batches were restored). The host echo server may still be
running (pid in `pgrep -f echo-server`). Root fs: rw after the hand pushes? — check
(`mount | grep store-root`), remount ro. No card open.

## 2026-10-06 (go-ahead) delta — everything that needed no hands: reinstall audit, reboot, a real sheet, Codex round 6, SDK 0.4, tabs groundwork

**The owner's word:** "You have my go ahead for all remaining tasks that you can achieve without me
physically touching the device. Also lay the groundwork for tabbed browsing but dont implement it
yet." Then: "Update to the latest community sdk" and "Pause completely when you need a sudo
command from me" (saved as a memory rule).

**Done, device-verified:**
- **SDK 0.4** (`~/eclipse-workspace/webos-sdk-redux` at tag `0.4-Release`; the owner ran
  `sudo ./install.sh`): `/opt/PalmSDK/Current → 0.4`, new `novacomd` (built 09:50) running, device
  seen. Among its fixes: novacom no longer drops a packet whose payload trails its header at
  close — the "output after stdin EOF is lost" trap may be softer now; `dev-sh.sh` stays the rule.
- **Enyo and Mojo removed through the installer and installed from nothing** (T-231–T-233, T-273;
  Mochi was 2026-10-05). Each removal left no app dir / job / shim / impl / role / service / state
  dir / socket, the hub forgot the name, the other daemons kept their PIDs, the citizen-audit diff
  shows only the variant's own entries (the empty package-registry dir stays, known). Each fresh
  postinst rescanned the hub, started the daemon from its deviceroot, registered Luna on first
  start, a card rendered Wikipedia, Palefill landed (Mojo's after ~70 s of an open card — the
  add-on manager is slow to come ready; the installer retries each start). Enyo's db8 history
  exported and put back (69 rows); Mojo's localStorage history restored. Backup of both profiles,
  state dirs and localStorage: `~/eclipse-workspace/Jihad/device-backups/jihad-backup-20261006.tgz`
  (+ `db8-enyo-*.json`). Snapshots in `build/webos-oe/out-audit/*-1006.txt` (git-ignored, host only).
- **Reboot (T-234):** `com.palm.power/shutdown/machineReboot`; back on novacom in ~40 s; 2.5 min
  later all three jobs running from the shipped upstart files, each daemon `luna: serving` with
  no `FAILED` and no retry, public-bus answered, sockets up, no D-state threads, `/` read-only, no
  crash reports, a card per variant rendering a live page. T-236's condition did not arise. The
  standalone `alsa_probe`/`plugin_mime_probe` were not re-run (diagnostic programs from closed
  investigations; the daemon itself plays media and scans plugins).
- **One real print** (T-310's last box): the small page printed to the IPP sink first
  (`evidence-2026-10-06/mochi_print-small-page-as-the-sink-received-it.jpg`, 0.7 % ink), then the
  same dialog to the Epson ET-2800 at 192.168.1.253 over IPPS: `sheet 1 accepted after 456 ms,
  job-id 32`. **The owner should find one sheet with three lines of text in the tray.**
- **Codex round 6** on the inspector-only range (its credits came back, then ran out again before
  the second range — retry 2:53 PM): nine findings, four already fixed, one accepted, four fixed
  now and installed as an upgrade: the padlock follows the COMMITTED address (typed https showed
  the old page's padlock, and its certificate, under the new address — Enyo `pending` through
  ActionBar/URLSearch/AddressInput, Mochi `_pendingUrl`; hook steps `U`/`L` drive it); Cut is bound
  to the field the copy came from and the copy must be under 15 s old; copied text is let go after
  15 s; `services_test`/`xpi_mismatch_test` sinks return `int`; `push-engine-update.sh` refuses a
  full push from a stale bundle before touching the device. Record: `impl-review-findings-6.md`.
- **Tabbed browsing — GROUNDWORK ONLY:** `context/kits/cavekit-tabbed-browsing.md` (R1–R6),
  `docs/TABS-GROUNDWORK.md` (plan B: pages in the daemon, one connection per card, `tabs/*` over
  the variant's own Luna service, YAP untouched; why not one adapter per tab: 37.7 MB of shared
  memory per connection), Tier 71 (T-347…T-354) all PENDING, overview row. Three questions for
  the owner at the end of the design note. Nothing built.

**Host test note:** `services_test` and `input_test` (desktop GTK path under Xvfb) read a black
window before any click — the desktop harness, not the device path; not chased.

**Not done, and why:** the two pushes (`git -C third_party/uxp push fork jihad-engine-mods`;
`git push origin jihad/about-preferences-and-settings-merge`) were refused by the session's
permission gate as outward publication — the owner runs them. The OE SRCREV is bumped to
`db070f0003` (the gitlink's commit; the recipe clones the in-repo submodule, so it needs no
push). T-341 / T-354 and T-280–T-289 / T-317 need a finger.

**Device state:** all three variants from the packages at this commit (bundle `3bafb9bb…`, daemon
`59c72b75…`, libxul `ddf8cc70…`; md5 `cf2fe975 / 5887986c / a5a78d55`), installed as upgrades
after the fresh installs, then REBOOTED and checked. Root read-only (the reboot did it). No hooks,
no staged packages, no backup copy on the device, `/tmp` holds nothing of mine. Palefill in all
three profiles. No card open. Enyo history 70 rows (69 restored + Wikipedia).

## 2026-10-06 (later) delta — Mojo's Copy/Cut/padlock never reached the engine; wide zoomed regions seen; three test hooks

**Why this session existed:** "Is there anything else you can do without me using the device
physically?" — the items that did not need a finger: the Mochi padlock after a failed load, a
pinch through the adapter's own gesture entry points, and a test hook for the Mojo shell. Each
turned up something.

**Found and fixed (device-verified, scripted):**
- **Mojo Copy, Cut and the padlock's `pageFocused` had never reached the engine.** The Mojo WebView
  widget (framework, not ours) implements `copy(callback)` as `this.adapter.copy(callback)`, so the
  shell's `callBrowserAdapter("copy")` handed the adapter one `undefined` argument, which
  `js_copy` refuses ("Bad arguments") — silently, because the shell's "method unavailable" line
  was at `Mojo.Log.warn`, which never reaches the device log (a trap already in the Mojo kit).
  And the widget wraps no `cut` and no `pageFocused` at all. Fix (`app-mojo/app/assistants/
  main-assistant.js`): `askCopy()` always passes a function; a method the widget does not wrap is
  called on the plugin element itself (`view.querySelector("object")` — `element.mojo` is the
  widget's exposed face and does not carry its `adapter`); the unavailable line is now `error`.
  The method-name set is unchanged (kit mojo-ui R3). Verified: word Copy → clipboard; field Paste;
  Select All → Copy/Cut appear; Cut → clipboard has the text, field empty, engine says "Cut.";
  padlock tap on Wikipedia → the Certificate alert; `pageFocused` logged by the daemon.
- **Wide zoomed regions were thrown away at the content's right edge.** The pinch hook (`g` step:
  adapter `gestureStart/Change/End`) does zoom (`setZoomAndScroll zoom=1.2434 scroll=658,686`),
  and the first wide frame came out one viewport wide: `mLastContentW * Zeff` gave 1387 while the
  band (clamped in CSS px, scaled the other way) ended at 1388, and the band-inside-region test
  dropped the wide region. `BrowserPageGoanna.cpp`: the content is at least as wide as the band.
  Verified: `region columns: content 1388 px wide at zoom 1.2434 ... -> [0, +1388), rows up to
  2266`, the composite on screen is right, pinch back to 0.8447 → 943x3335 with sweeps. The
  `region columns:` line logs only when the decision changes (kept; it is what made this visible).
- **Mochi padlock after a failed load** (`page:w6;l;a;w3;l;w3` over `https://no-such-host.invalid/`):
  showing before the engine's alert is answered, gone after, the tap then says "No certificate
  information is available for this page." Mochi hook gained `a` (answer the engine's alert).

**New: a Mojo test hook** — `render/goanna/test/mojo-selftest.js`, `card-selftest.sh mojo push|run|restore`
(the script now knows each shell's sources, manifest and hook path). Steps: `hX,Y` hold, `m`/`mN`
read/pick the open `popupSubmenu` (its model's items; a pick calls the model's `onChoose` with the
item's command, the popup's element removed first — this framework build's submenu has no
`mojo.close`), `l` padlock (`handleAddressTap` at x=12), `d`/`a` read and answer the open
`showAlertDialog`, `k`/`c=`/`p` clipboard, `W`/`P` list the widget's and the plugin's methods,
`?` state. The scenario comes from `PalmSystem.launchParams.jihadTest` (the stage hands the scene
only the url). Every `callBrowserAdapter` call is logged with the road it took (widget / plugin /
nowhere) — that is how the Copy defect showed.

**Review:** Codex still out of credits (retry 6:46 AM) → `ck:inspector` on the diff; findings and
what was done with them are in `context/impl/impl-review-findings-6.md` (round 5).

**Still open (unchanged in kind):** owner-only finger tests (T-341: pan/pinch feel, a hold on a link
per shell, the glyph itself), removal/reinstall (T-231…), hands-on checklist (T-280…), one real
print, pushing the engine branch. The sideways pan still has no script (it is the adapter's drag).
Agent-doable when Codex's credits return (6:46 AM local): a Codex pass over the inspector-only
rounds (3 and 5 in `impl-review-findings-6.md`; the scratch wrapper is described under "Codex
gate" in the delta below). Nothing else of the owner's list is reachable without a finger.

**Device state:** all three variants installed through the installer from the packages built at
this commit (bundle `622ea210…`, daemon `59c72b75…`, libxul unchanged `ddf8cc70…`, adapters
unchanged; packages `build/webos-oe/out-ipk/*.ipk`, md5 `c0273e34 / 3956cd95 / d7b7c1cd`) — the device is
the repository head. Each variant smoke-tested on Wikipedia from the package (title and frames
in its daemon log). Palefill XPI in each profile. Root filesystem read-only. Test hooks: none
loaded, manifests shipped. Staged packages and my `/tmp` files removed (`/tmp` 688 KB used). No
crash reports of mine (`/var/log/reports` holds only `librdx`). No card open.

**Review fixes applied after the inspector (same commit):** see `impl-review-findings-6.md`
round 5. The things to know: the Mojo hook answers an alert through the dialog's own
`close(value)` (a page `confirm()` → "answered yes" on the device) and taps a submenu node with
`Mojo.Event.tap`; Find on Page in Mojo had also never reached the engine (no `findInPage`
wrapper) and now does (`find 'charlie' -> 1`); a copy the engine answers `false` to gets its own
"could not be copied" toast after 1.5 s unless the engine's word came first.

## 2026-10-06 delta — the 2026-10-05 work finished, reviewed, packaged, device cleaned

**Commits (local, NOT pushed):** `657282c4` long-press menu · `debd1934` composed frames + padlock +
review fixes · `afb0db6e` Palefill · `707795de` / `bb16ea4a` docs · `31c5f445` review round 4
(Codex on Palefill, inspector on the last fixes). Engine branch `jihad-engine-mods` (local; owner pushes, then bump the OE SRCREV in
`build/webos-oe/recipes-jihad/goanna/goanna_1.0.bb`): `0048d50fa9` (windowless plugin),
`628ee50c99` (plugin child env), `db070f0003` (AppCompat vs toolkit target).

**What the owner asked for and what it is now** (kits: ui-shell R7/R8, offscreen R9, addons R9,
device-build R4; `context/impl/impl-review-findings-6.md` has every review finding):
- Long-press menu on any content, all three shells (Copy/Cut/Paste/Select All, page actions).
  Device, Enyo + Mochi, scripted holds. Mojo needs a finger.
- "Pages only load when observed": frames are composed (copy then render ≤ 768 new rows), region
  is the whole segment, sweeps, wide when zoomed. Row-exact after jumps. A real pan needs a finger.
- DDG "links don't work" = Flash pages killing the daemon in a loop → engine fix + crash guard.
- Padlock → certificate (+ connection, trust state). Enyo + Mochi device-verified; Mojo drawn.
- Palefill 1.30 bundled unmodified (MPL-2.0, hash-pinned, NOTICE); installed enabled in all three.
- Codex gate: Cavekit 3.1's script is silently incompatible with Codex CLI 0.160 — run
  `codex exec` directly with its prompt; `ck:inspector` when Codex's credits run out (they did,
  twice). Memory: `codex-gate-needs-direct-invocation.md`, `device-test-limits.md`.

**Device state:** all three variants installed through the installer from the packages built at
`31c5f445` (bundle `4887551a…`, daemon `b7be3e3c…`, libxul `ddf8cc70…`, adapters `88303cfc /
51d10886 / 1b0ac09d`, Palefill in each) — the device IS the repository head; nothing hand-pushed
on top. Packages: `build/webos-oe/out-ipk/net.riverstonerelay.jihad-browser{,-mochi,-mojo}_*.ipk`
(Enyo 1.0.4, the others 1.0.0). Root filesystem read-only. Test hooks restored (none loaded). `/tmp` holds nothing of
mine (39 MB free). `/var/palm/jihad/adapter-backup-20261005` removed; the 2026-08-10 backup is
still there. Crash reports: all of 2026-10-05's were mine (Flash loop, busybox, one
`media-pipeline.real` SIGSEGV at 15:18 during the first package install) and were deleted;
my attempt to copy them to the host first produced empty files, so they are gone unread.
Palefill in every profile. No card open.

**Still open:**
- Owner only: finger tests (pan/pinch smoothness; Mojo menu + padlock tap; Mochi padlock after a
  failed load; a hold on a link per shell) — T-341; Enyo/Mojo removal + install from nothing
  (T-231…); hands-on checklist (T-280…); one real print.
- Known gaps left on purpose: fields inside iframes get the page menu; Palefill buffers whole
  responses of the sites it rewrites (its own design); one `window.jihadClip` per card.
- Trap: after an upgrade that replaces the adapter, `/` will not remount read-only until
  LunaSysMgr restarts.

## 2026-10-05 delta — printing built; a stale-script defect found and fixed; Mochi installed from nothing (read first)

Per-task record: `context/impl/impl-ce310-loop.md` (rows from "2026-10-05"); evidence:
`context/impl/evidence-2026-10-05/`; plan: tiers 62–65 of `context/plans/build-site.md`.
**Nothing was pushed.** 10 local commits since `c726e8a7`.

**What the owner asked, and the answers:**
- *"I have a network printer, so why can't the TouchPad see it?"* It can. webOS's print daemon
  resolved the Epson over mDNS and logged `not HP printer and doing printer filtering` — the stock
  print stack discards every printer that is not HP. So the browser now prints by itself:
  `render/goanna/components/jihadPrint.js` finds IPP printers (mDNS, or a typed address), draws the
  page as JPEG sheets and sends them over IPP/IPPS; both the Enyo and the Mochi shell have a Print
  dialog (`JihadPrintDialog.js`) in place of the system one. On the device both dialogs list the
  Epson ET-2800 (192.168.1.253) and a Mac-shared ET-2720. Mochi's Print box is `[x]`; the parity
  list has no open row.
- *Share Image / Set as Wallpaper:* both run on the Mochi card through the long-press sheet's own
  handlers. The wallpaper changed and was put back (`19.jpg`); Share Image opened Email.
- *Why was `/` read-write?* The installer service (`org.webosinternals.ipkgservice`, Preware's
  backend) remounts `/` read-write before running a package's script and never restores it. Measured
  from a read-only start. Our scripts leave the state as found. A reboot, or
  `mount -o remount,ro /`, puts it back.
- *The Atlas fault report:* Atlas's own — a SIGBUS in its allocator thread at the 2026-10-02
  shutdown, nothing of ours in it. Atlas and a Jihad card rendered side by side again today.

**An accident, and the defect behind it.** A print test meant as a dry run put one full dark sheet
through the owner's Epson. The new print component was on the device and the daemon had been
restarted, but the engine ran the PREVIOUS version from its compiled-script cache
(`$APP/cache/startupCache`, keyed by path, never invalidated in an embedding — and untouched by an
`.ipk` upgrade, so every upgraded script was exposed to the same thing). Fixed in the daemon
(commit `c4e9bb9e`): it fingerprints the bundle at start and drops that cache when the bundle
changed. Look for `startup cache: bundle …` in the daemon log.

**Traps found this session:**
- **Test printing against `render/goanna/test/ipp-sink.py` first**, never the real printer:
  `python3 render/goanna/test/ipp-sink.py --port 8090 --out DIR`, then
  `card-selftest.sh <shell> run print:192.168.1.245:8090 <url> 66`. It keeps each sheet as a JPEG.
- After pushing ANY engine script by hand, confirm `startup cache: bundle CHANGED … dropped` before
  believing the new code is what runs.
- mDNS from an ephemeral port gets no answers on this device: the firewall admits only
  `udp dpt:5353` and established flows. Ask from port 5353.
- The Luna hub forwards a bus SIGNAL only from a sender named `com.palm.*`, and the device's
  `luna-send -s` needs `-m com.palm.lunasend` for that. Without it the signal shows in `ls-monitor`
  and reaches nobody.
- `ipkgservice/install` wants BOTH `filename` (the bare name) and
  `url` (`file:///media/internal/.developer/<name>`), and after a FIRST install the launcher does not
  know the app until `ipkgservice/rescan` (Preware calls it; a script must too).
- A card's `luna-send` on the device quits before its answer if its stdin is at end-of-file — which
  is what a carelessly held novacom session gives it. Use `build/webos-oe/dev-sh.sh`.
- `com.palm.display/control/setState off` is refused while on USB (`blockDisplay`), and there is no
  touch input device to inject a tap into.

**Tools added:** `build/webos-oe/luna-restart.sh` (restart LunaSysMgr and close the USB alert it
leaves over the top right of the screen; `--close` for the alert alone), `build/webos-oe/dev-sh.sh`
(run a local script on the device, all output, returns when it ends),
`render/goanna/test/ipp-sink.py`, `packaging/branding/make-enyo-toolbar-icons.py` (the Home and
Bookmarks/History toolbar icons, redrawn at the owner's request), print scenarios in both test
hooks, `holdpick` in the Mochi hook. `device-citizen-audit.sh` now lists the installer's package
directories.

**Still open, and why:**
- Enyo and Mojo removal and install from nothing (T-231…T-234, T-236, T-273): only the owner can run
  a removal on this device. Mochi's half is done. When that happens, look at
  `/media/cryptofs/apps/usr/palm/packages/<id>` afterwards: Mochi's removal left it as an empty
  directory (recorded in cavekit-device-build.md R8, not fixed — `prerm` cannot `rmdir` a directory
  ipkg still has files in). The test extension is no longer installed in any profile; T-273 needs it
  put back in two variants first.
- A sheet of paper printed from the dialog, seen by a person; a real long-press; and the rest of
  the hands-on checklist (T-280…T-289, T-317) — deferred by the owner.
- Not built yet: the daemon's "luna: serving" log line now names `findPrinters` / `printPage` in
  source, but the installed daemon predates that one-string change.

**Device state as left (2026-10-05):**
- All three variants installed from the same build through the installer: bundle id
  `a4a2f8e2b8bf…`, libxul `65e3cc84891c…`, daemon `889263013e40…`. Mochi was a fresh install, Enyo
  (1.0.4) and Mojo upgrades. Each daemon runs from its own deviceroot and answers on the public bus.
- Jobs: Enyo and Mojo as shipped; **Mochi's job carries `JIHAD_INJECT=1`** (added by the install
  helper). No test hook in any app directory. No extension in any profile.
- `/` is read-only (put back by hand after the installs). Wallpaper `19.jpg`, as found. No Email or
  Atlas card left open; one Enyo browser card is open.
- `/tmp` keeps the helpers (`fresh-card.sh`, `inst3.sh`, `rm1.sh`) and the test pages, including
  `jihad-print.html` and `jihad-print-tall.html`. `/tmp` is a tmpfs: all of it goes at a reboot.
- Old staged packages are still in `/media/internal/.developer/` from earlier sessions
  (`jihad-browser.ipk`, `jihad-mochi.ipk`, `jihad-mojo.ipk`, the 1.0.2 and 1.0.3 Enyo `.ipk`s) —
  about 230 MB of the user's volume that nothing uses. Left for the owner to delete.

---

## 2026-10-02 delta — owner decisions carried out; the Mochi parity omissions built (read first)

The owner answered the open decisions and gave a go-ahead for the removal audit, the engine push
and a reboot. Per-task record: `context/impl/impl-ce310-loop.md` (rows from "2026-10-02" on);
evidence: `context/impl/evidence-2026-10-02/`; plan: tiers 54–61 of `context/plans/build-site.md`.
**Nothing was pushed** (see "Waiting on the owner").

**Decisions taken, and done:**
- The card panels lose Block Popups / Accept Cookies / Enable JavaScript (Enyo, Mochi); the settings
  page owns them; "More Settings" opens it. The Enyo card no longer replays its stored copies.
- Flash comes from the device's own plugin folder (`/media/cryptofs/apps/usr/lib/BrowserServerPlugins`,
  the HP Flash plugin app) — scanned after the profile folder, skipped when the profile has its own
  copy. One stored on/off value (`plugin.state.flash`): a row on the settings page, a real switch in
  the Enyo and Mochi panels through the variant's Luna service (`getFlash` / `enableFlash` /
  `disableFlash`; the setters accept only the variant's own card).
- No Mochi parity omission was accepted. Built and shown on the device: bookmark editing, bookmark
  thumbnails, downloads a page starts (one fetch, with retry), long-press menu, share sheet and Add
  to Launcher, certificate details, search-engine choice, Flash switch, Clear History that clears the
  engine too, a confirmation before each clear, grouped history dates. `app-mochi/PARITY.md` is
  refreshed. **Print is not built**: no printer the device can reach, so nothing could be verified.

**Defects found on the way and fixed:**
- Closing ANY card unregistered the add-on install prompt and the JS notification door for the rest
  of the daemon's life (the page destructor cleared a process-wide sink, and clearing it dropped
  once-per-process observers). Installs were downloaded and then cancelled with no prompt.
- The Mochi bookmarks list could never show a row (ordered by an un-indexed db8 property), and a
  Mochi panel hidden at layout time opened blank (never measured).
- With a profile copy and the system folder both scanned, Flash was registered twice.
- The Enyo certificate view could never open on webOS CE (see traps) and threw on a certificate with
  no common name.

**Waiting on the owner (approved, but the session's permission gate refused both again):**
- Engine push: `git -C third_party/uxp push fork jihad-engine-mods`, then bump the gitlink and the OE
  SRCREV (T-279). Two local engine commits: `1fff802335`, `9dedcd5fe5`.
- Variant removal (T-231…T-234, T-273): the audit script is on the device —
  `/tmp/rm1.sh <variant> <appid> <job> <luna name> <shim>` (volatile: re-push it from the scratch
  copy or rewrite it if `/tmp` was cleared). The test extension is installed in the Enyo and Mochi
  profiles for the "its extensions go, the other's stay" check. Profile backups of all three variants
  were taken to the host before anything else.
- A printer the device can reach, for Print (T-310).
- The human checklist (T-317): hands-on steps, listed at the end of the session's report.

**Traps found this session:**
- `/tmp` on the device is a 40 MB tmpfs. Three profile tarballs filled it; `novacom put` then fails
  with "No space left on device". Stream large things straight to the host instead.
- A card may load a local file ONLY from its own application directory or `/media/internal`
  (LunaSysMgr `isAllowedFileAccess`), and its WebKit refuses a local file over XMLHttpRequest. A
  script or image tag pointing into the app directory works. `/var/…` and `/tmp/…` do not.
- `com.palm.certificatemanager` does not exist for a card on webOS CE ("Service does not exist").
- While an engine dialog is up the daemon answers nothing over Luna either.
- This Enyo 2 has `resize()`, not `resized()`; a panel shown after layout needs it.
- db8 refuses an ordered query on a property the kind has no index for (`-3965`), and an Enyo 2 card
  shows that as an empty list, not an error.
- `pkill -f <pattern>` kills the shell that runs it if the pattern is in its own command line.
- An upgrade `.ipk` install overwrites the package's files but does NOT remove an extra file: a
  pushed test hook's manifest edit is undone by an install, its `JihadSelfTest.js` is left lying in
  the app directory. Always finish a hook session with `card-selftest.sh <shell> restore`.

**Tools added:** `build/webos-oe/card-selftest.sh` (+ `render/goanna/test/{mochi,enyo}-selftest.js`)
drives a shell's own chrome on the device through its handlers; `build/webos-oe/prefs-row-walk.sh`
walks every settings-page row.

**Device state as left:**
- All three variants installed through `org.webosinternals.ipkgservice`: libxul
  `65e3cc84891c59e9ede40cc7b3de0802`, daemon `1a70344214e9e266c894782ed10286b9`, goanna.js `97f981b3bc03…`,
  PDK adapter impls unchanged (enyo `6a35d778…`, mochi `44ab2e23…`, mojo `25aa85a4…`). Shell sources
  on the device compare equal (md5) to the repo at the last commit. The Enyo package installed is
  `690d8c3c…`; Mochi and Mojo were installed from an earlier build of the same payload
  (`a9ca38d8…`, `59d727a0…`) — the copies now in `build/webos-oe/out-ipk/` are a later rebuild whose
  payload is identical but whose package bytes are not.
- **The device was rebooted once** (owner-approved) with the shipped, unmodified jobs: all three
  daemons came up, Luna registered at first start, extensions survived. Afterwards `JIHAD_INJECT=1`
  was re-added to the three jobs (remount rw → edit → remount ro) and the daemons restarted. The
  root filesystem is READ-ONLY at rest now (it was read-write before the reboot, found that way).
- Flash: no variant has a copy in its profile any more (the hand-copied one was removed from Enyo);
  all three get it from the system folder; the value is ON in all three.
- **The test extension `jihad-effect@riverstonerelay.net` is installed in the Enyo and Mochi profiles
  on purpose** (for the removal audit) — it turns every page's background magenta in those two
  variants. Remove it from `about:addons` once the audit is done.
- `/tmp` was wiped by the reboot. Restaged: the test pages (`stage-test-pages.sh`), `fresh-card.sh`,
  `inst3.sh`, `fin1.sh`, `ps.sh` and the removal audit script `rm1.sh`. NOT restaged: the media clips
  (`stage-media-pages.sh`), the Flash test movies except `jihad-anim`, `uinput_kbd`.
- Cards open: Enyo and Mochi on `file:///tmp/jihad-plain.html`. No test hook on the device: both
  manifests are the shipped ones and no `JihadSelfTest.js` is left (an upgrade install leaves an
  extra file behind — it was removed by hand).
- Mochi card data left from the tests: a few history rows and downloads-view rows (their files are
  deleted); the search engine is back on DuckDuckGo; no bookmarks.
- Four fault reports in `/var/log/reports/librdx/`; the new one is `BrowserServer-atlas` SIGBUS at
  the moment of the reboot — Atlas's daemon, not ours. LunaSysMgr was restarted about a dozen times
  by `card-selftest.sh push` / `restore` (by design: it caches card JS).
- `/var` 23%. Residue still to delete by hand: `/media/internal/downloads/jihad-testfile{,-1,-2}.bin`.
- Cavekit: registry 96 complete, 18 blocked (owner / person / printer), 1 pending behind them. The
  loop was torn down at the stop. `.cavekit/config` carries an uncommitted edit of the owner's.

---

## 2026-10-01 (third session) delta — every agent-doable sweep run on CE 3.1.0 (SUPERSEDED where the delta above disagrees)

`/ck:make` ran the rest of the build site inline. Registry: 72 complete, 18 blocked (owner / human),
1 pending behind a blocked task (T-236). Per-task record: `context/impl/impl-ce310-loop.md`; the kits
carry the evidence on each criterion; screenshots in `context/impl/evidence-2026-10-01/`.
**Nothing was pushed.** Engine commits `1fff802335` and `9dedcd5fe5` on `third_party/uxp`
`jihad-engine-mods` are LOCAL; the parent gitlink and the OE SRCREV still say `bd49435b` (T-279).

**Verified on the device (webOS CE 3.1.0), all three variants unless said:**
- Preferences: the page renders and writes only its own variant's `prefs.js`; typed values save on
  blur and on Enter; JavaScript row is back and survives a card relaunch and a daemon restart; the four
  frozen settings work from the page and from the shipping Enyo card; Mojo/Enyo/Mochi adopt page edits.
  Every one of the 56 table rows was then walked on the device through its own control
  (`build/webos-oe/prefs-row-walk.sh`): all 56 change the engine pref they name. A real key path
  (the kernel keyboard) types into a settings field.
- `window.open` from a tap opens a new card (new, `nsIWindowProvider` → `msgCreatePage`).
- Input sweep (taps, click count, toggles, key events, non-ASCII, selection, Enter/Tab, zoomed link),
  `about:config` end to end, the `about:addons` tools menu, touch events with one and two fingers.
- Offscreen sweep (size tracking, exact colours, buffer rotation, messages), `<select>` → card list.
- Shell sweeps: launch target on the variant's own socket, find, alert, failed load, 302, HTTP auth.
- Daemon sweeps: cookie + disk-cache persistence, low-memory guardrail, public `clearCookies` /
  `clearCache` on install-started daemons, dialogs hold the page.
- Device-build sweep: C++14 program, ELF attributes = CPU, memory (126 MB after eight sites, cap 150),
  the seven adapter-deps libraries match the manifest on CE.
- Key codes MEASURED from a real key path. `render/goanna/test/uinput_kbd.c` makes a kernel keyboard
  that LunaSysMgr on CE takes for a Bluetooth one; its keys reach the card and the daemon.
- Volume HUD: a volume KEY press during page audio changes the level and raises the HUD.
- Flash 33 fps; the in-tree control plugin loads, draws at the right place, takes a tap and a key.

**Defects found by the sweeps and fixed (all device-verified, all committed):**
no `change` event after typing; number fields edited the wrong element; chrome pages never scrolled
natively; the card re-enabled JavaScript on every connect; settings edits reverted on Back;
pages without a viewport tag drew as a thumbnail in Mojo; page key events carried raw webOS codes;
Up/Down were swapped, no Home/End; a field low on a tall page stayed under the keyboard; popup taps
were divided by the zoom twice and an opened menu was not painted; Mojo ignored a launch `target`;
find/selection was white on white; HTTP auth raised no dialog at all; damage rectangles were not
scaled at a fit zoom (clipped plugin, inexact Flash box).

**Still open, and why:**
- **Needs the owner's word:** removing a variant (T-231–T-234, T-273 — the permission gate refused
  it as irreversible deletion, so fresh-from-nothing install, the removal audit and "extensions of a
  removed variant" are untested); pushing the engine branch and bumping gitlink + SRCREV (T-279);
  how a user gets Flash; which rows the card's own settings panel should keep (T-290); Flash pacing
  B-vs-C (T-287); anything that needs a reboot (no reboot was made).
- **Needs a person at the device (T-280–T-291):** finger on card chrome, media controls, VKB typing
  and held Backspace, pinch, a real double tap on a plugin (T-212 is built and on the device), the
  physical volume rocker, the Mochi parity sign-off.
- **Known and recorded, not fixed:** arrow keys do not scroll a fit-zoomed page; the keyboard-cover
  check runs only at zoom 1; LunaSysMgr sometimes keeps Up/Left/Right from the kernel keyboard for
  itself; a failed load shows the engine's alert AND the shell's error panel; `window.open` gives
  the opener no window handle.
- **GRE key handover (gre-widgets R3):** `JIHAD_GRE_KEYS=1` in a job file turns it on for a session.
  It works for typing/arrows/Home/End/Backspace/Delete and does not crash; Enter/Tab stay on the
  daemon path. A clean handover needs two engine changes — see the kit.

**Device state as left:**
- All three variants installed through `org.webosinternals.ipkgservice` from the packages now in
  `build/webos-oe/out-ipk/` (enyo 1.0.4 `a0df34da…`, mochi 1.0.0 `dbe4f747…`, mojo 1.0.0 `074be9d3…`):
  libxul `65e3cc84891c59e9ede40cc7b3de0802`, daemon `50615b82ba73f06bb72cdbfc30a663fd`, goanna.js
  `82f9bbb3150b…`, PDK adapter impls enyo `6a35d778…` mochi `44ab2e23…` mojo `25aa85a4…`. Daemons were
  started by the installs; LunaSysMgr was not restarted by them (same pids before and after).
- Jobs are the shipped ones plus `JIHAD_INJECT=1` (re-added by hand after each install — an install
  writes the shipped job). No `JIHAD_GRE_KEYS`, `PULSE_SINK`, pacing or log env left behind.
- Enyo profile has `plugins/libflashplayer.so` (hand-copied, stock md5); the test plugin was removed.
  Mochi/Mojo have none. No test pref is left in any `prefs.js` (Enyo's was compared against a copy
  after the row walk).
- Cards left open: Enyo on `about:preferences`, Mochi and Mojo on `file:///tmp/jihad-shell.html` (none on `about:blank`).
- The uinput test keyboard is not running. `/tmp` holds test pages, scripts, `uinput_kbd` and
  screenshots (volatile). Residue to delete by hand: `/media/internal/downloads/jihad-testfile{,-1,-2}.bin`.
  `/media/internal/.developer/` holds our three `.ipk`s next to other people's.
- No reboot was made all session. `/` is read-write at rest (as found). `/var` at 21%.
- Three fault reports in `/var/log/reports/librdx/`, all from before this session's sweeps (the
  upgrade crash of the second session and two deliberate kills); none new.
- Cavekit: the loop is torn down (`teardown-loop`). The default `session_budget` of 500,000 stopped
  it at 1.1M tokens; the owner raised the live number in `.cavekit/token-ledger.json` to 10,000,000.
  `.cavekit/config.json` still says 500,000 and is what a NEW ledger starts from. `.cavekit/config` is
  a `key=value` file (it holds `codex_model`) and has an uncommitted edit of the owner's.

**Traps found this session:**
- Inject `click X Y` takes DOCUMENT px × zoom; `rect` answers in viewport CSS px. The card zooms to
  1.0 when a field takes focus, so coordinates taken before the first focus are wrong after it.
- `57346` is `0xE002`, not `0xE0A2` (57506). Arrow codes: Up 57504, Down 57505, Left 57506, Right 57507.
- Card JS is cached in LunaSysMgr until it restarts; `push-card-js.sh` handles it.
- `takeScreenShot` writes asynchronously: wait two seconds before reading the file.
- The `partial paint` log line is rate-limited to one per 2 s — it is not a frame counter.
- A banned port (e.g. 9) raises an engine alert that holds the daemon until the pipe is answered.
- An engine dialog holds the daemon: answer the FIFO named in the `dialog … -> card (pipe …)` line.
- `goanna.js` on the device comes from `make-device-bundle.sh`; a pref edit needs it re-run.
- A pref SET through the page while its value equals the default leaves no line in `prefs.js`.

---

## 2026-10-01 (second session) delta — kits updated, six defects fixed and device-verified; stopped early on the usage limit (SUPERSEDED where the delta above disagrees)

Kits were brought in line with CE 3.1.0 first (commit `f12c1111`), the build site regenerated
(`context/plans/build-site.md`, T-201…T-293), then `/ck:make` ran inline. Per-task record with every
number: `context/impl/impl-ce310-loop.md`. Screenshots: `context/impl/evidence-2026-10-01/`.
Nothing was pushed. The Cavekit loop was torn down at the stop (usage limit); the task registry (`.cavekit/task-status.json`, 37/91 complete) is intact and `/ck:resume` picks it up.

**Verified on the device (webOS CE 3.1.0), kit boxes closed:**
- `<video>` plays to the end — engine fix `1fff8023` on `third_party/uxp` `jihad-engine-mods`
  (LOCAL, unpushed; gitlink and OE SRCREV still `bd49435b`). 12/12 runs, VP8 + Theora, file + http.
- Codec table measured (VP8/VP9/Theora/Vorbis/Opus/WAV/FLAC play; H.264/MP3/AAC refused). FLAC needed
  the ffvpx libs, which were built but never bundled — now in `make-device-bundle.sh` and the push script.
- Idle daemon: 0.05% CPU, ~1 wakeup/s, 0 log bytes (was 2.4%, 117/s, 48 B/s). Log capped while running
  (copy-then-truncate, two in-lifetime rotations shown). `about:blank` settles (0 paints / 30 s).
- Card open on a static page: 2.2% CPU (was 12.3%) — quiet tick.
- Luna -1027 on fresh install: CONFIRMED, fixed in postinst (hub rescan) and daemon (retry), verified
  through `org.webosinternals.ipkgservice` on all three variants.
- Upgrade crash found and fixed: postinst `cp` over the mapped adapter shim killed LunaSysMgr at the
  next card launch; it now replaces by rename (three upgrades since, LunaSysMgr survived).
- TLS: `TLS 1.3` captured from howsmyssl and Cloudflare trace.
- Media controls: the stuck `0:00` scrubber bubble reproduced and fixed (daemon grows the damage box);
  click-seek works; mute/slider reach the pulse stream. Play/pause both directions.
- Cert store on CE works; two daemon fixes (retry the FAILED url after trust; drop the redundant
  engine error alert before the SSL confirm). Toast seen in all three shells.
- R9 probes: glibc 2.8 writes the same pshared-mutex `__kind` as 2.23 (the "second trap" was a
  2.5-proxy artefact); Flash's 67-lib closure resolves on CE.
- Flash on CE: works once `libflashplayer.so` is in the profile. The shipped build was pacing it on
  the 8 ms tick (worst histogram); the daemon now uses 16 ms while a plugin is on the page.

**Still open, and why:**
- **Fresh install from NOTHING + the postinst reboot (T-231…T-234, T-273):** removing a variant was
  refused by the session's permission gate (irreversible deletion). Needs the owner's go-ahead. The
  installs done today were install-OVER through ipkgservice.
- **Human-only (not attempted, not counted):** finger on the media controls / volume slider, volume
  HUD (needs a hardware key press), Flash B-vs-C eyeball, Downloads-app look, card-chrome taps, VKB.
- **Not reached (usage limit):** Atlas coexistence run (identity columns ARE checked: all distinct),
  volume-HUD write-up (T-240), add-ons/XPI sweep, preferences sweep, input sweep, offscreen sweep,
  shell sweeps, daemon sweeps, memory sweep, T-212 (plugin VKB), T-214 (arrow-key inject finding),
  rebuild of the three `.ipk`s.
- **Decisions for the owner:** how a user is meant to get Flash (nothing ships or installs
  `libflashplayer.so`; the CE profile had none); push `1fff8023` to the fork and bump gitlink + SRCREV.
- v3.1.0 `scripts/codex-review.sh` still needs `a833abf` cherry-picked; no Codex tier gate ran.

**Device state as left:**
- All three variants ipkg-registered, libxul `65e3cc84891c59e9ede40cc7b3de0802`, daemon
  `46d3714d430162502b3630cf63d4854b`, goanna.js `01154654…`, ffvpx libs present. **The `.ipk`s in
  `build/webos-oe/out-ipk/` are STALE** (daemon `3e29f045`, old Mojo toast): run `build-variant-ipk.sh`.
- Jobs are the shipped ones plus `JIHAD_INJECT=1` (all three). No pacing or log-cap env left behind.
  Enyo's `MOZ_LOG` is gone.
- Enyo profile has `plugins/libflashplayer.so` (hand-copied, stock md5). Mochi/Mojo have none.
- Mojo toast fix (`bottom: 84px`) is on the device but the card runs cached JS until LunaSysMgr restarts.
- LunaSysMgr crashed and restarted once today (the upgrade defect, 14:49 UTC; report in
  `/var/log/reports/librdx/`). The USB dialog it brought up was dismissed. Display set
  `onWhenConnected:true`.
- Residue to delete: `/media/internal/downloads/jihad-testfile{,-1,-2}.bin`; `/tmp/jm/*` and
  `/tmp/*.sh`/`*.png` are volatile. Other people's ipks in `/media/internal/.developer/` were left alone.
- `/` is mounted read-write at rest on this CE image (found that way). `/var` at 13%.
- Platform cert store holds session serials 1–3 from the tests (swept at daemon teardown/startup).

**Traps found today (all in `impl-ce310-loop.md`):** display off/locked or a system dialog makes
`takeScreenShot` return a stale frame; a second disconnected card is what gets photographed; inject
`click` takes CARD px, `clickoff`/`clickid` bypass the input queue; a `launch` in the first minute
after an ipkgservice install is dropped; `ipkgservice/install` returns before it is finished.

---

## 2026-10-01 session delta — device is now webOS CE 3.1.0, Cavekit is now v3.1.0 (SUPERSEDED by the delta above; kept as the stock-take)

This was a stock-take plus one finished diagnosis. **No kit was edited and nothing was fixed** — the
user's standing instruction is "update the kit criteria to reflect the current state BEFORE completing
tasks", and the session ended by moving the tooling to Cavekit 3, which needs a restart. Everything
below is input for that kit update. Nothing here is committed except what `git log` shows.

### Process: Cavekit v3.1.0 (was v2.0.0)

- `~/.cavekit` is on branch `cavekit-3.1.0` (tag `v3.1.0`, `9aa1905`). The two local v2 edits are saved
  as commits on `local/v2.0.0-edits-2026-10-01` (`a833abf` codex-review invocation, `b062631` findings).
  **v3.1.0's `scripts/codex-review.sh` still carries the stale `codex --approval-mode … -p` call and
  `o4-mini`**, so Codex review degrades until `a833abf` is cherry-picked onto it.
- **Start Claude Code from `Jihad-Browser/`, not from the parent `Jihad/`.** v3 resolves `context/` and
  `.cavekit/` against the CWD (`cavekit-tools.cjs`: `CAVEKIT_PROJECT_ROOT || process.cwd()`), and both
  live here. The parent's `CLAUDE.md` still loads from a subdirectory.
- First commands: `/ck:init` (idempotent — creates the v3 runtime state next to the existing v2
  `.cavekit/config`), then the kit update below, then `/ck:map`, then `/ck:make`. `/ck:status` and
  `/ck:resume` are new. The `bp:` alias is gone.
- **TRAP — v3's tool cache will serve stale device readings.** While a loop is active
  (`.cavekit/.loop.json` exists) a PreToolUse hook answers `Read`/`Grep`/`Glob`, and any Bash command
  that BEGINS with `ls|find|cat|head|tail|wc|which|file|git status|log|diff|show…`, from a 120 s cache.
  A device probe or a re-read of a growing log that starts with one of those words returns the previous
  output. Commands that begin with `novacom`, `cd`, or a variable assignment are never cached — keep
  device commands in that shape.

### The device: webOS CE 3.1.0 (build 86, BUILDTIME 20260830), freshly installed

Measured on the device, not assumed:

- Kernel `2.6.35-palm-tenderloin` and **glibc 2.8 are unchanged**, so every cross-ABI statement in
  cavekit-device-build.md R9 still describes this device.
- Stock OpenSSL 0.9.8 is still `/usr/lib/libssl.so.0.9.8`; the new stack is side-by-side OpenSSL 1.1.1w
  (`ssl11`, `ssl11dl`, `ssl11mail`; `curl 7.88.1 … OpenSSL/1.1.1w`). **Jihad uses neither** — page TLS is
  the engine's own NSS 3.90 (`security.tls.version.max=4`). HTTPS loads work (`https://example.com`,
  `https://www.howsmyssl.com/a/check`), but **the negotiated `tls_version` string was never captured**
  (the grep for it came back empty on 2026-09-27) — that one read is still owed before any kit says
  "TLS 1.3 verified".
- CE preinstalls the **Atlas** browser (`org.webosports.app.atlas`, `BrowserAdapterAtlas.so`,
  `/tmp/yapserver.atlas`, its own daemon). A fourth browser now coexists; R7 independence has not been
  re-checked against it.
- Flash is still present (`com.palm.app.flashplugin-001`, same `libflashplayer.so`), the
  `com.palm.flashgraphics` role name is in the stock browserServer role files, and there is still no
  keyboard (`gpio-keys`, `pmic8058_pwrkey`, `headset` only).
- **Every `[x]` that says "device-verified" was verified on webOS 3.0.5.** None has been re-run on CE
  3.1.0 except what is listed in this delta.

### What the interrupted 2026-09-27 session did (recovered from its transcript)

Rebuilt the daemon (YAP contract OK, 73 commands), built all three `.ipk`s (enyo 1.0.4, mochi/mojo
1.0.0) and deployed all three with `push-variant.sh` (the real postinst, as root). On CE 3.1.0 that
gave: three daemons running, three YAP sockets, card renders, pages load over HTTP and HTTPS.

- **`<audio>` works on a clean install.** Vorbis: `paused=false t=9.926 dur=15`, ALSA `state: RUNNING`,
  pulse sink-input RUNNING at 100%. The 2026-08-20 "currentTime never advances, stream stuck PREPARED"
  finding in `context/impl/impl-media-controls.md` was an artifact of the hand-pushed engine that
  session left behind — it does not reproduce. The scrubber/volume-widget/volume-HUD items in that file
  have NOT been re-tested.
- **Fresh-install LS2 ordering — unverified, looks real.** The first daemon start after postinst logged
  `LSRegisterPalmService('net.riverstonerelay.jihadBrowser') FAILED (code=-1027)`; it registered after
  `ls-control scan-services` plus a daemon restart. If postinst starts the daemon before the hub has
  rescanned the role files, the toast channel and `clearCookies`/`getChromePrefs` are dead until the
  next restart. Read `packaging/gen-variant-scripts.sh` before believing either way.

### NEW DEFECT 1 — `<video>` dies with MEDIA_ERR_DECODE after 10–60 frames. ROOT CAUSE FOUND, fix NOT applied

Symptom, every codec (VP8, Theora), `file://` and `http://`:
`err=3:0x8007000e: DoDecode`, `vq=9/0/0` … `57/0/0`, then playback stops. The frame count at failure
varies run to run, which is the tell.

Cause, from two rounds of temporary stderr traces plus the source:

1. `BasicImageLayer::Paint` (`gfx/layers/basic/BasicImageLayer.cpp:72`) swaps the `ImageContainer`'s
   factory to the BasicLayerManager's `BasicImageFactory` **for the duration of the paint** and restores
   it afterwards. `IsCompositingCheap()` is false for BasicLayers, and BasicLayers is what paints here
   because OMTC is off (`JIHAD_DISABLE_OMTC=1`).
2. The decoder thread calls `ImageContainer::CreatePlanarYCbCrImage()` concurrently. Inside that window
   it gets a `BasicPlanarYCbCrImage`.
3. `VideoData::SetVideoDataToImage` always does `SetDelayedConversion(true)` then `CopyData()`, and
   `BasicPlanarYCbCrImage::CopyData` (`gfx/layers/basic/BasicImages.cpp:88`) does
   `RecyclingPlanarYCbCrImage::CopyData(aData); if (mDelayedConversion) { return false; }` — it reports
   failure for a copy that succeeded.
4. `CreateAndCopyData` returns null → the decoder returns `NS_ERROR_OUT_OF_MEMORY` → MEDIA_ERR_DECODE.

On desktop the paint window is microseconds; on the TouchPad a software paint is 40–160 ms, so a decode
lands inside it within a second or two. Evidence: the trace fired `CreateAndCopyData:
SetVideoDataToImage/CopyData FAILED` with NONE of the inner allocation/lock/size traces — i.e. the base
copy succeeded and the `false` came from the delayed-conversion line.

Proposed fix (three lines, engine, **not built, not verified**): in `BasicPlanarYCbCrImage::CopyData`,
return the base class's result and return `true` under delayed conversion. A delayed image is fully
usable — `GetAsSourceSurface()` already converts on demand when `mDecodedBuffer` is null.

This also re-dates two kit boxes: "VP8 plays" (2026-08-10) and the play/pause `[~]` (2026-08-15,
`t=0.73`) were both read inside the first second, before the failure.

Test assets: device `/tmp/jm/` (volatile) holds `jihad-media.html` (state readout in `#state`, pick the
clip with `?v=clip10v.webm`), `clip10{,v,a,g,op}.webm`, `clip10.ogv`, `tone15.{ogg,wav}`. Regenerate:
`ffmpeg -f lavfi -i "testsrc=size=320x240:rate=15:duration=10" -c:v libvpx -b:v 200k -an clip10v.webm`,
`ffmpeg -f lavfi -i "sine=frequency=440:duration=15" -c:a libvorbis -q:a 3 tone15.ogg`. The page itself
was pulled off the device and is now `render/goanna/test/jihad-media.html` (untracked, md5-matched to
the device copy); the clips are regenerated, not stored.

### NEW DEFECT 2 — an idle daemon fills `/var`

A daemon with NO card connected writes one `tick period` line every 2 s and nothing else: **82 B/s,
~7 MB/day per variant** while the device is awake. mochi and mojo had reached **10.1 MB each** after
3.6 days idle, on a 62 MB `/var`. Three variants idle is ~21 MB/day. The job rotates the log only at
start. Same family as `jihad-var-full-kills-daemon-log`: a full `/var` freezes the log and a frozen log
reads as a live one. The same lines show the idle daemon ticking at 8 ms with no page (`n≈241` per 2 s,
~2.8% CPU each, indefinitely).

### NEW DEFECT 3 — `about:blank` is a repaint storm

On `about:blank` the daemon logs `painted shmid=… bytes=0 … ms=35` about 22 times a second forever
(663 full paints in 30 s, 2.4 KB/s of log, ~210 MB/day). The full path gets a zero-byte frame, will not
publish it, and tries again every tick. `about:blank` is an allowlisted home page (`safeUrl`), so a user
can select this state. A static page with real content is quiet (16 lines / 30 s).

### Seen, NOT verified

On the media test page the card and daemon traded `emitGeometry contentSize=…` / `setZoomAndScroll
zoom=…` continuously (1662 → 2102 → 2022 → 2012 → 1972 → 2042 px). The page's `#state` is
`white-space:pre` and its event line grows, so the content width really does change every 500 ms —
this is probably the page and not a fit-width feedback loop. Do not record it as a defect without a
page whose content width is fixed.

### Kit work owed before any task (this is the next step, not optional)

- cavekit-device-build.md R4: the target is now CE 3.1.0; add criteria for fresh install, LS2
  registration on first start, coexistence with Atlas, and a re-verification sweep of the 3.0.5-only
  `[x]` boxes. R8: a log-growth bound and an idle-tick criterion (defect 2).
- cavekit-gre-widgets.md R1: `<video>` is broken past the first second (defect 1) — the "VP8 plays"
  and play/pause boxes are overstated. R7 still says "the engine has NO audio output at all", which
  has been false since 2026-08-15.
- cavekit-offscreen-rendering.md R8: a genuinely blank page must settle (defect 3).
- cavekit-browser-services.md R5: record the engine-NSS TLS position and the uncaptured `tls_version`.
- `context/impl/impl-media-controls.md`: the 2026-08-20 diagnosis is superseded (see above).

### Device and tree state as left

- All three variants installed from the 2026-09-27 `.ipk` payloads. **enyo runs a TRACED libxul**
  (md5 `cb514e9e11f34a6db94ceb1d44222cce`, prints `[jihad-media-trace]` on a failed frame copy); mochi
  and mojo run the `.ipk` build (`78c3b51a60d9959cbe313696e8ae26a7`). A push of all three puts them
  back in step.
- `/etc/event.d/jihad{,-mochi,-mojo}` all carry the device-local `JIHAD_INJECT=1`. **enyo's also carries
  `MOZ_LOG=sync,MediaDecoder:5,…`** from 2026-09-27 — it produced zero lines and should be removed
  (`sed -i 's/ MOZ_LOG=[^ ]*//' /etc/event.d/jihad`, then `stop jihad; start jihad`).
- The enyo card is parked on `/tmp/jihad-plain.html` (static). **Do not park on `about:blank`** — defect 3.
- mochi and mojo logs were truncated at 05:31 device time; `/var` is at 12% (54.7 MB free). At the
  idle rate that is days, not weeks — check `df /var` first thing.
- `third_party/uxp` is clean at `bd49435b`; the trace edits were reverted. The out-arm objdir libxul
  (2026-10-01 08:25) is the traced build and is stale against the tree until the next engine build.

---

## 2026-08-17 session delta — speaker route + live volume SOLVED, Mochi safeUrl done (read first)

The non-human-gated engineering surface is essentially exhausted this session. Kit-wide only **2**
criteria remain open (`grep -rn '\- \[ \]' context/kits`), BOTH keyboard/hardware-gated (there is no
keyboard on the device — open work item 1). PICKUP **open work item 3 is STALE**: R8's last criterion
is `[x]`, decided 2026-08-10 (geometry guards + the sub-rect argument bound the partial path; no blank
check needed).

- **Engine media now plays on the built-in SPEAKER at the system volume, and volume buttons track it
  live** (`render/goanna/BrowserPageGoanna.cpp`, commit `ed6cced6`; pairs with UXP-Jihad cubeb
  `bd49435b`). audiod refuses to route/scale OUR stream (its media volume is a PULSE control, proven by
  an `amixer contents` diff showing zero ALSA change on a button press), so the daemon drives the
  WM8994 mixer directly: a poll thread on `jihad_pulse_active_streams()` runs state-dir shell scripts
  it (re)writes from embedded constants — `audio-on.sh` (level `numid=74/86` from `getVolume`, then the
  DAC1→speaker switches `191/186/237/235/87`), `audio-off.sh` (mute amp `87` at rest → no max-volume
  burst), and `audio-vol.sh` every ~400ms (re-mirror `getVolume` → live tracking). `pulse.props` keeps
  the stream on `pcm_output` (NOT `media.role`/pmedia, which the forced route can't reach). Full detail
  + the dead ends: `context/impl/impl-audio-backend.md` §2026-08-17. Ear-confirmed: speaker ✓, no burst
  ✓, ~volume ✓. **RESIDUALS (human-gated, not shipped-blocking):** the volume OSD/HUD does not show for
  direct mixer writes (audiod-bypass, cosmetic); HTML5 video-controls taps are the separate offscreen
  hit-test item. **SHIP GATE:** parent gitlink + OE SRCREV stay at `81e10aa3` until UXP-Jihad
  `bd49435b` is pushed — the .ipk engine keeps the counter inert (audio unchanged) until then; the
  device runs the full hand-deployed stack now.
- **Mochi `safeUrl` allowlist done** (`app-mochi/source/JihadChromePrefs.js`): `http(s)://` or
  `about:(preferences|settings|jihad|isis|blank)` pass, everything else → `""`, applied in
  cleanLinks/loadHome/saveHome.

---

## 2026-08-16 session delta — bitbake `.ipk`s ship + the media scrubber is fixed (read first)

The two biggest open items are CLOSED, and this session's work IS committed (branch
`jihad/about-preferences-and-settings-merge`; engine mods on `third_party/uxp` branch
`jihad-engine-mods`).

- **OE bitbake produces all three `.ipk`s (device-build R3 DONE).** `bitbake
  net.riverstonerelay.jihad-browser{,-mochi,-mojo}` → `639 tasks ... all succeeded`, zero errors;
  each `.ipk` extracted + verified COMPLETE by content (daemon, libxul, plugin-container, ld-2.23,
  goanna.js, 1104-file chrome). Five recipe gaps were fixed to get here — see `../context/plans/build-site.md`
  T-154 and `../context/impl/dead-ends.md`. **Trap that ate two "successful" builds:** a goanna
  SRCREV bump does NOT re-fetch in this bitbake-1.18 setup (do_unpack keeps the old checkout); a
  chrome-only change needs `bitbake -c cleansstate goanna jihad-deviceroot
  net.riverstonerelay.jihad-browser{,-mochi,-mojo}` (after pre-warming the DL_DIR git mirror) + a
  CONTENT check of the packaged file, never mtime/size.
- **Media scrubber jitter/flash/no-settle FIXED (gre-widgets R1 back to `[x]`), device-confirmed.**
  Instrumentation proved the media/DOM state is perfect — the defect was the daemon's offscreen
  paint: damage-only repaint into three rotating buffers left GHOST thumbs (each buffer got only the
  latest frame's damage though it was several frames stale). Fixed with per-buffer damage
  accumulation (`BrowserPageGoanna` `BufFrame.dmg*`). Plus videocontrols: `ended` snaps the thumb to
  `duration`, and a 40ms interval interpolates the thumb from the live currentTime clock. 40ms is
  the ceiling — faster (25ms) overruns the adapter round-trip and FREEZES (checked against Atlas
  BrowserServer's identical double-buffer + wait-for-return model). Residual un-smoothness is the
  ~25–30fps software-paint cap, i.e. hardware.
- **Audio plays** through the cubeb PULSE backend (`JIHAD_PULSE_SINK=pmedia`), device-confirmed
  audible — the ALSA-bridged path was policy-muted; the pulse-native path gets 100%.
- **Engine provenance changed:** the jihad engine delta is now a durable commit `0c10df5c` on
  `third_party/uxp` branch `jihad-engine-mods` (pristine UXP `b2594a4` + the delta), pinned by the
  goanna recipe SRCREV — not only the desktop patch queue. Reproducibility caveat: that commit is
  now pushed to the fork `https://github.com/NotAlexNoyle/UXP-Jihad` (`.gitmodules` points there,
  branch `jihad-engine-mods`, parent gitlink bumped to `81e10aa3`), so a fresh clone + submodule
  update resolves the SRCREV.
- **Dotted-mochi `.ipk` was a 07-29 orphan (removed).** Current recipes emit only the HYPHENATED
  ids (`…-mochi` / `…-mojo`).

Device was used this session (TouchPad on novacom); it runs the pulse-audio libxul + per-buffer-fix
daemon + scrubber-fixed videocontrols. The 2026-08-15 and 2026-08-10 sections below are retained as
history — where they say "nothing is committed" or "the device is absent", read this delta instead.

---

## 2026-08-15 DEVICE session — the TouchPad reappeared near the end (historical delta)

Full transcript: `context/impl/impl-device-2026-08-15.md`. The device was plugged in mid-session and
the enyo variant was redeployed (ipk 1.0.4 + current daemon/adapter). Verified ON HARDWARE:

- **Cert store (T-135) — CLOSED end to end.** `/var/ssl/jihad/enyo` created (daemon is in group
  `luna`), real DER→PEM written, classified to ordinal 18 from `nsISSLStatus` flags, `CertInitCertMgr
  rc=0`, `Adding Entry … serial 6`, `CertAddTrustedCert` rc=0, NSS override + reload, page loads.
  `libPmCertificateMgr.so` present on 3.0.5. browser-services R5 device box → `[x]`.
- **Toast channel (T-146) — CLOSED.** `clearCookies` on the public bus pushed a notify and the Enyo
  card rendered the "Cookies cleared." toast, visible in a device screenshot. gre-widgets R5 last → `[x]`.
- **Focus transitions correct on device** (editorFocused 1→0→1); the desktop focus_test failure is
  harness-side, not the daemon.
- **AUDIO: the backend works and reaches pulse, but output is webOS-POLICY-gated — and the gate is now
  FULLY reverse-engineered.** `<audio>` gives `err=0` and pulse shows our sink-inputs at
  `s16le 2ch 44100Hz`, but sinks stay SUSPENDED — webOS powers the WM8994 codec route only while a
  policy-recognised media stream plays. Stock mechanism: `element.palm.audioClass="media"` (Palm
  WebKit extension, `media.js:288`) → `pmedia` sink + audiod media scenario. Port's path (specified,
  three parts, none human-gated, in `impl-audio-backend.md` §2026-08-15): (1) route engine ALSA at the
  `pmedia` sink via `ALSA_CONFIG_PATH`, (2) hold a `com.palm.audio/media` scenario ref-counted over the
  playback lifetime (daemon already has an outbound Luna client), (3) validate. the mechanism is now
  FULLY DECODED and the fix is DETERMINED (a bounded build task, not research). Read
  `module-palm-policy.so`: virtual sinks (pmedia/…) are NULL sinks; audiod bridges one to hardware +
  powers the codec ONLY for a stream CREATED on that virtual sink; default-device streams are muted
  ("PLEASE CATEGORIZE USING A VIRTUAL STREAM"). Engine decode+clock WORKS (t 0→3.00, ended, err=0) but
  is policy-muted on pcm_output at 0%. **The ALSA backend was a DEAD END (policy-muted); the cubeb PULSE
  backend was BUILT + DEPLOYED + DEVICE-VERIFIED 2026-08-15 and it UNMUTES engine audio.** The engine
  stream is now pulse-native (`application.name="Jihad Browser"`), `Volume: 100%`/uncorked (not the
  ALSA path's forced 0%), and `/proc/asound/…/status` shows the WM8994 DAC consuming its samples
  (`hw_ptr` advancing ~44100/s). Implemented: mozconfig `--enable-pulseaudio`, pulse-0.9.22 headers
  staged in the sysroot (device-ABI-matching; re-fetch via `curl
  freedesktop.org/software/pulseaudio/releases/pulseaudio-0.9.22.tar.gz`, headers `src/pulse/*.h` +
  a `libpulse.pc`), patch `0030-cubeb-pulse-webos-virtual-sink.patch` (`JIHAD_PULSE_SINK`; cubeb
  dlopens libpulse, no link dep — all 62 symbols present in the device lib). The pulse-native app
  IDENTITY is what unmutes it. **Residual (the only thing left, needs a human EAR — both automated
  oracles broken here: `parec` monitor = 0 bytes, `hw_ptr` runs during pause): whether the speaker
  physically emits, plus a possible daemon-side hold of the `com.palm.audio/media` scenario to power
  the speaker amp (the unmute does not need it, measured).** Full spec: `impl-audio-backend.md`
  §"RESULT 2026-08-15". **Bundle-Jessie-libasound decision is WRONG:** Jessie 1.0.28 → `err=3`,
  device's own `/usr/lib/libasound.so.2` → `err=0`. Stop shipping the bundled one. MP3/AAC/H.264
  decoders remain a separate, orthogonal gap.

Device traps found: two stray `jihad.bak.*` upstart jobs were contending for the enyo socket
(removed); cryptofs forbids symlinks; a `file://` XPI navigation does NOT trigger the install flow
(so T-103's device screenshot is still open — needs an http-served or card-initiated XPI). Device
left: enyo on current binaries, job env back to shipped flags, test certs swept, adapter backup at
`/var/palm/jihad/adapter-backup-20260815/`.

## 2026-08-15 session delta — read before the 2026-08-10 body

A cavekit loop (`context/plans/build-site.md`, now reconciled row-by-row; per-wave record in
`context/impl/loop-log.md` Iteration 3) closed or advanced every host-doable open criterion.
No device all session, so nothing below is device-verified unless it says so.

**Closed outright:** ipc-contract R1 (generator vendored+patched, regeneration reproduces the
shipped wire, zero hand edits — `render/browserserver/CodeGen/`); gre-widgets R5 first criterion
(notificationbox attach/dismiss PASS on the offscreen PuppetWidget path — `prefsui_test`);
gre-widgets R7 prefs-single-source (eleven rows observed from the shared file on desktop);
preferences-ui flush box (was already device-proven 2026-08-10, box reconciled); opal machine
config (kernel string was WRONG — board is `shortloin`; pinned from HP's own source drop);
T-115 prebuilt-input manifests (187-deb sysroot + adapter-deps, generators in `build/webos-oe/`).

**Built, awaiting a device:**
- **Engine audio output** — cubeb ALSA backend is IN the ARM libxul (`--enable-alsa`, Jessie
  alsa-lib staged; `DT_NEEDED libasound.so.2`). First listen: `jihad-media.html` with an
  Ogg/Vorbis or WAV asset (MP3/AAC/H.264 decoders are STILL OFF — ffvpx config, separate gap).
  Fallbacks if silent, in order, in `context/impl/impl-audio-backend.md` (PCM `default` may route
  to a nonexistent pulse plugin; `ALSA_CONFIG_PATH` override; drop-bundled-lib).
- **Cert store (T-135)** — all three 2026-08-10 defects fixed and desktop-proven live (real PEM
  certFile, Palm-ordinal error mapping off `nsISSLStatus` — the raw nsresult was a transport-class
  lie —, three-way trust with session-serial sweep at teardown AND startup). Platform writes via
  dlopen'd `libPmCertificateMgr`; first device line: `ls /usr/lib/libPmCertificateMgr.so*`.
  Read-direction (store→NSS) is COSTED not built (`context/impl/impl-cert-store.md`).
- **Touch events (T-120)** — fence out behind **`JIHAD_TOUCH_EVENTS=1` (default OFF)**; 28-byte
  header re-staged (sizeof guard proven both ways); double-activation suppressor daemon-side;
  device procedure in `context/impl/impl-touch-events.md`. Two real bugs fixed en route (TouchEnd
  OOB index; `npPalmEnableTouchEvents` was never set — un-fencing alone was a silent no-op).
- **Non-blocking toast channel (T-146/T-148)** — `jihad::PostNotification` → `notifications` Luna
  subscription → plain-DOM toasts in all three shells. The only informational dialog (T-103
  incompatibility alert) moved onto it; cookies/cache-cleared and add-on-installed notices ADDED
  (they emitted nothing before). Three device unknowns; one Preferences→Clear-cookies run splits
  them (`context/impl/impl-toast-channel.md`).
- **XPI mismatch alert (T-103)** — observer fires on desktop with a discriminating control; device
  screenshot is the closer.

**NEW TRAPS, same class as the body's:**
- **`out-ipk/` ipks ≤1.0.3 have NO libasound.so.2 and their daemon will NOT START** against the
  new libxul. Install 1.0.4+ only; the enyo 1.0.4 / mochi / mojo ipks built 2026-08-15 carry it
  (verified in all three).
- **`build-goanna-arm.sh` exited 1 on every SUCCESSFUL build until 2026-08-15** (grep|while under
  pipefail; 27/29 patches have no JS). Fixed; historical automation that trusted its exit code
  never saw its own staleness guards run.
- **`mFlashGestureLock` is set ONLY by a DOUBLE-tap** (`handlePenDoubleClick`, which also
  smart-zooms) — the "tap inside a plugin rect" wording in older notes is wrong, and NO latch log
  compiles (`Debug.h` DEBUG off). T-124/T-144 rescoped; keyboard-arbitration procedure rebuilt
  around the address-bar screenshot (addons kit R7, 2026-08-15 annotation).
- **`javascript:` URLs are dead in ALL chrome documents** (HTML too, not just XUL) — so
  `GoannaRenderPage::ScrollTo` is a no-op on chrome pages. And a **stale desktop profile** fakes
  pref regressions (see `context/impl/dead-ends.md`, both dated 2026-08-15).
- The dotted Mochi app id in the workspace CLAUDE.md is fixed (hyphens are correct).

**What remains, exhaustively:** every open criterion is device-, hardware-, or human-gated. With
a device + novacom (needs root for novacomd): the verification batch above, T-108 (hidd routing),
T-116, T-119/T-133, T-131, T-141, T-142→T-147. Human at device: T-150/T-151/T-152 and the frame
pacing EYEBALL decision (device deliberately left in Flash-alone — body below). Human decisions:
T-155 sign-off, T-156 Mojo settings exemption, whether to commit this tree (137+ files were
already uncommitted before 2026-08-15; the session added more and committed nothing).

---

## What this is

Jihad Browser: a fork of isis-browser (webOS 3 / HP TouchPad) with **UXP/Goanna** replacing
QtWebKit, keeping the isis UI and the BrowserAdapter↔BrowserServer YAP IPC contract. Three
variants ship independently: Enyo (`app/`), Mochi (`app-mochi/`), Mojo (`app-mojo/`).

Requirements live in `context/kits/` — start at `cavekit-overview.md`. The Flash/NPAPI work is
`cavekit-addons-extensions.md` **R7**.

---

## Flash: where it actually stands

Adobe Flash renders animated content on the TouchPad through UXP/Goanna, takes mouse and
keyboard input, **plays sound**, survives crashes and freeze/thaw, and holds ~30 fps composite
with patch `0027`. Two things are UNFINISHED: chrome-side keyboard arbitration (untestable on
this hardware) and frame PACING — the composite RATE is met, and the pacing ROOT CAUSE is now
found and measured: **two producers.** Flash invalidates itself and we also drive it, and our
frames land between its own. Isolated three ways; Flash alone is slower but has **zero** gaps
under 16 ms. The decision left is a design one, not a debugging one — see open work item 2.
**Audio is CLOSED**, at parity with stock; an
earlier version of this sentence listed "MP3 static (fix landed, unheard)" and that contradicted
the dated audio section below, which cost a session start. Precisely:

| | state |
|---|---|
| renders animated content | ✅ device-verified |
| **frame rate** | ✅ **composite 30.6-32.5 fps** via patch `0027` (CPU boost); gap avg 28-29 / max 45-49 ms |
| **mouse input** | ✅ `palm event 0x1/0x2/0x10000` at correct coordinates |
| **keyboard input → plugin** | ✅ Flash's own AVM1 runs on a keypress (green 11768 → red 11750) |
| **keyboard arbitration (chrome)** | ⚠️ **UNTESTABLE on this hardware** — no keyboard exists; synthetic one is read by hidd but never dispatched |
| crash containment | ✅ daemon survives a plugin SIGSEGV; plugin respawns on reload |
| spotlight event | ✅ suppressed by default (delivering it kills Flash — matches stock) |
| **audio** | ✅ **CLOSED 2026-08-10 at parity with stock.** All three defects were in the TEST ASSETS. The residual per-loop click is Flash restarting its MP3 decoder, and the STOCK browser does it identically |
| **frame PACING** | ⚠️ **ROOT CAUSE FOUND 2026-08-10: TWO PRODUCERS.** Flash invalidates itself ~25/s AND we drive it ~26/s, and our frames land between its own — that interleaving is the bunching. Isolated and measured all three ways: Flash alone is **slower but perfectly unbunched (zero gaps under 16 ms)**, the pull is faster and bunched. The device is LEFT in Flash-alone for a human to eyeball |

### Audio: solved, and the bug was in the TEST ASSET

**Flash audio needed no port-side change at all.** Every "silent" measurement in this tree was
taken against SWFs that could not have made a sound in any player.

`make-audio-swf.py` emitted `DefineShape` **and** `DefineSound` with the **same character ID 1**.
A SWF has ONE character dictionary shared by shapes and sounds, so the sound redefined an ID that
was already taken; the player keeps the first definition and drops the sound, `StartSound 1` then
resolves to a shape, and nothing plays. Silently: no error, no audio device ever opened, no mixer
thread. All three assets (PCM, MP3 mono, MP3 stereo) shared the bug, which is exactly why they
"behaved identically" and made this look like a player-side gate.

Fixed by giving the sound its own ID (`SOUND_ID = 2`). With the STOCK, UNPATCHED
`libflashplayer.so` the corrected SWF immediately produces the whole ALSA bring-up that was
missing for the entire investigation:

```
open("/usr/share/alsa/alsa.conf")                       = 27
access("/etc/asound.conf", R_OK)                        = 0
open("/usr/lib/alsa-lib/libasound_module_pcm_pulse.so") = 27
open("/usr/lib/libsndfile.so.1")                        = 27
```
plugin-container goes **3 → 5 threads**, and the tone is audible from the device speaker.

All three assets have been regenerated and re-pushed. Regenerate before trusting any audio
measurement anyway — `/tmp` is volatile, and any SWF still sitting on a device from before
2026-08-10 is a broken one. The `--mp3` variants need a BARE frame stream with no ID3; make one
with `ffmpeg -f lavfi -i "aevalsrc=..." -codec:a libmp3lame -write_xing 0 -id3v2_version 0`.
PCM is confirmed clean by ear. **MP3 was heard too and IS clean** — the per-iteration click is
Flash restarting its decoder at the loop point, and the stock browser does it identically, so it
is not a port defect. Judge MP3 quality ONLY with `jihad-audio-long.swf` (30 s, `--loops 1`),
which has no loop point at all; every other MP3 asset here clicks once per iteration no matter how
healthy the port is. There is no open audio item.

### The "audio gate" in the previous handoff was the VIDEO DECODER — do not chase it

The function at **0x70ee0** and the loader at **0x73020** have nothing to do with audio. Measured,
not guessed: 0x73020's string table is `libmm-omxcore.so` / `libOmxCore.so` resolving `OMX_Init`,
`OMX_GetHandle`, `OMX_GetComponentsOfRole`; 0x70ee0 passes `"video_decoder.avc"` (rodata 0x760cec)
and `strncmp`s candidates against `"OMX.Nvidia"` (0x760d00) with 128-byte entries
(`OMX_MAX_STRINGNAME_SIZE`). It is hardware H.264 decoder setup. `+24` is a codec enum, and it
**does** equal 7 — the factory at 0x5bff0 returns NULL unless the caller asks for type 7 and the
constructor at 0x72a30 stores that same 7 (`72a94: str r4,[r8,#24]`). The old note had the gate
inverted as well as in the wrong subsystem.

**Where the real ALSA code lives**, if it is ever needed again (all GOT-relative, base 0x85897c):
- **0x2f7bd0** — the ALSA loader. `dlopen("libasound.so")`, falls back to `"libasound.so.2"`,
  resolves ~50 `snd_*`, then NULL-checks every one; any NULL and it returns 0.
- **0x2f71e0** — `OpenPCM`, vtable slot +8 at vptr 0x84e440, ctor 0x2f75f0. Opens the PCM, sets
  access/format/rate/channels, 500 ms buffer / 20 ms period, then `pthread_create`s the mixer.
  It asks for **`plughw:0,0`** (0x7b54c8) as its FALLBACK name — the old note's `hw:0,0` was that
  string read four bytes in.
- `0x2fbf08` is a separate availability **probe** that loads libasound unconditionally at startup.
  That is the `dlopen` every previous trace saw; it proves nothing about playback.

**Already eliminated — do NOT redo these:**
- Our runtime can play sound. `render/goanna/test/alsa_probe.c` writes a square wave and it is
  AUDIBLE, under both the device's own loader and `./ld-2.23.so --library-path $HL`.
- Not PIpc (zero `PIpcClient` ctors even with an audio SWF), not LS2 permissions (role grants
  `outbound:["*"]`), not Flash's OEM profile (`/media/cryptofs/apps/etc/adobe/{mms,oem}.cfg`,
  `cctrl = 3`), not click-to-play deferred start, and not the host — `libWebKitLuna` has no
  PluginView audio methods and no ALSA/pulse references at all.
- Not the two gates that looked like candidates. Both were nopped on-device and changed NOTHING:
  the sample-count check `2f7234: cmp r1,#31 / ble` in OpenPCM, and the `audioEnabled` check
  `19ba54: beq` on `sound+0x270`. That pair of null results is what finally pointed at the asset.
- One real bug WAS found and fixed here: Flash's `kind not registered:
  'com.palm.app.flashplayer.prefs:1' (-3970)` on every instantiation. The db8 kind is now
  registered (owner `com.palm.flashgraphics`) and the error is gone. It was unrelated.

---

### Frame rate: the cause is CPU FREQUENCY, not the pipeline and not Flash

**Measured 2026-08-10.** Sampling `/sys/devices/system/cpu/cpu0/cpufreq/scaling_cur_freq` once a
second while `jihad-anim.swf` played:

```
192000 192000 192000 192000 192000 192000 192000 540000 384000 384000 384000 384000 384000
idle, right after navigating AWAY: 1188000
```

Flash renders at **192-384 MHz out of a 1188 MHz maximum**. Frame rate tracks it exactly — daemon
paints 20.8-23.9 fps, composite 16.3-29.1 fps — and the SPREAD is what reads as "skippy". The
system was only 69% busy across 2 cores at the time, so this was never a capacity wall; the
pipeline is clean (`deferred=0`, `wanted == done`), and on one run at a higher clock the same
pipeline reached **39.2 fps**, well above the 30 the content is authored at.

The governor is Palm's **`ondemandtcl`** — touch-biased. It boosts while the user is touching the
screen and decays otherwise, so passive playback (watching an animation, listening to audio) runs
at the floor. This also explains the audio xruns: MP3 decode at 192 MHz underruns.

**DO NOT "just set the governor to performance" — it WEDGES THE DEVICE.** Writing
`scaling_governor` while `ondemandtcl` is live deadlocks the cpufreq policy lock in the kernel.
Every later reader of any cpufreq sysfs node blocks in **uninterruptible D state** — including the
Jihad daemon, `powerlog`, and the restore script itself, so the governor never gets put back and
the daemon stops painting. D state cannot be killed; only a reboot clears it. Nothing persists
(it is a runtime sysfs value), so a reboot returns to `ondemandtcl`, but the whole session's
measurements are lost. This cost a device reboot on 2026-08-10.

**THE SAFE LEVER, AND IT WORKS — measured 2026-08-10.** `ondemandtcl` exposes ordinary governor
tunables at `/sys/devices/system/cpu/cpufreq/ondemandtcl/`. Writing those does NOT switch
governors and does NOT take the path that deadlocks; the write returns instantly and a readback
succeeds. Stock values and the two that matter:

```
up_threshold  = 95      <-- only ramps when a core exceeds 95% load
sampling_rate = 200000  <-- and only looks 5 times a second
```

95% is why Flash never boosts: the daemon runs ~26% and plugin-container ~11% of two cores, so no
single core ever approaches the threshold. Setting `up_threshold=40` and `sampling_rate=50000`
pins the clock at 1188000 and produces, on `jihad-anim.swf` (30 fps authored), single instance:

| | stock | tuned |
|---|---|---|
| daemon paints | 24.0-28.7 fps | **31.4-33.0 fps** |
| card composite | 20.4-27.5 fps | **30.7-35.2 fps** |
| frame gap avg / max | 34-42 / 63-81 ms | **30-31 / 49-56 ms** |

Composite now meets the authored rate AND is matched to the draw rate, which is what the
criterion asks for. `deferred` stayed 0 throughout, both before and after — the pipeline was
never the constraint.

**What is NOT yet done: making this OURS rather than a manual poke.** These are SYSTEM-WIDE
tunables, so the daemon must apply them only while a plugin instance is alive and restore the
stock values on teardown (and on crash — an upstart `post-stop` is the honest place for the
restore, since a daemon that dies with `up_threshold=40` leaves the whole device tuned for
battery-burn). Read the stock values rather than hard-coding 95/200000. Do NOT touch
`/sys/devices/system/cpu/cpufreq/override/{turbo_mode,vdd_*}` — that is overclocking, and
`vdd_freqs` goes to 1836000.

---

## Frame pacing — what was wrong, what is fixed, what is left (2026-08-10)

The user's report was "the pink square is smoother in the STOCK browser". It is a real defect and
the average frame rate never showed it: the daemon was delivering 35-42 fps for a 30 fps SWF.

**The measurement that found it is a gap HISTOGRAM, not min/avg/max.** Summary statistics cannot
distinguish "evenly late" from "unevenly on time", and every earlier session's numbers were
summary statistics. Added to the 2 s counter block; the failure looked like this:

```
gap hist ms <16=19 16-23=20 24-31=10 32-39=24 40-55=6 56+=0     <-- FLAT = no pacing at all
```

Frames were landing at effectively random instants between 8 and 55 ms, so the compositor held
each one for anywhere between half a refresh and three. Three separate causes, all measured:

1. **`PumpFor` burned the tick.** It `g_usleep(1000)`s every iteration, and a 1 ms sleep really
   costs ~3 ms on this device, so `PumpFor(4)` measured **12 ms** of a 16 ms tick with the page
   IDLE. The tick was therefore WORK-bound at 26-28 ms rather than timer-bound at 16, and since
   a frame can only be published on a tick, every gap quantised to that. Fixed by `PumpReady()`,
   which drains what is ready and returns without sleeping — **work avg 12 ms → 1 ms idle**.
   `PumpFor` KEEPS its old behaviour because the tests use it as "let the engine run for N ms".
2. **Nothing paced the publish.** The damage gate was an 8 ms floor deliberately set BELOW the
   tick so it never gated. A fixed 33 ms deadline grid (not a floor — a floor drifts and beats,
   which is what the 2026-08 note in the source records) moved 30% → 69% of frames into the
   32-39 ms bucket.
3. **The daemon could not tell a NEW plugin frame from a repeat**, because its only signal is
   PuppetWidget's sticky dirty boolean, which the refresh driver and ordinary page damage also
   set. That ambiguity makes BOTH available policies wrong: publishing on every dirty tick sent
   ~78 card frames for ~60 plugin frames (duplicates, and `deferred` 22-44 because the adapter
   could not drain them), while the 33 ms grid sent ~57 for ~68 and DROPPED frames, so the
   animation stepped two positions at once. Fixed by exporting `jihad_plugin_frame_seq()` from
   `PluginInstanceParent::RecvShow` (weak-linked exactly like `jihad_offscreen_take_dirty`) and
   publishing one card frame per plugin frame: **done=91 against palm draw=92, `deferred=0`.**

**Why stock is structurally smoother, and it is not a tuning difference.** Stock has exactly ONE
clock: `PluginViewQt`/`PluginViewPalm` pulls the plugin synchronously inside the page paint, and
the producer blocks until the consumer drains, so publish times ARE drain times. We have two
free-running clocks — the plugin child's own repaint timer (a delayed task RE-POSTED after its
work, so its period drifts) and the daemon's tick — and we SAMPLE the plugin rather than pull it.
That is the remaining gap, and it is the next thing to attack.

**Two things were tried and are NOT settled — the runs that judged them were confounded:**
- **An 8 ms tick** (`JIHAD_TICK_MS=8`). Works mechanically: tick period 9-11 ms, 1:1 delivery,
  `deferred=0`. But the plugin then redrew ~45 times/s for 30 fps content, so content frames are
  shown 1 or 2 times in a beat — even DELIVERY of uneven CONTENT, the same artifact one layer up.
  Worth revisiting only together with a draw rate that matches the content.
- **`JIHAD_PLUGIN_REPAINT_DIV=3`** on top of it, to bring draws back to ~30. Draw rate did land
  at 28-34 fps, but the daemon then logged `flashRect remove id=N (gone)` and stopped painting
  while the child kept drawing.
  **That was NOT caused by the divisor, and the first write-up of it here was wrong.** The same
  stall persisted after reverting to `JIHAD_TICK_MS=16` and the default divisor, and a CLEAN
  restart (`stop jihad; pkill -f jihad-browserserver; pkill -f plugin-container; start jihad;
  killall LunaSysMgr`) cleared it completely on the identical build: `done=61 palm draw=63
  deferred=0`. What actually happened is a plugin CRASH LOOP — the log carries a
  plugin-container maps dump — reached by cycling `inject url` between pages repeatedly. Once the
  child is in that state the plugin rect goes away, widget invalidation stops with it, and every
  later number reads as a pacing regression that is not one.
  **NEW TRAP, same family as the two below: repeated inject-driven navigation can wedge the
  plugin, and the symptom is silence, not an error.** `flashRect remove id=N (gone)` with the
  child still logging `palm draw` is the signature. Do a clean restart before believing any
  frame measurement that follows one.

Everything here is env-tunable for A/B without a rebuild: `JIHAD_TICK_MS` (4-64, default 8 in
code / 16 on the device job), `JIHAD_PLUGIN_FRAME_MS` (0 disables the pacer and the seq gate with
it), `JIHAD_PLUGIN_REPAINT_DIV` (1-8, child side), and — added 2026-08-10 because the frame
question could not be A/B'd without them — the two DRIVER switches:

| var | side | effect |
|---|---|---|
| `JIHAD_PLUGIN_PULL=0` | daemon | disables the host request ONLY, leaving the publish policy alone. Use this, NOT `JIHAD_PLUGIN_FRAME_MS=0`, which also drops the publish gate to the 8 ms floor and so changes two things at once |
| `JIHAD_PLUGIN_SELF_DRIVE=0` | child | disables the child's own repaint timer outright |

**Setting only `JIHAD_PLUGIN_PULL=0` does NOT isolate the plugin** — the child's host-drive lease
expires and its timer takes over, so you measure patch `0026`, not Flash. Both switches together
leave the plugin's own `NPN_InvalidateRect` as the sole frame source. Each logs a line when it
engages (`plugin PULL disabled` / `self-drive timer DISABLED`); grep for it before believing a run.

**And when reading `show req:`, `hostinval` counts everything that reached
`JihadPalmRepaintTick` — the pull AND the child timer. It is not "the pull" on its own.**

### The PULL is built and measured (patch `0029`, 2026-08-10) — and it did NOT fix the pacing

`0029` does exactly what the item above asked for: an async parent→child `JihadRequestFrame`, the
child answering it with its existing `JihadPalmRepaintTick()`, its own timer standing down on a
150 ms LEASE (not a latch — the daemon can stop asking at any moment, and a latched plugin would
then never paint again), and the daemon asking once per whole-tick grid slot from its own tick.
It is live on all three variants. **The mechanism works and the outcome is not a win:**

|  | `0028` (sample) | `0029` (pull) |
|---|---|---|
| daemon done | 29.4-31.9 fps | 32.8-34.0 fps |
| frame gap avg | 31-34 ms | 29-30 ms |
| frame gap max | 47-62 ms | 45-55 ms |
| gap hist `<16` ms | 1-4 of ~60 | **5-8 of ~68** |
| `deferred` | 0 | 0 |

Average and max improve; the HISTOGRAM gets flatter, which is the metric that matters. Both runs
were clean restarts of `jihad-anim.swf` at `JIHAD_TICK_MS=16`, log-growth and card-connection
asserted. Why it does not work is open work item 2: **the pull is not exclusive** — 3988 draws
against 3072 requests — so a third driver is producing most of the frames.

Two things worth keeping from this even if `0029` is later reverted:

- **THE TICK IS ITSELF A JITTERY CLOCK, and that bounds every pacing scheme.** Against a 16 ms
  timer the measured period is `min=15 avg=18 max=41`, with `work avg=10-11` (pump 7, paint 3).
  Locking the plugin to that clock inherits its jitter, so "one clock" is necessary and not
  sufficient. **`JIHAD_TICK_MS=8` is WORSE, measured, and not for the reason recorded earlier:**
  the tick cannot actually run at 8 ms (work is 11-13 ms, so the observed period stays 14-16 ms),
  the draw rate rises to 36-40 fps for 30 fps content, and the histogram spreads across the 16-23
  and 24-31 buckets. Leave the device job at 16.
- **There is no clean runtime A/B for the pull alone.** `JIHAD_PLUGIN_FRAME_MS=0` does stop the
  requests (the child's lease expires and it resumes self-driving, i.e. `0026`/`0028` behaviour),
  but the same variable also drops the publish policy to the 8 ms floor, so the two effects cannot
  be separated without a rebuild. Do not read a `=0` run as "the pull, off".

## Open work, in priority order

1. **Keyboard arbitration, card side — blocked on the hardware, not on the code.** Keys reach and
   drive Flash; what is NOT verified is that the CARD does not also act on them. The gate is
   deployed (`handleKeyDown/Up` on `mPageFocused && (bEditorFocused || mFlashGestureLock)`) and
   its return value IS the arbitration, so the expression is not in doubt — what needs proving is
   that `mFlashGestureLock` is true during play.

   **A human at the device cannot test this either.** There is no keyboard: `/proc/bus/input/
   devices` has only `gpio-keys`, `pmic8058_pwrkey`, `headset`, and webOS's on-screen keyboard is
   drawn by LunaSysMgr in-process, not through `/dev/input`. The daemon's `key` inject command
   goes straight to the page and bypasses the adapter entirely, which is why it proved "Flash gets
   keys" and can never prove anything about the chrome.

   `render/goanna/test/uinput_kbd.c` synthesises a real one (PDK build → device glibc, no bundled
   loader; `build` it with the PDK gcc plus `--sysroot`). `/dev/input/uinput` exists and works,
   the device registers as `event3`, and **both `hidd` and LunaSysMgr open it** — yet no key ever
   reaches the daemon and `window.pageYOffset` never moves. So hidd reads it and does not dispatch
   it. Next: `/etc/hidd/HidPlugins.xml` routes generic devices through `HidInputDev`
   (`/usr/lib/libhidinputdev.so`, `/var/run/hidd/InputDevEventSocket`) — find out what it requires
   of a device before it forwards. Also fix the observable: arrows were used on the assumption the
   chrome scrolls, which a touch OS may not do at all; the adapter's own comment says the leak
   appeared as keystrokes landing in the ADDRESS BAR, so screenshot the URL field instead.
   `jihad-keyarb.html` (tall page + key SWF + `gettext #sy` scroll readout) is staged for this.
2. **Frame pacing: the pull is BUILT (patch `0029`) and it is NOT the fix. Find the third draw
   driver.** The pull described in the previous handoff now exists end to end and is device-live —
   see the section above for the numbers. It did not tighten the gap histogram, and the reason is
   a measurement nobody had taken before: **the plugin's draw rate is not set by whoever you think
   drives it.** Over 123 s the child logged **3988 draws against 3072 host requests**, and at an
   8 ms tick the gap widened to 3988-vs-~1900 territory (38 fps of draws for ~15 requests/s). So
   the majority of draws — and ALL of the excess — come from neither the child's own timer (it is
   provably stood down: exactly one `frame clock -> HOST` transition and no fall back for the
   whole run) nor from Flash self-invalidating (`gJihadNPNInvalidateRectCalls` stays 0, which is
   precisely why the host-driven path keeps running).
   **ANSWERED 2026-08-10, and the suspect this paragraph used to name was WRONG.** The counters
   were added (every `AsyncShowPluginFrame` call site, tagged, reported next to `palm draw` as
   `show req:`) and `RecvUpdateBackground` measured **exactly zero** — as did every other
   background path. The hypothesis that it was parent-driven and correlated with daemon paints is
   refuted; do not re-run it.
   **It was OUR OWN LEASE FLAPPING.** Every draw traces to `InvalidateRect`, and the accounting
   closes to the unit: **1856 host requests + 1846 child-timer invalidates = 3702 total**, with
   the child logging `HOST -> SELF -> HOST`. The daemon does not re-ask while a request is
   outstanding — it waits out `kJihadPluginReqTimeoutMs` (250 ms) — but the child's lease was
   150 ms, i.e. SHORTER, so one late frame dropped the lease and restarted the second clock. The
   invariant is now written into the source: **lease > request timeout + one grid period +
   margin** (lease 500 ms). Verified: the clock log now shows one `-> HOST` and no fallback.
   **AND THEN THE REAL ONE — PATCH `0026`'s FOUNDING PREMISE IS FALSE.** With the lease fixed,
   1344 host requests still did not account for 2662 invalidates. Splitting the counter at the
   funnel by whether `JihadPalmRepaintTick` is on the stack settles it:
   **`hostinval` ≈ 27/s against `plugininval` ≈ 22/s.** Flash invalidates itself constantly.
   The reason three sessions believed otherwise is that `gJihadNPNInvalidateRectCalls` — the
   counter `0026` reads to decide "the plugin never asks to be repainted" — is **structurally
   blind**: it lives in `JihadNPNInterpose.cpp` and only sees calls that bind the
   `NPN_InvalidateRect` SYMBOL, while an ordinary NPAPI plugin calls through the NPNetscapeFuncs
   table, which `PluginModuleChild` fills with its own `_invalidaterect` (`:986`) that forwards
   straight to `InstCast(aNPP)->InvalidateRect` (`:1302-1310`) and never touches the interpose.
   It can read 0 forever while the plugin invalidates 22 times a second.
   **So the pacing defect is TWO PRODUCERS BEATING**, ours and Flash's, funnelled into one
   coalescing path (~49 invalidates/s collapsing to ~32 draws/s). That is exactly the shape that
   produces an unconcentrated gap histogram at a healthy average.
   **NEXT EXPERIMENT, and it is cheap:** measure Flash with BOTH drivers off. `JIHAD_PLUGIN_FRAME_MS=0`
   alone is not enough — it stops the pull, the lease expires and the child's own timer takes
   over, which is just `0026` again. It needs one more child-side kill switch to disable the
   timer outright. If Flash alone holds the authored rate, the host clock should be deleted for
   plugins that self-invalidate rather than tuned.
   Measure with the gap histogram, NOT with average fps: the average was 35-42 fps throughout the
   whole period the animation looked worst, and `0029` IMPROVED the average and the max while
   making the histogram flatter.
3. **~~The partial-paint path publishes with no blank check~~ — STALE, resolved 2026-08-10.** R8's
   last criterion is `[x]`: the second pass decided NO blank check is needed. The geometry guards
   (segment-size check) catch the corruption class, and a partial paint only ever rewrites a sub-rect
   of a frame that already passed the full path's non-blank check, so it cannot publish a blank frame
   invisibly. Do not re-open. (Full reasoning: cavekit-offscreen-rendering.md R8, lines ~200-218.)
4. **`plugin-container` aborts on teardown.** Every navigation away from a Flash page ends in
   `mozalloc_abort` (pc 0xc35c in plugin-container's own text) — a deliberate Gecko abort, not a
   segfault. Harmless today (the child is going away) but it is noise in every log.
5. **The in-daemon plugin scan is a landmine.** `nsPluginFile::GetPluginInfo` dlopens EVERY
   plugin in the daemon ("Sadly we have to load the library for this to work"), pulling
   libWebKitLuna/libPiranha/libv8/libEGL into it, and `dlclose` does not unload them. A hostile
   plugin can wedge the daemon before any plugin logging runs.

---

## Traps — every one cost real time and none is discoverable from the source

**Device / measurement**
- **AVERAGE FRAME RATE CANNOT SEE THE DEFECT THE USER IS REPORTING.** Throughout the entire
  period the animation looked worst by eye, the daemon reported 35-42 fps for a 30 fps source —
  ABOVE the content rate. min/avg/max cannot separate "evenly late" from "unevenly on time"
  either. Read the `gap hist ms` bucket line: flat across the buckets means no pacing, weight in
  one bucket means smooth. Every earlier session's frame-rate conclusions were drawn from summary
  statistics and are worth re-reading with that in mind.
- **THE PLUGIN'S DRAW RATE IS NOT SET BY WHOEVER YOU THINK DRIVES IT — count, do not reason.**
  Three sessions have now attributed the draw rate to a specific clock (the child's timer, then
  the daemon's tick, then the host pull) and every attribution was made from reading the code, not
  from a count. When `0029` finally put a counter on the request side the numbers did not agree
  with ANY of them: 3988 draws against 3072 requests, with the child's own timer provably stood
  down and Flash provably not self-invalidating. Whenever you change what drives a frame, log both
  ends and divide. The ratio is the finding; the fps number cannot express it.
  **And the follow-up is the sharper lesson: "provably stood down" was itself an inference, and it
  was wrong.** The child's timer was gated on a lease, one `frame clock -> HOST` line was taken as
  proof the gate held, and nobody checked for a LATER transition. There were three. Tagging every
  call site closed the accounting to the unit — 1856 host + 1846 timer = 3702 — and the answer was
  a bug in the gate, not a third party. A transition log only proves what it logged; grep for
  ALL of them, and make counters that must SUM to something you already measure.
- **A WEDGED PLUGIN LOOKS EXACTLY LIKE A PACING REGRESSION.** Cycling `inject url` between pages
  repeatedly can leave the child in a crash loop; the daemon then logs `flashRect remove id=N
  (gone)`, painting stops entirely, and the child keeps logging `palm draw` the whole time so the
  plugin looks alive. This produced a confident, WRONG attribution to a tick-rate change on
  2026-08-10 — the identical build measured healthy after a clean restart. Before believing any
  frame number that follows repeated navigation: `stop jihad; pkill -f jihad-browserserver;
  pkill -f plugin-container; start jihad; killall LunaSysMgr`.
- **AN EMPTY LOG PASSES EVERY CHECK.** `grep -c 'inject: no page' $LOG` returns 0 on a log that
  is empty because the daemon wrote NOTHING, which reads as "card fine" and is the opposite of
  the truth. This produced two clean-looking but entirely void runs on 2026-08-10. Assert the log
  GREW (`wc -c`) before believing any grep over it — a zero-byte log means the run never
  happened, not that it went well. Same class as the "card connected" trap below, one level down.
- **NEVER write `/sys/devices/system/cpu/cpu0/cpufreq/scaling_governor`.** Switching away from
  Palm's `ondemandtcl` deadlocks the cpufreq policy lock in the kernel; every later reader of any
  cpufreq node blocks in unkillable **D state** — the daemon, `powerlog`, and your own restore
  script, so the governor is never put back and the daemon stops painting. Only a reboot clears
  it, and **a clean `reboot` will NOT run**, because init waits on those D-state tasks: it takes
  `sync; sync; reboot -f`. The governor's own TUNABLES (`cpufreq/ondemandtcl/*`) are safe to
  write and return instantly — that is what patch `0027` uses. Cost a device reboot 2026-08-10.
- **Regenerating `/etc/event.d/<job>` from `packaging/gen-variant-scripts.sh` and pushing it
  verbatim KILLS THE INJECT CHANNEL.** The shipping template does not set `JIHAD_INJECT=1`; the
  device's copy carries it as a local addition. Lose it and every inject silently does nothing,
  the daemon logs nothing, and — see the first trap — every subsequent check "passes". Re-add
  `JIHAD_INJECT=1` to the `exec env` line whenever you reinstall the job, and remember the running
  daemon keeps its OLD environment until you `stop`/`start` it.
- **ASSERT THE CARD IS CONNECTED before believing any measurement.** If it disconnected, the
  daemon logs `inject: no page` and every downstream number — container present? draw count?
  thread count? — reads as a dramatic failure that is really "no page". This invalidated three
  of my own measurements and twice produced a wrong "audio kills the plugin" conclusion. Inject
  a known page and grep for `inject: no page` first.
- `novacom run` drops output arriving after host stdin hits EOF — pipe `sleep N |` into every
  run whose reply matters.
- `novacom run file://bin/sh -- -c '…'` silently drops the `-c` string. Stage a script with
  `novacom put` and run that.
- There is **no `timeout` binary** on the device. Background the process and `kill` it.
- `strace` DOES exist (`/usr/bin/strace`) and settled two problems in one run each.
- A screenshot captures the FOREGROUND card. The double-launch dance creates a second card, so a
  screenshot can silently be of the wrong one.
- The first card launch after `killall LunaSysMgr` does not navigate — launch twice, or use the
  inject channel (`JIHAD_INJECT=1`, `<state>/inject.cmd`), which is better.
- `/tmp` is cleared by a reboot; `/etc` comes back read-only (`mount -o remount,rw /`).

- **NEVER regenerate the YAP interface from `../ref-BrowserServer/CodeGen` — it would break every
  keystroke.** Established 2026-08-10 by building `YapCodeGen.cpp` against Qt 5.15 and RUNNING it,
  not by reading. The upstream `.defs` is stale against its **own** upstream output: it declares
  `KeyDown`/`KeyUp` (0x1008/0x1009) as two `uint16_t`, while both upstream's generated
  `BrowserServerBase.cpp` and ours read a third `int32 chr` — upstream hand-edited its generated
  file and never updated the `.defs` (the tell is the six-space indent on those lines inside a
  tab-indented generated file). Regenerating from it silently rewrites two LIVE commands from 12
  wire bytes to 4. Note this is a bigger break than the missing 0x1600, and the obvious fix —
  "just add our command to the upstream `.defs`" — would have shipped it.
  **Use the corrected in-tree copy: `render/browserserver/CodeGen/BrowserYapCommandMessages.defs`.**
  `build/webos-oe/check-yap-contract.sh` now runs inside `build-daemon-arm.sh` and fails the build
  on any drift (verified three ways: passes here, fails with 10 named defects on a real upstream
  regeneration, fails with exactly one on a regeneration from the corrected `.defs` — that one
  being the hand edit no `.defs` can express, since the generator emits every async command as
  `= 0;` and 0x1600 needs an empty default body to stay optional).
  **TRAP INSIDE THE TRAP:** a `.defs` line beginning with a SPACE hangs `YapCodeGen` forever —
  `ignoreLine()` scans for a non-space without advancing its pointer.

**Cross-ABI (bundled glibc 2.23 vs device glibc 2.8)** — see cavekit-device-build.md **R9**
- glibc 2.21 changed `sem_t`'s value word to `(tokens << 1) | has-waiters`. A named semaphore
  created by a 2.8 process reads to us as "0 tokens, waiters pending" and blocks FOREVER. This
  took Flash out entirely after one reboot and looked exactly like a code regression on
  untouched binaries — **it is a per-boot race, not a bug in your change.** Contained for
  `/PmLogLib` by `render/goanna/JihadPmLogSem.c` (patch 0025).
- `sem.browserserver.*` are created by the ADAPTER and nothing ever waits on them. The trap is
  ARMED, not sprung: adding a daemon-side `sem_wait` springs it, and `nwaiters` sits at a
  different offset too (8 in the 2.8 family, 12 in 2.23 — measured). Use SysV `semop` (a kernel
  object, no userspace layout) if a blocking handshake is ever needed. It does NOT fire on an
  EMPTY semaphore (raw 0 and `0 << 1 | 0` are the same word), so a first `sem_wait` would look
  fine right up until the adapter posts.
- **THIS WHOLE CLASS IS HOST-TESTABLE — stop spending device sessions on it.** Both toolchains are
  in the tree and `qemu-arm` runs their output on the build host: static-link one probe with the
  PDK gcc (sysroot glibc 2.5, the pre-2.21 side) and one with the crosstool gcc (2.23), run both,
  and the DIFFERENCE is the ABI. The `sem_t` hang above reproduces this way in about a minute.
  The PDK sysroot is 2.5 and the device is 2.8, so it is a pre-2.21 PROXY, not the device.
- **`pthread_mutex_t` PROCESS_SHARED is a SECOND armed trap, and the layouts being IDENTICAL is
  what makes it dangerous.** 24 bytes and the same fields in both, so every size and marker check
  passes — but glibc 2.23 sets `__kind = 128` (PTHREAD_MUTEX_PSHARED_BIT) and takes the futex
  private/shared flag from that bit, while the pre-2.21 side writes `__kind = 0` and returns
  EINVAL on a mutex whose `__kind` is 128. So one direction hangs under CONTENTION ONLY, and the
  other turns every `lock()` into a silent no-op. `ProcessMutex` is adapter-only and instantiated
  by nothing today; see cavekit-device-build.md R9 and the comment in `ProcessMutex.cpp`.
- `pthread_cond_t` still matches (48 bytes, same fields) — but **2.23 is the LAST glibc where that
  is true**; the condvar was rewritten in 2.25, and 2.24/2.25 tarballs are already in the
  toolchain source dir. `pthread_rwlock_t` ALREADY differs at 2.23 (same size, `__flags` narrowed
  and a new `__shared` byte added), which is the standing proof that `sizeof` does not clear a
  struct.
- The framebuffer header IS clean: `BrowserOffscreenInfo` is 32 bytes with identical offsets under
  both toolchains (plain int/double, so AAPCS fixes it and libc has no say). Do not re-check it.
- Prove each device library with a standalone probe run under BOTH loaders — the difference IS
  the diagnosis. See `plugin_mime_probe.c` and `alsa_probe.c`.

**Reverse-engineering libflashplayer.so**
- The code is **ARM, not Thumb**.
- String addresses are PIC: `add rX, r5, <negative literal>` with a base near 0x8ad010. Searching
  for an absolute address AND for `movw`/`movt` immediates both find ZERO references. Read the
  literal pool and add the base.
- Take PLT stub addresses from `objdump -d --section=.plt`, which labels them. A hand-rolled
  decode gave a wrong stub and made a BL scan report no callers.
- A function's entry can be one instruction BEFORE the `push` (the PIC `ldr rX,[pc,…]` comes
  first). Being off by 4 made a caller scan report zero callers and nearly sent the audio hunt
  down a "it must be a vtable" dead end.

**Build / deploy**
- **archive.debian.org's CDN serves cached 404s for files the pool lists.** 32 of the 187 pinned
  `.deb`s failed on a clean clone though every one is there; the same URL with a query string, or a
  later try, works. `--check-urls` used to probe five and pass. The fetchers now try five times with
  a cache-buster (`9ff7d71a`); sha256 still decides.
- **A PC reboot kills every background job of a session, and its wormhole-rs sends with them.** A
  wormhole code is one-use and lives in the sender process: after a reboot, resend and hand over the
  new code. The old session's subagent transcripts survive in
  `~/.claude/projects/<project>/<session-id>/subagents/agent-*.jsonl` (one that stops short has no
  verdict: run it again). A detached build (`setsid nohup … &`) survives a session, not a reboot;
  `mach build` resumes from its object directory.
- `push-engine-update.sh` pushes libxul + daemon + goanna.js. It does **NOT** push
  `plugin-container` or the adapter — **nor the loose JS components.**
  `components/jihadInstallPrompt.js` and `components/jihadAboutPreferences.js` live in each
  variant's `deviceroot/hl/components/` and are refreshed only by a bundle/`.ipk` push, or by
  pushing the one file per variant (which is what was done 2026-08-10 for the R3 install-failure
  observer). Editing one and running `push-engine-update.sh` ships nothing.
- **The variant app ids on device use a HYPHEN, not a dot: `net.riverstonerelay.jihad-browser-mochi`
  and `…-mojo`.** `CLAUDE.md` writes the Mochi id with a dot and is WRONG against the device.
  Pushing to the dotted path fails with `bad or error response from other side: 'file open failed'`,
  and the `ls` that follows reads as "this variant does not ship that file" — I briefly concluded
  mochi and mojo had no `components/` directory at all before checking the parent directory.
  Confirm a path against `ls /media/cryptofs/apps/usr/palm/applications/` before believing an absence.
- The `.ipk` ships the **PDK** adapter (`build-adapter-pdk.sh` → `adapter-deps/build-pdk/`), NOT
  the crosstool one (`build-adapter-arm.sh` → `adapter-deps/build/`). Rebuilding only the latter
  ships an old adapter in the package while the device runs the new one.
- The adapter runs INSIDE LunaSysMgr. Deploy it by swapping
  `/usr/lib/jihad/<variant>/BrowserAdapterImpl.so` + `/usr/lib/BrowserPlugins/BrowserAdapterJihad*.so`
  (needs `mount -o remount,rw /`), then restart LunaSysMgr. Back up first —
  `/var/palm/jihad/adapter-backup/` holds the pre-2026-08-10 pair.
- A hand-launched daemon survives `stop jihad` and serves a stale libxul. "Nothing changed" is a
  lie until you `pkill -f jihad-browserserver`.
- `cp` onto a mapped binary fails with "Bad file descriptor" on cryptofs — stop the daemon and
  `rm -f` first, or push to `.new` and `mv`.

---

## Build / deploy loop

```bash
# libxul (incremental ~45 s) and the daemon
podman run --rm --userns=keep-id \
  -v "$PWD/third_party/uxp:/src/uxp" -v "$PWD:/jihad" \
  -v "$PWD/build/webos-oe/toolchain/out-toolchain/x-tools/arm-webos-linux-gnueabi:/tc" \
  -v "$PWD/build/webos-oe/arm-sysroot/root:/sysroot" \
  -v "$PWD/build/desktop:/cfg" -v "$PWD/build/webos-oe:/armcfg" \
  -v "$PWD/build/webos-oe/out-arm:/out" \
  localhost/jihad-goanna-build bash /armcfg/build-goanna-arm.sh build   # or build-daemon-arm.sh

build/webos-oe/push-engine-update.sh enyo mochi mojo   # md5-verified

bash build/webos-oe/build-adapter-arm.sh    # adapter for a live swap
bash build/webos-oe/build-adapter-pdk.sh    # adapter the .ipk ships  <-- do both
bash build/webos-oe/build-variant-ipk.sh    # all three .ipks

bash build/webos-oe/build-test-plugin-arm.sh   # NPAPI control plugin
bash build/webos-oe/build-uinput-kbd.sh        # synthetic keyboard (PDK; needs --sysroot)
```

**Only `enyo` has libxul with patch `0027`.** `push-engine-update.sh enyo mochi mojo` pushes the
SAME libxul to all three, so just run it with all three variants next time you push and they are
back in step. Until then, a frame-rate measurement taken on mochi or mojo will show the OLD,
governor-limited numbers and look like a regression that is not one.

Clean device run:

```sh
stop jihad; sleep 2; pkill -f jihad-browserserver; pkill -f plugin-container; sleep 2
: > /var/palm/jihad/enyo/daemon.log
start jihad; sleep 3
killall LunaSysMgr; sleep 32
luna-send -n 1 palm://com.palm.applicationManager/launch \
  '{"id":"net.riverstonerelay.jihad-browser","params":{"target":"file:///tmp/jihad-plain.html"}}'
# then drive it with the inject channel:
echo 'url file:///tmp/jihad-anim.html' > /var/palm/jihad/enyo/inject.cmd
```

Read the `paint pipeline:` / `frame gap ms min/avg/max` counter pair for frame-rate work — the
gap SPREAD is what reads as stutter, not the average.

### Inject commands, and the two added 2026-08-10

`url`, `text`, `find`, `rect`, `gettext`, `clickid`, `dblclickid`, `clickoff`, `touch`, `cookie`,
`addon`, `spotlight`, `freeze`, `thaw`, `popups`, `jsurl`, and now:

| command | what it is for |
|---|---|
| `setpref <b\|i\|s> <name> <value>` | write a pref, with an immediate read-back on the same log line |
| `getpref <b\|i\|s> <name>` | read one back — after a restart, which is the half that proves persistence |
| `anon <selector>` | the element's NATIVE ANONYMOUS CONTENT: did an XBL binding actually attach. `?` = no such element, `0` = element exists and bound NOTHING (the real negative), otherwise a count plus the first few node names and `anonid`s |

**Both were added because their absence had already cost device runs, and both replace a probe
route that DOES NOT WORK — do not go back to it.** `jsurl` executes with the system PRINCIPAL but
in a CONTENT scope, so `Components` is not exposed: a `Components.classes[…preferences-service…]`
probe returns success and silently does nothing, which reads as a negative result about the thing
under test rather than a broken probe. Likewise `document.getAnonymousNodes` throws
`not a function` there regardless of privilege. Both questions have to be answered in the daemon,
which is in-process with libxul and already holds `nsIPrefBranch` and `nsIDOMDocumentXBL`.

---

## Test assets (`render/goanna/test/`)

| asset | what it answers |
|---|---|
| `make-anim-swf.py` → `jihad-anim.swf` | does content MOVE (x-centroid = frame number) |
| `make-audio-swf.py` → `jihad-audio*.swf` | audio; PCM by default, `--mp3`, `--stereo` |
| `make-key-swf.py` → `jihad-key.swf` | real AVM1: GREEN until a key is handled, then RED |
| `alsa_probe.c` | can THIS runtime play sound (run under both loaders) |
| `plugin_mime_probe.c` | reproduce the daemon's plugin scan standalone |
| `audio_shim.c` | LD_PRELOAD: trace dlopen/dlsym, substitute `snd_pcm_open` |
| `npapi_test_plugin.c` | control plugin — proves defects are OURS, not Flash's |
| `uinput_kbd.c` | synthesises a HARDWARE keyboard (this device has none) for chrome-side key tests |
| `abi_probe.c`, `sem_dump.c`, `mtx_dump.c` | **cross-ABI, and they need NO DEVICE.** Build each with both in-tree toolchains (PDK gcc 4.3.3 / glibc 2.5 and the crosstool 9.4 / glibc 2.23), run both under `qemu-arm`, and the diff IS the ABI. Reproduced the PmLogLib `sem_t` hang on the build host in about a minute. See the cross-ABI section at the end of this file for the 2.5-is-a-proxy caveat |

Pages/assets staged in `/tmp` on the device (volatile — re-push after any reboot). The HTML
wrappers are trivial and are NOT in the repo; regenerate them as a `<embed
type="application/x-shockwave-flash" src="<swf>" wmode="opaque" width="320" height="240">`:

| on-device page | asset | what it is for |
|---|---|---|
| `jihad-plain.html` | none | the SWF-FREE page. Navigate here first when you need a plugin-container to spawn FRESH on the next navigate, and to release the `0027` CPU boost |
| `jihad-anim.html` | `jihad-anim.swf` | frame-rate work |
| `jihad-audio.html` | `jihad-audio.swf` | PCM square — the only asset confirmed CLEAN by ear |
| `jihad-audio-mp3.html` / `-44k.html` | mono 22 k / stereo 44.1 k MP3 | MP3 decode path |
| `jihad-audio-5s.html` | `jihad-audio-5s.swf` | 5 s sine MP3. LOOPED, so it clicks once per iteration by design — that is Flash restarting its decoder, not a defect |
| `jihad-audio-long.html` | `jihad-audio-long.swf` | **30 s single-shot MP3 (`--loops 1`). The ONLY asset that can answer a question about audio QUALITY**, because it has no loop point at all. Every other MP3 asset here clicks per iteration no matter how healthy the port is |
| `jihad-keyarb.html` | `jihad-key.swf` + 3000 px scroll region + `#sy` readout | keyboard arbitration: read scroll back with `gettext #sy` |
| `jihad-media.html` | `jt.webm` (VP8) + `jt.mp3` | **ENGINE media, nothing to do with Flash.** Reports `canPlayType`/`readyState`/`currentTime`/`error` into `#r`; read it back with `gettext #r`. Measured 2026-08-10: **VP8 plays**, H.264 unsupported, **MP3 refused outright** (`error.code=4`) because the ARM build compiles cubeb with NO backend. Regenerate the two media files with `ffmpeg -f lavfi -i sine=…` and `-f lavfi -i testsrc=… -c:v libvpx` |

SWF authoring traps — **every one of these has already produced a false negative in this tree,
and a bad asset is indistinguishable from a broken port:**
- **Shapes and sounds share ONE character dictionary.** `DefineSound` may not reuse a
  `DefineShape` ID. The player keeps the first definition and drops the second, `StartSound`
  resolves to the wrong character, and the sound is silently never played. This cost a whole
  session chasing a nonexistent player-side audio gate. Fixed 2026-08-10 (`SOUND_ID = 2`).
- `0x00020000` is ClipEvent**KeyPress** (and carries a trailing KeyCode byte) — KeyDown is
  `0x00000040`; getting it wrong makes the SWF draw NOTHING rather than ignore keys.
- A sprite with no `Stop` on frame 1 loops, which looks exactly like a key response and is not.
- For MP3 event sounds the SoundData begins with a **SeekSamples SI16**, not the frame stream.

Parse an asset back out before believing a negative result from it. A 30-line tag walk that
prints each tag code and character ID is enough, and it is what caught the ID collision.

---

## Device state as left

- **2026-10-14 (round 25):** all three variants on daemon `06e75a68` with the round-25 impls
  (`1bafcc0c` enyo, `4b8c44ba` mochi, `a5c205d1` mojo; no home path), shims unchanged, no test
  hooks, no proxy, `/` read-only. Each was launched once on https://example.com/ and closed.
- **2026-08-10, later session:** the enyo daemon and libxul now also carry the frame-pacing work
  (`PumpReady`, the 1:1 seq gate, patch `0028`, the tick/gap counters). `/etc/event.d/jihad`
  carries `JIHAD_TICK_MS=16` and `JIHAD_PLUGIN_FRAME_MS=33` as device-local additions ALONGSIDE
  `JIHAD_INJECT=1` — all three are lost if the job is regenerated from the template. The device
  was last left on a CLEAN restart running `/tmp/jihad-anim.html`, measured healthy: `done=61
  palm draw=63 deferred=0`, gap mode 32-39 ms.
- **2026-08-10, pull session: ALL THREE VARIANTS ARE IN STEP** and were re-pushed together at the
  end of the session, so every one carries the same libxul and daemon with patches `0027`, `0028`
  AND `0029`. The previous enyo-ahead-of-mochi/mojo skew is gone, so a frame measurement on any
  variant is now comparable. (Read the current md5s off the device rather than trusting a number
  written here — this file has carried a stale one before. `push-engine-update.sh` prints them.)
- **The libxul on the device carries the pacing INSTRUMENTATION as well as the fix**, and it is
  what makes the open question answerable: the child logs `show req: setwin=… hostinval=…
  plugininval=… retry=… bgupd=… bgtail=… bgdestroy=…` next to `palm draw`, on the same 2 s
  boundary. `hostinval` is our pull, `plugininval` is the plugin invalidating itself. Those two
  counters are the whole of open work item 2 — read them before changing anything about pacing.
  Adapter is unchanged — still the PDK build matching the `.ipk` (md5
  `0410a348042af58a7e711b495db69833`).
- **THE DEVICE IS DELIBERATELY LEFT IN THE "FLASH ALONE" CONFIGURATION — this is not an accident
  and it is not the shipping default.** `/etc/event.d/jihad` carries `JIHAD_PLUGIN_PULL=0` and
  `JIHAD_PLUGIN_SELF_DRIVE=0`, so BOTH host frame drivers are off and the plugin's own
  `NPN_InvalidateRect` is the only frame source (verified: `hostinval` is exactly 0).
  **It is left this way so a human can LOOK at it**, because the eye is the only instrument that
  has ever detected this defect: Flash alone measures SLOWER (24-27 vs 30-33 fps) but perfectly
  unbunched (**zero** gaps under 16 ms, against 1-5 with the pull on). If evenly-spaced 25 fps
  reads better than bunched 32 fps, the host frame clock should be deleted — see the R7 frame-rate
  criterion for the full three-way table and the recommendation.
  **Revert to the shipped default in one line** (then `stop jihad; start jihad`):
  ```sh
  mount -o remount,rw / && sed -i 's/ JIHAD_PLUGIN_PULL=0 JIHAD_PLUGIN_SELF_DRIVE=0//' /etc/event.d/jihad
  ```
- `/etc/event.d/jihad` is back at **`JIHAD_TICK_MS=16`**. It was moved to 8 for one A/B during this
  session and moved back; 8 measured WORSE (see the pull section). The edit was a `sed` on that one
  token, never a regeneration from the template, so `JIHAD_INJECT=1` survived — verified after each
  edit. If you A/B it again, do it the same way and re-check `JIHAD_INJECT=1` afterwards.
- `/etc/event.d/jihad` is the normal job (`JIHAD_INJECT=1`, no `LD_PRELOAD`, no kill switches) and
  now also carries the `post-stop` governor restore. **TRAP: the SHIPPING template in
  `packaging/gen-variant-scripts.sh` does NOT set `JIHAD_INJECT=1` — that is a device-local
  addition.** Regenerating the job and pushing it verbatim silently kills the inject channel, and
  every subsequent test then "passes" against an empty log. Re-add it when you reinstall the job.
- db8 kind `com.palm.app.flashplayer.prefs:1` registered (owner `com.palm.flashgraphics`) — this
  is a deliberate addition that fixes Flash's only reported error. Remove with `delKind` if
  unwanted.
- `/var/palm/jihad/adapter-backup/` holds the pre-2026-08-10 adapter pair.
- Flash's `oem.cfg` was temporarily modified and has been RESTORED to original.
- **The device was REBOOTED on 2026-08-10** (forced: `sync; sync; reboot -f`, because a clean
  `reboot` hangs on D-state tasks — see the cpufreq trap). It came back healthy on `ondemandtcl`
  and all three daemons auto-started. Governor tunables are at STOCK (`up_threshold=95`,
  `sampling_rate=200000`); the daemon takes them to 40/50000 only while a plugin is instantiated.
- Test pages/SWFs re-pushed to `/tmp` after that reboot and ALL CURRENT — `jihad-anim`,
  `jihad-audio`, `jihad-audio-mp3`, `jihad-audio-44k`, `jihad-audio-5s`, `jihad-audio-sine`,
  `jihad-key`, plus `jihad-plain.html` and `jihad-keyarb.html`. `/tmp` is volatile: re-push after
  any reboot (see the Test assets table for what each one is for).
- The synthetic keyboard is NOT running — it was destroyed (`echo quit > /tmp/uinput.cmd`) and the
  process is gone. `/tmp/uinput_kbd` may or may not still be there; rebuild with
  `build/webos-oe/build-uinput-kbd.sh`.
- `libflashplayer.so` in the enyo variant's `profile/plugins/` is **stock**, md5
  `14c20ba9fc2183a93648c70488e0ec8e`, byte-identical to
  `/media/cryptofs/apps/usr/lib/BrowserServerPlugins/libflashplayer.so`, which is the restore
  source. Two patched builds were run there during the audio hunt and both have been removed.

---

## Uncommitted work in the tree (2026-08-10)

Nothing is committed. What this session added, and why, so it is not mistaken for cruft:

| path | what it is |
|---|---|
| `build/desktop/patches/0027-npapi-plugin-cpu-boost.patch` | **the frame-rate fix.** Holds a CPU-governor boost for the life of a plugin instance. Applied to `third_party/uxp` already, and the enyo device libxul is built from it |
| `packaging/gen-variant-scripts.sh` | adds the `post-stop` governor restore to the upstart template, so a crashed daemon cannot strand the tuning |
| `render/goanna/test/uinput_kbd.c` + `build/webos-oe/build-uinput-kbd.sh` | the synthetic hardware keyboard, for the open keyboard-arbitration criterion |
| `render/goanna/test/make-audio-swf.py` | two real asset bugs fixed: duplicate character ID, and `SeekSamples` 0 → 1105 |
| `render/goanna/test/audio_shim.c` | header rewritten — its old "measured" conclusion was wrong |
| `docs/PICKUP.md`, `context/kits/cavekit-addons-extensions.md` | this handoff and R7 |
| `build/desktop/patches/0028-npapi-plugin-frame-seq.patch` | **the 1:1 frame fix.** Exports `jihad_plugin_frame_seq()` from `PluginInstanceParent::RecvShow` so the daemon can tell a NEW plugin frame from a repeat. Applied to `third_party/uxp` already; the enyo device libxul is built from it. Dry-run verified against a reconstructed pristine copy, since several other patches also touch that file |
| `render/goanna/GoannaRenderPage.{h,cpp}` | `PumpReady()` (drain-and-return, the tick's pump) beside `PumpFor()` (spend-the-budget, what the tests need); weak `jihad_plugin_frame_seq` binding + `PluginFrameSeq()` |
| `render/goanna/BrowserPageGoanna.{h,cpp}` | the publish policy: 1:1 on the frame seq with a stale-damage fallback, the deadline pacer as the no-seq fallback, and the frame-gap HISTOGRAM that made the defect visible at all |
| `render/browserserver/JihadBrowserServer.cpp` | tick cadence counters (period vs work, split pump/paint) on a monotonic clock; the tick pumps with `drainOnly` |
| `render/browserserver/Main.cpp` | tick period is `JIHAD_TICK_MS` (4-64), so cadence can be A/B'd without a rebuild |
| `render/goanna/test/dump-swf.py` | walks a SWF back out and FAILS it on the three asset bugs that have each impersonated a port defect here (duplicate character ID, SeekSamples, SyncNoMultiple retrigger) |
| `render/goanna/test/make-audio-assets.sh` | regenerates every audio asset from scratch and verifies each one. The MP3 streams behind the checked-in SWFs previously existed only in `/tmp`, so the repo could not reproduce its own test assets |
| `build/webos-oe/stage-test-pages.sh` | pushes the SWFs + generates the HTML wrappers into the device `/tmp`, md5-verified. Replaces hand-making them after every reboot |
| `README.md`, `docs/*.md` | **de-duplicated against the kits** (user instruction 2026-08-10). The kits own requirements and per-criterion STATUS; docs own procedure. 233 lines of restated status removed, and with them three claims that had already gone stale and wrong: "Flash audio does not work", DEVICE-BUILD's "no device sysroot, no OE tree … and no TouchPad", and TOOLCHAIN's three-way toolchain choice presented as still open. README is now user-facing and positions against isis and Atlas |
| `context/plans/build-site.md` + `plan-overview.md` | regenerated from the kits: **56 tasks, 6 tiers, covering the 41 still-open criteria at 100%**, with the 8 hardware/human-gated ones quarantined in a final tier. The 2026-06-30 site is kept as `build-site-2026-06-30.archived.md` |
| `build/desktop/patches/0029-npapi-plugin-pull-frame.patch` | **the PULL.** New async parent→child `JihadRequestFrame`; the child answers with `JihadPalmRepaintTick()` and stands its own timer down on a 150 ms lease, logging every transition; `PluginInstanceParent` exports `jihad_plugin_request_frame()` over a file-static live-instance list. Applied to `third_party/uxp` already and live on all three variants. **Its own header records that it does NOT fix the pacing and why** — read it before building on it. Verified by reconstructing the pre-0029 baseline (reverse-applying only this session's edits), dry-running the patch onto it, and confirming it reproduces the working tree byte-for-byte |
| `render/goanna/BrowserPageGoanna.{h,cpp}` (pull) | `requestNextPluginFrame()`: the whole-tick request grid, the one-outstanding backpressure gate with a 250 ms timeout, and `jihadTickPeriodMs()` — the single definition of the tick period, which `Main.cpp` now calls instead of reading the env itself. Deliberately NOT gated on `mEmittedFlashRects`: that map is what EMPTIES when the plugin wedges, so gating there turns a recoverable wedge into a permanent one |
| `render/browserserver/JihadBrowserServer.cpp` (pull) | calls `requestNextPluginFrame()` once per tick — NOT from `maybePaint()`, which `returnBuffer()` also reaches off-tick, which would put requests off the grid they exist to stay on |
| `build/desktop/patches/make-0029.sh` + `.baseline-pre-0029/` | **the fix for the patch-authoring trap this file has warned about three times.** Reconstructs the correct baseline — `git show HEAD:` plus every EARLIER patch that touches the same four files (`0008 0017 0020 0022 0024 0026 0028`) — and diffs the live tree against it, so a new patch cannot silently fold in its predecessors or come out empty. `--rebuild-baseline` regenerates the dir. Generalise it before authoring `0030`; the file list and the `EARLIER` list are the only per-patch parts |

`third_party/uxp/dom/plugins/ipc/PluginModuleParent.cpp` is modified in place (that is how patches
work here — the build applies them to the shared tree, idempotently, with a dry-run gate). If you
regenerate `0027`, diff against a pristine copy of that file, not against the working tree.

---

## If you are picking this up cold, do this first

1. Read the Flash status table above, then the two open items at the top of **Open work**.
2. `novacom -l` — confirm `topaz-linux`. Re-push `/tmp` assets if the device rebooted.
3. The cheapest real progress available is **counting the third draw driver** (open work item 2):
   two 2 s counters, one on `PluginInstanceParent::SendUpdateBackground` and one on each
   `AsyncShowPluginFrame` call site, then one clean-restart run. Every pacing conclusion in this
   document rests on not knowing that number.
   **Audio is CLOSED — do not start there.** An earlier revision of this list sent you to an
   "MP3 static" question that the audio section above had already resolved at parity with stock;
   the contradiction cost a session start. If two parts of this file disagree, the dated
   subsection wins over this list.
4. Keyboard arbitration is NOT blocked on the browser — it is blocked on getting a key out of
   `hidd` into the card. Start at `/usr/lib/libhidinputdev.so`, not at the adapter.
5. Whatever you measure: assert the daemon log GREW, and assert the card is connected, BEFORE
   believing any number. Both failure modes look exactly like success.

---

## The cross-ABI class is now HOST-TESTABLE — do not wait for the device (2026-08-10)

`render/goanna/test/{abi_probe,sem_dump,mtx_dump}.c`, promoted out of a scratch dir because this
is the single most reusable thing found this session. Both toolchains are already in the tree and
`qemu-arm` runs their output on the build host:

- `build/webos-oe/pdk/opt/PalmPDK/arm-gcc` — gcc 4.3.3, sysroot glibc **2.5**
- `build/webos-oe/toolchain/.../arm-webos-linux-gnueabi` — gcc 9.4, glibc **2.23**

Static-link the same probe with each, run both under `qemu-arm`, and **the diff IS the ABI.**
This reproduced the PmLogLib `sem_t` hang off-device in about a minute — a bug that previously
cost a device session to find.

**CAVEAT, stated because it matters: the PDK sysroot is glibc 2.5 and the device is 2.8.** Both
are pre-2.21, so it is the right side of every cliff that matters here, but 2.5 is a PROXY and a
result that hinges on 2.5-vs-2.8 rather than pre-vs-post-2.21 is not proven by this method.
