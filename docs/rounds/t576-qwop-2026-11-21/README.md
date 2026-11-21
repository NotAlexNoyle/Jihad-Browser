# T-576: QWOP's player memory on engine 0126 (2026-11-21, Enyo)

`run.sh`: QWOP played 10 minutes (`--seconds 300`: 60 windows) on a hand-started Enyo daemon, with
`render/goanna/test/mmaptrace_shim.c` preloaded to count the player's anonymous mappings by caller.

- **The memory did not grow.** The player read 33.2 → 34.0 MB (max 34.6) over the 10 minutes, the rate 19.0 → 18.4
  (`trace.json`, `rss_w`; the soak line "ok"). On 2026-11-14 (engine 0113), the same script grew the player 1.4 MB a
  minute, 32 → 55 MB in 15 minutes, at about 12 frames a second (`docs/rounds/t576-soaks-2026-11-14/README.md`). The
  runner falls in this run too (`trace-qwop-play.jpg`).
- **The shim wrote nothing** (`mmaptrace.txt`): it was never active in the player. So the reading is the plain one.
- **Open until confirmed:** a 15-minute soak on the job's daemon (not a hand-started one), and a look at whether the
  rounds restart as they did on 11-14. Engine changes since 0113 that could explain it: 0114 (no second tick before a
  draw) and 0126 (the player in UX/APP).
