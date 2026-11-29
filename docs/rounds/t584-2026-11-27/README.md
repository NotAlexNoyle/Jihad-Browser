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
