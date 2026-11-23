# T-576: the daemon's threads held to core 0 (2026-11-22 evening, Enyo, engine 0129): nothing

`run.sh`: Age of War and Raft Wars by turns, three times each way. The screen's changes a second in the windows under
input and in the controls with nothing touched (`CNT`), and the player's share.

| | as shipped (`free1..3`) | the daemon on core 0 (`d0-1..3`) |
|---|---|---|
| Raft Wars, windows | 13.8, 12.1, 12.3 | 12.1, 12.1, 12.9 |
| Raft Wars, controls | 21.1, 18.2, 18.8 | 19.0, 18.7, 19.9 |
| Age of War, windows | 14.1, 14.2, 13.6 | 13.4, 14.3, 14.3 |
| Age of War, controls | 18.6, 19.4, 19.6 | 18.6, 18.8, 18.2 |
| the player's share | 69-80 % | 73-81 % |

Where the daemon's main thread runs changes nothing (the kernel then put the player on core 0 with it as often as
not). With `docs/rounds/t576-pin-2026-11-22/` that is every placement tried: none shipped.
