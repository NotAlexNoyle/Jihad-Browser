# cavekit-device-headroom.md R1 on engine 0126 (2026-11-20)

The Codex review of 2026-11-20 warned that engine 0126 moves each Flash player into webOS's UX/APP CPU group. That is
the system UI's own group, so a page's ActionScript could starve the system (`docs/rounds/review-2026-11-20/README.md`).
R1 says a CPU priority changes only if a measurement shows the system starved. This round measures it. `run.sh`
(`run.sh players` runs the A/B alone) has two parts:

1. **The stress, as on 2026-11-08** (`headroom-stress.sh 600` under `detached-run.sh`, `stallwatch` beside it):
   Learn to Fly 3 in Mochi, YouTube's watch page in Enyo, for 10 minutes. `stress.log`, `stress.host.txt` (the USB
   probe every 10 s), `stress-stallwatch.log`.
2. **Two busy players in two shells, the A/B** (`tools/device/finger/headroom-players.sh 300 [GROUP]`): Bubble Tanks 2
   in Mochi and Bloons TD 5 in Mojo, 5 minutes. Each run reads the players' share of a core, the window server's
   (LunaSysMgr), the web app manager's (WebAppMgr, the process that holds every card), the device's idle share and load,
   and how long the application manager takes to answer. Every 30 s it also times a screenshot. The A/B runs twice with
   the players where 0126 puts them (UX/APP) and twice moved to REST/DAEMONS (the group before 0126), alternating.
   `players-{uxapp,rest}-{1,2}.log` and `.host.txt`.

The first A/B run was void: on CE the window server and WebAppMgr both run as `LunaSysMgr -s`, and only their
`comm` tells them apart. The script found neither process, failed on its first line of arithmetic, and left both
cards running until the next run's start closed them. The script now takes both processes by `comm`, closes the cards
on any exit, and prints the memory guard's lines.

## The stress held

| | 2026-11-08 (0123, the run that held) | 2026-11-20 (0126) |
|---|---|---|
| USB probe | 73 of 73, worst 274 ms | 107 of 107, worst 1720 ms (t=103, swapping before the shed) |
| application manager | 370-460 ms after the shed | 420-1110 ms before the shed, 360-580 ms after |
| screenshot | 1.5-2.4 s | 1.9-2.6 s |
| witness (SCHED_FIFO) | never late | worst 1 ms late |
| the guard | Mochi's player ended, then the watch page stopped | Mochi's player ended at t=127; the watch page kept playing |
| after the shed | load 1.8-3.9, 330 MB available | load 4.1-6.6, 290-320 MB available, the CPUs 92 % busy (the video) |

R1's stress criteria all hold on 0126: every probe answered under 3 s, the application manager answered under 2 s,
the USB link never dropped, and the browser shed load. Only the first two minutes had the player up. The rest of the run
tests YouTube's playback against the system, as the 11-08 run did after its shed.

## The two players: the system is not starved by UX/APP

Medians of 17-21 readings in each run (the last reading of `players-rest-1` is excluded: the guard ended both players
at t=287-304 on a swap burst):

| players in | Mochi's player | Mojo's player | WebAppMgr | LunaSysMgr | idle | app manager | screenshot | load | USB probe |
|---|---|---|---|---|---|---|---|---|---|
| UX/APP (1) | 17 % | 74 % | 41 % | 1-8 % | 0-1 % | 640 ms (390-800) | 1.8-2.4 s | 6.1-9.9 | 80/80, worst 978 ms |
| UX/APP (2) | 17 % | 75 % | 42 % | 1-8 % | 0-1 % | 530 ms (410-760) | 2.0-2.6 s | 7.4-10.2 | 80/80, worst 742 ms |
| REST/DAEMONS (1) | 6 % | 59 % | 58 % | 1-7 % | 1-2 % | 570 ms (410-750) | 1.7-2.6 s | 7.1-11.7 | 80/80, worst 1245 ms |
| REST/DAEMONS (2) | 6 % | 59 % | 58 % | 1-8 % | 1-2 % | 620 ms (430-920) | 1.8-2.1 s | 7.1-8.5 | 80/80, worst 766 ms |

- **The system's own services answer the same in both groups.** The application manager's median answer is 530-640
  ms against 570-620 ms. A screenshot (the window server's work) takes 1.7-2.6 s in both. Every USB probe answered.
  LunaSysMgr took what it needed in both groups: 1 % between screenshots and 7-8 % in the reading that held one.
- **What the group moves is WebAppMgr's share.** In UX/APP the two players take 91-92 % of a core against 65 %, and
  WebAppMgr's share falls from 58 % to 41 %. WebAppMgr holds every web app's card, not only the browser's, so another
  app's card would get that much less while a busy movie plays. Neither the application manager nor the screenshot
  shows it, and this round has no measure of another app's card.
- **The device is saturated either way** (idle 0-2 %, load 6-12) by two busy movies. That is the movies' own demand,
  not the group's.

Verdict: no starvation of the system is measured, so the player stays in UX/APP and the switch stays opt-out
(`JIHAD_PLAYER_CGROUP=0`). WebAppMgr's 41-58 % of a core with two game cards up is the cost of the cards
themselves (the adapters' frame copies), and is a lead for the Mojo shell's 13 % gap
(`docs/rounds/t576-games-2026-11-19/README.md`).
