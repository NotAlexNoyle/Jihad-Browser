# Adversarial review, 2026-11-24 (ck:inspector on Fable)

Static review of the code of 2026-11-23 and 2026-11-24 that none had reviewed: T-580's Flash guard, the stopped
movie's box and its tap, the dialog change, the test channel's `target first`, the finger library and runner, the
blocker's sliced list update (`7885c5c7`), `35b2b681`, `9ef48b26`, `075d5ce6`, the first of T-581's tools
(`9579777d`) and the engine's 0130 to 0132. The agent read only: the TouchPad was charging and nothing was to run
on it. Twelve findings, each checked against the code before anything changed. This table is the record; the
agent's hand-back is summarised in it, not kept whole.

**Nothing of the fixes has run on the device.** The engine (0133, 0134) and the daemon are built; the bundle and
the push wait for the battery (the owner: 100 % held 30 minutes) and for T-580's last run, which reads the build
that is on the device now.

| # | sev | finding | checked | done |
|---|---|---|---|---|
| F-001 | P1 | `expect verify-outside` passed with structurally wrong page rows: the daemon's line named nine blocks and stopped without a word, and the check let the rows it did not name pass whenever the count was no more than the movie's height, however little of the movie was in the frame | holds (the agent's own line run through the check; run again here) | the daemon names every run of blocks, joined, and ends a cut list with " ..."; the check counts rows the line does not name as outside; one mark before the gestures and a last check three seconds after them (a frame compared late was read by none). The script had not run yet |
| F-002 | P2 | the hold compared the element's type as the page wrote it; the engine finds the plugin in any letters' case: `type="Application/X-Shockwave-Flash"` was never held | holds | compared in lower case |
| F-003 | P2 | an element already typed as a plugin with no instance (loaded with no box, `display:none`) is started from `HasNewFrame`, which asks no policy: a page with a row of hidden movies started a player inside the hold by showing one | holds (`nsObjectLoadingContent.cpp`) | engine 0134: `jihad.flash.held` (the guard sets it on the default branch, never saved) is read where an instance is started, by any path |
| F-004 | P2 | engine 0131: the click and the double click, sent without a wait, returned "handled" until the movie's first answer; a handled click is a default prevented, so a movie inside a link did not follow it at the first tap after each start | holds (the tree's own note: Flash answers 0 to both, seen on the device in August) | engine 0133: both sides begin at 0 for the two |
| F-005 | P2 | `expect memory-left` compared two counts of the kernel's kill lines; the ring is bounded, and two kills behind five old lines gone read "-3 since the start" and passed | holds in logic (the ring's size on the device not read) | the last kill line at the start is kept and the lines after it counted; if it has left the ring, every line there counts |
| F-006 | P3 | `fl_since` knew a rotated log only by a file shorter than the mark: a new file grown past the mark lost the old one's rest and its own beginning | holds | the old generation's listing is noted at the mark and compared; the old file's rest is counted from its end (this busybox's `tail -c +N`) |
| F-007 | P3 | the tap on a stopped movie's box took a script's click: `embed.click()` restarted a movie with nobody there | holds | `isTrusted` only |
| F-008 | P3 | the hold was a time compared with the wall clock: a correction of an hour back held Flash an hour under a box that says a minute | holds | the hold is a state a one-shot timer ends; stops noted before a clock that went back are dropped |
| F-009 | P3 | the stopped box forces `visibility: visible` from the agent sheet: a movie a page keeps hidden shows a grey box after a crash | holds in the sheet; the page is assumed | **held**: the rule was written against the toolkit's own sheet for the same state, and what the box does without it is a picture on the device. To try there |
| F-010 | P3 | "nobody to ask ends the runaway script" did not cover a reply pipe that could not be made (a full `/var`): Cancel at once, and the player asks for ever | holds | the same answer on that path |
| F-011 | P3 | `pause 2`, `pause 6`, `pause 8` in `flash-largest-title` and `flash-two-shells` are milliseconds; the games' start steps give seconds. Effing Meteors was read on its "Primer" page, not in play; the two taps in the card view came 2 ms apart | holds (the round's own text: "pause 6 ms") | 2000, 6000, 8000. Both scripts are to be run again and their frames looked at: R10's reading of the largest titles stands on a movie loaded and drawing, not yet on one in play |
| F-012 | P3 | `shell own` set the page top back to the table's constant and forgot the bar scrolled away; `shell other` took a log an earlier round left for a daemon | holds; neither met in the two scripts as written | a shell's measures are kept across the change, and the daemon must run |

**A criterion added to the kit** (`cavekit-flash.md` R10, the agent's proposal): the crash loop's bound holds for a
page that puts its movie back by script. `flash-crash` holds the guard to what a finger does; no script had a page
restart its own movie. `flash-crash-loop` on `jihad-flash-loop.html` does it every way at once (its own click, a new
element with the type in mixed case, a hidden spare shown): written, lint-clean, not yet run.

**Found nothing in:** `target first` (the order list is cleaned when a card goes, and the channel off makes it
unreachable), the dialog's text match (a page's own confirm with the same words gains nothing from an unanswered
yes), the tap listener's lifetime, the stop counter, the two bindings, the sliced list update and its writes off
the main thread, the popover shim, the lane's stamps, Find, engine 0130's bounds, 0131's ordering (queuing the
click removes a reordering), 0132 (one thread builds, empties and reads the list), `fl_daemon_pid` and
`fl_plugin_pid`, `other-shell.sh`, the clamp in `fl_region_of`, the instrumented page's new options. No new log
line carries typed text or an address, nothing new goes on the Luna bus, the YAP contract is as it was.

**Not reviewed:** what needs the device (busybox's awk and tail, the kernel ring, Flash's answer to a mixed-case
type and to a click), the uncommitted change in `app-mochi/source/JihadBrowser.js`, `4c63d8e9` (the sound reader,
written while the agent read).

## The fixes on the device (the evening, `verify.sh`; its output in `../t580-2026-11-24/run8.log`)

The bundle of the day (engine 0132 to 0134, the daemon, the guard) pushed whole to the three shells, md5-verified,
after T-580's last run had read the build before it.

| | Enyo | Mochi | Mojo |
|---|---|---|---|
| `flash-crash` (the hold by its timer; a finger's tap still starts the movie: `isTrusted`) | 20 of 20 | 20 of 20 | 20 of 20 |
| `flash-crash-loop` (R10's new criterion) | 17 of 17 | 17 of 17 | 16 of 17: the memory (below) |
| `flash-input-tap`, `flash-input-lock` (0133) | 9 of 9, 10 of 10 | 9 of 9, 10 of 10 | 9 of 9, 10 of 10 |
| `flash-two-shells` (its pauses real) | 9 of 9 | 9 of 9 | 9 of 9 |
| `flash-largest-title` (its pauses real) | 20 of 21 | 20 of 20 | 20 of 21 |

- **The crash loop a page drives itself is bounded** in the three shells: twice the page's `tryAll` starts a player
  again, after the third stop none of its three ways starts one (the engine's line "the Flash guard holds, no
  player is started" for the hidden spare shown), no plugin-container for the hold, and after "the hold is over"
  the page's next try starts one. `guard/kept/*-flash-crash-loop-held_.jpg`: the held box where the movie stood,
  two spares that had played showing "Adobe Flash stopped", and nothing where the three spares shown inside the
  hold stand (G-014 of the second pass: they stay empty).
- **The largest title is in play at its memory reading now** (`guard/kept/*-largest-title-meteors_.jpg`: Effing
  Meteors' planet under its meteors, not the "Primer" page of the morning's runs): every memory and player check
  passes in the three shells. The one failure in Enyo and Mojo is the script's: it waited for the Primer page,
  which stands still, to change after a tap. That wait is a pause now.
- **Mojo's memory over the mark, three times now** (43 and 56 MB in `flash-crash`, 73 MB in `flash-crash-loop`,
  and once within 30): the mark is taken 4 s after the daemon's start, and Mojo's log of its one clean run shows the
  blocker compiling its lists for 8.9 s after that start, then "update: no download". What the runs over the bound
  did in that time is not kept; `second.sh` runs the loop again with the log. Enyo's and Mochi's daemons load
  their lists from the cache. The memory rule of these two scripts reads the blocker's work, not the player's,
  wherever it falls after the mark.

## First runs of what was written without the device (Enyo, `first/`)

| script | first run | |
|---|---|---|
| `flash-two-cards` with 0132 | 9 of 9 | the lines of each instance: below |
| `flash-page-zoom` | 18 of 18 | the bars at the stage's corners and both taps within 3 px at 1, 1.9 and the fit zoom |
| `flash-page-rotate` | 20 of 20 | `first/kept/*-landscape-left_.jpg`, `-right_.jpg`: the movie laid out and playing in both |
| `flash-page-verify` | 8 of 8 | 107 frames verified over the gestures, none with a structurally wrong row |
| `flash-page-stack` | 19 of 19 | the element over the movie and the header's button take their taps, the movie none |
| `flash-page-pan-control`, `flash-page-pan` | fail | the scripts': a second double tap on another line of the block zoomed to that line's fit, not out. Out by two pinches now. The stream: the control 38 stale and 110 uniform bands, the movie's round 14 and 95 |
| `flash-sound-read` | pass | 10.0 s recorded, peak 31144, dropouts 0, clicks 0, cuts 0: the recorder and the reader work on the device |
| `flash-title-crimson-room` (the corpus by the runner) | pass | 12 of 12 windows, 6.4/s against its stored 6.4, every rule's line in the report; 215 s |

**The second card's movie, by each instance's own counts** (`first-two-instances.txt`). With both cards' movies
playing, each invalidates itself some 20 to 23 times a second, the one in front is drawn, the one behind is not
(its window's clip is empty: "hidden"). In the slow state the movie in front **invalidates itself 0 times** and is
drawn only when the daemon's fallback asks (5 a second), while the hidden first movie goes on at 22 a second. It
had stopped invalidating itself while still behind, some four seconds before the cards were changed, at about the
time the first card's movie was tapped; and it starts again by itself (18, 39, 46 in two-second counts) at the
moment the first movie's clip ends. So the engine loses nothing: the player itself gives the second movie no
frames while the first runs, from some event on. Not the lane, not the frame clock, not `sJihadPalmInstance`.
`second.sh` keeps the daemon's whole log of the script to place that event (the tap, the stream, the sound).

## The other shells, and what the logs said (`second.sh`, 23:32 to 00:11)

| | Enyo | Mochi | Mojo |
|---|---|---|---|
| `flash-page-zoom` | 18 of 18 (`first/`) | 18 of 18 | 18 of 18 |
| `flash-page-rotate` | 20 of 20 | 20 of 20 | 20 of 20 |
| `flash-page-verify` | 8 of 8 | 8 of 8 | 8 of 8 |
| `flash-page-stack` | 19 of 19 | 19 of 19 | 19 of 19 |
| `flash-page-pan` / its control (`pan2/`, `others/`) | 11 of 11 / 8 of 8 | 10 of 11 (the zoom back at 1.12 after two pinches: a third now) / 8 of 8 | 11 of 11 / 8 of 8 |
| `flash-sound-read` | pass | pass | pass (each: 10.0 s, peak 31144, no dropout, click or cut) |
| `flash-largest-title` again (`largest2/`) | 21 of 21 | (20 of 20 in `guard/`) | 21 of 21 |

The stream's bands, the movie's round against its control (stale / uniform; T-567 is open on every moved page, so
both read bands): Enyo 14 / 95 against 38 / 110 and, run again, 50 / 135 against 28 / 170; Mochi 11 / 54 against
20 / 82; Mojo 2 / 10 against 19 / 53. The movie's round reads fewer uniform bands in all four pairs and fewer stale
ones in three; one run's stale count is above its control's, inside the spread the control itself shows between
two runs (28 and 38). Nothing here says a movie adds a band.

**Mojo's memory is the blocker's update** (`mojo-loop-daemon.txt`): in the run that read 37 MB over its mark the
daemon fetched newer lists (`update: easylist received`), compiled them beside the card and said "an update beside
a card: the full collection waits for the last card to leave", which is T-578's design (a collection would stop
the movie). Mojo's suite profile is behind on its lists in most runs; Enyo's and Mochi's are not. `flash-crash`
and `flash-crash-loop` put the blocker's first look off for their run now (`jihad.blocking.firstLookSeconds`): the
memory they bound is the player's coming and going.

**The second card's movie: the cause** (`two2-log.txt`, the daemon's lines of the script in their order). The
hidden second movie invalidates itself 42 to 47 times in two seconds until the first card's movie is tapped. The
tap arrives as `palm event 0x100 at 4,0` and `0x100 at 3,0`, then the pen's down and up: Palm's system event,
lose-focus (4) and gain-focus (3). From the next report on the second movie invalidates itself 0 times. Palm's
focus events are the page's (a movie has the focus while its card has); in this engine a DOM blur and focus of the
plugin's element become them too, and the focus manager has one focused window in the process, so a tap on a movie
in one card blurs the movie tapped last in another. Flash gives a movie without the focus no frames of its own.
When the second card came in front nothing gave the focus back: the daemon's fallback drew it 4 to 5 times a
second until a tap did. **Fixed (engine 0135, the daemon's `thaw()`):** a card come in front tells its page's
movies they have the focus. `third.sh` runs `flash-two-cards` with the second card held to 5 a second.

## The focus given back with the card (`third.sh`, 00:16 to 00:59; engine 0135 pushed whole)

`flash-two-cards` with the second card held to 5 a second, 9 of 9 in the three shells (`focus/`). Changes a second
(the first card alone / the second at its first showing / the first in front again / **the second in front
again**): Enyo 19.3 / 8.7 / 15.0 / **14.3**, Mochi 18.0 / 13.0 / 14.0 / **11.0**, Mojo 18.7 / 13.3 / 14.3 / **14.0**
(it was 5.3, 4.7 and 5.0 in the morning). The daemon's log (`focus-enyo-log.txt`): the tap's lose-focus and
gain-focus as before, and at each card's coming in front "card thawed: 1 of its movies told they have the focus"
with the player's `0x100 at 3,0` after it.

A card behind is as it was: `flash-sound-background` 6 of 6 and `flash-two-shells` 9 of 9 in the three shells,
`flash-background-card` 3 of 3 in Enyo and Mojo. **Mochi's `flash-background-card` failed at its first rate**,
before any card was changed: `behind/kept/mochi-flash-background-card-15-flash-rate_.jpg` shows the instrumented
movie running (`frames 120`) on its blue stage and `video t=0 dropped=0 fps=0`: the clip had not begun. Run again
twice in `fourth.sh`.

Mojo's crash scripts with the blocker's first look put off: `flash-crash-loop` 17 of 17, **`flash-crash` 19 of
20, the daemon 66 MB over its mark again**. So the update is not all of it (the look was put off and the memory
rose all the same); `fourth.sh` keeps that run's log.

The pan scripts with a third pinch: 11 of 11 and 8 of 8 in the three shells (`pan3/`). The bands, the movie's
round against its control: Enyo 8 / 33 against 27 / 83, Mochi 15 / 25 against 11 / 37, Mojo 17 / 84 against
12 / 55. With the four pairs before: medians of 14 stale and 54 uniform with the movie, 20 and 82 without.

## Mochi's reload button, Mochi's clip, Mojo's memory once more (`fourth.sh`, 01:03 to 02:07)

- **Mochi's reload button** (T-580's round: a tap on it left the address selected and the keyboard coming up, and
  the field empty after a tap on the page). The card's JS with the label's fix pushed (`push-card-js.sh mochi`, its
  stamp seen in the device's log), `chrome-buttons` with the keyboard checked after the reload's tap: 1 of 1 in the
  three shells, and `buttons/kept/mochi-chrome-buttons-after-reload_.jpg`: the address there, not selected, no
  keyboard. Committed (`3b25abee`). The old card's JS was not put back to see the check fail on it.
- **Mochi's clip that did not start**: `flash-background-card` twice more, 3 of 3 each. Once in three runs, not
  seen again; nothing kept of the failing run but its frame.
- **Mojo's `flash-crash`**: 20 of 20 this time. Its log read "the compile: 13450 ms in 300 slices" at the daemon's
  start, which I took for a compile at every start of Mojo's daemon, and Mojo's own job daemon logged the same
  line; it is the blocker echoing the numbers of the compile that made its cache, at a load from the cache (the
  line is gone for that case now). So: four runs of seven over the mark by 43 to 66 MB, one of them explained (an
  update of the lists in the run), the others not. `../t579-2026-11-25/run2.sh` reads the daemon's memory after
  every step of the script, three times.

## Mojo's memory read after every step (`../t579-2026-11-25/run2.sh`, `mojo-look1` to `3`)

`flash-crash` with the daemon's resident memory read after each step, three runs (their "no reading" lines are
the look script's own: readings placed before its mark): 131.5 to 149.2 MB, 138.4 to 150.1, 134.0 to 146.5. Some
3 MB at the tap that starts the movie again, 4 at the reload, 10 at the reload inside the hold, flat between. None
of the three rose as the four failing runs did (43 to 66 MB). Of ten runs of the script in Mojo four were over the
mark, one of them with the blocker's update in its log; a failing run's whole log is still to be had. T-699.

# The second pass, the same evening (ck:inspector on Fable, read only)

On what was written that day without the device, before its first run there: the first pass's fixes (`a1d590e3`),
the sound reader (`4c63d8e9`), the corpus in the suite (`52f43b27`) and T-581's six scripts. Nineteen findings,
each read (or run on the host) before anything changed. The agent ran the host tools itself; its table of what the
sound reader made of square waves and clipped sines is the reason for G-006's fix.

| # | sev | finding | checked | done |
|---|---|---|---|---|
| G-001 | P1 | `tap over` could not pass: the card knows the movie's rectangle, not what stands over it, sends a touch there as the movie's pen events and reports no click of its own (`BrowserAdapter.cpp`); the engine's hit test still gives it to the element on top | holds | `touch over` and the page's own counter. **A product question stays, for the device:** a touch on page content over a movie engages the movie's gesture lock; does a drag begun on a fixed header over a movie pan the page? R11's last criterion |
| G-002 | P1 | `tap fixedbtn` first brings its target mid-screen (`fl_bring`: the card back to 0), so the header was read where it does not lie over the movie | holds | the button tapped where it stands with the card at 150 (a raw tap, a line a shell), the card's scroll checked after it |
| G-003 | P2 | flash-page-verify's last rate was read wherever the flick left the movie | holds | `card-to 300` before it |
| G-004 | P2 | the pan script and its control asked for no stale and no uniform band with T-567 open on every moved page | holds (pan-long-flick's stored reports: 16 to 46 and 1 to 6) | both known for T-567; the two STREAM lines are read side by side until the control has given a bound |
| G-005 | P2 | flash-sound-read recorded across the end of its thirty second tone: the restart reads as a dropout, a recording ending in the pause passes with no tone | holds (run by the agent) | the page loaded afresh, ten seconds, cuts counted too |
| G-006 | P2 | the sound reader counted a square wave's edges as clicks and every flat top (a square, a clipped sine) as a dropout or a cut | holds (1055 and 1176 in six seconds) | a still run held at the wave's own height is its flat top; a step with a step as large within 10 ms is the wave's; a peak under 200 is too quiet to read. In `--self` |
| G-007 | P2 | it misses joins in bright content and names a gap of lost samples a cut, which nothing counted | holds | `expect sound-read cuts N` for a steady sound; the misses are in the tool's header, measured |
| G-008 | P2 | the recorder asked for pieces of 23 ms, which the monitor's sink may take as its own latency: the instrument could cause what it counts | plausible; the device's sound server says | off unless `HWINPUT_FRAG=1`; the sink's latency is to be read with and without before a tap's sound is timed |
| G-009 | P2 | the tenth allowed against the stored rate is less than some games' own spread between minutes (Age of War 15.4 to 17.6 in an afternoon) | holds in the stored numbers | **open**: the kit's bound is a tenth; the stored rate should be the middle of several minutes, which only the device gives. The first corpus run will say how many titles it touches |
| G-010 | P2 | every hardware-keyboard title put its fixture up and down: two restarts of the window server a script, 96 for the corpus | holds | the titles run a shell's corpus first, the hardware-keyboard ones together with the fixture left up between them |
| G-011 | P2 | any failure of a limit game read `limit`, a minute not read at all included | holds (run) | a missing minute, a lost player or card, a fault and an orphan are never a limit. The stored round read this way: pass 71, fail 23, limit 17 (four limits were process failures) |
| G-012 | P3 | a corpus title's kept pictures were recorded without their folder | holds | `kept/…` |
| G-013 | P3 | `known:` for T-576 covers a spacing that doubled | holds | a rule against the stored spacing (more than twice it fails), not among the known words |
| G-014 | P3 | engine 0134: a hidden movie shown during the hold stays empty after it, with no box and no tap to start it | holds | **held**: a reload or the page's own script starts it. A box for it is the held state's box, to be drawn when the device can show it |
| G-015 | P3 | `fl_since` took the old log's copy in the making for a finished rotation | plausible | a changed listing counts only once the log is the smaller file |
| G-016 | P3 | `shell other` is satisfied by the job's daemon | holds; a worse message, not a false pass | left |
| G-017 | P3 | flash-page-pan's pinch back was on the movie at a zoom of 1.5 or more | holds | the card at 700 for it |
| G-018 | P3 | `expect sound-read` without a recording checked nothing; an empty trace fell back to another script's | holds | the lint asks for the one recording; the fallback only with a stream of the script's own |
| G-019 | P3 | in a mixed run a title played on a job daemon restarted seconds before | plausible | a shell's corpus titles run first |

**Found nothing in:** the guard's timer and its pref (held by the module, cancelled by a second hold, gone with the
process), the daemon's clicks being trusted (`WidgetMouseEvent(true, …)`: the tap that restarts a movie survives
`isTrusted`), engine 0133 and 0134's callers, `flash-crash` and `flash-crash-loop` line by line against what the code
prints, the joined runs, `fl_check_verify_outside`, the kill count, `fl_shell`'s eval, `hwinput.c`'s structures and
deadline, the corpus branch's bookkeeping, flash-page-zoom and flash-page-rotate.
