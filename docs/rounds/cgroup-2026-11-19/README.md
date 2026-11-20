# Engine 0126 (the player in UX/APP): the Flash regression subset, three shells (2026-11-19)

Ten scripts in Enyo, Mochi and Mojo on engine 0126 (`finger-run.py --only flash-input-tap,flash-input-keys,flash-lane,
flash-sound,flash-life-cycles-game,flash-background-card,flash-hostile-plugins,flash-switch,flash-video-h264-360,
memory-guard-task`): `finger-report.md`. 25 of 30 pass; none of the five is the patch's.

- **flash-life-cycles-game, three shells: the script's, not the browser's.** Its first run ever (T-580's scripts were
  written, not run). After `card-close` it sent the next page with `launch`, which only sends a URL to the page the card
  had, gone with the card: no load done for 60 s at each of the twenty cycles, and the session ran out (rc 124). The
  kept frames are the daemon's last picture of the closed card. Its memory mark read no process: `fl_daemon_pid` asked
  upstart for the job's pid, and a round runs against daemon-start.sh's hand daemon with the job stopped. Fixed in the
  tools: a `card-open URL [SECS]` step (a new card of the shell on the URL, its load done), used after each
  `card-close` in the three `flash-life-cycles-*` scripts, and `fl_daemon_pid` reading the hand daemon first. The
  scripts run in T-580.
- **flash-video-h264-360, Enyo:** `vendtime = []`: the page's element read empty once; the line it holds was in the
  log (`vend NetStream.Play.Stop t=20.01`) and the next read of the same page (`venddropped = 56`) answered.
- **flash-video-h264-360, Mojo:** the content rate 12.3 a second against the bar of 13.4 (Enyo 15.1, Mochi 14.6;
  2026-11-17/18: 14.1 to 18.0). The A/B below says the CPU group is not it: the H.264 drops are T-578's open item.

## H.264 360 with the player in UX/APP or moved back to REST/DAEMONS

`video-round.py` with `JIHAD_PLAYER_CGROUP=<group>` (the player's threads written into the group once its picture is
up), the two groups in turn, four runs each (`h264-ab/`; the content rate on the screen over ten seconds):

| shell | UX/APP (0126) | REST/DAEMONS (as before 0126) |
|---|---|---|
| Mojo | 12.8, 10.8, 10.9, 12.2 | 12.6, 12.9, 8.2, 11.8 |

The two groups read the same. (The Enyo arm ran while another device session was started by mistake for two minutes;
its readings are void and not kept.)
