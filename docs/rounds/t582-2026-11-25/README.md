# T-582: the corpus in the suite (cavekit-flash.md R13), 2026-11-25

What was run on the device, in order, and what each said. Times are the host's (US Eastern).

| what | script, log | result |
|---|---|---|
| a keys game's two scripts through the runner (03:25) | `first.sh`, `first.log`, `keys/` | pass, the fixture up once |
| the smoke subset on Enyo | `first.sh`, `smoke/` | 8 of 8 in 710 s (R13 asks under 15 minutes) |
| three scripts after `Cache-Control: no-store` | `nostore/` | no title left in the shell's disk cache |
| **the whole corpus, three shells, one command** (03:52 to 18:34) | `whole.sh`, `whole.log`, `whole.out`, `whole/` | 249 runs, 14 h 41 min, **203 pass, 26 limit, 13 known, 7 fail**; the device as it began |
| the seven failures twice more (18:36 to 19:33) | `rerun.sh`, `rerun.log`, `rerun1/`, `rerun2/` | below |
| the four titles that were not scripts (20:00) | `cartoons.out`, `cartoons/` | 12 of 12 in the three shells, section 5 |
| the smoke subset with the cartoon, on Mochi (20:21) | `smoke2.out`, `smoke2/` | nine scripts in 868 s, 8 of 9, section 6 |

## 1. The whole round

`python3 -I -B tools/device/finger/finger-run.py --shells enyo,mochi,mojo --round DIR --clock --with internet --match
'flash-title-*,flash-app-*,flash-video-*'`: the 37 games as 53 scripts (a game played with keys has a second minute on
the emulated hardware keyboard), 11 app scripts, 19 video scripts, in each shell. Unattended; the battery read 100 %
before and 98 % after; every line of the runner's device check at the end is ok (one daemon a shell, no card, no
hook, no gate file, no pad, no pipe, no dump, `/tmp` at 2 %), and no corpus title was in a shell's cache.

| shell | pass | limit | known (T-576) | fail |
|---|---|---|---|---|
| Enyo | 68 | 9 | 5 | 1 |
| Mochi | 67 | 9 | 4 | 3 |
| Mojo | 68 | 8 | 4 | 3 |

The 90 app and video runs all pass. The generated table of every title is `docs/FLASH-TITLES.md`.

## 2. The seven failures, their frames read, and the reruns

| title, shell | the round | rerun 1 | rerun 2 | reading |
|---|---|---|---|---|
| achievement-unlocked, Enyo | reacted 11 of 12 | pass | reacted 11 of 12 | one window in which under half the pictures are new against the control (25 of 78); the rate as ever (12.4 to 13.8) |
| achievement-unlocked, Mojo | reacted 11 of 12 | pass | pass | the same |
| super-mario-flash, Mochi | reacted 11 of 12 | pass | reacted 11 of 12 | the same (26 of 63) |
| paper-airplane, Mochi | reacted 11 of 12 | reacted 11 of 12 | reacted 11 of 12, rate 5.0 | its minutes are two kinds: 9 to 11 a second and 5 to 6 (seven minutes: 9.4, 10.2, 10.4, 11.2, 5.0, 6.2, 9.6) |
| paper-airplane, Mojo | reacted 11 of 12 | rate 6.2 | reacted 11 of 12 | the same |
| fancy-pants-1, Mochi | reacted 0 of 12, 2.0/s | pass, 17.2/s | pass, 17.4/s | the round's minute sat on the start screen: the system keyboard's keys never reached the game, once in three minutes. Its hardware-keyboard minute passed |
| learn-to-fly-3, Mojo | the card closed | the same | the same | section 3 |

So: **one window of twelve short on "reacted" comes and goes** in three titles whose play can end up, for a window,
where the no-input control stood (a death and a restart). The rule is the kit's (half the pictures of every window);
the plays are what to change (the owner, 2026-11-22: an ended game's minute is a matter of scripting), T-583.

## 3. learn-to-fly-3: its limit is not what the title does

Its record says "SWF 28 (Flash 21): the movie area stays empty on the device's Flash 10.3, the same in the stock
browser (2026-11-13)". In this browser the title **draws and animates**: its title screen, the developer's splash, its
menu (14.8 pictures a second on Enyo), the story's intro (21.6 a second). The stock browser's stored minute does not
draw it (68 off the reference, 0.0 a second). The play in `flash-games.json` was written for an empty movie: its
taps at the bottom right corner, meant for SKIP, land on the menu's "Learn 2 Fly is now on mobile" link once the menu
is up, and the link opens `http://bit.ly/L2FMobile`:

- on Enyo and Mochi as a new card, which the round closes and goes on (twelve of them in a minute);
- on Mojo as **a new scene on the same card** (`handleCreatePage` pushes it: Mojo's way, a back gesture returns to the
  game), which the round reads as the card having left the game, closes, and reports as "the card closed". Not a
  crash and not a lost card: the round's own close. The stored round of 2026-11-23 had the same and counted it under
  the limit.

To do (T-583): a play that starts the game (START GAME, the splash's SKIP, NEW GAME, the intro's SKIP, then the
game's own screens: the menu's timing varies with the 17 MB load, so the play needs waits on screens, not seconds),
and its verdict from that minute; the limit's text goes. The round should also return from a Mojo scene by a back
gesture instead of closing.

## 4. The stored baseline: the middle of a title's minutes (the review's G-009)

Measured on the whole round: each shell's rate over the middle of the three shells' is 1.00, 1.00 and 1.01 at the
median title (the hardware-keyboard minutes: 1.00, 1.00, 1.00), so the shells do not differ; one title's three
minutes differ by 5 % at the median and by more than a tenth for 6 titles of 31 (2 of 14 on the hardware keyboard).
Against one stored minute as the bar, the 10 % rule fails 11 pairs of this round's good minutes; against the middle
of three, one title's (sas-zombie-assault: 15.2, 19.2, 21.4, a game of random enemies) beside the minute that really
failed.

`tools/host/flash-baseline.py --from ROUND/corpus --also RERUN/corpus ...` therefore stores, beside each shell's own
minute, `mid` and `mid-hw`: the median rate and p90 of the title's good minutes with the lowest rate and the highest
p90 among them (a minute is not good when it lost its card or player, or took the input in under half its windows
while another did). `flash/corpus.py` holds a run to nine tenths of the middle, or, where the stored minutes
themselves lie more than a tenth under their middle, to nine tenths of the lowest. The stock browser's and the
software path's minutes are carried over from the round of 2026-11-23, which a suite round does not play.

Against that round, the same minutes: the count of passes is the same, the content rates 9 % higher summed and 4 % at
the median title; the large rises are the same in the three shells (bloons-td-5 5.6 to 8.6, gemcraft 12.4 to 20,
paper-airplane 5.2 to 9.4), which a minute's own spread does not give. The stored baseline is now this round's.

## 5. The four titles that were not scripts

`flash-video-cartoon-badger-2`, `flash-video-cartoon-end-of-the-world`, `flash-video-cartoon-salad-fingers`,
`flash-video-bbb-512kb`: named so that the one command's globs take them. Two of the cartoons wait on a title frame
for a tap on their own START (stage 717,415 of 780x440; stage 150,325 of 550x400); the scripts read the title frame
silent, tap, and read the film. 12 of 12 in the three shells (`cartoons/`); the content rates read, and the floors
set at three quarters of the lowest:

| script | Enyo | Mochi | Mojo | floor |
|---|---|---|---|---|
| badger-2 (25 authored) | 19.0, 19.7 | 17.7, 19.0 | 19.8, 18.8 | 13 |
| end-of-the-world (25 authored), three and fifteen seconds in | 23.5, 6.5 | 23.7, 4.0 | 23.5, 7.5 | 17, 3 |
| salad-fingers (14 authored) | 13.8, 12.8 | 13.5, 13.2 | 13.7, 12.5 | 9 |
| bbb-512kb through Flowplayer | 20.2, 23.5 | 21.2, 23.5 | 20.2, 23.7 | 15 |

The End of the World's second moment is a scene that hardly moves under its speech: the pictures that change there
are the daemon's own pulls of a movie that asks for none (p90 190 ms), so its floor says only that the film goes on.

## 6. The smoke subset again, with the cartoon in it

`--smoke` on Mochi (`smoke2/`): the nine scripts in 868 s, 8 of 9. `flash-video-h264-240` failed its audio watch:
"25 readings over 27 s, not running: stopped at +0 s". By the step clock, `expect sound heard` took 7 s where it takes
2 and the wait for the clip's end returned 10 s after the end it reports: the watch, which reads every second until
the script asks for its verdict, read on past the end of a 20 s clip. Run twice more by itself, it passed (14 and 15
readings, all running). A stall of the device or of the USB link ("novacom: unexpected EOF from server" stands at the
end of that run's text, and once more that evening), after 33 hours up; not the player's. The check's weakness is
open: a watch should stop at the clip's own end, not at the script's next line.

## 7. Open after this task

- learn-to-fly-3's play and limit (section 3); the round's return from a Mojo scene.
- The plays of achievement-unlocked, super-mario-flash and paper-airplane (section 2).
- fancy-pants-1 on Mochi: the system keyboard's keys not reaching the game, once in three minutes; not seen again.
- The audio watch reading past a clip's end when a step stalls (section 6).
- The device was up 33 hours under novacom when this ended, past the 14 hours at which its USB driver panicked twice
  on 2026-11-21: no panic, two "unexpected EOF" lines in the evening.
