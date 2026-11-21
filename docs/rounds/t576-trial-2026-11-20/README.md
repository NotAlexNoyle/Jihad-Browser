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
- **The cause: the Mojo card had no composited layer, so WebAppMgr painted it in software.** A stack census of
  WebAppMgr's main thread (`stacksample.c`, 4 s each) shows the Enyo card's paints going through the GPU (libEGL and
  libGLESv2 in 72 % of samples, the thread mostly waiting). The Mojo card's go through software (libPiranha in 87 %, no
  GL). LunaSysMgr leaves accelerated compositing on for every card unless the app is in its settings' blocklist
  (`PrvEnableAccelCompositing`, disassembled). What differs is the DOM: Enyo's `BasicWebView` gives the plugin its own
  layer with `-webkit-transform: translate3d(0,0,0)`, the Mochi shell's `JihadWebView` does the same, and
  `Mojo.Widget.WebView` does not.
- **The fix** (`.jihad-web object { -webkit-transform: translate3d(0,0,0) }` in `app-mojo/stylesheets/jihad-browser.css`).
  With the plugin on its own layer, WebAppMgr's main thread in Mojo sleeps on the static screen (0 % of samples
  running, against 98 %), and WebAppMgr as a whole reads 32 % against Enyo's 33 %. Bubble Tanks 2's minute in Mojo is
  27.2 frames a second (18.4 in the 11-19 round, Enyo 27.0) and Raft Wars' 8.4 (5.2, Enyo 7.2) (`layer-*`). The card
  looks right: the toolbar over the page, the command row at its foot, the movie in place.
- **With the layer alone, a Flash video test failed in Mojo.** The Mojo finger tests with the layer
  (`finger-mojo-layer/`): pan, pinch, rotate, double-tap zoom, field zoom and HTML video controls pass as on 11-16
  (`pan-long-flick` and `pan-speeds` read "known", as before). `flash-video-controls` failed twice: the seek tap came at
  47.4 s and 56.7 s into the 87 s clip, after its 40 s target, and the clip ended at 4.8 frames a second. The same test
  without the layer (`finger-mojo-nolayer/`) passed, with the seek at 34.5 s and 13.5 frames a second at the end. Enyo,
  whose widget gives the plugin the same layer (`finger-enyo-ref/`), passed with the seek at 33.9 s and 24 frames a
  second. Each step that reads the page (`wait text`) asks the daemon's main thread. With the layer, the first such
  reading came at 9.0 s of playback, against 2.2 s without it and 5.2 s in Enyo. So in a Mojo card with the layer, the
  daemon answers late and the video falls behind. What in the Mojo card does that, beside the layer, is next: the
  shell's screen-lock button, shown over a playing video (fixed, translucent, with an opacity transition), is the first
  suspect.
- **The screen lock's fixed parts were it.** Four runs of `flash-video-controls` in Mojo with the layer:

  | the Mojo card | seek tap at | the clip's end | result |
  |---|---|---|---|
  | no layer | 34.5 s | 13.5 fps | pass |
  | the layer, the lock button `position: fixed` (shown while a video plays) | 47.4 s, 56.7 s | 4.8 fps | fail ×2 |
  | the layer, the lock button hidden | 40.5 s | 23.4 fps | pass |
  | the layer, the lock parts on their own `translate3d` layers | 54.8 s | 26.4 fps | fail (and `screen-lock`) |
  | the layer, the lock parts `position: absolute` (as Enyo's) | 31.3 s | 25.1 fps | pass (and `screen-lock`) |

  The harness's steps go through the daemon's command file and log (`fl_inject`, `fl_wait`), not through the card. So a
  late seek means the device was starved, the harness's shell included, while a fixed element stood over the plugin's
  layer. The kept fix (`app-mojo/stylesheets/jihad-browser.css`): the plugin on its `translate3d` layer, and the lock
  button and shield `position: absolute`. The scene does not scroll, and the frames show the button where it stood.

**What was kept, after a reboot** (`post-*`, `finger-mojo-post/`; 2026-11-20 22:20-22:55): Bubble Tanks 2's minute reads
27.8 frames a second in Enyo and 27.8 in Mojo (18.4 in the 11-19 round), and Raft Wars' 8.4 in Mojo (5.2; Enyo 7.2).
`flash-video-controls` and `screen-lock` pass in Mojo. Before it (`finger-mojo-fix/`), pan, pinch, rotate, double-tap
zoom, field zoom, the Flash input lock and the HTML video controls passed in Mojo with the change.

**Trap: the device slows down after an evening of LunaSysMgr restarts.** From about 20:50, after some fifteen
restarts in four hours, every shell played at a third of its rate: Bubble Tanks 2 9.0 in Enyo and 10.6-13.8 in Mojo,
and Raft Wars 0.2-0.8 whatever the stylesheet (`ctl-*`, `fix-mojo*`, `ab-*`). In that state `flash-video-controls`
failed with every variant but one. Nothing at rest explained it: the clocks free (core 0 at 1188 MHz under load,
37 °C), no power-saver, the memory free, no leftover process. A reboot (`reboot` under `nohup` from a dev-sh script; the
three jobs `jihad`, `jihad-mochi`, `jihad-mojo` started by hand; `/tmp/fbstream` pushed again by `finger-run.py`)
restored it. Measure a control in Enyo before believing a regression.

`appmenu-find` failed in Enyo and Mojo alike: since the find commit (`60f6fc46`) the daemon logs a search's length,
never its text (F-163), and the test still waited for `'zebrafind' -> 1`. It now waits for `find (9 bytes) -> 1`.
