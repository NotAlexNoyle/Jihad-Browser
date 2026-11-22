# T-576: the drag and hold games read again (2026-11-21 afternoon, engine 0127)

`run.sh`. The rest of the round stands as read on 2026-11-19/20 (`docs/rounds/t576-games-2026-11-19/`), copied here;
these minutes replace theirs. `report.md` is `game-report.py` on this directory: fail 48, limit 21, pass 42 (it was
51 / 21 / 39 before Fantastic Contraption's script was fixed). Superseded the same night by the round on engine 0128,
`docs/rounds/t576-games-2026-11-21b/`.

**Two faults of the round tool, found by its pictures:**

- **The stock browser's "in play" minutes of the drag games were menus.** It has no gesture lock: a drag pans its
  page, and Raft Wars (25.0 a second), Paper Airplane (18.6) and Ragdoll Cannon 2 (20.4) had been read on their title
  screens. On a page that cannot be zoomed and does not scroll (`flash-serve.py ?fit=1`) isis's adapter hands the pen
  straight to the page: **Raft Wars plays there at 16.4 a second, Paper Airplane at 6.6** (`stock-<game>-windows.jpg`).
  Ragdoll Cannon 2 stays on its menu and Fantastic Contraption shows a flat grey there (on the plain page its first
  screen never matches either, while the frame reader counts 10 changes a second): for those two the bar is this
  browser's software path, as R3 says.
- **The round raised the system keyboard for every locked game**, drag and hold games too (the double tap that takes
  the lock), and LunaSysMgr's keyboard costs about 17 ms a shown frame. A person locks a movie by a tap. With the lock
  taken by one tap and no keyboard: Indestructo Copter 10.2 → 13.4 a second in Enyo, Raft Wars 7.2 → 10.2, Ragdoll
  Cannon 2 7.0 → 8.4.

**Fantastic Contraption's minute stood on a dialog.** "Skip Tutorial" ends in "Victory!", and every drag of the
minute fell on it (`enyo-fantastic-contraption-windows.jpg` of the first run, kept as
`docs/rounds/t576-windows-2026-11-21`'s reason). Continue, the next level's hint closed, then START and STOP by turns
and a drag in the build area: 12 of 12 windows, software path 8.4 a second, Enyo 17.8, Mochi 17.2, Mojo 16.0.

| game | stock in play | software path | Enyo | Mochi | Mojo |
|---|---|---|---|---|---|
| Raft Wars | 16.4, p90 58 | 4.8 | 10.2, p90 94 | 9.0 | 9.2 |
| Paper Airplane | 6.6, p90 116 | 4.2 | 6.2, p90 178 | 5.8 | 6.4 |
| Indestructo Copter | 14.4, p90 87 | 10.0 | 13.4, p90 117 | 12.0 | 12.8 |
| Helicopter | 23.2, p90 53 | 22.2 | 24.2, p90 51 | 23.6 | 24.0 |
| Ragdoll Cannon 2 | not in play | 3.0 | 8.4 | 7.4 | 7.4 |
| Fantastic Contraption | not read | 8.4 | 17.8 | 17.2 | 16.0 |

Raft Wars' gap is `docs/rounds/t576-raft-2026-11-21/`: the frames were lost after the player, at every drag.
