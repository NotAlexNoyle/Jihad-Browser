# Known issues

Everything above was measured on a TouchPad. Here's what doesn't work yet, or works with a catch.
Site-by-site details, with causes and what was tried, are in `docs/MODERN-WEB.md`.

- **Only the TouchPad** has been tested (on webOS 3.0.5, then webOS CE 3.1.0; every test is run by tools on the device, `docs/FINGER-TESTS.md`); the TouchPad Go runs the
  same binaries at the same resolution and is covered by that equivalence, not by a device test. Other webOS 3 devices should work and have
  not been tried.
- **The TLS fix covers Jihad only.** The stock browser, Mail and the system services still use the
  device's own OpenSSL; the [webOS Archive guide](https://docs.webosarchive.org/site/modern-tls/)
  covers those. Keep the clock set: certificate checks need the right date. howsmyssl.com's one
  "improvable" mark is post-quantum key agreement, which the engine does not have.
- **Frame rates are the device's.** Drawn on the GPU, a simple page pans at 30-36 frames a second
  and desktop Wikipedia at 23-24 (its two pinned side panels are drawn again for every frame); the
  first frame at a new zoom comes within a quarter of a second most of the time. Mochi's text can
  look soft at some zoom levels.
- **WebGL is version 1 on a 2011 GPU.** A 480-pixel spinning cube draws at 21-25 frames a second
  and reaches the card at about 20 (a smaller canvas reaches the card faster); four extensions desktop browsers offer are missing
  (`ANGLE_instanced_arrays`, `WEBGL_compressed_texture_s3tc`, `EXT_blend_minmax`,
  `EXT_shader_texture_lod`).
- **Modern single-page applications are slow.** A page built as one large script (GitLab, Reddit's
  login page, DuckDuckGo's full results page) takes tens of seconds of script on this CPU, and the
  page is frozen while it runs.
- **YouTube works, but it's heavy.** Its mobile watch page keeps one of the two cores busy for as
  long as it's open and grows past 200 MB. By default its video is decoded in software, at 360p in
  the upright card (YouTube offers no quality taller than its player's box), and drops 15 to 28 % of
  its frames. The TouchPad's hardware H.264 decoder is built in and off by default while its last
  checks run (Settings, Hardware video decoding): with it on, YouTube in landscape full screen plays
  480p and drops under 2 % of its frames in all three interfaces (`docs/rounds/t697-2026-12-06`).
  When a video ends nothing else plays by itself.
- **Video in a page is decoded in software unless the hardware decoder is on.** In software a
  480-row H.264 video drops 55 to 78 % of its frames on this CPU; with the hardware decoder one
  started on a loaded page drops 1 to 2 %, one started while its page is still loading 10 to 14 %,
  and a 720-row one 36 to 70 % (`docs/rounds/t695-2026-12-05`). A seek takes about a second with
  either. A video's full screen is left by the page's own control: the TouchPad has no Back gesture,
  and webOS takes a keyboard's Escape as its Back.
- **Two heavy cards don't fit.** A big Flash game beside a YouTube page pushes a 1 GB tablet, with
  the system's own memory already swapped out, into swapping so hard that the flash chip's queue
  stalls every process on it — the freeze and the dropped USB link of early November. The guard now
  cuts the browser back at the first sign (the game's player, then the page), and the tablet stays
  responsive; what you see is the game stopped and the page replaced by a notice with a link back.
- **Stopping a runaway page isn't free.** When the memory guard steps in, the tablet can hang for
  a few seconds while the system pulls its own memory back from swap.
- **Sites built as ES-module applications** load their frame but not every script-driven part
  (GitHub's commit list and README, Mastodon's timeline): the engine's module loading is behind
  them.
- **DuckDuckGo's full results page** shows its results, with its slide-out menu standing open at
  the top: the page is wider than the window and the card shows the strip past the edge where the
  page parks the menu. DuckDuckGo Lite, the default search, has no such page.
- **Some bot checks still refuse the engine.** Akamai's (eBay) and Reddit's login gate on
  old.reddit.com do, with any identity. Startpage's search works after its proof-of-work check,
  which takes about four minutes on this CPU the first time and then holds for a week.
- **What no shim covers:** CSS container queries, `backdrop-filter`, `content-visibility` and
  `Intl.Segmenter`. A page that needs one of those shows it.
- **`palm-install` skips the install scripts**, so a package installed with it does not work. Use
  Preware, WebOS Quick Install or `push-variant.sh`.
- **Flash Player is the device's own** and is not distributed with Jihad; a device without it has
  no Flash.
- **Flash Player 10.3 is from 2011.** Movies made for Flash Player 11 and later may show nothing or
  crawl (Run 3, QB Typing, Learn to Fly 3 at about a frame a second). The stock browser does the same
  with them.
- **A Flash movie in a card behind another one can go quiet** while the front card plays sound.
  Being looked at.
- **A few Flash games show slightly fewer frames than in the stock browser.** Of 37 games in the
  three interfaces (111 minutes of scripted play), 71 hold the stock browser's rate and spacing, 19
  fall short and 21 are games the device's Flash Player cannot run in any browser. The ones that
  fall short are within a frame or two a second (Raft Wars 13 to 15 against 16, Age of War 15 to
  17.6 against 17.4) or hold the rate with less even spacing: three or four frames a second reach
  the card and are not shown (`docs/rounds/t576-games-2026-11-23`, `docs/rounds/t576-count-2026-11-22`).
- **A Flash H.264 video's sound can trail its picture for its first seconds.** In about one start
  in three in Mochi and Mojo (rarely in Enyo) the device's Flash Player writes a little more silence
  before the sound, and for the first 12 to 14 s the sound comes 105 to 160 ms after its picture,
  past the 125 ms at which a lag can be noticed; after that it is in sync
  (`docs/rounds/t584-2026-11-27`).
- **A Flash video on a page that keeps changing** (a counter beside the clip, a busy chat) drops
  frames at each change: 17 to 19 of a 24-frame clip's frames a second, against 22 to 23 on a page
  that stands still (`docs/rounds/t578-lane-2026-11-22`).
- **Copy Image's picture pastes into Jihad's cards only.** webOS's clipboard carries text, so
  another app pastes the image's address. The image menu (Copy Image, Copy Image Address, Copy To
  Photos, Set Wallpaper) is proven on webOS CE 3.1.0; on stock 3.0.5 it waits for a device
  (`context/kits/cavekit-image-menu.md` R6, `docs/IMAGE-MENU-CALLS.md`).
- **A text-message link opens Messaging at its list.** On webOS CE 3.1.0 the Messaging app reads no
  number or text from a link, so an `sms:` link opens the app, not a new message to that number.
- **Very long email links are cut.** A `mailto:` link is handed to the Email app at 8 KB at most, its
  body cut at a whole character; one whose addresses alone are longer opens nothing, and after your
  tap the card says "This link is too long to open." A page that asks before you leave it ("leave this page?")
  asks before an email or phone link opens its app too.
- **Eaglercraft doesn't play yet.** EaglercraftX 1.8.8 gets past its launch, but its start takes
  15-20 minutes: its Java longs run as JavaScript BigInts, which this engine runs about sixty times
  slower than numbers. On the way it can run the tablet out of memory, and then the memory guard
  stops the page (`docs/rounds/t666-2026-11-18`, `docs/rounds/t672-2026-11-19`). Making BigInt fast
  is planned for after the rest of the browser.
- **Mojo with a hardware keyboard: Ctrl acts as Sym.** Mojo reads the Ctrl key as the phones' Sym
  key, so Ctrl over one of the Mojo interface's own text fields can open its accent picker (Ctrl+F's
  release over the find bar no longer does). Enyo and Mochi don't do this.
