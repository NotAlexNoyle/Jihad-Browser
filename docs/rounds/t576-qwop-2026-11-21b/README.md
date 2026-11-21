# T-576: QWOP's player memory, and a wrong turn worth keeping (2026-11-21, engine 0127, Enyo)

QWOP played five minutes a run (`game-round.py enyo DIR --only qwop --seconds 150 --smaps`, 30 windows; the player's
resident memory after each). `run.sh`, `run-shim.sh`, `run-bisect.sh`, `run-trace.sh`, `run-keys.sh`; `<label>.json`.

## What is true

**The memory grows with the game's rounds, and only with them.** The same keys make two different games:

- the runner gets up, runs a metre, falls, the round ends ("you ran 1.4 metres, press space to restart"), Space starts
  the next: `wjob-windows.jpg`, a picture after each of twelve windows. The player grows 2.6 MB a minute (33 → 47 MB in
  five minutes; 33 → 66 MB in the 15-minute soak, `docs/rounds/t576-soaks-2026-11-21b/`), its rate swings between 19
  and 23 a second with a window of 4 to 13 at each end of a round, and those are the windows read as not reacting;
- or he sinks to one knee at the start and shuffles there for the whole run, and no round ever ends:
  `wv10-windows.jpg`. The player stays at 33-34 MB, the rate is one steady number, every window reacts.

Which of the two it is turns on the timing of the first key presses against the game's physics, nothing else: the
player is handed the same key events in both (`keys-wjob.txt`, `keys-wv10.txt`: its own log of the first 24 events).
This is what `docs/rounds/t576-soaks-2026-11-14/README.md` had already found by other means ("only whole rounds grow
it: run, fall, restart"), and the ten flat minutes of `docs/rounds/t576-qwop-2026-11-21/` were the kneeling game.

| run | preloaded | the game | player RSS | rate | reacting |
|---|---|---|---|---|---|
| `job`, `hand`, `v0`, `v4`, `e0128`, `v9` | nothing, or a library that changes no timing that matters | rounds | 32 → 46-48 MB | 17.4-19.8 | 20-28 of 30 |
| `shim`, `v1`, `v2`, `v3`, `v7`, `v7b`, `v10`, `v11` | a library that takes `mmap` or `munmap` from glibc in the daemon | kneeling | 32 → 33-34 MB | 19.2-22.8 | 30 of 30 |

## The wrong turn

The table reads as if a preloaded `mmap` cured a leak, and for four hours it was read so:

1. The tracer preloaded: flat. Nothing preloaded: grows. An empty library: grows. `mmap` or `munmap` handed to the
   kernel by a C wrapper: flat. So "it is the bundled glibc's wrappers".
2. glibc 2.23's `mmap` saves r7 under the stack pointer where the device's glibc 2.8 does not, the player's collector
   is conservative, and its commit routine holds the heap block's address in r7: a mechanism that fitted every row.
   With glibc 2.8's two wrappers preloaded, instruction for instruction (`src/v7.c`): flat.
3. So they were built into the player's program image as engine patch 0128, and **on the job's daemon the player grew
   as before** (`e0128.json`).
4. A library that put the 2.8 wrappers in the player alone (`v9`): grows. In the daemon alone (`v10`): flat. The
   mechanism of step 2 lives in the player, so it was wrong; and a tracer active in the player alone was flat again
   (`v11`), against step 4's own reading.
5. Only then were the pictures looked at: the "flat" runs are another game. A library that takes `mmap` or `munmap`
   in the daemon shifts when the daemon hands the first keys on by enough to put the runner on his knee; that is all
   the eight flat rows have in common.

Engine patch 0128 was withdrawn the same afternoon (the branch, the queue and the pins are at 0127, and the player on
the device is the 0127 one again). What the detour is worth keeping for:

- **A run is the game's pictures before it is a number.** `game-round.py --winshots` and one look would have ended this
  at step 1. A QWOP reading without its frames says nothing about memory.
- **An instrument that changes the result has changed the timing** until shown otherwise, and on a game whose physics
  is chaotic that is enough.
- **A mechanism that fits every row is still a guess** until a run can only come out one way if it is true: step 3
  was that run, and it was made after the patch was written, not before.
- The pieces that are true and may matter another day: the bundled glibc's wrappers do differ from 2.8's in what they
  leave under the stack pointer (disassembly in `src/v7.c`'s header); the player's four heap routines are at
  `libflashplayer.so` + 0x555a30 (decommit), 0x555a70 (commit), 0x555b00 (release), 0x555b20 (reserve); the player
  gives memory back (`v1-qwop-smaps.txt`, the `SMAPM` lines: committed runs with `---p` holes between them).

## What is open

Whether the growth with rounds is the player's own. The stock browser cannot restart QWOP (2026-11-14), so QWOP
cannot say. Red Ball 4 grows the same way as its level starts again (89 → 105 MB in 15 minutes) and the stock browser
does take its keys from a hardware keyboard: `docs/rounds/t576-soaks-2026-11-21c/` reads it in both.
