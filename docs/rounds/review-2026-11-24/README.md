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

## To run on the device, after T-580's last run and a push of this build

`make-device-bundle.sh`, `push-engine-update.sh enyo mochi mojo` (the engine and the component changed, so a whole
push, not `--daemon-only`), then in the three shells: `flash-crash` (the hold by its timer, the tap by a finger
still starts the movie), `flash-crash-loop`, `flash-two-shells`, `flash-largest-title` (frames: is Effing Meteors
in play now), `flash-input-tap` and `flash-input-lock` (0133: a tap on a movie as before), and a movie inside a
link by hand of the finger tool if one of the corpus pages has it. Then F-009 with and without the rule.
