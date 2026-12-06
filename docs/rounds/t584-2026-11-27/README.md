# T-584: sound against picture, round 1 (2026-11-27, 18:45 to 19:53)

`round1.sh`: the two sync videos and the piano in the three shells (`sync/`), then twelve games' minutes with the
sink recorded (`probe/`, `game-round.py --sound`, Enyo). Engine 0136, the daemon of 15:05.

**The videos: 6 of 6 failed by the script, not the player.** With `?quiet=1` the page changes nothing until the clip
ends, and the scripts waited for `vmeta` and `video t=` before recording: both came with the end (29 s of a 30 s clip),
so the 20 s recorded were silence (peak 0). Fixed: the recording starts at the movie's box (28 s) and the codec is read
after it.

**The piano: 3 of 3 failed, and that is real.** Each key's note reached the sink's mix 680 to 730 ms after its picture
(the median 714.6 Enyo, 694.4 Mochi), the picture 54 ms after the tap; the first tap made no sound in each shell (3 of 6
notes paired). The games agree: impossible-quiz's 16 sounds paired with their taps at a median 810 ms. The monitor's
time is the mix's, so what is heard is later still.

**The cause: the player's own ALSA buffer.** libflashplayer.so opens ALSA by dlopen and asks for a 500 ms buffer and a
20 ms period (memory `jihad-flash-audio-path`, its PCM open at 0x2f71e0); through the pulse plugin that buffer is the
delay. The stock browser hosts the same player the same way. By the owner's rule of 2026-11-27 it is fixed here:
`render/goanna/JihadAlsaShim.c`, shipped as `libasound.so` in the daemon's library directory (the plugin child's
loader searches it first): DT_NEEDED the device's libasound.so.2, it defines only the buffer-sizing calls and the start
threshold, capped (120 ms by default; `JIHAD_FLASH_ALSA_MS`, or `/media/internal/.jihad-flash-alsa-ms` for a
measurement), and hands every call on. Not in the bundle yet: `ab.sh` measures it on Enyo first (the three sync
scripts without and with it, then four games with sound for dropouts and clicks) and takes it out again.

**The games' minutes with sound** (`probe.out`): no dropout in any of twelve; helicopter 18 clicks (to read); onsets in
eight. The sync games for R14's second criterion: impossible-quiz (16 paired) and a second to choose from desktop-tower-
defense (44 onsets, its pictures 1.2 s after a tap at the median: a tower placed, then built) or fancy-pants-1.

# The shim's A/B (`ab.sh`, 2026-11-27, 20:40 to 21:07, Enyo)

The shim was loaded: `[jihad-alsa] the player asked a buffer of frames 32768, given 5292 (cap 120 ms)`, five players.
The player asks 32768 frames (743 ms at 44.1 kHz), not the 500 ms the August notes had.

| reading | without (`abA`) | with, 120 ms (`abB`) |
|---|---|---|
| piano, a key's note after its picture | 632, 764 ms | **49, 74 ms** (bar: 125) |
| piano, the key's picture after the tap | 54-62 ms | 50-60 ms |
| spark video, sound before picture (median) | 62 ms | 66 ms (bar: 45) |
| H.264 video, sound before picture (median) | 233 ms | 240 ms |
| impossible-quiz, sound after picture (median, 16) | 810 ms (round 1) | 235 ms |
| dropouts in four games' minutes | - | 0, 0, 0, 0 |
| clicks | helicopter 18 (round 1) | helicopter 7, the rest 0 |

- **The piano is fixed by the shim.** Still only 2 of 6 events, for two reasons of the script and the player: the
  recording was 18 s while six keys take 32 (keys 4 to 6 unread; fixed: 35 s), and the first key sounds in no run
  (with or without the shim). `suite/piano-first.test` asks when the stream opens.
- **The videos are not the buffer's.** The player keeps the video in step with its sound whatever the buffer (the
  same offsets at 743 and 120 ms); the pictures come late by 62 to 66 ms (spark) and 233 to 240 ms (H.264), the H.264
  clip with no reordering (Constrained Baseline, `max_num_reorder_frames=0`, `max_dec_frame_buffering=3`). The early
  bar is judged without the sink's latency. Round 2 reads the stock browser's own offsets on the same clips
  (`video-round.py --sync`) to split the player's part from ours.
- **impossible-quiz's 235 ms** is 170 ms more than the piano's sound after a tap (109-124 ms): likely the game's own
  (its sound starts later than its picture, or the sample begins with silence). Not a sync game for R14 on that alone.
- The sink's latency was never read (`pcm_output read but not running`): it was read only before and after a
  recording, when the sink is idle. `fl_sound_record` reads it twice during the recording now.

Shipped: `make-device-bundle.sh` puts `libasound-jihad.so` in the bundle as `libasound.so`, and
`push-engine-update.sh` pushes it beside the daemon (both modes). `round2.sh` (queued after t679) pushes it to the
three shells and measures there.

**helicopter's clicks are the game's own (read 2026-11-27 21:40).** Each of the 18 (round 1) and 7 (the A/B) comes
exactly 36852 samples (836 ms) after a sound's onset, with the same few step sizes over and over (4877, 3376, 1903,
5215). The play holds the screen 700 ms (`flash-games.json`); the game plays its engine sound while held and stops
it at the release, and the player stops a sound where it stands, with no fade: a step in the wave. The interval is
the hold plus the input's own delays, the same with the 743 ms buffer and the 120 ms one. Round 2 reads the stock
browser's helicopter minute: the same player should click the same way.

**impossible-quiz's sounds, read from the SWF (21:45).** Its 70 DefineButtonSound tags put the sounds on the press
(sound 375, MP3 44.1 kHz, 33 buttons; 916 and 1461, MP3 11.025 kHz, 29): the down state's picture and the sound
start at the same event, so the game is a fair sync title. Decoded with ffmpeg, 916 and 1461 begin 147 ms in, 375
65 ms in; their SeekSamples (1661, 1633, 1633: 151, 148, 37 ms) cover that lead if the player skips them, as Ruffle
does after Flash. The piano's 24 sounds are MP3 at 22.05 kHz. Why the quiz's sound comes 170 ms later than the
piano's after the same kind of tap is open: the sample rate (a resampler's block), the lead silence (if the device's
player does not skip SeekSamples), or the game. To be told apart by a fixture SWF of the piano's kind with one sound
at each rate and a known zero lead.

## Round 2 (2026-11-27 22:42 to 23:39, `round2.sh`, read 23:45)

The shim reached the three shells (md5 4b6af90d… in each, the host's). Sound after its picture, ms (negative: the
sound first); R14's bar is 45 early, 125 late:

| shell | keys (10) median, min..max | piano (5-6) | spark video | H.264 video | impossible-quiz (16) |
|---|---|---|---|---|---|
| Enyo | 78, 19..109 | 90, 48..122 | -61, -68..-31 | -244, -317..-214 | 221 |
| Mochi | 63, 36..105 | 107, 75..132 | -64, -176..-38 | -255, -275..-221 | 214 |
| Mojo | 68, -149..278 | 105, 62..115 | -60, -230..-54 | -237, -267..-206 | 225 |

- **The keys answer the format question: no key is slower.** PCM and MP3, 44.1, 22.05 and 11.025 kHz all sound
  19-109 ms after their key (Enyo); the MP3 keys carry 1105 samples of decoder lead (100 ms at 11.025 kHz) and show
  none of it: the device's player skips SeekSamples. Neither the rate nor the codec is impossible-quiz's 220 ms.
- **The first press after the load is the slow one, in every shell:** its picture 148-317 ms after the tap (the rest
  40-60) and its sound 259-426 ms (the rest 90-150). Mojo's two outliers are a late first sound (278) and a late
  picture (297.5, the sound then reads 149 early). The piano's first note is never heard in any shell; its second,
  15 s later in the probe, came 190 ms after its tap. `suite/piano-first.test` waited for a line that is written only
  when a stream opens, and none opened after its mark: the stream was open already, or never reopened.
- **impossible-quiz is not a clean sync title.** Read from its SWF: 603 buttons, 70 with sounds, 62 of those on the
  press, and 33 of those draw no down state of their own (their down and over states are the up state). The picture
  paired with a tap is then whatever the press leads to, not a press state. The sound starts 200-340 ms after the tap
  while the picture changes 45-80 ms after it, in each shell alike. Its decoded sounds begin where their SeekSamples
  end (375 has 24 ms more). Open: the sound may wait for the frame that the press's script builds.
- **Videos:** the same as in round 1 and the A/B: the spark clip's sound 60 ms early, the H.264 clip's 240-255 ms early,
  in each shell.
- **Games with sound:** no clicks; dropouts 0, except one in Mojo's desktop-tower-defense minute. desktop-tower-defense
  makes no sound on a tap (0 paired), so it is no sync title.
- **The stock browser was silent:** peak 0 on both sync clips and both games, though its movie played (the spark clip:
  870 frames, 22 fps, 16 dropped). No stock offset was read. Its quiz picture came 589 ms after a tap (ours 53-57).
  The stock bench runs the stock browser under its own app id; webOS's audio policy opens a stream from a process it
  does not know at 0 % (T-614), and the stock bench may be one.

Next, `audio-probe.sh` (queued after the t679 re-run): `suite3/keys-idle.test` presses keys across quiet spells of
3 to 15 s in Enyo, with the sound server's streams read every 250 ms (`pa-log.sh`) and the daemon's audio lines kept;
then the same stream log over the stock bench's two sync clips.

## Round 3 (2026-11-28 09:37 to 09:57, `lead.sh`): the delay 60 ms off, H.264's sound led 220 ms

The shim of e9e3e446 (pushed by fills2.sh): snd_pcm_delay's answer 60 ms smaller, and while the player holds
/dev/msm_vidc_dec its sound passes through a 220 ms queue the player is not told of. Sound after picture, ms, each
event in order (negative: the sound first); R14's bar 45 early, 125 late, every event:

| shell | spark (median) | H.264 (median) | keys (median) | piano (median) |
|---|---|---|---|---|
| Enyo | **-94** 5 3 2 -4 8 7 1 **-267** -24 -4 (1) | 21 33 -3 47 64 29 36 1 (31) pass | **203** 98 77 52 53 57 **126** 63 21 69 (66) | 84 112 77 95 123 pass |
| Mochi | 26 27 -5 **-68** -6 -7 -2 -6 -1 4 -3 -20 **-59** (-5) | 51 57 62 -38 -19 48 20 4 -9 35 83 37 (36) pass | **-139** 101 64 83 20 93 80 52 71 52 (67) | **137** 101 72 114 |
| Mojo | -12 7 -5 **-167** **-47** -2 -7 2 4 -15 -19 (-7) | 97 43 **159** **-61** 29 94 54 29 10 -34 63 (43) | 110 59 42 62 66 64 52 55 55 59 pass | 67 104 99 43 100 pass |

- **The offsets are in.** The spark clip moved from 60 ms early to 1-7, the H.264 clip from 240-267 early to 31-43 late,
  both medians well inside the bar; the keys and the piano did not move (a game's sounds do not read the delay, and
  no decoder is open for them).
- **What fails now is single events.** (1) The keys' FIRST press after the load in every shell (203, -139, 110): the
  first press is the slow one (round 2: its picture 148-317 ms after the tap). (2) One spark event a run whose picture
  came 47-267 ms after the others' timing (Enyo's ninth, Mojo's fourth, Mochi's fourth and last): a frame shown late,
  the display's hiccup, not the sound's offset. (3) Mojo's H.264 spread (159 late, 61 early). (4) Mochi's piano 137.
- Next: the late single pictures read in the kept frames' timing (picture-wait in the avsync files), and the first
  press after a load.

## The late single pictures (2026-11-28, `beat.sh`, Enyo, every tick of 100 ms or more logged)

Round 3's outlier (Enyo spark event 9) came with the plugin lane's beat and a 237 ms tick. With JIHAD_TICK_LONG_MS=100:
the spark clip's offsets -229 -126 -8 -9 -5 6 -2 0 6 6 -14 -1 (the two late pictures are the first two events, while
the page settles); the long ticks are of two kinds: (1) the event pump, 100-280 ms with 100-215 ms of the main thread's
CPU, at the load (one of 1563 ms) and now and then after (the engine's own work: collections, the player's messages);
(2) the paint, 251 ms right after the lane's first beat (5 s in: "the time is up"), the whole page drawn again. The
player's frames come over IPC on the main thread, so either holds the movie's picture. Next (performance, main thread):
what the pump's long ticks are (a profile of the engine's collections at a movie's start), and the beat's whole-frame
paint off the movie's way (the lane kept open while the normal path draws). The medians stand in the bar.

## The app sounds' growth is the device's state (2026-11-28, `beat6.sh`, `beat7.sh`, Enyo)

| reading (sound after picture, ms) | 9:37 AM, 2 h up (`lead`) | 5:03 PM, 9 h up (`beat6`) | 7:47 PM, 2 min after a restart (`beat7`) |
|---|---|---|---|
| keys | 21-126 (median 66) | 104-168 (142) | 60-108 (86); the first key 269 |
| piano | - | 156-174 (165) | 55-99 (76) |
| H.264 clip | - | -61 to 62 (4) | -5 to 107 (37) |
| spark clip | - | -12 to 21 (0) | -22 to 4 (-1) |

The restart took the app sounds back, so the growth is a state of the device that builds with use, not a change of
ours. The keys failed only on the first key (269 ms against the 125 bar: the sink waking from idle). The sound server's
latency lines are not in the system log (64 of its lines before the restart, none on latency or underruns: its
default log level). The charger came back at 1400 mA after this restart (287 mA in). `beat8.sh` (queued after
suite7) reads the sink's configured latency and range and the player's stream's latencies live through the keys
script at ~4 h up, then restarts and reads them fresh.

## The sound server holds no growth; the first sound was the PCM's open (2026-11-29, `beat8.sh`, `first.sh`, `ahead.sh`)

**beat8** (12:05-12:53 AM, Enyo; `pa-lat.sh` read every stream and sink twice a second): at ~5 h up the keys read
23 -25 89 77 97 91 86 87 31 57 (median 86); the player's stream's buffer latency median 56.6 ms (p90 103), the sink's
26.9 ms. Restarted: 381 72 66 46 83 74 68 65 39 47 (median 68), buffer 59.9 ms, sink 26.1 ms. The sound server's
latencies are the same at 5 h and fresh: the 142 ms of beat6 (9 h up) was not reproduced and is not the server's.

**The first key.** Neither the sink waking (keys-idle, r3probe: keys after 3, 12 and 15 s of quiet came alike) nor the
device's age: in both beat8 halves the first key's SOUND came late (470 ms fresh, 228 at 5 h, against 90-150 for the
rest; at 5 h its picture was late as well, so the offset hid it). The stream log shows the player's stream appearing in
the sound server within a second of the first tap: the player opens its PCM at its first sound. **first.sh** (8:08 AM,
the shim timing each step once a stream): the player opens "flash" (playback, non-blocking) in **159-160 ms**; the
setup 6-10 ms, the first write 9-14 ms after the open, holding the player 2-3 ms. First keys 273 and 260 ms of sound.

**The PCM opened ahead** (shim built 8:20 AM, commit c9ac7089; `JIHAD_FLASH_ALSA_PREOPEN` or
`/media/internal/.jihad-flash-alsa-preopen`, default on): the shim opens "flash" the same way when the player loads it
and again after each close, and hands that handle to the player's open (another name or mode: the real open). The
open makes no stream (the pulse plugin makes it at the prepare), so nothing sounds or is zeroed by the policy early.
**ahead.sh** (Enyo): "flash opened ahead in 66 ms"; the player's open 0 ms, 9.6 s after the library loaded; first key
**121 ms** of sound (offset 29), the rest 96-166; run 2 likewise (opened ahead in 67 ms, the player's open 0 ms
9.3 s after the load; first key 144 ms of sound, offset 45; the rest 73-150). Both runs pass: the first key failed in
every run before. After the player's close the next one is opened ahead in 6 ms. Mochi and Mojo get the shim with the
T-686 closing sweep's push; their keys and the other sync titles are read after it.

## sync4: the four sync scripts, three shells, the PCM opened ahead (2026-11-29, 1:20-1:45 PM)

The reviewed shim (bb1f03d3: a handle older than 120 s not handed over, a new one only after the "flash" stream
closes, no overlap with a real open) and the daemon of 6f491f2e (the clock hold on cpu0 alone). Sound after picture,
ms, each event; R14's bar 45 early, 125 late:

| shell | keys | piano | spark | H.264 |
|---|---|---|---|---|
| Enyo | 91 31 63 42 43 71 55 54 56 64 pass | - 107 - 115 115 104 pass | -6 -7 0 5 **-64** 8 **-79** 0 0 -2 1 | 22 25 51 -13 62 18 36 73 **186 205 193** |
| Mochi | **-383** 94 87 112 59 56 80 57 37 79 | - 104 88 104 86 70 | **-152** -7 3 0 -4 **-78** -1 0 -7 -14 3 -2 | **-68** 49 89 **-102** -39 10 46 48 2 49 80 |
| Mojo | -40 47 54 55 73 66 73 88 24 51 pass | - 71 104 112 87 72 pass | -2 **-63** 1 2 1 4 4 2 -8 -7 -24 | 20 37 14 45 18 22 63 25 pass |

- **The first sound is in time in every shell:** the first key's sound 110 (Mochi), 111 (Mojo), 201 ms after its tap
  with its picture at 109 (Enyo, offset 91): the player's open 0 ms each time, the handle opened ahead 0.2-8.6 s
  before. Mochi's keys fail on the first key's PICTURE (493 ms after the tap; sound 110): round 2's "first press after
  a load is slow", now the first key's only fault.
- **The piano's first note** has no sound paired in any shell (picture 98, 413, 180 ms): round 1's "the first note
  never sounds", still open (the PCM is open; what the player does with its first note is to be read).
- **Single late pictures** in the clips (spark: two in Enyo and Mochi, one in Mojo; Mochi's H.264 two): the main
  thread's long ticks (the late single pictures section above). The medians stand inside the bar.
- **Enyo's H.264** went ~150 ms later from its ninth event and stayed (no dropout; the shim's lead begun at the stream's
  start and ended only at its drop: `sync4/enyo-daemon-after-h264.log`). Mochi and Mojo had no step. `h264x.sh` runs
  it twice in Enyo with the sound server's latencies read beside it.

## The H.264 clip and the PCM opened ahead (2026-11-29, `h264x.sh`, `h264ab.sh`, `h264v.sh`)

Enyo's H.264 clip with the handle handed over swung in five runs of five: sync4 (22..73 then 186-205), h264x
(-205..-1; -160..31; the sound server's latencies steady beside them: buffer median 70 ms, sink 24), h264ab's two on
(-128..99; -257 then a drift to 152). With the real open (h264ab's two off): 1..95 pass; one first-event -115. A
video's sound begun 160 ms sooner than the player's own open allows unsettles its pictures against the hardware
decoder. **The shim (cbec38da) makes the real open while the player's hardware decoder is open** (the handle opened
ahead kept for the next open). h264v (2:55-3:10 PM): Enyo H.264 38 71 **-100** 40 **-74** 47 57 21 85; -39 109 -41 -9
-17 36 21 -27 8 pass; 52 53 -7 54 -21 60 51 49 pass; Mochi 24 **-102** 22 45 67 27 42 **128** 16 -30 **-48** 76 104;
Mojo 69 15 35 73 30 30 22 122 36 40 98 96 pass: no step or drift; what fails is single events (late pictures, the main
thread's long ticks). The real open took 7-25 ms now (the sound server warm), not 160. Enyo's keys on the fast path:
-20 94 87 34 25 37 61 85 104 78 pass (the handle opened ahead 9.6 s before).

## The piano's first note: what its SWF says (2026-11-30, read on the host)

`virtual-piano.swf` (SWF 5, AVM1, 12 fps): 24 sounds, every one MP3 at 22.05 kHz mono with 1669 SeekSamples, 1.1 to
4.0 s long; 18 keys are buttons whose sound is a `DefineButtonSound` on **OverUpToOverDown** only (the press of a
pointer already over the button). The control SWF (`jihad-sync-keys.swf`) sounds its keys by the same tag and
transition, and its first key IS heard (110 ms): so a first press does reach the player as a press over the button.
What differs: the control's first key is PCM at 44.1 kHz, the piano's first note MP3 at 22.05 kHz. To test on the
device: the control's keys with an MP3 key pressed first (does the session's first sound, when it is MP3, go
unheard?), and the piano's same key twice. The piano's second note is the same format as its first and sounds
160-170 ms after its tap.

## 2026-11-30: the piano's first note, the late single pictures, Mochi's first picture (`probe6`, `probe7`, `late`, `firstpic`)

**The piano's first note is a press from nowhere.** `probe6` (Enyo): the control movie's MP3 key pressed first sounds
(389 and 235 ms after its tap, the later ones 100-133), so it is not the first sound's format; the piano's same key
pressed twice is silent, then sounds. `probe7`, with the sound shim's trace (`JihadAlsaShim.c` THE TRACE: what the
player writes each half second): the piano's stream runs from its load, and after the first press the player's own
samples are silence (loudest 0), after the second 7372, after a third on another key 12626: the player made no sound
for the first press. And the movie's title tapped first, then two keys: both keys sound. The player's events for a
tap are a pen down and a pen up with no move before them (`palm event 0x1`, `0x2`; never `0x4`): the first press of a
movie reaches a button as a press with no pointer over it, and a button's sound is on "over to down" alone. Four
fixes tried, none kept, each in the three shells or Enyo (2026-11-30 and 12-01):

| probe | what the player was given before its first press | first press |
|---|---|---|
| `probe8` | a move with no button at its point, the same instant (the daemon) | drawn, silent |
| `probe11` | no "gained focus" at its element's focus (the engine; Palm's host sends none) | drawn, silent; and a movie in Mochi stood at 5 frames a second after a pinch (it had lost its focus and nothing gave it back): reverted |
| `probe12` | a move a second and a quarter before (on the key, on the stage's corner, outside the movie) | drawn, silent |
| `probe13` | a pen up at its point, the first pen down of the instance (the engine) | drawn, silent |

In every run the first press is a picture with no sound and the second press of the same key sounds 136-166 ms after
its tap. `probe14`: not the sound shim either (the delay offset off, the buffer cap off, the stream opened ahead off,
all three off: the first press silent each time; with the cap off the later presses sounded 779-797 ms after their
taps, the player's own buffer).

**Closed: the first press is the movie's own activation.** The stock browser (`stock-piano.sh`: the system's own
BrowserServer, adapter and player under a test id) shows the movie dimmed with **"CLICK THE SCREEN TO ACTIVATE
KEYPAD"** over its keys, and so do our shells before the first press (`r2probe/kept/enyo-piano-first-14-wait-line_.jpg`):
the movie takes its first click to activate its keypad, by its own design, and plays no note for it. Not a defect of
the browser's; the sync scripts already pair no sound with the piano's first press. (The stock run itself rendered
landscape and its taps missed the keys, so its sound says nothing.) The four experiments above are reverted.

**The late single pictures are the lane's closes** (`late.sh`, Enyo, the two clips as shipped and with the beat put
off, twice over; every long tick and every close and open of the lane stamped with the wall clock, paired with the
events outside the bar by `late-read.py`):

| clip | as shipped | the beat put off (`JIHAD_PLUGIN_LANE_BEAT_MS=600000`) |
|---|---|---|
| Spark | 23 -2 2 -1 **-93** 1 4 -32 1 6 1 -4 (13 closes); 24 -3 4 -1 -1 5 1 3 -6 -3 1 6 (14 closes, pass) | 29 -11 3 -3 -3 2 2 5 2 -24 1 7 (3 closes, pass); 30 -8 7 -10 -4 7 -2 -6 7 -5 -4 0 (3 closes, pass) |
| H.264 | **-79** 11 87 **164** 52 105 78 54 52 32 42 39 (8 closes); -10 -20 97 **-123** 26 52 62 48 30 **-61** 35 (16 closes) | **-68** 8 88 40 -1 47 28 41 -29 40 43 (2 closes); 8 -36 50 70 43 45 6 44 37 52 (3 closes, pass) |

The -93 came 237 ms after a close for "the time is up" and 139 ms after the lane opened again; the -123, 522 ms after
a close for "the page changed (a composite asked)", the lane shut for 510 ms. Through one clip the lane's life was:
a beat at 5 s; opened again 140 ms on; shut 226 to 459 ms later by "a composite asked" (the whole frame's own
aftermath, later than the 100 ms in which such a request is taken for the plugin's own); a look 800 ms on; another
beat; and so round: thirteen closes in 28 s on a page that never changed, each 80 to 530 ms of pictures by the
compositor's slower way. H.264's first event (-68, -79) is the video's start (the main thread standing runnable 100
to 229 ms with 12 to 26 ms of work), with the beat or without; its +164 had no line of the daemon's near it.
The collections the engine logged (9 to 13 a run) fell on no event outside the bar.

**Mochi's first picture is the same close** (`firstpic.sh`, the control movie's first three keys): Mochi 265, 388 and
394 ms from the tap to the picture (the later keys 41-61), Enyo 166, Mojo 154. In each the lane shut 60 to 70 ms after
the tap for "a composite asked", and the frame that followed composed and read back the whole 1228 rows in 150 ms
(compose 62, read 65, swizzle 20) to find rows 181..481 x 40..640 changed: the movie's own rect and nothing else.

**What is done about it.** (1) The lane's blind time is 500 ms after its own beat
(`JIHAD_PLUGIN_LANE_BEAT_BLIND_MS`), which lets the beat double as it was meant to: `probe8`, the clips as shipped,
Spark twice and H.264 once, all pass; the lane's closes 6 to 7 a clip where they were 13 to 22. (2) The daemon knows
WHERE the page painted: `jihadPageCommands.js` listens for the engine's `MozAfterPaint` on the window's root (chrome
listeners only; this embedding's docshell has no chrome event handler of its own, the first try found none) and the
lane asks it, a string answered in place as Find's step is. A composite asked with nothing painted, or for the
plugin's own rect alone with nothing over it, keeps the lane; what is painted outside it shuts it. The rects are
asked for again every 60 ms for 600 ms after such a composite (the engine tells of a paint after composing it).
`probe10` and `probe11`: the first key's picture 81 to 130 ms after its tap in the three shells (Mochi's had taken 265
to 394; one Mochi run 240 when a beat fell on the tap). `JIHAD_PAINT_RECTS=0` is the lane as it was. Whether it
costs the H.264 clip anything is `probe13`'s A/B (H.264 failed on single events in the three shells with it on in
`probe11`, as it has with it off on other days).

**A CPU group of its own for the main thread is no lever** (`group.sh`, Enyo, the two clips, twice over; the thread
moved while a lane is open by `JIHAD_LANE_CGROUP`, into `/dev/cpuacct/UX/JIHAD` made for the round at 1000, 2500 and
5000 shares, and into the system's UX/APP; the group removed after):

| group | Spark (events outside the bar) | H.264 |
|---|---|---|
| REST/DAEMONS (shipped) | -62, -46; -92 (22 and 9 closes of the lane) | pass; pass |
| UX/JIHAD 1000 | pass; -181 | 152 246 244; every event 226 to 274 late |
| UX/JIHAD 2500 | pass; pass | 134; five events only |
| UX/JIHAD 5000 | pass; -122 | pass (nine events); seven events only |
| UX/APP | -58; pass | 156 108 136; pass |

The long ticks stay (3.1 to 4.6 s of them a run in every group against 3.7 to 6.2 shipped), the Spark clip's late
pictures come in every group, and the H.264 clip's sound falls behind its pictures or its events go missing when the
thread leaves the daemon's group. The default stands; the late pictures are the lane's closes, above.

**The review of the paint rects (2026-12-01, Codex through the inspector; one review): nine findings, each fixed.** The
one that mattered: a composite asked with no main-thread paint behind it (an HTML5 video's frame, an animation the
compositor runs on an element with its own layer) gives no `MozAfterPaint`, and the lane took "nothing painted" for
"nothing changed": such a page beside a movie would have stood still on the card. Now a composite asked is looked into
for 200 ms (the engine tells of a paint by its 100 ms fallback timer while this daemon pulls no composite) and shuts
the lane unless a paint of the movie's own rect explains it. The others: a look after the blind time too (a paint told
just after it); the long blind time only within a second of a beat's close; the component's answer marked "P" (a
missing component hands the question back, which read as an answer); a frame's own paint events left out (the top
window's already holds their damage), which made every answer "outside" on a page with an iframe; the listener taken
off on a page with no movie; at most one asking every 40 ms; the counter of keeps counts explained keeps only; the tick
wakes the lane for its look. New script `flash-lane-beside`: a movie beside a box the compositor animates and one
script repaints; both must change on the card (`probe15`).

## 2026-12-01, early: the sound buffer's cap, the beat as a backstop, the stream opened ahead

**The cap at 80 ms** (`probe16`, Enyo, twice; then `cap80v`, the three shells): at 120 ms (the default since 11-27)
the piano's sound came 129-138 ms after its picture and failed both runs; at 80 it passed both (offsets 58-114), the
keys both, and at 60 nothing more. In the three shells at 80: the two sync apps 6 of 6, H.264 2 of 3, and no dropout
or click in any sound script (the tone read, the MP3 player, the long sound and a video, the drums, a card behind).
80 is the shim's default now.

**The beat a backstop** (`probe17`): with the paint rects on, the lane learns of each change of the page's itself, so
its beat (a whole frame by the compositor's way every 5 s, each a picture or two late: `h264y`, one 218 ms late 196 ms
after a beat) now first comes at 30 s and takes no look after a change. 33 of 33 lane and page scripts in the three
shells (nothing stale); H.264 2 of 3. Spark's late pictures left (123-174 ms) each sit on a long tick of the main
thread: 126-173 ms of wall time on 1-25 ms of its own CPU, the thread waiting for a core while the player decodes.

**H.264's step** (`h264y`, four runs with the shim's trace and the sound server's latencies): not seen in these four;
the shim's lead began at the stream's start each time and the sound server's latencies stayed steady (buffer median
66-71 ms, sink 24-26). Its failures there were single late pictures.

**The stream opened ahead outlived its movie** (`cap80v`, `probe18`): `flash-sound-close` failed in the three shells
("open running, wanted closed" after a navigation away and after the card's close); it passed with the open ahead
switched off (2 of 2). The shim opened the player's stream ahead again at each close, and that open makes a stream in
the sound server (the shim's note said it did not). Now the engine's plugin child tells the shim how many movies its
process holds (`jihad_alsa_movies`); at none the shim closes its handle and opens no other (`probe19`).

## 2026-12-01, morning: the late single pictures are core 1's hot-plug (`probe20` to `probe23`)

**Where a late picture is held** (`probe20`, `JIHAD_FRAME_GAP_MS`: each stage of a movie's frame logs its gaps with the
wall clock, the player's show in the plugin child, the daemon's receipt, the lane's publish): before a late Spark
picture the PLAYER showed no frame for 165 ms, the daemon received it 1 ms after it was shown, and its own publish then
lagged some 90 ms more on a long tick. Both sides starved at once.

**Who starved them** (`probe21`, `cpuwatch.c`: each change of core 1's being on line and of core 0's clock, with the
wall clock): core 1 went off line and on again 20 to 37 times in each clip's 90 s, and each late picture of the failing
Spark run came 67-215 ms after core 1 came back, having gone off 400-590 ms before it. The rule is `powerd`'s ("MPD",
`/var/preferences/com.palm.power/powerd.conf` `[mpdecision]`: core 1 up when the run queue's average is over 2.7 for
180 ms, down when under 2.1 for 270 ms); during a movie the queue hovers near 2. On this kernel a hot-plug stops every
core for a moment, and while core 1 is off the player and the daemon share core 0.

**With the rule off and core 1 on line** (`probe22`, for the round only: `palm://com.palm.power/com/palm/power/
mpdecision {"enable":false}`, then `true` again, powerd's default): the Spark clip 4 of 4 with no late picture at all
(the largest offset 25 ms), core 1 never off line; H.264 1 of 2 (a late sound, not a late picture).

**So the daemon holds core 1 while a movie draws** (`JihadLunaService.cpp` `LunaServiceCoreHold`): the player's frames
moved in the last 3 s on one of its pages and the screen not off: the rule asked off and core 1 brought on line (its
online file, written only where it reads 0, as for a gesture, T-516); asked on again 3 s after the last frame or with
the screen off; asked again every 10 s while held (another shell's daemon may release it). The daemon asks it on at
its start and the job's post-stop does too (a daemon that died holding it). `JIHAD_CORE_HOLD=0`: never held.

`probe23`: core 1 went on flapping under the hold. powerd answered the daemon's own Luna call `{"returnValue":true}`
and left its rule as it was; the same request from a root `luna-send` holds it, and powerd honours the value (not a
toggle: `probe24`'s calls, two of each, each followed by bursts of load). And with the rule off, core 1 stays where it
was, often off. So the daemon asks through the system's own `luna-send` (spawned with an environment of its own: the
daemon's library path would load our libraries into it) and, while holding, looks at core 1 twice a second and brings
it on line where it reads 0. `probe25`: the clips 9 of 9 in the three shells (Spark 7, H.264 2; the largest Spark
offset 47 ms, at a clip's first event), core 1 off line 0 times inside each movie's span (10 in 20 s before: probe21),
the lane's, the sound's and the sync scripts 23 of 24 (Mochi's piano: a single late picture), and after the round,
with no movie, core 1 flapping again by powerd's rule.

## 2026-12-01, afternoon: Codex on the core rule; the touch trigger (`probe27` to `probe29`)

The owner asked that the core rule be settled with Codex, not with him. Codex (`codex-core/answer.md`): keep the
policy (held while a movie draws 8 frames a second or more on a card in front, the screen on; 3 s after), and harden
the rule's restoration: the record written before the rule is asked off and removed only after it is asked on
successfully, the record a lease (renewed every 30 s, a 90 s old one a dead holder's), the kernel's thermal guard never
fought. Done (088a3833); `probe27`: a still movie takes no hold and a closed card lets go in the three shells, core 1
off line 0 times inside a movie, no record left after a run. Codex's battery A/B (ten minutes unplugged, with and
without the hold) cannot be run on this bench: the device is reached only over its USB cable, which charges it.

Apps that stand still between taps never reach 8 frames a second, and a tap's picture came late now and then (185,
380 ms) under core 1's flapping. Codex again (`codex-core/answer2.md`): a pen down on a movie holds core 1 for 5 s
after the last touch, touch OR playback one hold; core 1 brought on line at the acquisition at once (not at the next
half-second look); that first write not counted toward the thermal guard; a release in flight let finish before a new
hold (two luna-sends reach powerd in no fixed order). `probe28` (some 150 taps in the three shells; its first pass lost
to the host's test servers not answering: "The server took too long to answer"): about 1 tap in 25 late. `probe29`
(the keys with each stage's gaps and core 1 watched, twice in each shell): 59 of 60 taps in time; the one late was a
run's FIRST tap (Mochi, 312 ms), core 1 taken off line 5 ms before its picture: the hold is asked at the pen down but
reaches powerd after powerd's own rule acted. The first tap after a quiet spell is the case the touch hold cannot
cover (its ask is asynchronous); every later tap was held.

## 2026-12-01, evening: a run's first tap (`probe30` to `probe33`)

Every run's first tap is slow in every shell (picture 90-170 ms; Mochi 210-363 ms at times) and every later one
45-60 ms. Not the CPU: core 1 on line and cpu0 at 1188 MHz at every first tap (`probe29` laid against cpuwatch). The
daemon's log at a first press (`probe29`, `probe31`, JIHAD_TICK_LONG_MS=30):

- the element's focus sends the player npPalmGainFocusEvent (the one synchronous call left on a press; the pen events
  go without waiting, JihadPenEvent): "long input: kind 0 took 20-41 ms (cpu 16-17)";
- the next pumps: "the events 43-65 ms (cpu 4-5)" and "kind 1 took 38-66 ms (cpu 8-15)": this thread waits 40-60 ms
  with little CPU of its own;
- meanwhile the player showed its frame (+82 ms) and the daemon took it in only at +264 ms (`probe29` Mochi, the frame
  gap instrument): the frame waited on the daemon's main thread;
- the lane then closed, "a composite nothing painted explains": the engine's paint-rect answer came after the look
  (`probe31` Mojo: the answer 200 ms after the close).

`probe30`: the lane's look lengthened by this thread's stalls in it (pumps and paints past 20 ms, up to a second):
first taps unchanged (Mochi 210-363, Enyo 94-138, Mojo 137-166); the lane's scripts pass. Kept out of the commits until
the wait is named. `probe32`: the engine's IPC message log (MOZ_IPC_MESSAGE_LOG) is compiled into DEBUG builds only;
nothing printed. `probe33`: the engine's own count of waits (JihadIpcWait, ipc/glue/MessageChannel.cpp) is in globals
this build hides from the dynamic table ("not found"); engine patch 0142 exports it as a function, jihad_ipc_waits.

`probe34` (engine 0142 exports the count as jihad_ipc_waits; the daemon's long-pump line prints it): the first press's
pumps made 2 waits, 3 ms. Not the player. The thread was PUT OFF (30-50 involuntary switches in a tick, 0-5 voluntary).
`probe35` (procwatch.c, each process's ticks every 80 ms): no two cores full at a first tap (some 12 of 16 ticks an 80
ms); the card's process (WebAppMgr) 11 ticks in one 80 ms at Mojo's first tap. Found on the way: our own harness reads
the whole daemon log with `wc -c <` before every tap (fingerlib fl_mark/fl_since), some 450 ms of a core each time at
nice -1, above the browser's nice 5; done 40-90 ms before each tap, so not this, but a load on every measurement.

`probe36`, `probe37` (pcwatch.c: the daemon's main thread's state and user PC every 2 ms from /proc; pcread.py names them
against the unstripped libxul): the first tap's window holds 78-122 running samples, later taps 48-69; the first's own:
a GC's unmarking (js::gc::ChunkBitmap::unmark, Arena::unmarkAll, marking), zlib's inflate, the JIT, first restyles and
display lists. `probe38` (MOZ_GCTIMER, MOZ_LOG for the loader and the jar): no module is loaded at a first press; a
page's first GC (CC_WAITING, then INTER_SLICE_GC slices of 40 ms every 100 ms: the engine's budget when nothing has
painted for 100 ms, which in this off-screen daemon is always) runs some 20 s after the load, the time of a test's
first tap. `probe39` (engine 0143: that budget a pref, 10 ms): the slices at 10 ms, the first taps unchanged (Enyo
119-145, Mochi 115-375, Mojo 162-185). Dropped.

Every first tap shut the lane, "a composite nothing painted explains" (probe31 to probe38). `probe40`/`probe41` (a
composite within 600 ms of a pen down on the movie looked into for a second): the lane stays open a second, the engine
never tells of that paint until a real composite, and the first picture is as late: the close was not the cause.
Dropped, with probe30's change.

`probe42` (legs.py; JIHAD_FRAME_GAP_MS=1 stamps every stage of every frame and each pen down on the movie): a tap's
picture in its legs, the first tap against the later ones:

| leg | first tap | later taps |
|---|---|---|
| the card's, in: the tap to the daemon's pen down | 15-26 ms | 9-26 ms |
| the player's: the pen down to its next frame shown | 36-81 ms | 0-18 ms |
| the receipt: that frame to the daemon's main thread taking it | 33-141 ms | 0-21 ms |
| the lane: the receipt to the lane's publish | 10-25 ms | 1-5 ms |
| the card's, out: the publish to the screen | 11-46 ms | 22-60 ms |

So a first tap is the player's own first press (Flash's work, in its process) and the daemon's main thread's one-time
work over that press, which the player's frame waits behind.

`probe43`: the engine and daemon back without the dropped changes (0143's GC pref, the look's), the instruments kept:
the lane's, the sound's and the sync scripts 18 of 21 (the three: first taps).

## 2026-12-01, night: the lane's frames off the main thread (`probe44` to `probe46`)

A design read (an Opus subagent; Codex was out of credit until 12:14 AM): the link thread notes each JihadShow as it
arrives, and the daemon's express thread publishes the newest noted frame while the main thread is away; every answer
to the player stays on the main thread. Engine (patch 0143): MessageChannel's gJihadLinkHook; in PluginInstanceParent
the notes (every JihadShow, its instance and surface), a surface table (the SharedMemory held), the main thread's
pairing (the first note of its instance, its surface checked), a frame on the card answered at once and an older one
never shown; jihad_plugin_offmain_arm/_copy/_stats. Daemon: BrowserPageGoanna::laneOffMainStep on the express thread
(no engine call; the lane's last word from the main thread), JIHAD_PLUGIN_LANE_OFFMAIN_MS (15 by default, 0 off).

`probe44` (on with the switch): the keys in the three shells pass; frames went off the main thread 3 to 32 times a run;
the main thread's receipt of Enyo's first tap's frame came 777 ms after the show, the picture at 127 ms. `probe45`
(on by default): the lane's, sound's and sync scripts 22 of 24, the clips 5 of 6. A review (ck:inspector, Opus): F-1
a lane close could put an older (perhaps torn) frame on the card and an answer could go out of order; F-2 async IPDL
messages carry no seqno (the pairing was first in, first out, and "unpaired 0" proved nothing); F-3 an actor's Id() is 1
in its destructor (the clear never ran); F-4 no publish with the screen off; F-5 the counters; F-7 includes. All fixed
(F-6, the link thread waiting out a copy of 1-2 ms under the lock, left). `probe46` (the fixed build): 21 of 24 (the
three: first presses), the clips 6 of 6, the sync scripts 5 of 6; off the main thread every run, unpaired 0 or 1.

What it does not do: a first tap's picture is still 78-177 ms (the keys) and Mochi's piano's first press 451-511 ms.
The main thread's wait was one leg; the card's legs and the player's own first press remain.

## 2026-12-01, late night: the piano's first press; core 1's write (`probe47` to `probe50`)

`probe47` (the piano stamped): the first press's legs: the card's in 18-134 ms, the player's 59-228 (later presses
2-35), and in Mochi a pen up that held the main thread 231 ms on 7 ms of CPU. The main thread's long ticks just after
every first press, in every shell (and back to probe31): "core 1 brought on line", then a tick of 106-273 ms with the
thread in the kernel's hot-plug (synchronize_sched, kthread_create): the core hold's write of cpu1/online, from the main
thread. `probe48` (the write on a thread of its own, jihadCoreUpAsync; the gesture path's too, from the card's reader
thread): no main-thread tick in the hot-plug; the gesture scripts 12 of 12; the sync scripts: Enyo and Mojo pass, Mochi
the keys and the piano fail on their first taps (the piano's activation picture 273 ms, at most 250; the keys' first
sound 119 ms before its picture). Committed (42148727).

`probe49` (pcwatch on the card's process, WebAppMgr, at Mochi's first press; the device's libraries named by their
nearest exported symbol): the card's main thread asleep in 141 of 167 samples: the card is not busy. `probe50`
(cpuwatch, Mochi): core 1 on line at every first tap (the system's compositor runs there when it is): not that either.
The legs tool's "card out" at a first press takes the player's next frame, which need not be the reaction: the
player's own first press is the long leg (the piano's is the movie's activation, the stock browser's too).

**Where a first tap stands** (late night 2026-12-01): Enyo and Mojo within the bars in probe48; Mochi's first tap
107-481 ms with the card asleep and both cores up. Not explained yet: Mochi's first press against the others' (the same
daemon, player and adapter). Tried and dropped: the lane's look lengthened (by stalls, after a touch), 10 ms GC slices,
the daemon's thread in UX/APP (T-576). Kept: the lane's frames off the main thread (0143), the core-1 write off the
main thread, the instruments (0142's waits, the pen-down stamp, pcwatch, procwatch, legs.py).

## 2026-12-02, small hours: the reaction frame; the harness (`probe51` to `probe53`)

`probe51` (fingerlib's marks and waits read a file's size from its listing, `fl_fsize`, not by `wc -c <` through it:
some 450 ms of a core at nice -1 before every tap): the mark-heavy scripts 12 of 12, the lane's and sound's pass.

Codex (`codex-core/prompt4.txt`, `answer4.txt` in the scratchpad's record): nothing in Mochi's card holds a received
frame (the adapter's msgPainted asks the repaint at once; no JS gate); legs.py paired the NEXT frame, not the reaction.
`probe52` (each lane publish signed by a 16 x 16 sample of its picture; legs.py takes the first publish whose picture
changed after the pen down): Mochi's first tap's card-out leg 31-50 ms (later taps 23-27): the card is not it. The
legs that grow at a first tap: the player's own (34-157 ms) and, once, the frame's wait for the main thread (57 ms)
behind the off-main step's own bar: it refused while a look or the blind time ran, and a first tap's focus repaint
starts a look. `probe53` (that bar dropped: the main thread publishes through both): first taps' frames go off the
main thread (3-61 ms to the card); Mochi's first taps 112-216 ms, Enyo 92, Mojo 197; the lane's scripts pass.

**Left at a first tap:** the excess is in every leg at once (the card's in 19-41 ms against 12, the player's 30-157
against 10, the card's out 33-104 against 24): every process's first touch on two cores at the same moment. A first
tap focuses the movie's element (the DOM's focus, the player's gain-focus call, a restyle, the repaint and its look);
focusing it before the first tap would take that out of the tap, but it hands the movie the keys before a person
touched it (cavekit-flash.md R5: with the movie engaged the card acts on no key; GoannaRenderPage::FocusedIsPlugin):
not done without a decision.

## 2026-12-02, small hours: the clips again; H.264's residue (`probe54` to `probe56`)

`probe54` (the video sync scripts twice in the three shells on today's build): Spark 6 of 6, no event outside the bar;
H.264 2 of 6 (single pictures 52-148 ms late, once the sound 206 ms late). `probe55` (H.264 with every stage stamped,
vlegs.py): 4 of 5; at the misses our pipeline was on time (the publish 4-5 ms after the player's show, the card 24-30
ms): one picture followed a 93 ms gap between the player's own shows; the other was the clip's first event (the sound
149 ms late: the stream's start). `probe56` (pcwatch on the player's main thread, pcwait-player.sh, gapstate.py): in
the player's long gaps its main thread is mostly asleep in libpthread or running in libflashplayer, not waiting for a
core; Enyo's miss (-59) came with the player's cadence normal (31, 43, 28 ms): the picture left the player late
against its own sound.

Both of T-584's residues now sit in the player: its own first press (and every process's first touch at once) and its
own audio-to-picture jitter with the hardware decoder. Asked Codex whether either is within Jihad's reach (the owner's
rule: a cause outside our code is still fixed when Jihad can reach it).

Codex (`answer5`): neither residue is a demonstrated limit. For the first tap: the element's focus is delivered before
the press with a waiting call into the player; send it without a wait, in order. For H.264: no fixed lead fits
-148..+206 into the bar; instrument the decoder's and the sound's clocks first; the shim's look for the decoder's open
every 500 ms is no synchronisation signal. `probe57` (engine 0144: the gain-focus through the pen's queue): the Flash
key, text and focus scripts and the sync and lane scripts 20 of 21 in the three shells (the one: Mochi's piano's
activation picture, 299 ms); the keys' sync scripts pass in the three shells; Mochi's first taps 98-155 ms, Mojo's 206;
a first press's input 22-46 ms on 16 ms of its own CPU (the wait gone, the DOM's work left).

**H.264 at the sound's clock** (`probe58`: the shim's trace with the device's own delay and the lead's line every
quarter second). The player is told the device's delay less 60 ms (not below 0); the sound's real delay is the lead's
line (220 ms) plus the device's. With a sync event's offset, that gives the hardware decoder's hold H of each picture:
H = (line + device - max(0, device - 60)) - offset. Per event (the three runs): steady H about 250 ms but 167-332 from
event to event; the clip's FIRST event's H 154-169 in Mochi (the decoder's pipeline still filling: that is the first
event's late sound) and 254 in Enyo (its first event in the bar). The device's delay climbs from 50-80 ms at the start
to 90-110 within four seconds. **No fixed lead can hold every event in the bar:** H's spread (about 180 ms) is wider
than the bar (170). What could: each decoded picture held so the decoder's hold is constant (its own time per picture:
the hardware decoder's calls timed in the player's process), or the lead made to follow H. Next for H.264.

## 2026-12-05: H.264's residue timed in the player's process (`probe59` to `probe62`)

**The instrument.** The player loads its OpenMAX core by `dlopen("libmm-omxcore.so")`, then `"libOmxCore.so"`; the
TouchPad has only the second. `render/goanna/JihadOmxShim.c` is shipped under the first name beside the daemon's
libraries (built by build-daemon-arm.sh, carried by make-device-bundle.sh and push-engine-update.sh), opens the device's
`/usr/lib/libOmxCore.so` and hands every call on, with callbacks of its own and its own functions in the component's
slots. Its trace (`/media/internal/.jihad-flash-omx-trace`, one line a buffer event in `/tmp/jihad-omx-trace.<pid>.txt`):
ETB a compressed picture in, FBD the decoded one out, FTB its buffer returned, the commands, events and ports, and on
each ETB and FBD the sound's clock from the ALSA shim (`jihad_alsa_clock`). Readers: `hold.py` (the holds, the levels,
each sync event in legs), `drift.py` (the picture's and the sound's clocks against the wall clock, a second a line),
`calib.py` (a run's constant).

**`probe59`** (the clip in the three shells, Mochi twice; `probe59-*-hold.txt`, `probe59-drift-*.txt`). What was
believed, "the hardware decoder holds each picture 154-332 ms", is wrong in its cause:

- The decoder is a pipeline of two pictures and no time of its own: it hands picture N back 16 ms (median; p90 26)
  after picture N+2 is handed in and never before it. Its "hold" of 100 ms is two of the player's hand-ins.
- A picture is on the screen 80-130 ms after it leaves the decoder (the player's show 17-97 ms, the lane's publish
  0-50, the card 23-70).
- **What wanders is when the player hands a picture in:** its timestamp less the sound heard at that moment sits on
  levels one frame period apart (about 125, 165, 200, 245, 283, 322 ms), a level held for seconds, a step when its
  timer hands two pictures in at one instant or loses a tick. A whole Mochi run sat at 134 with spells at 175; a Mojo
  run moved between 155 and 322. Per event the offset is that lead less the picture's way to the screen plus a run's
  constant (`calib.py`: 43-45 in six runs of eight, 67 and 114 in the other two; within a run it moves by 4 ms).
- The player never hands some pictures in: 3 to 6 times a run its timestamps step over two to seven pictures to the
  next key picture (it is late by its own clock), with no flush.
- The sound side: the frames the player writes run steadily against the wall clock from the start, while the device's
  reported delay reads 210 ms in the first second, 40-64 at two seconds and 125 from six on (the pulse plugin's
  estimate settling): the reported delay is no clock for the first six seconds.
- The output port has 9 buffers after the stream's sizes are known (the component's least 5; the player keeps 3).
  A pause closes the sound stream and a resume opens another, the decoder going on; a seek frees the component and
  takes a new one, the sound stream going on (`probe61`, suite29).

**`probe60`** (a negative delay told to the player in place of the line: lead 0, 280 ms off the answer, free to go
below 0): the player takes no negative delay. Its hand-ins sat 20-50 ms behind the sound heard and the events 126-265 ms
late: it clamps the answer at 0. The line stays. The switch (`.jihad-flash-alsa-delay-neg`) is kept, off.

**`probe62`, first half** (each compressed buffer marked OMX_BUFFERFLAG_ENDOFFRAME on its way in): the decoder's
two-picture wait unchanged (median 100 ms, 2-3 pictures inside). Dropped, the switch removed.

**The gate** (a design read first: Codex was out of credit until 6:03 PM, so a Fable reviewer through ck:inspector, its
brief `codex-core/prompt6.txt`; its findings, each checked in the traces: the 9 buffers, the two-picture pipeline, the
skipped pictures, the sound written on after the clip's end, the callbacks on one thread, a freed buffer still queued,
empty returns at a flush). Every decoded picture and every event go through one queue of the shim's, handed to the
player by one thread, a picture at its own moment of the sound: when the ALSA shim's written clock (the wall clock set
by the frames written, `jihad_alsa_wclock`), less the sound's line, is a set time past the picture's timestamp. So that
a picture leaves the decoder before its moment the line is longer while the gate is on.
**`probe62`, second half** (the gate as first built, the line 400 ms, the moment 30 ms past): the events' spread in a
run fell from 150-200 ms to 68 (Mochi: 99 to 168) and 70 (Enyo: 33 to 103); no more pictures skipped than without
(4 and 6 steps), the decoder's wait unchanged with up to five pictures waiting. Open after it: Mochi's 28 pictures past
their moment (its level low: a longer line), the run's constant (Mochi's run 70 ms off Enyo's, as `calib.py` shows two
ungated runs of eight off too), and the stream time after a pause or a seek.

## 2026-12-05, afternoon: the gate's buffers; the player's silence before its sound (`probe63` to `probe65`)

`gate-round.sh NAME LEADMS PASTMS "SHELLS" [push]` plays the sync clip gated with both traces and reads each run
(`hold.py`, `calib.py`, the beeps' onsets); its knob files are made and removed by name.

**The buffers.** A picture that waits keeps its output buffer and the port has 9. `probe63`: asked for more when the
player reads the port after the stream's sizes are known, the component refuses (OMX_ErrorIncorrectStateOperation: the
port is still up); with two pictures allowed to wait nearly every picture went early and the events came 140-340 ms
after their pictures. `probe64`: the player is told the raised count (15) at that read and the component is set when
the port is down, at the player's port enable: accepted, 15 allocated, pictures wait up to 480-590 ms, the decoder's
own wait unchanged (median 94 ms). The review's other points built the same day: the input port's buffers done handed on
by the gate's thread too (one thread in the player's callbacks at a time), a header freed while it waits not handed
on, pictures waiting at a flush, a port's disable or the way down to idle handed back empty, no more pictures waiting
than buffers were added.

**What the gate gives.** In a run whose constant is the usual one the events sit within some 70 ms of each other
(`probe65`: Enyo -20 to 90 and -4 to 81, Mochi 6 to 79; `probe64` Mochi 5 to 127 with its first two events at 113 and
127). What is left in such a run is a picture's way from the gate to the screen (the player's show 14-78 ms after it
has the picture, the lane, the card) and the first seconds.

**The run's constant is the player's own silence.** `calib.py`'s constant c (how much later the sound is heard than
"written less line less reported delay" says) is 42-45 in most runs and 67, 114 or 136 in about one of five. The ALSA
shim's trace now says where in the frames written each beep begins (`trace onset`): 48278 for the first beep in every
usual run, to the frame (the clip's second at 44100, the MP3's own 1105, and 3072: three chunks of 1024), and 51350
(three chunks more, 70 ms) and 52374 (four more, 93 ms) in the two runs of `probe65` whose constant was 114 and 136.
The player's mixer writes silence in chunks of 1024 frames until its stream's sound is decoded: a race at the stream's
start, in the player. Its own clock knows (its hand-ins sit that much later against the frames written); a clock that
counts the frames written does not. Not told by anything else in the traces: not the sizes of its writes (1176 frames,
always), not the decoder's start-up times, not the levels of its hand-ins (their phase is its timer's), not the
lateness at which it skips to a key picture (185 to 570 ms).

## 2026-12-05, later: the start's silence held; a pause, a resume and a seek (`probe66` to `probe68`)

**`probe66`** (the gate, the line 480 ms, 6 buffers more, a hardware video's first write held 150 ms; nine runs): the
usual onset (48278) in eight runs, three chunks more in one: the hold at the first write does not settle the start (the
mixer has mixed its first blocks before that write). Three runs of nine pass. What fails besides the one run's silence:
pictures sent early for want of buffers where the hand-in's level is high (the events 141, 142 and 204 ms after their
pictures: 120 to 451 pictures a run sent early with 7 allowed to wait and a median wait of 250 ms), and the clip's
first two events (the first three seconds). Where neither is in play the events sit within 70 ms of each other around
+45 (Mochi -5 to 62, Enyo 9 to 71).

**`probe67`, `probe68`** (suite29: the clip paused near 8 s, resumed, sought to 20 s; the frames written at a drop and
the sound's clock at each decoder command traced; `anchor.py` lays each stream's "frame 0" against them):

- **A pause** drops and closes the sound stream; the decoder is told nothing. **A resume** opens a new stream, and its
  frame 0 is the stream's sample at the 1024-frame chunk the player had written up to: with W frames written at the
  drop (and the start's 3072 of silence), the new frame 0 is sample floor((W - 3072) / 1024) x 1024, to the frame, in
  six runs of six (352258 after 356328 written, 320514 after 324576, 288770 after 292824, 300034 after 303408, ...).
  No silence of its own at the new stream's start in those six.
- **A seek** pauses and flushes the component, frees it and takes a new one; the sound stream goes on, the player
  writing silence until the new place's sound comes: its first MP3 frame at or after the key picture (sample 905472
  for the key picture at 20.525 s), written at a chunk's boundary 20, 36, 38, 52, 120 and 768 ms after the flush
  command, and 530 to 770 ms before the new component's first picture is handed in, or 24 ms after it (the run of
  768). Nothing the shims see says when: after a seek the stream time of the frames written is not known.

## 2026-12-05, 3 PM: the gate with room, the resume's rule built (`probe69`, `probe70`)

**`probe69`** (the line 440 ms, 8 buffers more: 17, accepted; the sound stream's open held 150 ms; nine runs): six of
nine pass, no picture sent early for want of buffers. The open held settles the start no better than the first write
(one run with four chunks more, one with one more): the switch is dropped. In the usual runs the pictures wait a
median 193 to 246 ms at the gate (1 % of them under 100 to 160): room enough. What failed:

- the run with four chunks of silence more (every event 88 to 210 ms after its picture);
- a run whose player stood 0.7 s and 1.6 s without handing a picture in or writing a sound in its first five seconds
  (the clip's data late from the host): its first event 379 ms early, and the written clock, which takes the lowest
  of its last 64 readings, stayed with the old count for 1.7 s after each gap. The clock now begins anew after 150 ms
  without a write (the device has run dry: the sound goes on that much later);
- one event 75 ms early in an otherwise clean Mojo run: the picture left the gate on time, the player showed it 93 ms
  later and the card put it up 111 ms after that (25 to 55 as a rule): a stall after the gate, not the decoder's side.

**The start's silence read from the waits.** The player's own clock knows its silence, so its pictures come later
against the frames written and wait less at the gate: a median of the line and the moment less 290 ms in the usual
runs, within 30 (twelve runs), and 36 to 102 ms under that in the runs with three and four chunks more. The gate now
reads the waits of two seconds of pictures from 2.5 s after a stream's first gated picture, once a stream, and takes a
median more than 30 ms under the usual for whole chunks of silence (`JIHAD_FLASH_OMX_GATE_USUAL_MS`).

**`probe70`** (suite30: the gate across a pause, a resume and a seek): the resume's rule and the seek's stand-aside
work as built (the gate "with its sound to the end, across a resume"; at the seek it stands aside and the sound's line
is cut from 440 to 220 ms; nothing fails or hangs in the three shells). Its sync was not read: with fingers in the
recording the runner paired taps, not flashes. The runner takes `expect av-sync flashes-min N` now (the events are the
flashes though the recording holds taps), and the script taps with `stage-tap` on the quiet page.

## 2026-12-05, 4 PM: the start's silence is not told by the waits; a resume's sync (`probe71`)

**The plain clip, nine runs** (the line 440 ms, 8 buffers more, the level read, the clock begun anew after a gap): eight
pass; the ninth never loaded its page (the USB link dropped in it: "novacom: unexpected EOF from server"; no plugin
process ever). But the level's reading is not good enough to keep: the usual runs' median waits were 383, 228, 200,
235, 233, 280 and 149 ms where 205 is "usual" (the 149 was read as two chunks of silence that were not there: its
events came 20 ms before their pictures to 16 after, still inside the bar), and of the runs that did have silence more,
one with three chunks read 159 (two taken off, right enough), one with three read 252 (nothing taken off: its first
events 130 ms late until the resume's second reading took three off). The level a player settles at moves by more than
the silence it is to tell. The reader is off by default now (`JIHAD_FLASH_OMX_GATE_USUAL_MS` 0), kept for measurements.

**The pause, the resume and the seek with the sync read** (`probe71p`, suite30, `flashes-min`): after a resume the
events sit where they sat before it (Enyo 59, 47, 68, 8; Mojo 82, 52, 84, 101 in a run with one chunk more; Mochi 93,
115 then 39, 27 once its three chunks were taken off): the resume's rule holds the sync. After the seek, with the gate
aside and the line back at 220 ms: 0, 25, -11 / -30, -1, 6 / 51, 17, 24. Two events just before the pause's tap read
45 and 88 ms early in Mojo, 43 in Mochi (the finger's work or the pairing at the pause: not followed further yet).

## 2026-12-05, 5 PM: twelve runs; the hand-ins' floor (`probe72`)

**`probe72`** (the gate as in probe71, the level's reader off, a wait of 120 ms after the stream's first write; twelve
runs): ten pass. The wait settles the start no better than the two before it: eleven runs with the usual three chunks,
one with three more (its events 37 to 153 ms after their pictures). The other failure is one event 52 ms early in a
Mochi run. In the ten: every event between 41 ms early and 95 late, the medians 33 to 53.

**The hand-ins' floor.** Laid against the written clock, a run's hand-ins (timestamp less the frames written, at each
ETB, after the first three seconds) have a firm lower part: their 25th percentile over a whole clip is -194 ms within
8 in each of 24 gated runs once the start's silence (known from the beeps) is taken off (-185 to -201 in the twenty
usual runs; -256, -264, -286 and -216 in the runs with 70, 70, 93 and 23 ms of silence more: -186, -194, -193, -193),
where the median wanders by 40 ms and the gate's waits by 100. Ungated it is nearly as firm (-194, -196, -197, -187,
-196, and -164 in the Mojo run that walked high), and after a seek too once 2.5 s have passed (-203, -198, -197, -196,
-195 against the true stream time from the beeps in five runs of probe68, -135 in the sixth). Over three seconds of
hand-ins it is not: 61 % of such windows within 12 ms, a tenth 48 ms and more above (the level walks up for seconds),
the first window of a run worst; over ten seconds 84 % within 12 ms.

So the gate's stream time is built on what is exact where it is exact (a start's usual three chunks, a resume's rule)
and read from the floor where nothing else tells (after a seek, after a clock lost), the floor's reading also moving a
start's stream time by whole chunks when it says so (`JihadOmxShim.c`, THE STREAM TIME). The stand-aside with the line
cut back is gone: after a seek the pictures go at once until the floor's first reading, then at their moments.

## 2026-12-05, 6 PM: two things tried and dropped (`probe73`)

**A component's first pictures kept for its sound stream** (those that leave the decoder before the stream is opened
waited for it, 1.5 s at most; the thought: the runs with silence more had the stream's first frame within 30 ms of
the first picture out, the player busy as its sound was to join). In Mochi and Mojo the player then ran its pictures
400 to 650 ms ahead of its sound for the whole clip, drifting on (hand-ins 219 to 462 ms AHEAD of the frames written
where they sit 194 behind; no sync event could be paired); Enyo's runs were as before. And the silence came as before
(three runs of twelve). Dropped, its switch removed. What it shows: this player does not slave its pictures to its
sound unconditionally; held back at its start it goes by its own timer.

**The floor read in windows of three seconds, moving the stream time by whole chunks at its first reading.** A usual
Enyo run read 15 ms low and lost a chunk it had not; another moved up two. Three-second windows are too rough for a
chunk's 23 ms (`probe72`'s section has the numbers). The reading is now slow and one-sided (THE STREAM TIME in
`JihadOmxShim.c`): at a start or after a resume two windows of six seconds in a row 35 ms and more low move the stream
time down by whole chunks, nothing moves it up; after a seek two windows of 36 hand-ins that agree give the stream
time, corrected down on two low readings and up on three high ones.

## 2026-12-05, evening: nine runs on the slow floor; the review; the defaults (`probe74`, `review-2026-12-05.md`)

**`probe74`** (the stream time as now built, nine plain runs): seven pass, every event between 20 ms early and 77
late. The two that fail are the two with four chunks of silence more: their first three to five events 92 to 158 ms
after their pictures, then the floor's second window read 106 and 109 ms low and four chunks were taken off, and the
rest sit as a usual run's (61, -29, 44, 48, 9, 36, -8 / 29, -7, 41, 22, 10, 57, 43, 67). So the start's silence costs
its run's first 15 s, in about one run of five. `probe74p` (the pause, resume and seek script on that build): after the
resume the events as before it (54, 51, 30, 46 / 59, 8, 9, 7 / -8, 51, 5, -9); after the seek the floor's two readings
agreed to the millisecond (11514 and 11513; 11712 and 11710; 11484 and 11479) and the event after them read 40, 74 and
64, but the two events before them 300, 235 / 262, 287 / 275, 259: the pictures at once with the sound on the long
line, the review's F-002. The two events just before the pause's tap read early in every shell (-61, -140 / -49 / -40,
-146): the finger's own work before a tap, not seen in the plain runs.

**The review** (one, by the first reviewer with credit: `review-2026-12-05.md`): no blocker, four majors, each a way
the gate, on by default, could leave sync worse than no gate or cost another component its pictures; all four true
and fixed the same evening, with the minors and nits. The gate is ON by default from this build (the moment 55 ms,
the line 440 ms, 8 buffers more); `/media/internal/.jihad-flash-omx-gate` holding 0 turns it off.

**`probe75`** (the fixed build; the clip plain in the three shells twice, then suite30): six runs of six pass, every
event between 22 ms early and 76 late, the medians 29 to 52. Across the pause, the resume and the seek: after the
resume 39, 40, 26, -29 (Mochi), 46, 31, 41, 32, 12 (Enyo), 39, 48, 74, 8, 50 (Mojo); after the seek, from its first
event, 55, -10, 27 / -17, 6, -6 / -3, 1, 20 (139 or 140 pictures held as without the gate, then the floor's two
readings: 11759 and 11761, 10781 and 10773, 10823 and 10831 ms). Mojo's script passes whole. Mochi's and Enyo's fail on
events BEFORE the pause's tap (-157, -41, -190; -124), as probe74p's did in every shell: the pictures left the gate on
time ("0 of them past it"); what is late there is after the gate, in the seconds in which the finger's tap on the
movie is being prepared (the stage's geometry asked of the daemon) with the recorders running. Not seen in any plain
run; to be told apart by a script that pauses without a finger (open, with the kit's criterion).

## 2026-12-05, 7:30 PM: the gate on by default against the Flash suite (`reg1.sh`, `reg1/`)

No switch file on the device; 22 Flash scripts (the crash, the lane, full screen, the sound's close, the four sync
scripts, fourteen video scripts) in the three shells, 5:54 to 7:29 PM, the battery 97 % at both ends. Sixty runs: 54
pass, 6 fail, the three scripts that need the internet not run. Every video script passes in every shell (H.264 at
240, 360, 480, the MP4, the two real players, Spark, VP6, the slow link, the controls): the gate costs no clip its
pictures, its player or its plugin-container. The six:

| shell | script | the check | what it is |
|---|---|---|---|
| Enyo, Mochi | `flash-crash` | the daemon 34.7 and 89.9 MB over its mark at the end (30 MB allowed); Mojo 17.9 | T-699's rise, until now seen in Mojo only (four runs of ten there); no video in the script, the shim not loaded |
| Enyo | `flash-sync-app-keys` | the first key's sound 152 ms after its picture; the other nine 48 to 83 | residue 1, a page's first tap |
| Mochi | `flash-sync-app-keys` | the first key's sound 46 ms before its picture (its picture 170 ms after the tap; the others 38 to 64) | residue 1 |
| Mochi | `flash-sync-app-piano` | the first tap's picture 420 ms after it; the others 54 to 68 | residue 1 |
| Mochi | `flash-sync-video-h264` | the first five events 153, 127, 145, 140, 131 ms; then 75, 75, 58, 37, 74, 28, 80 | the start's silence more (three or four chunks), taken off by the floor's second window |

Enyo's and Mojo's H.264 sync runs pass (41 to 81; Mojo's as usual). So nothing new is broken by the default; what
fails is what was open: the first tap (three runs of nine app runs), the start's silence (one run of three), and
T-699, which is no longer Mojo's alone.

**The start's silence, once more from the traces at hand.** The clip's own first second is digital silence and comes
out of the player as exact zeros, as the player's own silent chunks do (`probe72-*-alsa.txt`: 40 writes of 0 before
the beep in a usual run, 43 in a run with three chunks more), so what is written cannot tell the chunks apart on this
clip; and the floor read over six seconds still wanders (a usual run of probe74: -182, -122, -230, -207 where -194
is the truth), so its two windows cannot be made one or shorter without moving usual runs. The cost stays a run's
first 12 to 15 s in about one run of five until something in the player's own start tells the chunks.

## 2026-12-05, 8 PM: the gate on the clip's three variants (`probe76.sh`, `suite31-*`); what is queued

Nine runs (reordered pictures with AAC; 30 pictures a second; 1280x720; each in the three shells): 5 pass.
- **Reordered with AAC** (`gen-sync-h264-main.flv`): Enyo passes; the events sit some 45 ms lower than the plain clip's
  (median 7 against 45; Mochi fails on one at -50, Mojo on its first at -196). The cause is read, not yet fixed: this
  file's sound begins at 60 ms (its first sound packet; the pictures' first time is 83 ms, not 25), the player writes
  it from the stream's first frame, and the gate takes the stream time as 0 at a start: every picture is shown 60 ms
  late, and waits 60 ms longer at the gate (77 to 297 pictures of 716 "sent early for want of buffers"). The fix to
  try: at a start the stream time is the first picture's timestamp less 25 ms when that is small (the plain clip:
  25 - 25 = 0; this one 83 - 25 = 58), behind a knob, proven on this clip and on an MP4 with reordered pictures (where
  the sound may begin at 0: then the rule is wrong by the same 58 ms and must not be used). The hand-ins' floor
  cannot tell it: reordered hand-ins read 134 to 309 ms off.
- **30 pictures a second**: Enyo passes (21 to 75); Mochi and Mojo had the start's silence (three chunks more, by the
  beeps: 51350), their first four or five events 116 to 156 ms, then moved down by 69 ms and 57 to 78.
- **1280x720**: Mochi and Enyo pass (14 to 76); Mojo had the start's silence too (moved down by 92 ms where 70 was
  true: this clip's floor sits some 25 ms lower than -194, so one chunk too many; the events after it 8 to 46), and
  one event 121 ms early: the picture left the gate on time and the player took 296 ms to show it (38 to 68 usual).
- The floor is not one number: -194 ms on the plain clip, about -170 at 30 pictures a second, about -220 at 720 rows.
- The start's silence came in 4 runs of 12 tonight (never Enyo), three chunks each time. Over all gated runs of the
  plain clip the usual events' median is 45 ms (194 events, -29 to 95) where the bar's middle is 40.

**Not yet run or installed when this was written (the session's usage ran out at 8:05 PM):**
- `render/goanna/test/make-instrument-swf.py` has the player's controls by the clock (FlashVars pa=, ra=, sa=) but
  `jihad-instr-avm2.swf` is NOT regenerated: run `python3 -I render/goanna/test/make-instrument-swf.py`, then
  `suite32/h264-auto-pause-seek.test` (a pause, a resume and a seek with no finger) in the three shells.
- Queued on the device and finishing by themselves: `../t695-2026-12-05/probe.sh` (the decoder asked for linear NV12),
  `probe77.sh` (a first tap's legs, keys and piano, nine runs), `../t695-2026-12-05/probe2.sh` (main and high
  profiles, 720 rows, dumps against FFmpeg, a flush, two decoders). Their logs are the next reading.

## 2026-12-05, night: a first tap again; core 1 is off line under a still movie (`probe77`)

The keys and the piano with every stage stamped, nine runs on today's build (engine 0144, the gate on):

| run | first tap's picture | its legs: card in + player + to the card + card out | first sound after the tap | later taps |
|---|---|---|---|---|
| keys, Mochi | 87 ms | 16 + 39 + 7 + 25 | 98 ms (offset 11) | 40 to 68 |
| keys, Enyo | 118 ms | (the pairing missed: 199, 68, 96, -245) | **291 ms** (offset 173: fail) | 38 to 62 |
| keys, Mochi | 99 ms | 15 + 38 + 18 + 28 | 97 ms (offset -2) | 39 to 48 |
| keys, Enyo | 85 ms | 12 + 60 + 27 + (-14) | 105 ms (offset 20) | 40 to 53 |
| keys, Mojo | **157 ms** | 24 + 48 + 61 + 24 | 107 ms (offset -50: fail) | 40 to 56 |
| piano, Mochi | **321 ms** | 16 + 215 + 38 + 52 | | 53 to 74 |
| piano, Mochi | **259 ms** | 20 + 186 + 8 + 44 | | 54 to 72 |
| piano, Mochi | **412 ms** | 45 + 332 + 12 + 23 | | 56 to 71 |
| piano, Enyo | **713 ms** | 551 + 140 + 17 + 4 | | 56 to 69 |

So on the keys a first tap's SOUND comes when a later tap's does (97 to 107 ms after the tap; once 291) and its
PICTURE late (85 to 157 ms where 40 to 60 is usual): the sync check fails when the picture passes the sound by more
than 45 ms (Mojo) and the picture-wait check never; the piano's first press fails the picture's own bar (250 ms), its
longest leg the player's (140 to 332 ms; later presses 17 to 27).

**Core 1 was off line at every one of these first taps.** The daemon's lines at the press, in each run kept
(`probe77-*-first.txt`): "core hold: powerd's MPD rule asked off, core 1 held on line (a movie draws or was touched)",
then "core hold: core 1 asked on line (1 so far)", which is printed only where core 1's `online` read 0. The hold's
rule (settled 2026-12-01: a movie that draws 8 pictures a second, or was touched in the last 5 s) leaves a movie that
stands still, as the keys and the piano do before their first press, without a hold: powerd has taken core 1 away in
the quiet seconds, the first pen down asks it back, and the tap's own work in three processes runs on one core while
the kernel brings the other on line (100 to 270 ms). probe29 said this of one run ("the hold is asked at the pen down
but reaches powerd after powerd's own rule acted") and probe50's "core 1 on line at every first tap" was Mochi under
the watcher's own load; here it is every run. `probe78` measures it: the same scripts with core 1 held from the
movie's load (a measurement's switch in the daemon, JIHAD_CORE_HOLD_LIVE=1).

## 2026-12-05, midnight: the stream's start, a pause without a finger, core 1 held, the beat (`probe78`)

The daemon pushed with the stream time at a start taken from the first picture's timestamp (less 25 ms, the sound's
priming: the plain clip 25 - 25 = 0, the reordered one 83 - 25 = 58) and a measurement's switch that holds core 1
while a movie is in front.

**The reordered clip** (`gen-sync-h264-main.flv`, and the same packets as an MP4): with the rule Mochi and Enyo pass
the FLV (10 to 88, 33 to 80; in probe76 the medians were 7) and Enyo and Mojo are in the bar on the MP4 (-7 to 78,
20 to 87: the player goes by the same times there, the first picture at 83 ms; their "fail" was the script's own
check for "codec=7" where an MP4 says "avc1", corrected). The plain clip is unchanged by it (Enyo 21 to 83, Mojo -5
to 78). Every other failing run of the twelve had the start's silence (below): Mochi's plain run, Mojo's FLV,
Mochi's MP4, Mojo's pause script.

**A pause, a resume and a seek with no finger** (`suite32`: the instrument movie's own clock pauses at 6 s, resumes
at 9 s and seeks to 20 s at 17 s): Enyo 42 to 76 over all eleven events, Mochi 21 to 114, Mojo's first five 119 to 144
(its start had three chunks more) and then 83 to 110 across the resume and the seek. No event early: what read early
in suite30 (-41 to -190 before each tap) was the finger's own preparation with the recorders running. R14's
criterion for a pause, a resume and a seek is met by the gate; what fails there is the start's silence.

**The start's silence** came in 5 of these 12 runs and 9 of the night's 27 on Mochi and Mojo, never on Enyo, three
chunks each time; the floor found it after 12 to 26 s, in one run never right (it read 92 and 86 ms HIGH for its
first two windows, then moved two chunks where three were true). The floor cannot be the instrument. The next
section's can.

**A first tap with core 1 held from the load** (`suite33`, nine runs): the keys' first pictures 75 to 146 ms (probe77:
85 to 157) and their first sounds as on time as before; the piano's 95 (Enyo), 132 (Mojo), 267 and 273 (Mochi)
where probe77 had 259 to 713. So the held core takes the worst away (713, 412, 321, and the sound 291 ms late) and
leaves the first tap's picture some 50 to 100 ms behind a later tap's, Mojo's keys failing as before (-57: the
picture at 146 ms, the sound at 89).

**What the rest of it is: the lane's beat.** In every first tap kept, the lane had been shut "the time is up" 100
to 400 ms before the pen down and opened again after it: with the paint rects the beat (the whole frame taken by
the compositor's way as a backstop) came 30 s after a lane's opening and every 40 s after, each time 200 to 380 ms
of the movie's frames by the slower way, and a script's first tap, some 30 s after its movie loaded, fell into the
first one every time. A person's tap meets it once in a hundred; a playing video met one every 40 s. The beat
with the paint rects is now two minutes at first and doubles to ten while the page stands still
(BrowserPageGoanna.cpp, "AND RARER STILL"), and the core is held for 30 s after a movie comes to be in front and
20 s after anything a finger does in its card (JihadBrowserServer.cpp): both measured next.

## 2026-12-06, small hours: the hand-ins' phase (`phase.py`, `probe79`)

**What the start's silence is, from the writes.** The player's sound thread writes periods of 1176 frames; its first
three or four come in one burst (15 to 30 ms) and fill the 80 ms buffer, the next waits 55 to 70 ms for room. In a
usual run the stream's sound joins the mix at its third chunk of 1024, inside the burst; in a run with silence more
it joins at the sixth or seventh, after the first wait. Nothing the shims see at the start tells the two apart: the
component's first hand-in, its first picture out, the stream's open and its first writes fall alike in 60 usual and
14 silent starts (the table is `phase.py`'s sibling in the scratch record; write 1 comes 6 to 13 ms after write 0 in
12 of the 14 and in 18 of the 60).

**What does tell: the phase.** The player hands a compressed picture in as its own stream clock crosses a frame's
boundary, then up to some 25 ms late. So a hand-in's timestamp less the written clock, taken in the frame's cycle,
sits in one arc with a sharp upper edge, whatever whole number of frames the hand-in's level wanders by (the
floor's trouble: its windows read 92 ms high and 80 low in usual runs). Read over two seconds of hand-ins
(`phase.py`: the arc's edge, the cycle cut in the middle of its emptiest third):

| the start (by the beeps) | the edge, ms into the cycle | runs |
|---|---|---|
| usual, 24 pictures a second, plain and reordered, FLV and MP4 | 10 to 20 (mean 14.5) | 44 |
| three chunks more | 25 to 33 (mean 28.5; 13.7 on is 3 x 23.22 less two frames) | 6 |
| four chunks more | 1 to 12 (mean 6; 9.5 back) | 3 |
| usual, 30 pictures a second | 13 to 18 | 1 |
| three chunks more, 30 a second | 10 to 14 (three chunks are two frames and 3 ms: not told apart) | 2 |
| usual, 1280x720 | 6 to 17 (the decoder is slow and the hand-ins rougher) | 2 |

The reordered clip's edge taken on its raw timestamps stands at 31 to 34: 16.3 on, which is its 58 ms of stream start
in the cycle. The phase reads the stream time itself modulo a frame.

It is not there from the first second: for a stream's first 6 to 12 s the edge wanders and then climbs (6 to 9,
then 12 to 15), as the delay the player is told swings (220, 16, 84 ms) and settles (125): the player's clock is its
frames written less a smoothed reading of that delay.

**`probe79`: the player told one steady delay (65 ms) under the gate, to still its clock from the start.** Dropped.
With it the edge does stand from the second window on where nothing else disturbs (32.5, 33.7, 32.8, 34.9, 34.5,
34.0), but the player hands its pictures in 90 to 200 ms earlier, the gate runs out of buffers (207 and 540 of 716
pictures "sent early" in two runs of six) and events come 92 to 171 ms after their pictures; one run had an event 221
ms early. The knob is out of the ALSA shim again.

**The phase in the gate** (`JihadOmxShim.c`, THE HAND-INS' PHASE): from 7 s after a start, three windows of 36
hand-ins in a row whose edges agree say 0 or 3 chunks more when the reading is within 3.5 ms of one (4 chunks only
from 12 s and within 2.5 ms: a usual start's edge passes there on its climb); the stream time is moved down by them at
once and the floor is not asked again for that start. Where the cycle cannot tell (30 pictures a second) it says
nothing and the floor goes on. Replayed on the host through the shim's own code over 57 kept traces of the plain
and reordered clips (a fake clock, the written clock rebuilt from each hand-in's reading): 40 of 42 usual starts
read as usual and two left undecided, none moved; 4 of 6 three-chunk starts moved by three (one undecided; one, an
MP4 run, read as usual: there the player's own clock did not know of the silence either, phase and floor both at
their usual places while the beeps came 70 ms late); 3 of 3 four-chunk starts moved by four. The reading comes some
14 s into the stream: no sooner than the floor's, but exact, and never a usual run moved.

## 2026-12-06, 12:15 to 1:35 AM: the phase on the device, the first tap on the new defaults (`probe80`)

The daemon with the phase read, the beat at two minutes doubling to ten, core 1 held 30 s after a movie comes to be
in front and 20 s after a finger in its card (`probe80.sh`, `probe80.log`).

**The phase, six runs of the plain clip** (Mochi, Mojo, Mochi, Mojo, Enyo, Mochi): six usual starts (the beeps'
onsets 48278 in each), six readings of "0 chunks more" (the edge 13.6 to 16.2 ms into the cycle), nothing moved, every
run passes (the events 21 to 118 ms). No start with silence more came in these six, nor in the three of the regression.

**The first tap, nine runs with every stage stamped:**

| run | first tap's picture | = card in + player + to the card + card out | later taps |
|---|---|---|---|
| keys, Mochi (twice) | 93, 93 ms | 22 + 33 + 10 + 28; 17 + 38 + 16 + 21 | 43 to 58 |
| keys, Enyo | 89 | 15 + 52 + 21 + 0 | 43, 44 |
| keys, Mojo (twice) | 148, 153: the sound 46 and 61 ms BEFORE the picture, fails | 19 + 33 + 31 + 65; 17 + 33 + 17 + 86 | 44 to 56 |
| piano, Mochi (twice) | 298, 297: over 250, fails | 23 + 201 + 19 + 55; 25 + 224 + 13 + 34 | 69 to 89 |
| piano, Mojo | 130; its third tap 383 with the sound 55 ms after it (the tap took 315 ms to reach the daemon) | the stamps do not pair | 94 |
| piano, Enyo | 94 | the stamps do not pair | 52, 64 |

The outliers of probe77 (713, 412, 321 ms) are gone; the lane was not in a beat at any first tap. What is left has
three parts: every stage is some 10 to 20 ms slower the first time (a first tap 90 where a later one is 45: inside
the bar); the piano's own first press takes the player 200 to 224 ms (its second 25: the movie's first run of its
press, inside the player); and in Mojo the first frame's way out of the card takes 65 and 86 ms where 21 is usual,
which puts the key's sound before its picture (`probe81` asks whether that is the card's first tap or the movie's).

**The regression, 27 runs** (the lane's, the two-card, the full-screen, the controls and the sync scripts in the
three shells): 22 pass; the lane's, two-card, full-screen and controls scripts all pass. The five that fail:

| run | what | cause |
|---|---|---|
| Mochi and Mojo, `flash-sync-video-h264` | one event 144 ms after its picture; two at 134 and 116 | pictures "sent early for want of buffers" (below) |
| Enyo, `flash-sync-app-piano` | one sound 132 ms after its picture (median 110) | the piano's sound sits at 106 ms at the median of 103 kept runs, 129 at their 90th centile: the bar's edge, as before tonight |
| Mochi, `flash-sync-app-keys` | the first tap's picture at 290 ms, its sound at 324 | picture and sound late together: the tap reached the player late (no stamps in this run) |
| Mojo, `flash-sync-app-keys` | the first key's sound 53 ms before its picture | Mojo's first frame out of the card, as above |

**Pictures sent early for want of buffers.** The gate keeps a waiting picture's output buffer; with 8 buffers more
nine pictures may wait, 375 ms at 24 a second. The player hands its pictures in up to 200 ms ahead of its usual
level for seconds at a time (the longest waits of these runs 430 to 589 ms), and then the oldest goes early: 54, 39,
20, 534, 0 and 254 of the six runs' 716 pictures, 407 and 108 in two of the regression's, each such event 60 to 90 ms
further after its picture (118 and 117 in the run with 534; 134 and 144 in the two that fail). `probe69` had none
with the same 8 and `probe78`'s runs had 0 to 407 (why the level runs higher on some runs is not known). The default
is now 15 more (24 buffers in all at most, 12 MB at most: 15 at 240 and 480 rows, 8 at 720), `probe81`.

## 2026-12-06, 1:50 to 2:45 AM: 15 buffers, a tap on the page before the first key (`probe81`)

- **The gate with 15 buffers more** (six runs of the plain clip): no picture sent early in any (0 of 716 six times;
  the longest waits 302 to 568 ms), every event 1 to 88 ms after its picture, six usual starts read as usual.
  `flash-sync-video-h264` passes in the three shells.
- **Mojo's first key** (`suite34`: one tap on the page under the movie four seconds before): 58 and 66 ms with the
  tap before (card in 10, player 20 and 24, to the card 6 and 11, card out 22 and 21: a later tap's legs), 146 and
  125 ms without (card in 49 and 17, player 59 and 73, "off the main thread"); Mochi 75 and Enyo 66 with it. So the
  excess is the card's first tap of its life, not the movie's, and it is in the daemon: `ActivateContent`
  (GoannaRenderPage.cpp: the browser made active, its content window focused, the docShell active) runs under a page's
  first tap. In the cold run's log the main thread is away while the player's frame waits, a composite is asked
  "that nothing painted explains" and the lane shuts 300 ms after the tap. The activation is now made when a movie's
  page comes to be in front (`ActivateAhead`, with the core hold's "live since"; no element is focused: the movie is
  handed no keys), `probe82`.
- **The sync scripts, 15 runs:** 14 pass (the piano in the three shells, the two clips, the controls); Mojo's keys
  fail on the first key as above.
- The one review of this change came back at 2 AM (`review-2026-12-06.md`): its F-1 means these first taps and
  probe80's were read with core 1 held for good after a first touch; measured again in `probe82`.

## 2026-12-06, 4:10 to 5:30 AM: the review's fixes, the activation ahead, a file encoded straight to MP4 (`probe82`)

The daemon with the review's eight fixes (`review-2026-12-06.md`) and a movie's page activated when it comes to be in
front (`probe82.sh`, `probe82.log`).

- **The plain clip, three runs.** Mojo's start had three chunks of silence more (the beeps at 51350): the phase read
  "3 chunk(s) of silence more (the edge 26.3 ms into a cycle of 41.6)" and moved the stream time, its first five
  events 105 to 153 ms and the eight after 38 to 86. The first catch on the device, and right. Mochi and Enyo usual,
  read as usual, in the bar (-21 to 90). No picture sent early in any (15 more).
- **The first tap is not the daemon's activation.** With `ActivateAhead` (one "activated ahead" line a shell) the
  first key's picture came at 179, 131 and 143 ms in Mojo (card in 19, 40, 18; player 33, 47, 33; to the card 24,
  28, 20; card out 103, 16, 72), 99 in Mochi, 101 in Enyo: as without it. One Mojo run of three fails (-46.7 ms where
  -45 is the bar). What a tap on the page before it warms is elsewhere; Mojo's is mostly the card's own time
  (`probe83`: the cards' process sampled at the first tap).
- **The first lane knows its paints** (F-5): "the next whole frame in 120000 ms (the first value)" at every first
  lane; no beat near any tap.
- **The regression, 30 runs** (the sync, lane, two-card, controls, 480-row, focus and keys scripts in the three
  shells): 27 pass. Mochi's piano fails on one note 129 ms after its picture (the piano's notes sit 72 to 129 ms
  after their pictures in every shell, the keys' 38 to 91: the title's own sound is some 50 ms later than the
  control movie's; with the activation tap before the recording all six presses are paired now). Mochi's 480-row
  clip drew 9.2 pictures a second where the script wants 9.3 (Enyo 12.5, Mojo 12.2; once, watched). Mojo's keys:
  the first tap, as above.
- **The clip encoded straight to MP4** (`suite35`, sound from 0, the first picture's raw time 83 ms; the start rule
  takes 58): Mochi 7 to 80 ms (median 60), Mojo 41 to 84 (63): the rule holds for such a file. Enyo's run was late
  throughout (92 to 168, then 67 to 102 from its ninth event): a start with silence more by its shape, moved late
  and short (the phase is rougher on reordered hand-ins; no trace was taken in this script: `probe84` plays it with
  the traces).
- **A pause, a resume and a seek with no finger** (`suite32`): the three shells pass, every event -3 to 84 ms.
- The core hold ends now (F-1): "core 1 asked on line" once a run, as before; what the taps cost with the core let go
  between them is in these numbers (later taps 40 to 60 ms, as with it held for good).

## 2026-12-06, 6:10 AM: the cards' process at Mojo's first tap (`probe83`)

`pcwatch` on the cards' process (the second LunaSysMgr, "-s": every card's WebKit; its maps hold libWebKitLuna) beside
the stamped keys in Mojo, three runs: the first key's picture at 155, 150 and 137 ms (card out 79, 71, 43; player 33,
38, 74), and in the 60 ms before to 260 ms after that tap the card's main thread is ASLEEP in 94 of 109, 98 of 115
and 83 of 116 samples, as at the second tap (109 of 128, 103 of 125, 97 of 122), where the picture takes 44 to 56 ms.
What runs is Qt, GL and a copy: a frame drawn. So the card is not busy at its first tap, in Mojo as in Mochi
(probe49); the time is spent waiting. **Which process that was is not sure:** both LunaSysMgr processes carry "-s" in
their command lines and the lowest pid was taken; its running samples sit in Qt's GL and EGL, the system
compositor's work more than a card's WebKit. `probe84` samples the one whose parent is a LunaSysMgr (the cards') and
plays the keys with the page tapped thirty seconds before (does what a tap warms cool again).

## 2026-12-06, 6:50 AM: the cards' process, and what a tap warms cools again (`probe84`)

- The cards' process this time (the LunaSysMgr whose parent is a LunaSysMgr, pid 21479; probe83's was the system's):
  at Mojo's first key (120 and 150 ms) its main thread ran in 32 and 23 of some 110 samples (2.9 ms each) and slept
  in the rest; at the second key (47, 64 ms) it ran in 14 and 16. Some 30 to 50 ms more of the card's own work at a
  first tap (libc, a copy, Piranha's software drawing, a little V8), not the 80 to 130 ms the tap is late by.
- **With the page tapped THIRTY seconds before the first key** (`suite36`, two runs) the key's picture came at 210 ms
  in one (card in 12, player 90, to the card 53 "off the main thread", card out 54) and at 75 in the other (12, 34,
  6, 23). Four seconds before, 58 and 66 (probe81). So what a first tap pays is not paid once in a card's life: it
  can come back after half a minute of nothing, in every stage at once, and does not always: something that happens
  in the quiet time or falls on the tap (the engine's garbage collection is the candidate: next paragraph), not a
  state that idleness alone brings.
  probe36 named the daemon's share at such a tap: a GC's unmarking, zlib's inflate, the JIT, first restyles and
  display lists. A person's tap on a movie that has stood still for half a minute meets it; one in a run of taps
  does not. Mojo alone fails the bar by it (the sound 46 to 61 ms before the picture, the bar 45; one run in two or
  three), Mochi and Enyo stay at some 100 ms.
- Not it, by measurement: core 1 (held at every first tap), the lane's beat (two minutes now), the daemon's
  activation of the page (probe82), the card's main thread (asleep), the system compositor's (asleep).

## 2026-12-06, 7:22 AM: a steady told delay once more (`probe85`, its first part)

The player told 125 ms from a stream's first asking (where its own smoothed reading settles), the phase read from 2
s, the gate holding 16 pictures; the plain clip in Mochi, Mojo, Mochi, Mojo. Worse again, another way than probe79:
no picture was sent early, but the phase's edge wandered from 4 to 32 ms from window to window and decided nothing in
any run, and the floor read the stream time 54 to 170 ms LOW in usual starts and took two to seven chunks off that
were not there: events 44 to 79 ms early in one run, 58 early in another; and the one start with silence more (the
beeps at 51350) was 110 to 145 ms late for its first five events. Three runs of four fail. What the player does with
the delay it is told is not a smoothing we can stand in for. The switch is out of the ALSA shim.

Next at the root: `probe87` paces a stream's first writes (the shim lets them through no faster than they play), so
that the stream's sound joins the mix at the first chunk after it is decoded and not three or four later.

## 2026-12-06, 7:30 to 7:50 AM: the other clips in the three shells (`probe85`, its second and third parts)

| clip | Enyo | Mochi | Mojo |
|---|---|---|---|
| reordered pictures, AAC, encoded straight to MP4 (`suite35`, with the traces) | 19 to 74 ms | 14 to 89 | 32 to 77 |
| reordered pictures, AAC, FLV (`suite31-main`) | 31 to 87 (median 63) | 5 to 78 (50) | 12 to 81 (53) |
| 30 pictures a second (`suite31-30`) | 53 to 77 (63) | 17 to 91 (57) | -23 to 86 (48) |
| 1280x720 (`suite31-720`) | 7 to 63 (49) | -35 to 69 (27) | -13 to 71 (34) |

Twelve runs, twelve pass, every event in the bar (45 early, 125 late). The straight MP4's three starts: "START ts=83
theta=58", the beeps' onsets 48228 in each (usual), no picture early (14 buffers more: this stream's port had ten of
its own). probe82's late Enyo run of that clip was a start with silence more, as read then. R14's criterion for
other clips is met (the kit, 2026-12-06).

## 2026-12-06, 8:50 AM: the engine's collections beside a first tap (`probe86`)

suite36's keys (the page tapped thirty seconds before the first key) with every collection told (MOZ_GCTIMER), Mojo,
four runs: the first key's picture at 107, 72, 76 and 67 ms, every run passing (the later keys 42 to 46). The page's
collections came at 8, 16 and 22 s after its load (100 to 430 ms each, in slices) and again at 83 s and after, never
within 25 s of a tap. With probe84's two runs: a tap on the page thirty seconds before warms the first key in five
runs of six. So the engine's collection is not what makes a cold first tap: the four runs here had none near their
taps and were warm, and the cold ones (no tap before) come too far after the load's collections for those to be it.
What is left from probe84's samples is the cards' process: some 30 to 50 ms more of its own running at a cold tap, in
libc and its drawing. Next: count the page faults of the cards' process, the daemon and the player at the first tap
(a code page put out of memory in a quiet spell and read back at the tap would cost exactly this and cool again).

## 2026-12-06, 9 AM: the start's silence at its root, a stream's first writes paced (`probe87`)

The player's sound thread writes its first three or four periods in one burst and then waits for room; its stream's
sound joins the mix at the third 1024-frame chunk when it is decoded inside the burst and at the sixth or seventh when
not. The ALSA shim now can let a stream's first writes through no faster than they play (25 ms apart, eight writes,
under the gate only), so that each chunk is mixed as the one before it goes.

- **Without the pace** (the same daemon, Mochi, Mojo, Mochi, Mojo): three usual starts (the beeps' onsets at 48278,
  read as usual by the phase) and one with three chunks more (51350), Mojo's, whose events stayed 71 to 149 ms late
  for the whole clip: the player's own clock did not know of the silence (the phase's edge 22 to 31 ms, between the
  usual place and the three-chunk one; the floor read the stream time 10 to 38 ms LATE), so neither reader could tell
  it. Such a start had been seen once before (an MP4 run, the 2026-12-06 small hours section).
- **With the pace**, eight runs (Mochi and Mojo by turns): eight usual starts (48278 every time), every event 19 ms
  early to 85 late, eight passes; the phase read "0 chunks" in each (edge 11.6 to 15.8 ms).

Starts with silence more had come in about one of three Mochi and Mojo runs (9 of 27 on 12-05, 5 of 12 the night
before); eight usual starts in a row by chance at that rate is about one in twenty-six. The pace is the default under
the gate now (`JihadAlsaShim.c`, A STREAM'S FIRST WRITES PACED; 0 by its knob turns it off), the phase and the floor
kept behind it; measured in a longer round next.

## 2026-12-06, 10:50 AM: page faults at a cold first tap (`probe88`)

The system's major faults, faults and swap-ins (/proc/vmstat) every 100 ms through Mojo's keys (three runs with no tap
before, one with the page tapped four seconds before), set against each pen down (`faults.py`): **no major fault and
no swap-in in any tap's window** (from 500 ms before to 300 after), cold or warm; the minor faults the same at every
tap and in a quiet window (14,000 to 27,000 in 800 ms: the frames' own buffers). So a quiet spell does not put code
out of memory: paging is not the cold first tap. In these four runs the first key's picture came at 116, 130 and 120
ms without the tap before and 76 with it, every run passing; the excess sat in the player's own leg (77 to 88 ms where
a later key's is 8 to 10): the Flash player's handling of its first press after a quiet spell, in its own process.
Ruled out so far: core 1, the lane's beat, the daemon's activation, the card's and the system compositor's main
threads, the engine's collections, paging.

## 2026-12-06, 11 AM: the pace on by default, the longer round (`probe89`)

The daemon of hw11 (the first writes paced 25 ms apart by default under the gate). The plain clip eight times: seven
usual starts and one, Mojo's, with **ten** chunks more (232 ms: the onsets at 58518), which the phase read as three (a
frame's modulo: ten chunks sit where three do) and the clip stayed 185 to 289 ms late. The other clips, three shells:
reordered FLV 19 to 93 ms (pass x3); 30 a second: Enyo and Mojo pass, Mochi's first six events 238 to 276 ms late
then 28 to 72; 720 rows: Enyo and Mochi pass, Mojo's first three 216 to 284 then -25 to 50; the straight MP4: Enyo and
Mochi pass, Mojo's first six 127 to 162 then 56 to 97. So four starts of twenty had a silence of 8 to 10 chunks with
the pace, where no start of some 130 traced without it had more than four (93 ms): the pace makes a start's silence
rarer (probe87: none in eight; here four in twenty, against about one in three without) and much larger, and a large
one is far easier to notice. **The pace's default is off again** (its switch kept). What stays: the floor moves a
start once more after the phase has read it, for a silence the phase cannot tell (two readings 130 ms or more below;
replayed over 131 traces it moves that run alone). A start's silence stays open (R14's "from its first second").
The round's last part, on the same paced daemon: the pause and seek with no finger pass in the three shells (every
event 29 to 84 ms); the sync, controls and app scripts pass 14 of 15: **the piano passes in the three shells** (its
movie's activation now tapped before the recording) and the keys too; Enyo's H.264 clip had another large start
silence (its first six events 174 to 200 ms late, then 2 to 94), a fifth of twenty-three paced starts.
