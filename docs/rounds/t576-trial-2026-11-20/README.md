# T-576 trials after the games round (2026-11-20)

`run.sh` runs three sets of trials, with frames and json in this directory:

1. **Motherload's splash stall** (`ml-plain-{1,2,3}`, `ml-kbd-{1,2,3}`; Mochi, 20 s minutes): three runs without the
   emulated hardware keyboard and three with it.
2. **The start steps and the windows** of Age of War, Alien Hominid and Wonderputt (`steps-*`, Enyo, `--steps
   --winshots`).
3. **Where the Mojo shell's 13 % goes** (`thr-{enyo,mojo}-bubble-tanks-2-threads.txt`, `--threads`), followed up by
   hand (below).

## Motherload: the stall does not reproduce

All six runs reached the title in time (first screen 0.0 off its reference), and the player read 44-47 MB. In the
11-19 round, three minutes in eight never got past XGen's preloader, with the player at 37-39 MB. That is 0 stalls in
6 here and 0 in 11 before 11-19. The host's server handles requests in parallel. The stall stays open: the report
names it ("first screen 69.9 off its reference"), and a next one is read with the player's memory and the daemon's
log at that moment.

## The scripts (frames looked at)

- **Age of War does play.** The start reaches the battlefield (`steps-age-of-war-s2`). The game is lost in about 30 s
  ("Defeat!", `w5`). "Play again?" then leads to the menu, where the cycle's old (0.5, 0.54) hit Instructions, and that
  page held the rest of the minute (`w6`-`w11`; every 11-13 to 11-19 round, the stock browser's included). Fixed in
  `tools/host/flash-games.json`: each cycle taps a unit, then Play again (0.5, 0.71), then the menu's Play
  (0.5, 0.48), then Normal (0.5, 0.38), in that order.
- **Alien Hominid** loses its ten lives in about 25 s (`w0`-`w5`), then shows the credits' "PLAY AGAIN?" with GO! at
  (0.25, 0.75). The store link at (0.78, 0.8) is not near it. Its `seq` now taps GO! once a window between the keys.
- **Motherload** runs out of fuel within the minute ("GAME OVER", Continue at (0.5, 0.89)). Its `seq` now taps Continue
  once a window between the keys.
- **Wonderputt plays.** Hole 1 is played and the course rebuilds into hole 2 within the minute (`w7`-`w9`). Its 5 of
  12 reacting windows come from the scene: a ball a few pixels wide on a 750×650 island, and the seconds of the
  rebuild. The script is not at fault. Its rate (12.6 a second against the authored 27) fails either way.

The three fixed scripts are next run in each shell, on both keyboards, and on the stock browser for Age of War's bar.

## The Mojo shell's 13 %: the card repaints the whole plugin at every frame

| reading (Bubble Tanks 2) | Enyo | Mojo |
|---|---|---|
| the player's share of a core (`--threads`) | 57 % | 53-60 % |
| the daemon's main thread | 24-26 % | 19-20 % |
| WebAppMgr's main thread (the process that holds the cards) | 17-18 %, 94 sleeps a second | 57-60 %, 8-16 sleeps a second |
| frames shown a second (the minute) | 25.2 | 17.8 |

- **Where WebAppMgr's time goes in Mojo** (`pcsample` on its main thread, the game's static "Click to Play" screen):
  98 % of samples running, nearly all in `libPiranha.so`, Palm's 2D software rasterizer:
  `PPatternStrip<PColor_0888_PM,…>::DrawCopy` (the frame's copy), `PColorStrip<…>::Draw` (a fill) and
  `PSoftContext2D::DrawSimplePatternRectRotateNoScale`. In Enyo, on the same screen, the thread sleeps.
- **The adapter's paint log** (`<state>/adapterlog`): Enyo paints 53 a second, 205 kpx each (the movie's 500×400 rect,
  1.4 ms a blit). Mojo paints 29 a second, 765 kpx each (the whole 768×996 plugin, 6.4 ms a blit, plus what WebKit
  draws over it).
- **The adapter asks for the small rect in Mojo too.** `[msgp-dirty] partial=1 rect[0,149 500,549]` on every frame.
  A counter added to the adapter's whole-card `invalidate()` (paint-log gated) read 2 calls in 5 s. So WebKit,
  not the adapter, widens each repaint to the whole plugin. Palm's `PluginView::invalidateWindowlessPluginRect` is
  WebKit's plain `repaintRectangle` of the given rect (disassembled from the device's `libWebKitLuna.so`).
- What differs between the cards is their layout. In Mojo the plugin covers the whole card and the toolbar and the
  command row float over it. In Enyo nothing overlaps the plugin.
- **The overlays are not it.** A device-only copy of the Mojo card hid the toolbar 55 s after setup and the command
  row 80 s after. Screenshots confirm each hide. WebAppMgr read 78 % of a core with both overlays, 79 % with the
  toolbar hidden and 78 % with both hidden. The card was put back as the repo has it.
- **Open: why a Mojo card repaints the whole plugin.** In Enyo, on the same static screen, WebAppMgr's main thread
  sleeps while the card is painted 53 times a second. In Mojo the paints run on that thread and cover the whole
  plugin. The hot routine is Piranha's *rotate* blit. The remaining candidates are in how WebAppMgr paints a Mojo
  card (its window settings, the rotation applied in software) and in the Mojo scene's DOM (the scene scroller's clip,
  the scene's background). The next reading is a stack sample of WebAppMgr's main thread (`stacksample.c`) in both
  shells, resolved against the device's `libWebKitLuna.so` and `LunaSysMgr`, which carry symbols.
