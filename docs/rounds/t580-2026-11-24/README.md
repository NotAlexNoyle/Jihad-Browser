# T-580: the movie's life (2026-11-24, engine 0129, the three shells)

cavekit-flash.md R10's open criteria: twenty cycles, the teardown without an abort, the player killed three times,
two cards with movies at once, the largest title. What was run, in the order it was run, with what each run found.
Every kept frame named here was looked at.

## 1. Twenty cycles on three titles

`flash-life-cycles-tone`, `-instr`, `-game` (the suite's, written 2026-11-19 and never run to their end): twenty
times away to about:blank, back, reload, the card closed and a new one opened; after each new card at most one
plugin-container of the shell, none stopped, and a live one; the daemon's resident memory marked after cycle 1 and read
after cycle 20; 35 s after the last card no player left.

| run | what | result |
|---|---|---|
| `run.sh` (`enyo/`) | Enyo | every cycle's plugin and audio checks pass; the memory check read nothing |
| `run2.sh` (`cycles/`) | three shells | memory within 10 MB in the eight runs that read it; 4 false "no load done", 1 false "another daemon" |
| `run3.sh` (`cycles2/`) | three shells | 6 of 9 clean; memory within 10 MB in all nine; 4 "no load done for about:blank" in three runs |
| `cycles3/` | Enyo, two scripts | 2 of 2 clean |

**No run ever showed a second plugin-container, a stopped one, an orphan or memory beyond the bound**: the daemon's
resident memory after cycle 20 stood -8.5 to +9.4 MB from cycle 1's in the eighteen readings (110 to 134 MB).

The failures were the test tool's, three of them found and fixed in `fingerlib.sh`:

- the memory reading matched `VmRSS:` followed by spaces; the kernel writes a tab (`fl_rss_kb`);
- the daemon's log rotates in place at 2 MB (old lines to `.old`, the file cut to nothing), and "what came since the
  mark" then read nothing (`fl_since` reads the old file's rest and the new file);
- a forked, not yet exec'ed child of the daemon carries the daemon's command line, and the daemon's pid was sometimes
  read as that child's (`fl_daemon_pid` takes the one whose parent is not another match).

The fourth is open: **"no load done for about:blank" about once in fifty `launch about:blank` steps**, in the first
minute of a run as well as the last (so not the rotation). The kept frames show about:blank loaded with its address in
the bar (`cycles2/kept/*-launch_.jpg`), so the card was told; the daemon's `load done uri=` line was not read within
40 s. A failed load now prints the log's marks and the daemon's last lines (`fl_load`), for the run that meets it next.

## 2. Leaving a page ends the player without an abort

`teardown/leave.test`: the movie's page left for about:blank and waited out (the engine keeps a player 30 s after its
last movie), back, then the card closed and waited out. What ended each player is the kernel's to say:
`teardown/signals-up.sh` points `core_pattern` at a pipe that logs every process a signal ended with a core
(`signals-down.sh` reads it and puts the pattern back; a shell that aborts is the proof the pipe is honoured with the
core limit at 0).

| | lines in the kernel's record |
|---|---|
| Enyo's two players (`teardown/enyo/`, `enyo-signals.txt`) | the proof shell only |
| Mochi's and Mojo's (`teardown/others/`), then every player of `flash-crash` and of the nine cycle runs in the three shells, 1.7 h (`signals.txt`) | the proof shell only |

**No plugin-container ended by SIGABRT or any other signal with a core**: August's `mozalloc_abort` at teardown is
gone. No crash report since 2026-10-17 either. (A player killed with SIGKILL, as `flash-crash` does, leaves no core
and is not in the record; that is the script's own doing.)

## 3. The player killed three times

What a card with a killed player showed before this round (`crash-look/`): an empty grey box, for good. The toolkit's
plugin-problem binding takes the element over with `!important` rules and shows its words only after a browser's own
chrome marks them visible, which this embedding has none of.

Now (`packaging/prefsui/flashoff/`, `render/goanna/components/jihadContentBlocker.js`):

- the movie's place says **"Adobe Flash stopped. Tap here to start it again"** (`crash-tap/enyo/kept/enyo-flash-crash-stopped_.jpg`);
- **a tap on that box starts that one movie again in place**, the page not reloaded (the owner's question,
  2026-11-24: a single pane cannot crash alone, one plugin-container serves every movie of a shell, so every movie
  of the shell shows the box; each is started again by its own tap, and a reload of the page does the same);
- **three stops within a minute hold Flash for a minute**: no player is started, the box says "Adobe Flash keeps
  stopping. It is held for a minute. Tap here after that" (`...-held_.jpg`), a tap or a reload during the hold starts
  nothing, and after it either does.

`flash-crash` (the suite's, new): the player killed, the box, the tap, the movie and its sound back and the page's
own mark still there (not reloaded); killed again, a reload; killed a third time, the hold's line, a tap and a reload
that start nothing, no plugin-container for the rest of the minute, then a tap that starts the movie, one
plugin-container, the daemon's memory within 30 MB of the start (measured 135 to 145 MB over the kills, levelling).

| | result |
|---|---|
| the reload-only version, three shells (`crash/`, `run3.sh`) | 16 of 16 checks in each |
| the tap version, Enyo (`crash-tap/enyo/`) | 20 of 20 |
| the tap version, three shells | section 7 |

## 4. Two cards with movies at once

New tool verbs for it: `card-second URL` (a second card of the shell), `card-view` and `card-pick X Y` (the card view
as a person reaches it, another app closed, and a tap on a card there), `shell other|own` with the fixture
`other-shell` (the other shell's hand daemon and card beside this one's), `shoot-screen` (the system's own screenshot:
the framebuffer read that `shoot` keeps still showed the app last in front while the card view stood), and in the
daemon's test channel `inject target first` (the first of two cards: a card picked in the card view says nothing of
focus, so `target focus` does not follow it).

What the looks showed (`two-look/`, `two/shells/kept/*-screen.jpg`): two cards of one shell stand as a stack in the
card view, the second in front, the first behind with its left edge showing (a tap at 186,450 opens it, 384,512 the
second). Cards of two shells stand side by side; a tap on the side one moves it to the middle, a second tap opens it.
A launch with a target opens a second card in Enyo only; Mochi and Mojo take the page into the card they have, and
their second card comes from the new-card button. Enyo's new-card button opens a card with the shell's own start page
and no page in the daemon until an address is entered.

**One shell** (`flash-two-cards`: the instrumented movie playing a 120 s clip in each card): one plugin-container
serves both; each card in front draws, takes a tap the movie reports at its place, and the card behind is frozen
(the daemon's new `card frozen: N of M pages frozen` and `card thawed` lines).

**Across two shells** (`flash-two-shells`): each shell's own daemon and plugin-container; each card in front draws at
14 to 22 changes a second and takes a tap, its sound running; both players alive throughout (`two/shells2/`, 3 of 3).

**The open finding: the second card's movie of one shell is drawn 4 to 5 times a second** once the cards have been
changed, while the first card's movie plays on behind it (at its first showing 4 to 15); the first card in front,
with the second behind, gets 13 to 16. Alone a card's movie gets 19 to 23. What the logs say (`two/enyo2/`, the daemon's log of that run): a frozen card paints nothing but its movie
is not stopped, so one player runs two clips; with two live instances the plugin lane does not open (it takes the one
live instance's frame), and in that state the player draws the second instance 4 to 6 times a second
(`palm draw: 12 in 2062ms`) while the daemon's main thread is idle (work 5 to 9 ms a tick). Across two shells, a
player each, the rates hold. Not fixed here. Stopping the movie behind is not the answer: R9 holds a background
card's sound to the stock browser's, which plays on. What is to be found is why one player draws its second instance
so seldom (the child's frame clock and its one `sJihadPalmInstance` for the whole process are where to look, with
counts for each instance). The script holds the second card to 2 changes a second and says why.

## 5. The largest titles

Learn to Fly 3 (22 MB, SWF 28) is the corpus's largest file and stays a limit: a movie of Flash 21 on the device's
Flash 10.3, its area empty in the stock browser too. The largest that run: **Effing Meteors** (13 MB, the largest
file) and **Bloons TD 5** (the heaviest in memory). `flash-largest-title` plays each for a minute and a half with no
other card open (the games round's taps) and reads the device's memory with the new `expect memory-left`:

| | Effing Meteors: left / player / daemon | Bloons TD 5: left / player / daemon |
|---|---|---|
| Enyo (`largest/round/`, `round2/`) | 961, 936 MB / 54, 53 / 122, 118 | 898, 870 MB / 120, 119 / 134, 123 |
| Mochi (`largest/round/`) | 964 MB / 54 / 117 | 889 MB / 120 / 131 |
| Mojo (`largest/round/`, `round2/`) | 897, 838 MB / 53, 54 / 176, 204 | 874, 835 MB / 118, 119 / 147, 154 |

(left: free, cached and free swap.) The kernel killed nothing for memory in any run, the player and the daemon stayed
the same processes, and Bloons TD 5 stands in its first round at the end (`largest/round/kept/*-bloons_.jpg`).
Mojo's daemon is the larger (its suite profile fetches its block lists anew in a long run, PICKUP's known item).

## 6. The card closed under the player's own question

PICKUP's pending defect, reproduced (`dialog-look/enyo/`): Website Viewer's ActionScript runs away once tapped and
the player asks "Kill this Action Script?" through the card's dialog. With the card closed under it the daemon took
the default, Cancel; the player asked again at once and was answered Cancel again; the script ran on, the instance's
destroy never got through, **the daemon's main thread stood in a futex wait for 74 s and its hang watchdog ended the
daemon**; no new card got a plugin meanwhile (the stock browser's player hangs the same way).

Fixed in the daemon (`BrowserPageGoanna.cpp`, the dialog's entry): that question, matched by the player's exact
words, with nobody to answer it (the card gone, or its minute passed) is answered yes. A page's own confirm keeps
Cancel. `dialog-look/enyo2/`: the daemon's line "the player's runaway script has nobody to ask: it is ended", then
the new card's page, its plugin instance and its sound, the same daemon. The suite's `flash-dialog-card-closed` is
that as a script.

## 7. The round's scripts from the suite in the three shells (`run6.sh`, `final/`)

The daemon of section 6 with the freeze and thaw lines and `inject target first`, the component with the tap.

| script | Enyo | Mochi | Mojo |
|---|---|---|---|
| `flash-crash` (the tap version) | 20 of 20 | 20 of 20 | 19 of 20: the daemon's memory 56 MB over the start (below) |
| `flash-two-cards` | 9 of 9 | 9 of 9 | 9 of 9 |
| `flash-two-shells` | 9 of 9 | 9 of 9 | 9 of 9 |
| `flash-largest-title` | 20 of 20 | 20 of 20 | 20 of 20 |
| `flash-dialog-card-closed` | 5 of 5 | 5 of 5 | 5 of 6: the daemon's line not within 10 s (below) |

Two cards in one shell, changes a second (the first card alone / the second card at its first showing / the first in
front again / the second in front again): Enyo 21.3 / 12.7 / 14.7 / 5.3, Mochi 22.3 / 16.0 / 14.0 / 4.7, Mojo 18.7 /
5.0 / 13.7 / 5.0. The largest titles left 856 to 941 MB in the three shells (the player 53 and 117 to 122 MB).

Open from this run, each to be read again on a charged device:

- **Mojo, `flash-crash`: the daemon at 192 MB after the kills, 56 MB over its start** (Enyo and Mochi 9 MB over,
  144 MB; Mojo's own run of the reload-only version stayed within 30 MB). Mojo's daemon stood at 176 to 204 MB in
  `flash-largest-title` too while Enyo's and Mochi's stood at 117 to 134: its suite profile fetches the block lists
  anew in a long run (PICKUP's known item), which is the first thing to rule out.
- **Mojo, `flash-dialog-card-closed`**: the new card's movie played, the daemon stayed and its memory held, but the
  line "the player's runaway script has nobody to ask" did not come within 10 s of the card's closing (within a second
  in Enyo and Mochi). The log went with the battery. The script now gives it 30 s.
- **Mochi's address field** stands empty ("Search or type a URL") over the loaded page in
  `final/kept/mochi-flash-crash-held_.jpg`, after a tap on the reload button inside the field and a tap on the page;
  in `crash/kept/mochi-flash-crash-held_.jpg` the reload's tap left the address selected and the keyboard coming up.
  A tap on reload should not take the field's focus. Not looked into on the device yet.

**The device's battery ran out at 10:50** in the cycle scripts that followed (`final-cycles/`: five hours of rounds
on a host's USB port do not hold it). Enyo's game cycles had finished: every plugin check passed and the memory read
120.8 MB, 11.2 MB over cycle 1's, the first of nineteen readings over the bound of 10 (the end values of the four
Enyo game runs: 120.0, 110.8, 120.2, 120.8 MB; what moves is cycle 1's reading). The three cycle scripts are owed
once more in the three shells.

## 8. The evening: the cycles met, and what the day's tools cost first

The device was charged by 19:08 and held at 100 % until 19:39 (the owner's wait). `run7.sh` (its log `run7.log`;
`run7-first.log` is the attempt before it, below), then `run8.sh` for the one script whose reading was lost.

**Twenty cycles, the three titles, the three shells: every check passes** (`final-cycles2/`, and Mojo's game again
in `final-cycles3/`):

| | Enyo | Mochi | Mojo |
|---|---|---|---|
| `flash-life-cycles-tone` | 65 of 65, the daemon -0.2 MB from cycle 1 | 65 of 65, -1.4 MB | 65 of 65, -1.7 MB |
| `flash-life-cycles-instr` | 44 of 44, -7.6 MB | 44 of 44, -2.7 MB | 44 of 44, -28.9 MB |
| `flash-life-cycles-game` | 44 of 44, +5.8 MB | 44 of 44, +1.4 MB | 44 of 44, +7.9 MB (`final-cycles3`) |

No wedged player, never a second plugin-container, no orphan 35 s after the last card, the daemon the same process,
its memory within 10 MB of cycle 1's in the nine. No `launch about:blank` failed this time (three had, of some
hundred and fifty, in the morning's runs: not seen again, not explained; `fl_load` prints the daemon's last lines
under such a failure now). Mojo's game in `final-cycles2` read 43 of 44: its one failure was the memory check itself,
"the daemon is another process than at the mark", of a daemon that had not moved (every later check of the run
passed on it). `fl_daemon_pid` took a forked child for the daemon: the daemon forks its sound scripts once a second
while a movie sounds, a child carries the daemon's command line until it becomes the script, and one whose own
parent had already gone had no parent among the candidates, which was the rule. The candidate started first is the
daemon now. Run again alone on the same build: 44 of 44. **R10's first criterion is met.**

**Mojo's two readings:** `flash-dialog-card-closed` 5 of 5, the line "the player's runaway script has nobody to ask"
within a second of the card's closing (`final-mojo/`). `flash-crash` 19 of 20 again: the daemon 183.9 MB at the end,
43 MB over its mark (56 in the morning; Enyo's and Mochi's 9). Twice now, in Mojo alone: not chance. The mark is
taken 4 s after the daemon's start. Its own run with the daemon's log kept whole is in the review's `verify.sh`.

**What the day's own changes to the tools cost.** The finger library was changed on the host while the device
charged (two reviews' fixes). `run7.sh` therefore ran one short script first and was to stop if it failed, and it
did (`run7-first.log`, `final-lib-first/`): `flash-input-tap` missed every third answer of the daemon and ran ten
minutes into a syntax error. The log's rotation was looked for between reading the log's size and `tail -c`, which
takes the file's last bytes as it is when it opens it; under a playing movie the log grows some 18 KB a second, so
the window had slid past the answer that stands just after the mark. The size is read last now, nothing between it
and the tail. Ten minutes instead of the hour and a half the long run would have spent reading nothing: a library
changed without the device gets a short script before a long one.

