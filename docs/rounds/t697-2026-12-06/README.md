# T-697: YouTube at 480p with the hardware decoder (2026-12-06 on)

The 30 s clip measurements are in docs/rounds/t695-2026-12-05 (hw16-hw19). Here: YouTube itself.

## yt1, yt2: YouTube's watch page, the hardware decoder on and off (2026-12-07, 4:47 and 5:41 AM)

`tools/device/finger/yt-play-hw.sh` (yt-play.sh with `media.jihad-omx.enabled` set for the run): the lite technique,
rows capped at 480 (YouTube picked 640x360 every time), the play tapped at 25 s, 60 s measured, the page's probe 75 s
after its root.
- Software: 225 of 1449 dropped (15.5 %), 325 of 1155 (28 %); one run of yt1 gave no probe.
- Hardware: **one run of five played** (yt1 run 3: 2 of 709 dropped, 0.3 %, the video at 23 s when probed); the
  other four stayed at 0:00 with YouTube's spinner, then its poster (kept frames `yt2-<k>-hw1-a.png` 30 s into the play,
  `-b` at the end). The module logged decoders created and opened, one given back as "all of the video is decoded"
  (the state machine's Completed, which releases decoders: upstream's own rule) and another created that never said
  it opened. yt3 traces it (JIHAD_OMX_TRACE, the daemon log kept from the first decoder).

## yt3, yt4: why the hardware runs stayed at 0:00 (6:00 AM)

yt3 (the finger tool's own daemon, the tap on the video's rect, the module traced): **2 of 2 played**, 618 frames with
2 dropped and 1290 with 2 dropped (0.3 %, 0.15 %). yt4 (yt-play-hw.sh with the job daemon's log kept): one at 0:00,
one played (984, 2 dropped). The failing run's log: the player's `play()` came 23 s after the tap (allowed), the
decoder opened, the state machine reached its end at once ("give back: all of the video is decoded": Completed,
upstream's release), and the player called `play()` again at 35 s, **refused by the YouTube play gate** (30 s since
the last gesture). The playing runs met the same early end with the retry inside 30 s. The gate now lets an element a
gesture started play again for twice the window, until it has played 2 s of its media (`jihadWebCompat.js` YT_QUIET;
a host harness: the retry allowed, autonav after a real play, a preview with no gesture and a retry after 60 s refused).
Why the state machine ends before the first picture is still to be found (it happens with the hardware decoder in
every run read; software runs have no log).

## yt5: the gate's first retry rule did not hold (6:07 AM)

Deployed (the startup cache cleared by push-engine-update), then youtube-no-next and three hardware runs: one played
(738, 2 dropped), two stayed at 0:00 with the retry refused again (37-39 s since the tap). The rule counted "played
2 s" by currentTime, and an early end moves currentTime to the media's end: the start looked done. Now it counts the
pictures shown (the most the element ever showed: 60 = 2 s), and a refusal says whether the element had a start and
how many it showed (yt6). youtube-no-next: nothing played after the 19 s video's end (no `play()` allowed for 70 s,
its purpose kept), but the page's address moved to the next video: YouTube now navigates without playing (it did not
on 2026-11-08); the check of the address no longer says what the gate does.

## yt6: the early end was a pre-roll ad (7:04 AM)

The retry by pictures: run 1 played (the retry allowed, 507 frames, 2 dropped); run 3 was refused with "this element
started 13 s ago, 143 pictures shown". Its log: the decoder drained "the end of the stream ... 144 samples in, 144
pictures out", and YouTube's own stats request around it read `el=adunit`, `adformat=15_2_4`, another `video_id`,
`cmt=4.606`: **a 4.8 s pre-roll ad played and ended**, and the player's play() for the video itself came 35 s after
the tap. So the hardware decoder was right all along; the gate cut the chain ad-then-video. The gate now keys on the
page: an element a gesture started may play again for 60 s while the page's address is the one it had at that start
(autonav goes to the next video's address first; a feed preview never had a gesture's start). Host harness 9/0. yt7.

## yt7: the gate keyed on the page; YouTube plays with the hardware decoder (7:28 AM)

**Three hardware runs of three played**: 2 of 409, 2 of 877 and 2 of 392 dropped (0.2-0.5 %), the gate saying "the
player carrying on a start 13 s ago on the same page" where it refused before. Software (yt2): 15.5 % and 28 %.
youtube-no-next: nothing played after the 19 s video's end, the page paused and ended at 19 s **on its own address**
(the probe's location); the one failed check read the address from the daemon's "load done" line, whose query T-711's
R7 rule now hides: the script reads the page's location instead.

## yt8-yt10: why YouTube picks 360p (8:20 to 9:10 AM)

- yt8: YouTube keeps four localStorage keys here; its bandwidth estimate is about 600 KB/s (4.9 Mbit/s): plenty for
  480p, and no performance cap is stored.
- yt9: the inline player is offered `medium tiny auto` only (360p at most) and picks medium: its video box is 768x432
  at a pixel ratio of 1, and YouTube offers no level taller than the player's box. Not the device judged slow.
- yt10: in full screen (from a probe, the trusted-request pref off for the run) the player is the full-screen element but
  in portrait its box stays 768x432: still 360p. Frames there: 2 of 1098 and 9 of 1139 dropped (0.2 %, 0.8 %).
- yt11 turns the device to landscape (a 1024-wide screen: a 1024x576 box) in full screen, with a 3:33 video.

## yt11: landscape full screen offers 480p; YouTube still starts at 360p (9:25 AM)

Turned left and in full screen the box is 1024x576 and the levels are `large medium small tiny auto`, but the player
picks `medium` (640x360). Run 2's 60 s: 1528 frames, 1 dropped (0.07 %); run 1 stood paused at 2.2 s after the turn.
YouTube's starting quality is now written as 480 rows into its own preference (yt-player-quality) when none is kept,
a person's pick never written over (yt12).

## yt12: YouTube starts at 480p (9:38 AM)

With YouTube's quality preference written as 480 rows (none was kept), in landscape full screen the player picks
`large`, the video 854x480. 60 s windows: 0 of 1559 and 8 of 1523 dropped (0 %, 0.5 %); from the play's start 51 of
2952 and 51 of 2761 (1.7 %, 1.8 %: most at the turn and the change from 360p). youtube-no-next passes (its address read
from the page). In the portrait card the player stays at 360p: YouTube offers no level taller than its 432-row box.
R2's round (`tools/device/finger/suite/youtube-480.test`, three runs a shell, the daemon's CPU and memory by the new
`cpu-mark`/`cpu-say` verbs): yt13.

## yt13: R2's round, 480p in the three shells (10:05 to 10:41 AM)

youtube-480 (landscape, full screen, the hardware decoder, 60 s of the page's own count, the daemon's CPU and memory),
three runs a shell interleaved: every run at `large` 854x480. In the 60 s window: Enyo 0/1566, 0/1587, 0/1556; Mochi
0/1561, 0/1579, 9/1555; Mojo 27/1532 (1.8 %), 0/1538, 10/1528. The daemon 124-128 % of a core, its main thread 39-45 %,
271-370 MB resident, the load 5-6. From the play's start (the turn, the change from 360p): Mochi 298/2635 and
247/2979 (11 %, 8 %), the others 1-4 %. The screen's content rate not yet taken.

## yt14: seek and quality, the first frame, ten minutes (11:00 to 11:38 AM)

- youtube-seek-quality, three shells: the seek to 90 s plays on (past 90, frames grew); the change of quality made by
  the player's API (setPlaybackQualityRange) left the video paused: YouTube's play() after it was refused by the play
  gate ("82 s since the last gesture"). A person changes the quality in YouTube's menu by taps that arm the gate; the
  script now presses a left Shift (a gesture with no effect) before each change.
- youtube-first-frame (Enyo, from the tap): hardware twice, a 6 s pre-roll ad each time: its first picture at 9.6 and
  9.9 s, the video's own at 17.7 s, playing at 7.4 and 7.5 s; software once with no ad: the first picture at 5.7 s,
  playing at 5.5 s; the other software run showed no picture (looked into with more runs). Not yet comparable.
- youtube-10min (the 24/7 live stream at 480p, hardware): its first minute played (299 frames, 38 dropped), then
  YouTube's player said "Something went wrong. Refresh or try again later." and the video stood at 0x0 for the rest;
  the daemon held 124 % of a core (its main thread 72 %) and 256-272 MB throughout. yt15 runs the stream three
  minutes with the hardware decoder and in software, the daemon's log kept.

## yt15: the live stream fails in software too (12:35 PM)

Three minutes of the 24/7 live stream (rFZHOHl-L8A) with the hardware decoder: its first minute played (149 frames, 3
dropped), then YouTube's player said "Something went wrong. Refresh or try again later." and the video stood at 0x0.
In software it never started: the same message, no picture. So it is not the decoder: YouTube's live streams do not
play here (T-721, found). youtube-10min now plays Blender's Big Buck Bunny (aqz-KE-bpKQ, 10 min 34 s).

## yt16: seek and quality with Shift, the first frame, ten minutes on Big Buck Bunny (12:54 to 1:38 PM)

- youtube-seek-quality (Enyo, Mochi): the changes of quality with a Shift first now play on (medium 640x360 at 105 s,
  large 854x480 at 122 s, playing); "grew=false" only because a change of quality starts the page's frame count
  again: the check now also counts the video's time going on (committed 1fc93a48; Mojo not reached in this round).
- youtube-first-frame, two more pairs: hardware 9.4 and 11.4 s to the first picture (a 6 s pre-roll ad both times,
  the video's own at 17.4 and 31.8 s); software 32.2 and 6.3 s, no ad. Over yt14 and yt16: hardware 9.4 to 11.4 s,
  always with an ad; software 5.7 to 6.3 s, once 32.2 s, once none, never an ad. The hardware decoder's first picture
  is about 3 to 5 s later than software's (R2 "no longer than before": open, T-695).
- youtube-10min (Big Buck Bunny, aqz-KE-bpKQ, not live; hardware, 480p, full screen): its first minute played (1803
  frames, 41 dropped), then between 117 and 179 s YouTube's player said "Something went wrong. Refresh or try again
  later." and the video stood paused at 0x0 for the rest; the daemon held 125 % of a core (its main thread 71 %) and
  227-253 MB with nothing playing (its compositor drawing frame after frame). So the error of yt14/yt15 is not the
  live stream's alone (T-721 is wider). Both runs had jihad.compat.trace on (about 100 wrappers in the page); yt17
  rules the trace and the decoder in or out.

## yt17: Big Buck Bunny three ways (1:42 to 2:00 PM)

- plain (the hardware decoder, the compat trace OFF, no probes): playing at 0:59 (a loading ring), at three minutes
  "Something went wrong. Refresh or try again later.": not the trace.
- sw (software): never started (0 frames, paused, 0x0), the same message: not the decoder.
- hw (the hardware decoder, the trace on): its first minute played (1803 frames, 18 dropped), then the message.
The cause, read in t720's diag runs (docs/rounds/t720-2026-12-07/README.md): the player's {"errorCode":
"ump.spsrejectfailure"} after the pre-roll ads: YouTube's servers refuse the main video's stream (T-721).
