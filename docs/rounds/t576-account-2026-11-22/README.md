# T-576: the minute counted like for like (2026-11-22 evening, engine 0129 as committed)

`game-round.py` prints two new lines with `--threads`: `CNT` after every window (the screen's flips and changes in
the 5 s control with nothing touched, and in the 5 s window under the script's input), and `SPAN` at the end (what
the player says it drew, what the daemon took from it and what the plugin lane carried, from the logs over exactly
the stretch the controls and windows span). `acct1`, `acct2`: Enyo. `stock1` (`stock.sh`): the stock browser.

## Where the frames are

| | nothing touched (the controls) | under input (the windows) | the player's thread |
|---|---|---|---|
| **Age of War**, stock | 19.9 a second | 16.6 | 86.6 % of a core |
| Enyo | 19.2, 20.2 | 14.9, 14.6 | 83.2 %, 79.8 % |
| **Effing Meteors**, stock | 15.2 | 12.1 | 91.6 % |
| Enyo | 13.6, 13.3 | 10.7, 10.7 | 83.5 %, 80.3 % |
| **Raft Wars**, stock | 19.4 | (24.4: another state of the game, below) | 82.9 % |
| Enyo | 18.9, 19.1 | 12.2, 12.9 | 84.7 %, 77.6 % |

- **With nothing touched Age of War and Raft Wars run here as in the stock browser** (97 to 101 %). Their deficit is
  under input: Age of War's windows at 89 % of the stock browser's, Raft Wars' at 75 to 84 % of its earlier minutes
  (15.4, 16.4).
- **Effing Meteors is 12 % under in both**, with a player that has 80 to 84 % of a core where the stock one has 92 %.
- The player's own count over the span: 16.8 draws a second in Raft Wars, 20.9 in Age of War, 13.4 in Effing Meteors;
  the daemon took every one (2566 of 2537, 2830 of 2754, 1791 of 1760: the counts' two-second edges), and the lane
  carried 77 to 90 % of them. **Nothing is lost between the player and the daemon**; the rate is the player's.
- Raft Wars' windows flip the screen 19.7 times a second and change it 12.2 times: under a drag the game draws
  frames that hold the same picture (the stock browser's minutes of 2026-11-21 had the same 7 a second between the
  two). A content rate under a drag undercounts both browsers alike.

**The stock browser's Raft Wars minute here is not the game the others played**: 24.4 changes a second in its
windows, over its own controls, where its minutes of 2026-11-21 read 15.4 and 16.4. No picture was kept of it
(`--winshots` moves a game's timing and was left off); not used.

## What stands beside the player (the thread tables of two windows under input)

| | the player's core (1) | the other core |
|---|---|---|
| stock, Age of War | the player 86.6 %, LunaSysMgr 6.2 %, the sound's thread 2.7 % | the card's thread 25.9 %, the frame reader 19.5 % |
| Enyo, Age of War | the player 81.8 %, **the daemon's main thread 13.3 %**, LunaSysMgr 7.9 % | the frame reader 13.6 %, the card's thread 12.6 % |
| stock, Raft Wars | the player 81.8 %, LunaSysMgr 7.9 %, the sound 4.5 % | the card 38.0 %, the reader 21.1 % |
| Enyo, Raft Wars | the player 76.0 %, **the daemon 10.4 %**, LunaSysMgr 10.1 % | the card 19.6 %, the reader 13.4 % |

The stock browser's player is the browser's server itself and draws into the card's buffer. Ours draws in its own
process, and the daemon's main thread copies each frame into the card's slot (`pluginLaneFrame`: the plugin's rect,
1.5 MB a frame, and the message that says it is painted): a tenth of a core and more, which the scheduler puts on
core 1 beside the player (the card's thread is held to core 0 by webOS, and the kernel balances by the tasks'
weights). `docs/rounds/t576-daemon-core-2026-11-22/` is the run that says whether that thread's place is the loss:
the same two games by turns with the daemon's threads held to core 0.
