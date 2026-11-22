# T-576: where a drag game's frames went (2026-11-21 evening; engine 0127 → 0128, Enyo)

Raft Wars was the widest gap left against the stock browser with both in play
(`docs/rounds/t576-games-2026-11-21/`): 10 shown frames a second against 16. Three things were found on the way to
its cause, and a fourth that is the device's own.

## 1. The player is as fast here as in the stock browser

`run.sh`: `game-round.py --threads` (no program-counter sampler), each thread's CPU read over every window.

| run | the player's main thread | shown content | the player's CPU for a shown frame | the player's own draws |
|---|---|---|---|---|
| stock browser, the page that cannot be zoomed (`stock-threads`) | 85 % of a core | 15.4 a second | 56 ms | |
| Enyo as shipped (`enyo-threads`) | 76 % | 9.8 | 81 ms | about 15 a second |
| Enyo, the player held to core 1, the daemon to core 0 (`enyo-pin`) | 81 % | 9.0 | 94 ms | |

The player draws about 15 frames a second in Enyo (its own readout, `DRAWS` in `enyo-threads-raft-wars-threads.txt`):
51 ms of its CPU a draw, the stock player's cost. A third of what it draws does not reach the screen as a new picture.
A core of its own changes nothing: the frames are lost after the player, not for want of CPU.

## 2. The plugin lane shut at every drag

`game-round.py` now prints a `LANE` line for each game from the daemon's log (json `lane`): how often the plugin lane
(`BrowserPageGoanna::pluginLaneFrame`: the player's frames straight into the card's slot) opened, the frames it
carried against the frames the daemon took from the player, and why it shut. `lane.log`, `enyo-lane.json`:

| game | input | the lane shut for "the page changed" | for its 5 s beat | frames outside the lane |
|---|---|---|---|---|
| Helicopter | hold | 2 | 34 | 195 of 4680 |
| Age of War | tap | 3 | 40 | 499 of 3770 |
| Effing Meteors | tap | 1 | 39 | 558 of 3018 |
| Indestructo Copter (`enyo-lane2`) | hold | 2 | 40 | 293 of 3577 |
| **Raft Wars** | **drag** | **47** | 24 | 623 of 3187 |

Once for every drag. The daemon was made to say which of its three signs of a page change it was (`lane2.log`): "a
composite asked", the compositor's count of requests moving with no damage on the widget. One run told the cause
apart: the title page with nothing selectable (`flash-serve.py ?nosel=1`, `enyo-nosel`) shut 3 times instead of 45
and showed 12.6 frames a second instead of 9.0.

**The cause.** `nsFrame::HandleEvent` takes a mouse-down as the start of a selection drag of the page unless the
plugin's listener prevented the default, and on webOS it never does: the Palm pen events go to the player without
waiting for its answer (engine 0112). Every move of a drag on a movie was the page's own selection drag as well (its
autoscroll timer with it), each asking the compositor for a frame with nothing changed; the lane read that as a change
of the page's, shut, and the movie's frames went the compositor's way for the half second and more until it opened
again, exactly while the shot flew.

**Engine patch 0128** (`layout/generic/nsPluginFrame.cpp`): a press on a plugin does not begin a selection drag.
On the plain page afterwards (`enyo-fix`, `--threads`): the lane shut twice for a page change, 13.4 shown frames a
second, spacing p90 67 ms (it was 9.0-9.8 and 92-110; the stock browser 15.4 and 60).

## 3. The lane's beat cost every game a tenth of its frames

The lane shut every 5 s by design, for one frame of the normal path "with all the page has" (a change of the page's
in the first tenth of a second after it opens is not seen). That one frame cost 5 to 14 of the player's frames each
time (the table's last column over its beats): a third to nine tenths of a second in every five on the compositor's
path, in every Flash game, and about the size of the gaps left on the tap games (Age of War, Effing Meteors, Desktop
Tower Defense, GemCraft: 80-88 % of the stock browser).

**The daemon** (`BrowserPageGoanna.cpp`): the beat doubles, 5 s to 40 s (`JIHAD_PLUGIN_LANE_BEAT_CAP_MS`), each time
the whole frame it brought holds outside the plugin's rect exactly what the one before held (a hash of those pixels),
and falls back to 5 s at any change of the page's, of the frame's shape or of the plugin's place. A change that falls
in the blind tenth of a second and is followed by no other now shows after at most 40 s instead of 5. Raft Wars'
minutes after it: 8-9 beats where 17-24 were.

`enyo-0128.json` is the eight games with gaps on engine 0128 and this daemon, Enyo; the round in the three shells is
`docs/rounds/t576-games-2026-11-21b/`.

## 4. The device's kernel panicked, in its USB driver

At 20:41 the TouchPad restarted in the middle of Indestructo Copter (`lane.log`: "incomplete (the device lost?)").
Its kernel command line read `lastboot=panic`, and `/var/log/klog_1.txt.gz` has it (`kernel-panic.txt`, the telling
lines): a NULL function called from `__wake_up_common` ← `complete` ← `usb_interrupt`, in interrupt, 14.6 hours up,
with a novacom session open. A completion of the USB gadget driver's whose waiter had gone: the kernel's
(2.6.35-palm-tenderloin), not the browser's (the interrupted process was whatever ran on that core). The morning's
restart "after leaving USB during a soak" fits the same. `game-round.py` now puts the frame reader and the three jobs
back when it finds `/tmp` empty and plays the game again (`device_ready`): the games after that restart had read
nothing, with no fault to show for it.
