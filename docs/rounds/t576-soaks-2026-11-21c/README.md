# T-576: Red Ball 4 for 15 minutes on hardware keys, the stock browser and Enyo (2026-11-21, engine 0127)

`run.sh`: the emulated hardware keyboard up (`suite/fixtures/kernel-kbd.sh`), `game-round.py stock` and then `enyo`
(`--label enyo-hw`) with `JIHAD_KERNEL_KEYS=1 --only red-ball-4-v3 --seconds 450`; the stock browser's player lives
inside `/usr/bin/BrowserServer`, whose resident memory `sampler.sh` reads every 30 s (`stock-rss.txt`). The question
was whether the memory that grew in `docs/rounds/t576-soaks-2026-11-21b/` (89 → 105 MB, the ball dying and the level
starting again) is the player's own.

- **The stock browser never played.** Its minute stood on the title, where the game shows a sponsor's video fetched
  from the network (`stock-red-ball-4-v3-first.jpg`, `-play.jpg`: two frames of the advertisement over PLAY); the first
  screen read 18.9 off its reference and 5 of 90 windows reacted. Its server sat at 75-78 MB throughout. No reading of
  the game, so no answer from it.
- **Enyo, the same keys:** the rate 15.6 → 13.0, and the memory tells its own story (`enyo-hw.json`, `rss_w`):
  69-77 MB for the first 61 windows (ten minutes: the same level played over and over, the ball lost and the level
  started again many times), then 88, 107, 102 … 145 MB over the last five minutes, when the ball reached the next
  levels (`enyo-hw-red-ball-4-v3-play.jpg`: a dark level with its own pictures).

**What it says.** A level started again does not grow this player: ten minutes of it stay inside 69-77 MB. A new
level does, by tens of megabytes at once. The 17 % of the 2026-11-21b soak was the game moving on, as Hobo 2's falling
rate is its level filling and QWOP's growth is a new world at every round
(`docs/rounds/t576-qwop-2026-11-21b/README.md`). A soak reads the browser only where the game holds one state for its
15 minutes: `game-round.py --soak` plays a game's `soak` entry of `tools/host/flash-games.json` (Red Ball 4: the ball
rolled to and fro on the first ledge).

## The soak that holds one state (the same evening)

`game-round.py enyo DIR --only red-ball-4-v3 --seconds 450 --soak --smaps --winshots --label enyo-soak`, on the system
keyboard, run from `docs/rounds/t576-windows-2026-11-21/run.sh`. `enyo-soak-red-ball-4-v3-windows.jpg` is one window a
minute and every window whose pictures the control had already shown: the ball on the first stretch of level 1
throughout, three hearts, the score at 00500 from the first window to the last. (A ball rolled to and fro comes back
to pictures its control showed: the 26 "no reaction" windows of this run say nothing, and a soak does not ask.)

| | minute 1 | the end | |
|---|---|---|---|
| content rate | 11.0 a second | 11.0 | the same |
| the player's resident memory | 71.0 MB | 71.6 MB (max 81.4) | 0.9 % up |

The memory is a saw: 71 MB at rest, 78-81 MB for a window or two about once a minute, and back to 71 (`enyo-soak.json`,
`rss_w`); the floor rose from 71.0 to 71.6 MB over the 15 minutes. **Red Ball 4 is R6's second heavy game** (Happy
Wheels held both readings on 2026-11-15), with the two others of `docs/rounds/t576-soaks-2026-11-21/`.
