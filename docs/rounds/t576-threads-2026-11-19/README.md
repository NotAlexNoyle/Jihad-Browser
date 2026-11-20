# T-576: the player's share of a core, found (2026-11-19)

The open question of `docs/rounds/t576-games-2026-11-16/README.md`: the player's main thread was runnable nearly all
the time and given 63-70 % of a core (the stock browser's 84-87 %), with a fifth of the device idle. One game,
Achievement Unlocked, Enyo against the stock browser, `game-round.py --threads`.

## The tool

`cputop.c` now reads each thread's switches over the window from `/proc/PID/task/TID/status`: the times it slept of
itself (voluntary) and the times it was put off a core while it could still run (nonvoluntary: preempted), the core it
was on, the ten threads that wake most, and the window sampled every 20 ms for core 1's online share and the clock.
`game-round.py` gained `JIHAD_NO_PC=1` (no 1 kHz program-counter sampler, itself a waker that showed in the
preemptions), `JIHAD_PLAYER_CGROUP=<group>`, `JIHAD_ISOLATE=1`, `JIHAD_KERNEL_KEYS=1` (below), the player's own draws a
second from its readout (`DRAWS`) and the composite rate (`flips`, the fifth field of each `WIN` line).

## What it showed

| run | the player's share | preempted a second | sleeps a second | device idle | its draws / content a second |
|---|---|---|---|---|---|
| stock browser (`stock`, `stock-flips`) | 81-86 % | 87-88 | 0 | 4 % | content 22.0-23.0 |
| Enyo, engine 0125 (`enyo`) | 56-58 % (sampler on), 58-68 % | 590-680 (sampler on) | 14-16 | 22-25 % | content 11.8 |
| Enyo, player reniced to 0 (`enyo-nice0`) | 57-63 % | ~790 (sampler on) | 14-17 | | content 12.0 |

The clock stood at 1188 MHz and core 1 was online throughout in both (no hot-unplug in play). The player hardly ever
sleeps (one wait a frame, 4 % of its time, a futex in libpthread); the rest of its lost time is waiting for a core.

**The cause: webOS's CPU groups.** The kernel has `CONFIG_FAIR_GROUP_SCHED` and webOS's `cpushareholder`
(`/etc/default/cpushareholder`) divides the CPU between cgroups before tasks: UX 7500 shares (UX/APP 10000 under it)
against REST 2500 (REST/DAEMONS 2200, shared by some 270 tasks). The upstart rule `*browserserver` puts the stock
browser's job, and with it its in-process Flash player, in UX/APP beside LunaSysMgr and the web app manager; our
daemons' jobs (`jihad`, `jihad-mochi`, `jihad-mojo`) match no rule and fall to REST/DAEMONS, and every player forked
from them with them. A thread's nice moves its share only inside its group, which is why renicing the player changed
nothing (here and on 2026-11-16).

With the player's threads moved into UX/APP (`JIHAD_PLAYER_CGROUP=UX/APP`; no frame reader, the player's own count,
medians of each minute):

| run | the player's draws a second | the player's share | preempted a second |
|---|---|---|---|
| REST/DAEMONS (`fboff-rest1`, `fboff-rest2`) | 14.3, 14.3 | 66-67 % | 286-310 |
| UX/APP (`fboff-uxapp1`, `fboff-uxapp2`) | 15.6, 14.9 | 71-72 % | 108-165 |
| UX/APP, nice 0 as the stock player (`fboff-uxapp-nice0`) | 16.3 | 72 % | 101 |

**Engine patch 0126** (`plugin-container.cpp`): a Flash player writes itself to `/dev/cpuacct/UX/APP/tasks` at its
start, before its first thread, so every thread inherits the group; `$JIHAD_PLAYER_CGROUP` names another group, `0`
or `none` leaves it. The daemon stays in REST/DAEMONS (cavekit-device-headroom.md R1: a page's script is what starves
the system); the nice is left as inherited (one run at nice 0 is inside the spread). On the device: `enyo-0126`, the
player in UX/APP by itself, 68-74 %, content 12.6 a second on the screen, its draws 15.0.

## What it did not explain, and what does

The share went up by a sixth and the rate by a tenth. Per frame the player still costs more here: about 46 ms of CPU
against the stock player's 37. Two things were measured on the way to that number:

- **Palm pins the system's own processes.** WebAppMgr's threads are in cpuset `/dev/cpuset/cpu0` (cpu 0 only), and
  LunaSysMgr's main thread is put back on cpu 1 whenever cpu 1 is online (a pin to cpu 0 was undone within a second;
  `JIHAD_ISOLATE` therefore could not give the player a core of its own). The player floats and meets LunaSysMgr on
  cpu 1.
- **The system keyboard is up in our minute and not in the stock browser's.** Achievement Unlocked is a keys game:
  the round raises the system keyboard by the double tap on the engaged movie and plays its keys on it; the stock
  browser cannot raise a keyboard over a movie. LunaSysMgr draws that keyboard: on the instrument page with a still
  movie it went from 1.5 % to 10.7 % of a core with the keyboard up and nothing else changed; in play, 24-30 % at
  12.7 shown frames a second (about 19 ms a frame) against the stock browser's 8.4 % at 27.3 (about 3 ms). That is
  LunaSysMgr's work on cpu 1, the core the player needs. (The cards' adapters, ours and the stock one, both live in
  WebAppMgr: the card's blit is not what LunaSysMgr pays for here.)

The same at rest, on the instrument page with a still movie, about 5.6 shown frames a second in each state: LunaSysMgr
1.5 % of a core with the keyboard down and 10.7-11.1 % with it up, in Enyo, Mochi and Mojo alike: about 17 ms more of
LunaSysMgr's work for every frame the card shows while the system keyboard is up. It is the system's composite with
its keyboard, not a shell's.

## The keys from a hardware keyboard: like for like with the stock minute

`JIHAD_KERNEL_KEYS=1` plays a game's keys on the emulated hardware keyboard (`suite/fixtures/kernel-kbd.sh up` first,
`down` after): with a hardware keyboard attached the system keyboard stays down, as in the stock browser's minute.

| run | the player's share | content on the screen | the player's draws |
|---|---|---|---|
| Enyo 0126, system keyboard (`enyo-0126`) | 68-74 % | 12.6 | 15.0 |
| Enyo 0126, hardware keyboard (`enyo-0126-kkeys`, `enyo-kkeys-2`) | 75-84 %, 66-70 % | 16.4, 10.9 | 18.3, 14.1 |
| the same, player on core 1 and daemon on core 0 (`enyo-kkeys-pin`, `-pin-nice0`) | 84-87 %, 86-90 % | 16.5, 16.5 | 17.3, 18.0 |
| stock browser, hardware keyboard (`stock-kkeys`) | 97 % | 22.4 | |

With the keyboard down and the daemon off its core, the player's share is the stock player's (84-90 % against 84-97 %)
and its CPU a frame the same (43-50 ms against 43). Two things are left between the 16.5 and the 22.4:

- **The stock minute is not play.** Its keys reached the game in 3 of 12 windows from the hardware keyboard, and from
  the system keyboard's taps never (the stock browser has no way to raise it over a movie; its 9 of 12 "reacted" there
  were the game's own animation). Flash redraws what changed: a game standing still draws cheaper frames. So the
  stock bar of a keys game is not a reading of the same work, as R3's second criterion says of a title the stock
  browser cannot run.
- **Where the scheduler puts the threads.** Unpinned runs spread from 10.9 to 16.4 on the same build; the two pinned
  ones read 16.5 and 16.5. With the system keyboard up, the player held to core 0 (away from LunaSysMgr, `JIHAD_PIN="1 2"`,
  `enyo-vkb-pin10`, `-pin10b`) read 12.0 and 11.4 against an unpinned 8.5 (`enyo-vkb-free`) and the earlier 12.6: inside
  the spread. No pin is shipped.

## The change on the device

Engine patch 0126 on the three shells (`push-engine-update.sh enyo mochi mojo`); each shell's daemon log reads
`[jihad-npapi-child] cpu group UX/APP: joined` for its players.
