# T-576: the player's loop pumped when its next timer is due (2026-11-22 evening, Enyo): worse, not kept

The whole account is `docs/rounds/t576-pin-2026-11-22/README.md`, section 4. `run.sh`: `exact1`, `exact2` the build
with the change (`exact-pump.diff`), `old1` the same build with `JIHAD_PLUGIN_PUMP_EXACT=0`.

| | Age of War | Raft Wars | Effing Meteors |
|---|---|---|---|
| the pump when the timer is due | 10.4, 12.2 a second | 10.8, 10.2 | 6.4, 4.6 (spacing p90 658, 854 ms) |
| the pump 4 ms after the work (as shipped) | 15.6 | 12.6 | 11.2 |

The device runs the committed engine again (queue 0001-0129, rebuilt and pushed after this run).
