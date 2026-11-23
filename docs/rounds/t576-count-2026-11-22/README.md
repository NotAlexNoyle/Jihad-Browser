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
on. `run3.sh`: the two by turns, with the daemon's tick lines kept: below when run.
