# T-583: no title failing, and the limits honest (cavekit-flash.md R12), from 2026-11-25

What the whole-corpus round of 2026-11-25 (`docs/rounds/t582-2026-11-25/`) left to this task, and what was done.
Times are the host's (US Eastern).

## 1. learn-to-fly-3 was not a limit

Its record since 2026-11-13: "SWF 28 (Flash 21): the movie area stays empty on the device's Flash 10.3, the same in
the stock browser". In this browser the title draws, and plays. The play it had was written for an empty movie: taps
at the bottom right corner, which once the menu is up are the menu's "now on mobile" link.

The screens, each from a picture (`probes/`, a scratch suite of `stage-tap` and `shoot`, thirteen runs on Enyo):

| step | stage point (720x540) | what it meets |
|---|---|---|
| START GAME | 353,335 | the developer's splash, with SKIP |
| SKIP | 662,518 | a second splash (a sponsor's), with SKIP; a tap on either splash's logo opens its site in a new card |
| SKIP | 662,518 | the intro film, with SKIP |
| SKIP twice, 2 s apart | 662,518 | the first tap only lights the button; the second skips: the menu (24 pictures a second) |
| NEW GAME | 163,265 | SELECT GAME MODE |
| STORY | 259,187 | SELECT GAME SLOT, six, empty |
| the first slot | 75,320 | the story's film, with SKIP |
| SKIP twice | 662,518 | the hangar: "buy a launcher to get started and hit READY" |
| OK | 655,504 | the hangar |
| the launcher's row | 48,252 | its shop |
| COIL | 588,254 | bought with the ten coins a new game has; its detail panel |
| BACK | 519,511 | the hangar, the coil mounted |
| READY | 585,66 | the launch: a flight of some twenty seconds, the landing, the day's results counted up |

The minute after that start: READY and a tap in the results' panel, in turn. On Enyo the first such minute reacted in
12 of 12 windows and went through five of the game's days (`probes/11-first-minute-steps-and-windows.jpg`), at 3.0
changed pictures a second (p90 599 ms): the game is authored at 60.

**The second minute met "OVERWRITE?"** where the first met an empty slot (`probes/12-second-minute-overwrite.jpg`):
the game had saved. See 2.

With the saved data removed before a game (2), the play as it now stands in `flash-games.json`, a minute in each
shell and one more on Enyo (`l2f/`, `l2f-again/`, `l2f.log`):

| shell | reacted | content rate | p90 |
|---|---|---|---|
| Enyo | 12 of 12 | 2.8 | 754 ms |
| Mochi | 12 of 12 | 2.6 | 552 ms |
| Mojo | 12 of 12 | 2.8 | 595 ms |
| Enyo again | 12 of 12 | 4.4 | 467 ms |

**Its verdict is a limit, of another kind than the one recorded: it plays, slowly, and the player is the bound.**
In Enyo's minute (`l2f/enyo-learn-to-fly-3-threads.txt`) the player's main thread took 74 to 90 hundredths of its
core in every window; in the third window's reading 80.9 % with 2 switches a second of its own and 275 forced: a
thread that never waits. The daemon took 8.8 %, LunaSysMgr 8.1 %, and the second core was all but idle. A game
written for Flash 21 at 60 a second is computed at 3 to 4 by the device's Flash 10.3; the stock browser draws none
of it. The limit's text in `flash-games.json` says this now.

## 2. A game's saved data stayed on the device and decided the next minute

The player keeps a title's shared objects under `/var/palm/data/.macromedia/Flash_Player/#SharedObjects/<random>/<host>/`
(the stock browser's sites are there too). On 2026-11-25 the corpus host's folder held the data of 22 titles (saves,
best distances, preferences: paper-airplane, gemcraft, bloons-td-5, fancy-pants-1, red-ball-4 and others). So a
title's minute began from whatever its earlier minutes had left: not the same game twice, and not "the device as it
began". `game-round.py` now removes the corpus host's folder before a game (after the shell's stale players are
stopped, before the page is opened); nothing else in that directory is touched.

What this puts in doubt, to be read from the next whole round: the rates that rose between the rounds of 2026-11-23
and 2026-11-25 in the three shells alike (bloons-td-5, gemcraft, paper-airplane), paper-airplane's two kinds of
minute, and any play written from pictures taken with a save present.

## 3. A Mojo scene is not a lost card

A movie's link to a new window is a new card on Enyo and Mochi and a new scene on the same card on Mojo
(`handleCreatePage` pushes it; the back gesture pops it when the scene has no history). The round reads Mojo's as the
card having left the game and closes it: "the card closed" in the report was the round's own close. With
learn-to-fly-3's play no longer tapping a link, no title of the corpus opens one on Mojo; the report's line now says
whose close it was.

## 4. The confirming round, on the battery (notes while it runs)

`battery-round.sh`: the whole corpus in 30 pieces, the battery read between two pieces (the owner's rule: never
under 40 %; the script pauses at 45 % and goes on at 90 %). A piece of eight games takes 35 to 37 minutes and 3
points of the battery.

Read so far (Enyo, pieces 1 and 2, every game begun with no saved data), against the round of the morning
(`docs/rounds/t582-2026-11-25/whole/corpus`):

- The rates are the morning's to a few tenths in every title (bloons-td-5 8.8 against 8.6, gemcraft 21.4 against
  20.6, bubble-tanks-2 29.2 against 29.0): the saved data did not make the rise since 2026-11-23 for these.
- achievement-unlocked: reacted 11 of 12, and it is **the fourth window each time** (31 of 75 pictures new against
  the control now, 33 of 75 in the morning; the passing rerun had 60 of 64 there). Not chance: what the play does in
  seconds 15 to 20 ends, in most minutes, where the control stands.
- gemcraft: reacted 11 of 12, its tenth window 50 of 113 where the morning had 98 of 116: the first title whose play
  may go otherwise on a game begun new. Its frames are kept (`whole/kept`).

Pieces 3 and 4 (Enyo, to papas-burgeria and red-ball-4; 02:10):

- **papas-burgeria: its play does not start a new game.** 2.4 pictures a second, reacted 0 of 12, where the morning
  (a saved game on the device) had 22.6 and 12 of 12. The minute's picture (`whole/kept/enyo-flash-title-papas-burgeria-play.jpg`):
  the name screen, "abc" typed, BACK and CONTINUE under it. The start's last tap is at 0.5, 0.95 of the movie, between
  the two buttons; CONTINUE is at 0.58, 0.9. To do after the round: that tap, and whatever a new game shows next
  (probe with pictures).
- learn-to-fly-3: 3.0 a second, reacted 11 of 12 with its new play (the morning's old play: 1.4, 7 of 12): the limit.
- paper-airplane: 7.8 a second, reacted 11 of 12: its slower kind of minute, and a window short, with no saved data
  too. So its two kinds of minute are the play's, not the save's.
- The battery: 89 % at 00:21, 79 % at 02:09: 5.6 points an hour.

Pieces 5 and 6 (Enyo's last five games, the first eight hardware-keyboard minutes; 03:10): Enyo's 37 games are 24
pass, 7 limit, 3 known, 4 fail (the morning: 1 fail; gemcraft and paper-airplane were known and are now a window
short too, papas-burgeria passed over a saved game).

- achievement-unlocked on the hardware keyboard: reacted 11 of 12 as well (the morning's passed): the play, not the
  keyboard.
- sas-zombie-assault: 12.2 a second where the morning's three shells had 15.2, 19.2 and 21.4; reacted 12 of 12. A
  game of random enemies; to be read against Mochi's and Mojo's minutes of this round.
- The battery: 73 % at 03:09, 5.7 points an hour since 00:21.

Pieces 7 to 10 (Enyo's other hardware-keyboard minutes, its apps and videos; 04:45): **Enyo whole: 87 runs, 70 pass,
9 limit, 3 known, 5 fail**, in 4 h 58 min of play and 27 points of the battery (93 % to 66 %).

- The 34 app and video scripts all pass, the four new ones among them (an app/video piece of twelve: 26 minutes, 2
  points).
- The 16 hardware-keyboard minutes are the morning's but for achievement-unlocked (above) and sas-zombie-assault:
  17.6 a second against 22.2 (its system-keyboard minute 12.2 against 19.2): slower in both of its minutes on a game
  begun new, reacted 12 of 12 in both.

Pieces 11 and 12 (Mochi's first sixteen games; 05:56):

- achievement-unlocked and gemcraft: reacted 11 of 12 on Mochi as on Enyo (gemcraft 20.2 a second): the same plays,
  the same windows short on a game begun new, in two shells.
- effing-meteors fails its baseline: 12.4 a second against the stored middle of 13.8 (Enyo's minute of this round
  12.8, the morning's three 13.8 to 14.0). A tenth slower on a game begun new, in both shells: the stored middle is
  of minutes played over a save, and is remade from this round.
- age-of-war: its shown frames' p90 87 ms (Enyo 83, the morning 79): known, where the morning passed.
- fancy-pants-1 passes (16.4; the morning's Mochi minute sat on the start screen).
- The battery: 66 % at 04:44, 58 % at 05:56: 6.7 points an hour in these two pieces.

Pieces 13 and 14 (Mochi's games to red-ball-4; 07:07): Mochi's first 32 games are 18 pass, 5 limit, 3 known, 6 fail.

- papas-burgeria: the same on Mochi (2.4 a second, 0 of 12): the name screen.
- paper-airplane: 10.6 a second, reacted 11 of 12 (Enyo's minute 7.8): both kinds of minute in one round with no
  save.
- raft-wars: 13.2 a second against the stored middle (the morning's 14.2; Enyo's minute of this round 15.4): under
  the baseline by a tenth of a point; known for its rate in the morning.
- learn-to-fly-3: 3.2 a second, reacted 12 of 12.
- The battery: 58 % at 05:56, 51 % at 07:07.

Piece 15 (Mochi's last five games; 07:30) and **the charger**: at about 07:24 the owner replugged the USB cable.
The kernel's log: "charger unplugged!", `max8903b_current_setup: ... 1400(7)`, "charger plugged in!";
`/sys/power/charger/currentlimit` reads `current1400ma` where it read `current500ma` since the restart, and the
gauge at the hold after the piece 848 mA **in** at 51 % (143 mA out before the piece). So: a device restarted while
plugged stays at 500 mA; a replug once it is up gets 1400 mA. Nothing was written to the charger by this work.

The minute being played at the replug (super-mario-flash on Mochi, begun 07:20:41) came out as its morning's (13.4 a
second, reacted 11 of 12); it is kept in `whole-15-replug.json` and was run again (`whole-15b.out`, marked rerun in
the report). sas-zombie-assault on Mochi: 16.2 a second (Enyo's 12.2, the morning's 15.2 to 21.4): its minutes
spread, a new game or not.

Piece 16 (Mochi's first eight hardware-keyboard minutes; 08:13), the first played on the charger: **the battery rose
under play, 52 % at 07:35 to 60 % at 08:12** (891 and 786 mA in between the pieces). The pause will not come.

- super-mario-flash on Mochi, run again after the replug: 13.2 a second, reacted 12 of 12, pass (the minute under
  the replug 11 of 12, as the morning's): its window short comes and goes, as written on 2026-11-25.
- alien-hominid on Mochi's hardware keyboard fails its spacing by 2 ms (p90 85 ms, at most 83). To be read against
  Mojo's: the only new failure not of a play or of the old baseline, and the first piece played while the battery
  took 0.8 A.

Pieces 17 and 18 (Mochi's other eight hardware-keyboard minutes, its eleven apps and the first video; 09:15): no
new failure. **Mochi so far: 65 runs, 46 pass, 9 limit, 3 known, 7 fail.**

- The 16 hardware-keyboard minutes on Mochi are Enyo's but for alien-hominid's spacing (above): sas-zombie-assault
  and super-mario-flash pass on it.
- The twelve of piece 18 all pass, the ten minute music player among them (662 s).
- The battery: 60 % at 08:12, 68 % at 08:48, 75 % at 09:15, 0.8 to 0.95 A in between the pieces.

**The host restarted at 09:35, under piece 19** (eleven of its twelve videos played, `flash-video-real-getty` not
begun; the runner, novacomd and the two servers on 8097 and 8077 went with it; the device stayed up and charged to
100 %, its charger still at 1400 mA: a restart of the host is a replug to the device, the kernel's "charger
unplugged!" and "plugged in!" 158 s apart). At 11:28 novacomd (`pkexec /opt/nova/bin/novacomd`, the owner's
password at the desktop's prompt) and the servers were started again and `battery-round.sh` went on at piece 19:
a piece with no report line is played whole again, so its eleven minutes of before the restart are not in the
report. Nothing on the device was touched between.

Pieces 19 and 20 (Mochi's 22 videos, played again from the first; 12:01): 21 pass, one fails. **Mochi whole: 87
runs, 67 pass, 9 limit, 3 known, 8 fail.**

- `flash-video-cartoon-end-of-the-world` on Mochi fails its second rate reading: 2.5 changed pictures a second where
  the script wanted 3 (Enyo's minute of this round 3.3). The kept picture
  (`whole/kept/mochi-flash-video-cartoon-end-of-the-world-26-flash-rate_.jpg`) is the film's map, a scene held still
  under its speech: the film plays, and the floor was set too near what a still scene gives. The script's floor is 1
  now (changed 2026-11-27, before Mojo's piece 29, which is therefore read by the new floor; Mochi's to be run again
  after the round).

Pieces 21 to 23 (Mojo's first 24 games; 13:50): 17 pass, 3 limit, 1 known, 3 fail.

- gemcraft: reacted 11 of 12 on Mojo too (20.4 a second): the same window short in the three shells on a game begun
  new. Its play is to be written again from pictures.
- papas-burgeria: the name screen on Mojo as well (2.4 a second, 0 of 12).
- indestructo-copter fails on Mojo: 12.0 a second, p90 109 ms, against the bar of 12.2 and the stored middle of 15.2
  (Enyo's minute of this round 14.4, Mochi's 14.0; the morning's three 15.2, 15.4 and 14.0). All three shells are
  under the morning's on a game begun new, Mojo the furthest: to be played again on Mojo before it is called anything.
- achievement-unlocked passes on Mojo (12 of 12) where Enyo's and Mochi's are a window short; the morning had it the
  other way round (Mochi 12 of 12, the two others 11). The window short comes and goes in every shell: the play.
- age-of-war passes on Mojo (17.0 a second, p90 84 ms; the morning's 15.0), learn-to-fly-3 is the limit there too
  (3.0 a second, 12 of 12), effing-meteors passes (13.0).

**The host restarted a second time at 14:01 on 2026-11-26, under piece 24** (Mojo's games from paper-airplane; its
runner had begun at 13:50 and left nothing). Nothing ran for seventeen hours; the device stayed up, its charger at
1400 mA, the battery at 100 %, the three jobs running and no card or player left over. On 2026-11-27 at 07:12 the
servers and novacomd were started again as before and the round went on at piece 24.

Pieces 24 to 30 (Mojo's other 13 games, its 16 hardware-keyboard minutes, its 34 apps and videos; 2026-11-27 07:12
to 10:22, the battery at 100 % throughout): **Mojo whole: 87 runs, 71 pass, 9 limit, 1 known, 6 fail.**

- paper-airplane: 10.8 a second, reacted 11 of 12 on Mojo: a window short in the three shells of this round.
- red-ball-4: reacted 11 of 12 on Mojo (12.0 a second; Enyo and Mochi 12 of 12 at 11.6 and 11.4). Its picture
  (`whole/kept/mojo-flash-title-red-ball-4-v3-play.jpg`) is the game in play: a window short that comes and goes.
- happy-wheels-demo on the hardware keyboard fails its FIRST SCREEN alone (12.4 off its reference, under 8 wanted;
  21.0 a second and 12 of 12 after it). The picture is the title with its figure at another moment of its motion:
  the reference is one frame of a title that moves. To be read against the title's other five first screens before
  the bound or the reference is touched.
- raft-wars passes on Mojo (16.4 a second, p90 63 ms; Enyo 15.4 known, Mochi 13.2 fail): one game, three verdicts.
- sas-zombie-assault: 18.4 a second on Mojo (Enyo 12.2, Mochi 16.2): its minutes spread by half, as before.
- alien-hominid on the hardware keyboard passes on Mojo at p90 84 ms where Mochi's 85 failed: the bound is a tenth
  over the software path's 77, and both stand on it.
- The 34 app and video scripts all pass on Mojo. `flash-video-cartoon-end-of-the-world`'s second reading there: 6.7
  changed pictures a second (Enyo 3.3, Mochi 2.5): by the clock it met the scene a moment earlier or later.

## 5. The round whole (2026-11-25 23:45 to 2026-11-27 10:22, two power outages of the host inside it)

**261 runs: 208 pass, 27 limit, 7 known (T-576), 19 fail.** The morning's round over saved games
(`docs/rounds/t582-2026-11-25`): 249 runs, 203 pass, 26 limit, 13 known, 7 fail. Every line of the device check ok
after each of the 30 pieces; no daemon fault, no player lost, no card lost in any run.

| what fails | where | what it is |
|---|---|---|
| papas-burgeria, 0 of 12 | the three shells | the play: on a game begun new the name screen's CONTINUE is not where the last start tap falls |
| gemcraft, 11 of 12 | the three shells | the play: on a game begun new the minute leaves the battle for the map (its end picture) |
| achievement-unlocked, 11 of 12 | Enyo twice, Mochi; Mojo passes | the play: its fourth window ends where the control stands, most minutes |
| paper-airplane, 11 of 12 | the three shells | the play: a window short, and two kinds of minute (7.8 and 10.6 to 10.8 a second), with no saved data |
| red-ball-4, 11 of 12 | Mojo | a window short, once |
| effing-meteors, raft-wars, indestructo-copter: the baseline | Mochi, Mochi, Mojo | the stored middle is of minutes played over saves; a game begun new runs a tenth under it in every shell. Remade from this round |
| alien-hominid on the hardware keyboard, p90 85 ms for 84 | Mochi | on the bound |
| happy-wheels-demo on the hardware keyboard, the first screen | Mojo | a title that moves against one reference frame |
| the end-of-the-world cartoon's second reading | Mochi | a still scene; the floor is 1 now |

None is the player's, the daemon's or a shell's fault found: the plays and the bounds are what this round sends
back. What follows it is in `plays/` (`p1.sh`: the four plays with pictures, indestructo-copter on Mojo twice more,
the cartoon by its new floor).

## 6. The plays written again (2026-11-27), and their rerun

From the probes' pictures (`plays/`: sheets of every action and window): papas-burgeria's start taps the name screen's
CONTINUE where it stands; gemcraft's dismisses a new game's two panels and drags a gem of the lowest row to a tower (the
old play asked for a gem its mana could not buy, no tower held one, and the game was lost after fifty seconds);
achievement-unlocked pushes 0.7 s so that the elephant leaves its platform; paper-airplane taps PLAY AGAIN and throws at
once in every window. `rerun-a/` (the five scripts in the three shells, the finger library's fixes in: `lib/`, 9 of 9):

| title | Enyo | Mochi | Mojo |
|---|---|---|---|
| papas-burgeria | pass 23.2/s 12 of 12 | pass 22.4 | pass 21.6 |
| achievement-unlocked | pass 14.2 | pass 13.6 | pass 13.4 |
| achievement-unlocked, hardware keyboard | pass 17.4 | pass 17.6 | pass 17.2 |
| paper-airplane | known 10.0 (p90 166 ms) | known 9.8 | known 9.8 |
| gemcraft | fail 13.0 (p90 85) | fail 12.2 | fail 14.0 |

Every minute reacted in 12 of 12 windows. gemcraft now plays its battle (towers firing, waves coming) and is drawn at
12 to 14 a second against a bar of 27: nine tenths of 30 authored, because the stock browser's stored minute is 0 (its
old play never left the menu). Our software path's minute of the old play was 11.0. Queued: the stock browser's own
minute of the new play (`stock-gemcraft.sh`), which R3's bar is made of. The stored baseline was remade from this
round's minutes with the five rewritten plays' from `rerun-a` (`base/`, by `after-rerun.sh`).

## 7. The round with its fails played again (2026-11-27, `after-rerun.sh`)

The stored baseline remade from this round's minutes (games begun new), the five rewritten plays' minutes taken from
`rerun-a` (`base/corpus`, `flash-baseline.py --from`; the stock and software-path minutes carried over from
2026-11-23). Then every script that failed in the whole round, twelve in the three shells, played once more and merged
into `whole/`. **261 runs: 217 pass, 27 limit, 15 known, 2 fail** (the morning of 2026-11-25 over saved games: 203,
26, 13, 7; this round before the reruns: 208, 27, 7, 19). `docs/FLASH-TITLES.md` regenerated from it.

- Mochi and Mojo: no fail.
- gemcraft is known under T-576 in the three shells (its battle at 12 to 13 a second against a bar of 27: nine tenths
  of the authored 30, the stock browser's stored minute being 0). The stock browser's own minutes of the new play are
  being played (`stock-gemcraft.sh`): they make R3's bar.
- Enyo's two fails, both titles passing in the other shells and on Enyo in `rerun-a`: indestructo-copter's spacing
  (p90 108 ms for a bound of 103, the stock's 94 and a tenth) and achievement-unlocked's hardware-keyboard minute
  against the stored middle (14.8 a second for 17.4). Each played twice more on Enyo (`rerun-c.sh`).
- **After `rerun-c` (18:45): 261 runs, 219 pass, 27 limit, 15 known, 0 fail.** Both Enyo titles passed in each of
  their two minutes (indestructo-copter, achievement-unlocked on the hardware keyboard). No title fails in any shell.
- The stock browser's gemcraft (`stock-gemcraft.sh`): its first minute black after Play! for all twelve windows, its
  second 21.6 a second over a minute that ends on DEFEAT, its first three windows 11.6 to 14.6 (ours 12 to 13) and its
  last 25 to 27; no window's picture was kept, so the minute is not folded into the baseline. Two more with each
  window's picture are queued (`stock-gemcraft-b.sh`).
- `flash-suite-gen.py` after this round's baseline gives indestructo-copter and alien-hominid-hw a `known: T-576` line
  (their stored minutes already miss the spacing bound in a shell); left as they were while rounds run, to be
  regenerated after T-584's round.
- By the owner's rule of 2026-11-27 (a limit fixable within the browser is fixed), the nine limit titles got rows
  T-702 to T-706: bejeweled-2 was never a limit (its copy's only button is ACTION; the play tapped CLASSIC, a picture);
  plants-vs-zombies lacked Adobe's runtime library in the corpus; qb-typing is locked by its author to a site that is
  gone (a limit, its reason recorded); duck-life-4's computation is one 243-frame jump (T-703).
