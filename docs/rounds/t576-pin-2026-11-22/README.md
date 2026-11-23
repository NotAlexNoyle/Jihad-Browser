# T-576: does a core of its own give the player its frames? (2026-11-22 afternoon, Enyo, engine 0129)

The owner, 2026-11-22: the rates under the stock browser's bar are work for now. The lead was the kept thread readings
of 2026-11-21: the stock browser's player has 81 to 85 % of a core, ours 72 to 76 %. Two runs: this directory (a pin
from outside, `game-round.py`'s `JIHAD_PIN`) and `docs/rounds/t576-core-2026-11-22/` (the same done by the engine
itself, built for the run and not kept).

## 1. The pin from outside (`run.sh`; one round of three arms is whole)

`free1` as shipped; `pin1` the player's main thread held to core 1 and every thread of the daemon to core 0;
`ponly1` the player's thread alone held. The player's share is its main thread's over the two sampled windows.

| | Age of War | Raft Wars | Effing Meteors |
|---|---|---|---|
| as shipped | 13.4 a second, the player 74-75 % | 12.2, 72-74 % | 10.8, 78-82 % |
| player to core 1, daemon to core 0 | 15.2, 81-83 % | 13.2, 81-82 % | 7.4 (the pin did not hold, below) |
| player to core 1 | 15.6, 80-81 % | 13.2, 82-83 % | 9.8 (the same) |

**Effing Meteors' pin did not hold**: core 1 was unplugged when the pin was asked (the device idles while the game
loads), the kernel refuses a pin to a core that is off, and the daemon's threads were then all on core 0 with the
player: 7.4.

## 2. The second round is void, and why: the tool held the whole device to one core

`free2-age-of-war`: 4.2 frames a second, spacing p90 646 ms, core 0 busy 100 % and core 1 9 %
(`free2-age-of-war-threads.txt`). `game-round.py` read every thread's core mask before an experiment and put it back
after. **The kernel answers a thread's mask without the cores that are unplugged at that moment**
(`sched_getaffinity`), so a reading taken while core 1 slept said "core 0" for all 330 threads, and putting that
"back" pinned 290 of them to core 0 until something gave them core 1 again. The run was stopped there; every thread
was given both cores back by hand (61 keep one: the kernel's per-core threads, the web app manager's cpuset,
LunaSysMgr's own pin). **Fixed in the tool**: what an experiment held is given both cores at its end, whatever a
reading said before; a cpuset still cuts the mask to its own cores. Nothing before this afternoon was touched by it
(the last `JIHAD_PIN` run was before the device's restart of 2026-11-21, and `free1`'s table has the system's
threads on both cores).

## 3. The engine doing it (`docs/rounds/t576-core-2026-11-22/`)

The drawing thread held itself to core 1 and asked again every two seconds (a build for this run). `hold1`, `hold2`;
between them `none1`, the same engine told to leave the thread alone (`JIHAD_PLAYER_CORE=none`, a daemon by hand).

| | Age of War | Raft Wars | Effing Meteors |
|---|---|---|---|
| held (`hold1`, `hold2`) | 15.0, 14.0; the player 85-86 %, 81-82 % | 12.2, 12.4; 80-82 %, 82 % | 10.8, 11.0; 86-88 %, 84-87 % |
| not held (`none1`) | 14.2; 81-82 % | 12.0; 78 % | 11.2; 78-79 % |

**The hold gives the player 4 to 9 points more of a core and the screen nothing that stands out of the spread.**
All of the day's Enyo minutes together: Age of War 13.4, 14.0, 14.2, 14.8 not held and 15.2, 15.6, 15.0, 14.0 held
(a mean 0.85 apart, 6 %); Raft Wars 12.0 to 13.6 not held and 12.2 to 13.2 held; Effing Meteors 10.8 to 11.2 either
way, whether the player has 78 % or 88 %. A pin costs something it does not show here (LunaSysMgr's own thread lives
on core 1; two players would share it): **not shipped**, as on 2026-11-19. The build was not kept.

## 4. What the same readings did show, and a second thing tried

The player's own two-second readout (the daemon's log, `palm draw` and the lines under it) in Raft Wars' minute:
34 to 44 frames in 2 s, 1.71 to 1.81 s of the 2 inside the player's own loop sources (the game's frames, 38 to 52 ms
each), 2.1 to 2.9 ms a draw, 45 to 61 pumps of the loop around 34 to 48 frames. **The player's thread is in the
game's own frame for 85 to 90 % of the time**: the rate is what Flash's frame costs, and neither a core nor a
shorter wait gives it more.

The wait was tried all the same (`docs/rounds/t576-pump-2026-11-22/`, a build not kept, its change in
`exact-pump.diff`): the plugin process pumps the player's glib loop from its own message loop, 4 ms after each pump's
work ended; the build asked glib when its next timer was due and pumped then, at once when it was due already.
**Worse, a great deal**: Age of War 10.4 and 12.2 a second (15.6 with the old pump on the same build, `old1`), Effing
Meteors 6.4 and 4.6 with gaps of 0.7 to 0.9 s (11.2), Raft Wars 10.8 and 10.2 (12.6), while the player drew as many
frames as before (its own count 16.5 to 17.8 a second). Frames drawn back to back with nothing between them do not
reach the screen. Why was not looked into (a drawn frame's hand-over runs on the same thread, between two pumps: a
guess). Left as it was.

**What the two runs leave**: in every minute the player's own count of draws is above what the screen shows (Raft
Wars 16 to 17 drawn, 12 to 13 shown; Age of War 15 to 17, 14 to 15.6; Effing Meteors 13, 11). The player's count is
over its whole session, menus and loading included, so the two are not yet a like-for-like reading; one that is
(draws, the lane's frames and the screen's changes over the same two minutes) is the next thing to make.

(Two readings of the sampler that mislead. Its hottest address, a fifth of the samples at `clock_gettime` in libc,
is no cost: for a thread that is running, `/proc` gives the place of its last entry into the kernel, so a system
call made often is over-counted; by library the samples are 70 % the player's own code. And "running 97 %" is the
thread's state, which says nothing of what it runs.)
