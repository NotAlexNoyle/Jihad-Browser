# T-576: QWOP's player memory on engine 0126 (2026-11-21, Enyo)

**Read `docs/rounds/t576-qwop-2026-11-21b/README.md` first.** The memory was flat in this run because the runner
knelt at the start and no round ever ended (the picture below is that game), not because of engine 0126: when the
rounds are played the player grows 2.6 MB a minute on any daemon. The preloaded tracer only moved the timing that
decides which game the same keys make.

`run.sh`: QWOP played 10 minutes (`--seconds 300`: 60 windows) on a hand-started Enyo daemon, with
`render/goanna/test/mmaptrace_shim.c` preloaded to count the player's anonymous mappings by caller.

- **The memory did not grow.** The player read 33.2 → 34.0 MB (max 34.6) over the 10 minutes, the rate 19.0 → 18.4
  (`trace.json`, `rss_w`; the soak line "ok"). On 2026-11-14 (engine 0113), the same script grew the player 1.4 MB a
  minute, 32 → 55 MB in 15 minutes, at about 12 frames a second (`docs/rounds/t576-soaks-2026-11-14/README.md`). The
  runner falls in this run too (`trace-qwop-play.jpg`).
- **The shim's summary was lost, not absent** (`mmaptrace.txt`). `run.sh` stopped the daemon before it pulled the
  summary, and `daemon-stop.sh` deletes `/media/internal/jihad-stream`, where the summary is written. This README first
  said the shim "was never active in the player"; that was not shown (the inspector's review, 2026-11-21, F-006:
  nothing strips `LD_PRELOAD` on the way to `plugin-container`). `run.sh` now pulls first, the shim makes its
  directory and says `[mmaptrace] active pid N` in the daemon's log. Its blind spot for a rerun: mozjemalloc maps with
  the raw system call, so the player's `malloc` growth would not show in it. The memory reading above stands either way
  (`rss_w` comes from `/proc`, not from the shim).
- **Open until confirmed:** a 15-minute soak on the job's daemon (not a hand-started one), and a look at whether the
  rounds restart as they did on 11-14. Engine changes since 0113 that could explain it: 0114 (no second tick before a
  draw) and 0126 (the player in UX/APP).
