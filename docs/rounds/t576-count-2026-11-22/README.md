# T-576: where a touch's frames go, counted (2026-11-23 03:28 to 04:22, Enyo and the stock browser, engine 0129)

`docs/rounds/t576-idle-2026-11-22/` left two things unknown: the stock browser's own loss under the same taps (it had
three windows), and where our frames go. `run.sh`: Age of War left alone as there (the battle is windows 1 to 4; from
window 5 on the base has fallen and the screen stands), four "taps" a window where the game has nothing.

- **The stock browser, twice each**: taps on the sky (`stock-sky1`, `stock-sky2`) and on the system's bar
  (`stock-bar1`, `stock-bar2`); the `CNT` lines of `*-threads.txt` (the screen's flips and changes in each control
  and window).
- **Enyo, the daemon counting** (`JIHAD_PLUGIN_COUNT_MS=250`: every quarter second on the kernel's clock, the frames
  it has taken from the player, those the plugin lane carried, and its publishes to the card, the lane's among
  them). `game-round.py` lays those over every control and window it timed (`EDGE`, `PCNT`):
  `<label>-<game>-counts.txt`, a line a window: the control's taken, lane, published a second (the screen's flips
  and changes), then the window's. `sky1`, `sky2`, `bar1`, `bar2`, `click1` (clicks put to the daemon itself: no
  touch, no card), and `play1`: the three games as played.

## The battle's windows (1 to 4 of each run), a second

| | windows | the player's frames (taken) | carried by the lane | on the screen (changes) |
|---|---|---|---|---|
| **stock**, nothing touched | 16 | | | **31.0** |
| stock, taps on the sky | 8 | | | 26.9 (-13 %) |
| stock, taps on the system's bar | 8 | | | 27.1 (-13 %) |
| **Enyo**, nothing touched | 20 | **32 to 33** | 29.4 (90 to 92 % of them) | **27.4** |
| Enyo, taps on the system's bar | 8 | 28.6 (-10 %) | 25.6 (90 %) | 22.8 (-17 %) |
| Enyo, clicks put to the daemon | 4 | 30.3 (-5 %) | 25.1 (83 %) | 22.4 (-20 %) |
| Enyo, taps on the sky | 8 | 29.5 (-10 %) | 22.7 (**77 %**) | 20.1 (-26 %) |

## What it says

1. **A touch costs the stock browser an eighth of its frames too**, wherever it lands (13 % from sixteen windows;
   the idle round's 5 % was three). Our player draws a tenth fewer frames under a touch on the system's bar: that
   part is the device's, not ours.
2. **Our player draws as many frames as the stock browser shows** (32 to 33 a second against 31), **and a sixth of
   them never reach the screen even with nothing touched**: 3 a second are taken by the daemon and carried by no
   lane frame, 2 more are published and the screen does not change for them. The idle round's "left alone, the game
   runs here as fast as in the stock browser" was read against stock minutes of 25.6 to 28.6; these sixteen controls
   read 30.2 to 33.4. **With nothing touched we are 12 % under the stock browser** on this game, and no part of it is
   the player's pace.
3. **A tap on the page, or a click with no touch behind it, costs lane frames on top**: the lane carries 77 % of the
   player's frames under taps on the page and 83 % under clicks, where a touch that is not the page's leaves it at
   90 %. That is some five frames a tap that the daemon had and did not pass on.
4. In the games as played (`play1`): Raft Wars' windows 15.5 taken, 12.8 carried, 9.0 changes (under a drag the game
   draws frames that hold the same picture); Age of War 18.2, 14.5, 13.6; Effing Meteors 13.1, 10.5, 10.2. The same
   gap between taken and carried: 2.6 to 3.7 frames a second.

So the rate under the bar is in two places of ours, neither the player: **frames the daemon takes and the lane does
not carry** (a tenth at rest, a quarter under a page's tap), and **lane frames that do not change the screen** (2 to
3 a second). A lane frame is skipped where a paint is put off because the card still holds the buffer it would be
written to (`paintToSharedBuffer`'s flow control, three buffers in turn), or where the daemon's own thread comes
to the frame after the player's next one is already there.

## `run2.sh`: which frames (2026-11-23 06:22, the daemon counting the two apart)

The count line's `lost held`, `lost late` and `put off` (`counts.txt`'s last three numbers a window, the control's
and the window's): a frame of the player's that no lane frame carried, with a paint put off in between for a buffer
the card still held, or without one. A second, windows 1 to 4 (Raft Wars: the whole minute):

| | nothing touched: taken, carried, lost held, lost late | under input: taken, carried, lost held, lost late |
|---|---|---|
| taps on the sky (`sky3`) | 37.4, 33.4, 0.0, **3.9** | 33.5, 26.1, 0.0, **7.5** |
| clicks put to the daemon (`click2`) | 31.9, 29.4, 0.0, **2.3** | 30.9, 25.7, 0.0, **5.1** |
| taps on the system's bar (`bar3`) | 32.3, 30.1, 0.0, **2.1** | 29.9, 26.3, 0.1, **3.5** |
| Raft Wars as played (`play2`) | 20.1, 19.7, 0.0, 0.3 | 15.9, 13.6, 0.0, **2.2** |

**None is the card's hold** (a paint was put off 0 to 0.8 times a second and cost nothing). Every frame the lane did
not carry was one the daemon had taken and not yet painted when it took the player's next: the lane's surface is the
player's newest frame, and "a newer frame answers the older" (`PluginInstanceParent::RecvShow`, the lane's direct
mode). The daemon's pump of the engine's events went on after the event that brought a frame.

**The change** (`PumpReadyMainThread`'s `stopAtPluginFrame`, `JIHAD_PUMP_EACH_PLUGIN_FRAME=0` for the pump as it
was): with the lane open the pump returns at the event that brings a frame, the tick paints it, the next tick goes
on. 
## `run3.sh`: the pump that returns at each frame, against the pump as it was (2026-11-23 08:03 to 08:45)

By turns, twice each, the same daemon (`each1`, `old1`, `each2`, `old2`; `-sky` taps on the sky, `-click` clicks put
to the daemon; windows 1 to 4, a second):

| | nothing touched: taken, carried, on the screen, lost late | under input: taken, carried, on the screen, lost late |
|---|---|---|
| the sky, the pump as it was | 34.0, 29.6, 27.9, 4.2 and 33.0, 30.1, 29.0, 2.7 | 30.4, 22.9, 20.3, 7.4 and 29.8, 23.4, 21.3, 6.6 |
| the sky, **returning at each frame** | 32.0, 32.0, **28.9**, **0.0** and 31.5, 31.4, **29.3**, **0.0** | 28.9, 24.7, **21.7**, 4.2 and 27.8, 24.0, **21.8**, 3.9 |
| clicks, the pump as it was | 33.0, 30.2, 28.3, 2.7 and 32.8, 29.6, 27.2, 3.0 | 31.4, 25.5, 22.6, 5.6 and 30.6, 23.9, 21.8, 6.5 |
| clicks, **returning at each frame** | 30.2, 30.2, **28.9**, **0.0** and 31.2, 31.0, **28.1**, **0.0** | 29.6, 26.3, **24.5**, 3.1 and 29.8, 26.5, **22.8**, 3.2 |

- **With nothing touched the lane now carries every frame** the daemon takes (lost late: nothing). The screen gains
  less than the lane does: 29.1 a second from 28.5 on the sky's minutes. Three frames a second are now published and
  do not change the screen (they were two): a frame that would have been lost late now reaches the card 4 ms before
  the next one, and the card shows one of the two.
- **Under input half of the late losses are gone** (4 a second from 7 under taps, 3 from 6 under clicks) and the
  screen gains 5 to 6 % (21.8 from 20.8; 23.7 from 22.2). What is still lost late is taken inside one event of the
  engine's: the pump cannot return in the middle of one.
- **The stock browser is still ahead**: 31 a second left alone (ours 29), 27 under taps (ours 22).
- The games as played with it (`play3`): Desktop Tower Defense 26.6 taken and carried, 24.4 on the screen with
  nothing touched; Age of War 21.5, 21.4, 20.0; Raft Wars 18.7, 18.7, 18.2; Effing Meteors 13.9, 13.9, 13.3.

**The daemon's tick lines** (`each1-daemon-ticks.txt`, `old1-...`): a tick every 4 ms that works for well under a
millisecond on average, and **in every two seconds one tick of 24 to 35 ms** (70 and 213 ms now and then), with
either pump. A tick longer than the player's frame is two frames at once for the card, whatever the pump does with
them. So the loss with nothing touched is now those ticks, not the lane.

The pump's change stays (the default).

## `run4.sh`: the long ticks are not the engine's events (2026-11-23 10:24)

The daemon's stall sampler over the same minute (`JIHAD_STALL_SAMPLER=20`: every event of the engine's that lasts
20 ms or more; `stall1-daemon.txt`, `stall1-samples.txt`): 58 such events in the whole run, most of them the game's
load (two of 0.9 and 1.7 s there). **In the battle's 45 s: three** (35, 37 and 41 ms), where the tick lines have some
twenty ticks of 24 ms and more. So a long tick is seldom one long event. Of the events that were sampled, two in
five of the samples stand in libpthread: the main thread waiting, not working. (The samples' function names are not
to be had: the unstripped libxul on the host is not the build on the device.)

## `run5.sh`: every lane frame's paint waits (2026-11-23 10:58)

`JIHAD_TICK_LONG_MS=15`: a line for every tick of 15 ms or more, with the thread's own CPU time over it, the pump's
and the paint's parts and the loop's gap before it (`tick1-daemon.txt`, `tick2-daemon.txt`). The tick's two-second
line had shown one long tick in a window of some 420 and an average of nothing; the ticks one by one say otherwise:

| | run 1 | run 2 |
|---|---|---|
| the busy stretch (the player over 25 frames a second) | 83 s | 80 s |
| ticks of 15 ms or more in it | **1496** (18 a second) | **1502** |
| of those, in the paint | 1396 | 1399 |
| of those, on less than half their time in the thread's own CPU | 1410 | 1415 |

A typical one: 26 ms of wall time, 5 ms of CPU, the pump 0, the paint 26. **Nearly every frame the lane carries
holds the daemon's main thread for 15 to 45 ms, and for most of that the thread is not running.** The player's next
frame comes 30 ms after the last, so the daemon is seldom free when it comes: that is the frames lost late, the two
frames that reach the card 4 ms apart, and, under input, an event that waits behind a paint.

## `run6.sh`: where it waits, and why (2026-11-23 11:15)

"long lane frame" lines (`lane1-daemon.txt`), 1408 of them, each a frame of 650 x 450: **the copy from the player's
surface 19.1 ms on 5.5 ms of the thread's own CPU; the rows' cleaning nothing; the publish and the card's message
9.4 ms on no CPU at all.** Nothing in either part blocks: a copy of a megabyte, a short write to a socket. The thread
is runnable and not run.

**The cause is webOS's CPU groups** (`/dev/cpuacct`: UX 7500 shares with UX/APP 10000 under it, against REST 2500 and
REST/DAEMONS 2200 for some 270 tasks). The card's thread and the system's UI are in UX and are busy with the frame
before this one; the player is in UX/APP since engine 0126; **the daemon's main thread is in REST/DAEMONS**, where
its job starts it, and gets a core only when UX leaves one. The write that wakes the card puts this thread off its
core at once. The stock browser's server does this same work inside UX/APP. It is also why a touch costs more here:
a touch is more work for UX.

## `run7.sh`: the main thread in UX/APP while a lane is open: tried, and worse (2026-11-23 11:20)

`jihadLaneCpuGroupTick`: the daemon's main thread joined UX/APP while a plugin lane was open and went back two
seconds after the last one shut. By turns with the thread left in REST/DAEMONS, twice each (`ux1`, `rest1`, `ux2`,
`rest2`; windows 1 to 4, a second):

| | long lane frames in the minute | nothing touched: taken, carried, **on the screen** | under taps: taken, carried, **on the screen** |
|---|---|---|---|
| in REST/DAEMONS (as it was) | 1251, 1289 | 30.8, 30.6, **28.2** and 29.6, 29.5, **26.8** | 27.7, 23.0, **20.4** and 27.0, 22.8, **19.9** |
| in UX/APP while a lane is open | 241, 141 | 31.4, 31.3, **24.8** and 30.2, 30.2, **25.8** | 28.6, 25.1, **17.6** and 28.3, 24.9, **19.4** |

**The waits go and the screen shows fewer frames**: 25.3 a second for 27.5 with nothing touched, and Desktop Tower
Defense as played 19.6 for 22 (`play4`, run with the thread in UX/APP). What the daemon's thread no longer waits
for, the card's thread and the system's UI now wait for, and they are the ones that put the frame on the screen:
six lane frames a second were published and never shown. **The core beside the player's has no time left**: the
card's thread, the system's UI, the daemon's copy and the frame reader of this very measurement share it, and a
larger share for one is a smaller one for the others.

So the switch is **off** (`JIHAD_LANE_CGROUP=UX/APP` turns it on), and no ten-minute stress is owed. What the
finding leaves is the right lever: **less work a frame on that core**, not more share of it. In the order of what a
frame costs there:
1. the lane's copy: 5.5 ms of CPU for a megabyte (a loop that sets each pixel's alpha, in the engine:
   `PluginInstanceParent::JihadLaneCopy`), a sixth of a core at 30 frames a second, where the device's own
   `libmemcpy` moves that in under 2 ms; or no copy at all (the player drawing into the card's buffer, as the stock
   browser's does);
2. the card's side of a frame (the adapter's blit and the system's composite), which the stock browser pays too;
3. this measurement's own frame reader (13 to 20 % of a core), which both browsers pay in a round and neither in a
   person's hands.

## `run8.sh`: the lane's copy with NEON (engine patch 0130; 2026-11-23 12:10)

`JihadLaneCopy` sixteen pixels a step (`neon1`, `neon2`, every lane frame timed): **the copy 1.9 ms on 1.1 ms of the
thread's CPU, where it was 19 ms on 5.5**; the card's message 5 ms on none, as before. On the screen: 29.1 and 28.1
a second with nothing touched, 20.9 and 21.0 under taps: where the day's other minutes stand (28.2, 26.8 and 28.9,
29.3; 20.4, 19.9 and 21.7, 21.8). The games as played (`play5`): Desktop Tower Defense 22.2 with a spacing of 66 ms
(p90), Age of War 14.0, Raft Wars 12.6, Effing Meteors 10.6. **Four milliseconds of that core given back each frame
and no frame more on the screen from it**: kept for what it is (the copy was a sixth of the core). The frames still
missing with nothing touched (29 of 31 or 32) are published and not shown: the card's side.

(`neon*-counts.txt` have no count of the player's frames: with a line for every frame the daemon's log passed its cap
and the count lines went with the old generation. Not a reading of nothing taken.)

`run9.sh` (under taps the pump lasts 150 to 300 ms on some 15 ms of CPU at about every tap, `tick1-daemon.txt`:
where in the pump): below when run.

## `run9.sh`: a tap holds the pump 140 ms, in the click itself (2026-11-23 12:45)

"long pump" lines (`JIHAD_TICK_LONG_MS=40`: a pump of 40 ms or more in three parts: the queued input before the
engine's events, the events, what comes after; `pump1-<kind>-daemon.txt`), one idle minute each:

| the window's four "taps" | pumps that stood 40 ms or more BEFORE the engine's events | their time | the thread's CPU in it |
|---|---|---|---|
| taps on the sky | **39** (of 48 taps) | 141 ms each | 8 ms |
| clicks put to the daemon | **28** | 124 ms each | 10 ms |
| taps on the system's bar | 5 | | |

**At about every tap that reaches the page, the daemon's main thread stands 140 ms in the queued click**
(`GoannaRenderPage::ClickAt`, called from the pump before the engine's events), on 8 ms of its own CPU: it waits for
something. The player draws four frames in that time and the daemon shows the last. Four taps a window are half a
second of a five-second window: a tenth of its frames, which is the size of what a tap on the page costs here over
a tap on the system's bar. (The pumps that are long in the engine's events, some 25 to 30 a minute whatever the
input, are mostly one or two events of 40 to 100 ms; the load's own are the 1.5 s ones.)

`run10.sh` (which call to the player waits: the engine's line for an event that waited 20 ms or more for the
player's answer, `JIHAD_PLUGIN_CALL_LOG_MS`): below when run.

## `run10.sh` to `run14.sh`: what the tap waits for (2026-11-23 13:00 to 14:10)

Five short minutes, each with one more instrument, taps on the sky:

- `run10` (the engine's line for an event that waited 20 ms or more for the player's answer, built for the run and
  taken out again): nine waits of 20 to 28 ms in the minute. **Not the events sent to the player.**
- `run11` (the steps of the queued click, `GoannaRenderPage::ClickAt`): none took 10 ms. **Not the click's own
  dispatch** (that instrument is out again).
- `run12` (the stall sampler put over the pump's own work before the engine's events, `JihadStallBracket`): of the
  samples of the stalls of 100 ms and more, 202 in some 250 stand at one place of libpthread,
  **`pthread_cond_timedwait`**. The thread waits for another's answer.
- `run13` (each queued input timed by its kind, "long input"): **the pen-up of a tap**, 46 of the minute's 48 taps,
  115 to 250 ms on 8 ms of CPU (and the pen-down nine times, 27 to 77 ms).
- `run14` (the sampler keeping, with each sample, the stack's words that point into libxul's code;
  `stall3-stacks.txt`, resolved against the unstripped libxul of the same build): the wait is
  `mozilla::ipc::MessageChannel::Call` under `PPluginScriptableObjectParent::CallHasProperty` and `CallHasMethod`,
  under **`NPObjWrapper_Resolve`**.

**A script looked a property up on the movie's element, and the engine asked the player whether it has one.** A
plugin's element has the plugin's own scriptable object first in its prototype chain: every name that is not the
element's own is put to the player first, twice (a property? a method?), in calls that wait for its answer, and the
player answers between two of its frames. The script was ours: the popover shim's capturing `click` listener
(`jihadWebCompat.js`), which read `t.closest` on the click's target four times. Some 150 to 250 ms of the daemon's
main thread at every tap on a movie, with the player's frames of that time never shown: the stock browser has no
such listener, and that is the difference a tap on the page made here over a tap on the system's bar.

**The fix**: the listener calls `Element.prototype.closest` on the target and looks nothing up on it. `run15.sh`
(the engine as committed and the component in the three shells; the idle minutes; six games as played): below when
run. For whoever writes a listener that runs on a page with a movie: **never read a property of an event's target
before knowing it is no plugin's element**; a page's own scripts that do so pay the same in any browser with the
player in another process.

## `run15.sh`: the shim's fix on the device (2026-11-23 13:58)

The engine as committed (0130) and the component in the three shells. Windows 1 to 4, a second:

| | nothing touched: taken, carried, on the screen | under input: taken, carried, **on the screen**, lost late |
|---|---|---|
| taps on the sky, before (`each1`, `each2`, run3) | 32.0, 32.0, 28.9 and 31.5, 31.4, 29.3 | 28.9, 24.7, **21.7**, 4.2 and 27.8, 24.0, **21.8**, 3.9 |
| taps on the sky, **the shim fixed** (`shim1`, `shim2`) | 32.0, 31.9, 28.1 and 33.8, 33.8, 28.0 | 27.9, 26.9, **22.6**, 0.9 and 28.8, 28.1, **24.4**, 0.8 |
| clicks, before (`each1`, `each2`) | 30.2, 30.2, 28.9 and 31.2, 31.0, 28.1 | 29.6, 26.3, **24.5**, 3.1 and 29.8, 26.5, **22.8**, 3.2 |
| clicks, the shim fixed (`shim1`) | 31.3, 30.9, 27.7 | 30.0, 29.1, **25.9**, 0.9 |

Under a tap the lane now carries all but one frame a second of what the player draws (it lost four). The games as
played (`play6`), against the same day's minutes before:

| game | before | **now** | the stock browser's bar |
|---|---|---|---|
| Age of War | 14.0 to 15.6 | **16.8** | 15.7: held |
| Effing Meteors | 10.6 to 11.0 | **12.4** | 11.0: held |
| Desktop Tower Defense | 22.0, 22.2 | **23.0** | 21.8: held |
| Raft Wars | 12.4 to 12.6 | **14.0** | 14.8 |
| Indestructo Copter | | 12.6 | 13.0 |
| Paper Airplane | | 10.4 (11 of 12 windows) | 5.9: held |

A pen-up still stood some 56 ms on 5 ms of CPU at two taps of three (`shim1-sky-daemon.txt`: 33 "long input" lines
of kind 1, where there were 46 of 114 ms).

## `run16.sh`: the pen-up's other wait (2026-11-23 14:25)

The sampler with its stacks again: the wait is `PluginInstanceParent::NPP_HandleEvent` in `CallNPP_HandleEvent`,
and run10 had named that event's kind: 65536, **the pen's click** (`npPalmPenClickEvent`), which follows a tap's up.
The pen's down, up and move go to the player without a wait since engine patch 0112; the click and the double click
were left on the waiting call. Engine patch 0131 sends them the same way. `run17.sh`: below when run.

## `run17.sh`: the pen's click without a wait (engine patch 0131; 2026-11-23 15:10)

| | nothing touched: taken, carried, on the screen | under input: taken, carried, **on the screen**, lost late |
|---|---|---|
| taps on the sky (`pen1`) | 31.6, 31.6, 27.6 | 26.6, 26.6, **23.3**, **0.0** |
| clicks (`pen1`) | 31.1, 31.1, 28.9 | 29.1, 28.9, **26.6**, 0.0 |

(`pen2-sky`'s first windows fell on the game's start: its control's numbers are not the battle's; its windows read
25.0 on the screen, 0.1 lost late.) **Nothing is lost late any more, touched or not**: the lane carries every frame
the daemon takes. The games as played (`play7`): Age of War **17.6**, Effing Meteors **13.2**, Indestructo Copter
**14.0**, Desktop Tower Defense 22.8, Raft Wars 13.8, Paper Airplane 10.0 (10 of 12 windows).

## Where the day leaves the rate (Enyo, Age of War's battle, a second on the screen)

| | nothing touched | under taps on the page |
|---|---|---|
| the stock browser | 31 | 27 |
| this browser, the morning (`sky1`, `sky2`) | 27.4 | 20.1 |
| this browser, the evening (`pen1`) | 27.6 to 28.9 | 23.3 to 25.0 |

What a tap cost here over the stock browser is gone but for a few frames in a hundred: it was our own listener asking
the player, the pen's click waiting for it, and the pump taking a second frame before the first was painted. What
is left is the same with and without a touch: **three or four frames a second that the lane publishes and the screen
does not show** (the card's side: its thread and the system's UI share the core beside the player's with the daemon,
and the frame reader of the measurement). That, and the pen-up that still stands 46 ms at two taps of five on 4 ms
of CPU (`pen1-sky-daemon.txt`), are what comes next.

The three shells and the report: `docs/rounds/t576-games-2026-11-23/`.

## `run18.sh`: the card's adapter shows every frame it is sent (2026-11-23 19:15)

The adapter's own paint log (`tools/device/adapter-log.sh enyo on`, the system's UI started again for it and again
after; `card1-adapter.log`) over an idle minute under taps: **3101 paint messages taken, 3090 paints made** for
them, nearly all of the plugin's rect alone (`partial=1`). The card's host asks the adapter to paint for every frame
the lane publishes. So the three or four frames a second that are published and do not change the screen are lost
after the adapter: in the system's composite of the card, which takes one picture where two frames came too close
together. The frames come uneven because the daemon's main thread is run uneven (REST/DAEMONS, run6).

`run19.sh` (the main thread in UX/APP while a lane is open, once more: it lost in run7 when a lane frame cost 5.5 ms
of CPU on that core; the copy is 1.1 ms now and the tap's waits are gone): below when run.

## `run19.sh`: UX/APP for the main thread once more: worse again (2026-11-23 19:30)

| the daemon's main thread while a lane is open | nothing touched: taken, carried, **on the screen** | under taps: taken, carried, **on the screen** |
|---|---|---|
| in REST/DAEMONS (`rest3`, `rest4`) | 31.7, 31.6, **28.5** and 32.6, 32.6, **27.3** | 26.5, 26.4, **22.6** and 27.2, 27.0, **22.4** |
| in UX/APP (`ux3`, `ux4`) | 32.7, 32.6, **23.5** and 32.0, 31.9, **24.9** | 29.6, 29.6, **16.9** and 28.8, 28.7, **17.4** |

With the copy at a fifth of its cost the answer is the same as in run7, and plainer: in UX/APP the lane publishes
every frame on time and **the system shows three in four**; Desktop Tower Defense as played 20.4 (`play8`) for 22 to
23. Whatever share of the core this thread takes in the system's own group, the system's UI loses, and it is the
system's UI that puts a frame on the screen. **The switch stays off, and this lever is closed**: the daemon's thread
belongs where it yields to the card and the system.

What the day leaves open is therefore small and not of one cause: 28 a second on the screen of the player's 32 with
nothing touched (the stock browser, which has no second process between its player and the card, shows 31), and 22
to 25 under taps (27).
