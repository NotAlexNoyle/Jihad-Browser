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
