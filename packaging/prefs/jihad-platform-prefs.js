// Jihad Browser — platform prefs (what this DEVICE is). Copyright 2026 NotAlexNoyle. MPL-2.0.
//
// THE single source of these values: appended to goanna.js by BOTH the device bundler
// (build/webos-oe/make-device-bundle.sh) and the desktop build (build/desktop/build-goanna.sh),
// exactly as packaging/prefs/jihad-addon-prefs.js is. The sharing is the point — prefs that
// only existed on one side is how the desktop loop ended up unable to exercise features that
// worked on device, and vice versa.
// --- JIHAD platform prefs ---

// W3C TOUCH EVENTS: ON, not autodetected.
//
// The engine default is 2 = autodetect (modules/libpref/init/all.js), and its own comment says
// autodetection "is currently only supported on Windows and GTK3". This build is
// cairo-headless: there is no GTK, so autodetect finds no touch device and settles on OFF.
//
// The result is a browser that reports no touch support on a machine that has no other kind of
// input. Measured 2026-08-04: a page with touchstart/touchmove/touchend listeners received
// NOTHING from a fully wired multi-point touch dispatch — the events were suppressed before
// they reached the document. Anything that feature-detects `'ontouchstart' in window`, and
// every touch-driven site, silently takes its no-touch path.
//
// 1 = enabled unconditionally. That is the honest answer for a TouchPad, and it is also right
// for the desktop harness, whose whole job is to stand in for the device.
pref("dom.w3c_touch_events.enabled", 1);

// --- about:preferences rows that the GRE honors but ships no default for -----------------
// Both are read directly by platform code with a fallback, so they WORK with no browser app
// above the engine — they simply have no default pref entry, which made about:preferences
// show them as "not available in this build". Shipping the upstream defaults makes the rows
// live without changing behaviour.
pref("privacy.donottrackheader.enabled", false);   // necko sends DNT when true
pref("places.history.enabled", true);              // Places records visits when true

// --- date/time inputs: OFF, deliberately (cavekit-gre-widgets.md R2) ---------------------
// `dom.forms.datetime` defaults TRUE in this GRE, which makes <input type="date"> render as a
// date field whose picker is a XUL popup — a separate display root, the same class as the
// <select> dropdown and the about:addons tools menu. Measured on device 2026-08-05: tapping a
// date field opened NO popup (popups=0 before and after), so the field looked editable and was
// not. R2 names that outcome the worst of the three available, so the feature is turned off
// rather than left half-working: with this false the input degrades to a plain text field,
// which the VKB and the engine's own editing keys already handle.
// To revisit: route the picker card-side the way <select> is (cavekit-ui-shell.md R5), or make
// the popup composite (cavekit-offscreen-rendering.md R7); then flip this back and re-measure.
pref("dom.forms.datetime", false);
pref("dom.forms.datetime.timepicker", false);   // already the default; pinned so it cannot drift
pref("dom.forms.datetime.others", false);       // month/week — same story, same reason

// --- prefs that back an about:preferences ROW: SHARED, not device-only -------------------
// Moved here 2026-08-10 (T-111, cavekit-gre-widgets.md R7) out of the inline low-RAM heredoc in
// build/webos-oe/make-device-bundle.sh, which only the DEVICE build ever appended. Everything
// below is read by a row in packaging/prefsui/content/preferences.js, so a value that exists on
// one side only makes about:preferences a different page on each — the exact drift R7 forbids.
// The rest of that heredoc (surfacecache, JS GC water marks, media cache,
// max-persistent-connections-per-server, bfcache viewers, initialpaint delay, storage.synchronous)
// backs NO row and DELIBERATELY stays device-only: those are 512 MB / ARM numbers, and a desktop
// harness that GCs at a 32 MB heap and caps its surface cache at 32 MB is not standing in for the
// device, it is simulating a memory ceiling the host does not have.
//
// READ FROM SOURCE, NOT MEASURED — no device and no build was involved in this move, and two
// things in the kit's own wording were WRONG when checked against the tree:
//   * ELEVEN prefs back rows, not nine. Taken by intersecting the heredoc's pref names with the
//     `pref:` keys in preferences.js, so it is a complete list rather than a sample.
//   * Only THREE of the eleven ever rendered as "not available" on desktop — `prefExists()` is
//     `getPrefType() != PREF_INVALID` (preferences.js), and only these three have no default
//     anywhere in the GRE (grepped `pref("<name>"` across third_party/uxp):
//     general.smoothScroll (the GRE ships only its `.mouseWheel`/`.pixels`/… sub-prefs — the
//     master bool is a Firefox app pref), browser.sessionhistory.max_entries, and
//     browser.cache.memory.capacity, whose default is COMMENTED OUT at all.js:71.
//     The other EIGHT do have upstream defaults, so their rows were never disabled on desktop —
//     they silently showed the STOCK value instead. That is the quieter and more misleading half
//     of the same bug: a row that reads "not available" at least announces itself.
//
// These are the TouchPad's values on purpose, on both sides. The desktop build's job is to stand
// in for the device — the same argument dom.w3c_touch_events.enabled is set on above — and a
// harness running a 256 MB disk cache with an uncapped refresh driver cannot reproduce what the
// device does. The stock value each one overrides is named so the next reader can see the delta
// without opening all.js.
// Selection colours. There is no native theme in this build (headless widget), so the engine
// takes them from its stand-in palette — which has no entry for the TEXT-selection colours and
// answers white for every one it does not list: selected text was white on white. Measured on the
// device 2026-10-01: a find-in-page hit drew as a solid white box with the word gone, in all three
// shells. These are the stand-in palette's own `highlight` / `highlighttext` pair for a normal
// selection, the stock green for the "attention" selection find-in-page uses, and the stock
// magenta for highlight-all.
pref("ui.textSelectBackground", "#3399ff");
pref("ui.textSelectForeground", "#ffffff");
pref("ui.textSelectBackgroundDisabled", "#b0b0b0");
pref("ui.textSelectBackgroundAttention", "#38d878");
pref("ui.textHighlightBackground", "#ef0fff");
pref("ui.textHighlightForeground", "#ffffff");

pref("general.smoothScroll", false);                 // no smooth-scroll compositing (no GRE default)
pref("browser.sessionhistory.max_entries", 20);      // bound history depth (no GRE default)
pref("browser.cache.memory.capacity", 16384);        // 16 MB in-RAM HTTP cache (no GRE default)
pref("layout.frame_rate", 30);                       // cap the refresh driver at 30 Hz (GRE: -1)
pref("image.animation_mode", "once");                // animate GIFs once, not forever (GRE: "normal")
pref("network.dns.disablePrefetch", true);           // no speculative DNS (GRE: false)
pref("network.prefetch-next", false);                // no speculative page prefetch (GRE: true)
pref("network.http.max-connections", 32);            // fewer sockets = less buffer RAM (GRE: 256)

// Disk cache. 50 MB is isis's own CacheMaxSize — the number the people who shipped this browser
// on this hardware chose — and smart-sizing stays OFF because cache2 sizes itself from FREE
// space, so a 10.2 GB partition would claim GBs. WHERE the cache lives is not decided at a pref:
// see render/goanna/JihadRuntimePaths.h and the long comment in make-device-bundle.sh for the
// cryptofs/VFAT reasoning, which is device reasoning and stayed there.
pref("browser.cache.disk.enable", true);
pref("browser.cache.disk.capacity", 51200);          // 50 MB (GRE: 256000)
pref("browser.cache.disk.smart_size.enabled", false); // never autosize from free space (GRE: true)

// HAZARD for whoever edits this file next, and it is asymmetric between the two builds.
// The device bundler wipes its whole $OUT and re-copies goanna.js every run (`rm -rf "$OUT"` at
// the top of make-device-bundle.sh), so its `grep -q 'JIHAD platform prefs'` guard can never be
// true and an edit here always lands. The DESKTOP build appends into
// out/obj-jihad-goanna/dist/bin/goanna.js in place under the same guard, so if a `mach build`
// does not rewrite that file, an edit to THIS file is silently not re-appended. Check for the
// value, not the marker, before concluding the desktop dist has what you just wrote.

// --- HTML5 media: ON, because it WORKS — measured on the device, per format ------------------
// (cavekit-gre-widgets.md R1 "codec reality" + R7. Device-measured 2026-10-01 on webOS CE 3.1.0
// with render/goanna/test/jihad-codecs.html; this block replaces the 2026-08-10/08-15 text, which
// said "VP8 plays" before it did and "no engine audio" after there was.)
//
//   plays to the end   VP8/WebM, VP9/WebM, Theora/Ogg, VP8+Vorbis/WebM (picture and sound),
//                      Vorbis/Ogg, Opus/Ogg, WAV, FLAC
//   refused cleanly    H.264/MP4, MP3, AAC — canPlayType "" and MEDIA_ERR_SRC_NOT_SUPPORTED at
//                      load, because ffvpx is built with CONFIG_H264_DECODER 0, CONFIG_MP3_DECODER 0
//                      and CONFIG_AAC_DECODER 0 and the device has no system libavcodec to fall
//                      back to. A missing DECODER, not a defect, and the refusal is the behaviour
//                      we want: nothing is advertised that cannot play.
//
// So nothing media-related is turned off here, and this block is the "working, with the reason
// recorded" half of R7. Three things made that true, none of them a pref:
//   1. <video> past the first second — an engine fix (BasicPlanarYCbCrImage::CopyData reported
//      failure for a successful copy under delayed conversion; every clip died with
//      MEDIA_ERR_DECODE after 10-60 frames until 2026-10-01).
//   2. Audio output — the cubeb PULSE backend (mozconfig --enable-pulseaudio), with the daemon
//      routing its stream to the speaker at the system media volume (context/impl/
//      impl-audio-backend.md). The ALSA backend that preceded it was policy-muted on this platform.
//   3. FLAC — ffvpx (libmozavcodec/libmozavutil) is dlopen'd at runtime and was built but never
//      SHIPPED until 2026-10-01, so FLAC was advertised ("maybe") and failed every load. It is
//      the one format with no other decoder. make-device-bundle.sh now bundles both files.
//
// media.webm.enabled is already the default; it is pinned so a future trimming pass cannot take
// the main video path silently. media.mp4 is deliberately left alone: H.264 is refused by the
// decoder chain regardless, and that refusal is correct.
pref("media.webm.enabled", true);

// VP8/VP9 GO TO LIBVPX, FLAC STAYS ON FFVPX (cavekit-lowpower-uxp.md R4, T-558; engine patch 0093).
// ffvpx's ARM tree has no NEON for VP9, libvpx has. Measured 2026-11-10 on a clean profile, three
// runs of a 30 s clip each side (docs/research/lowpower-uxp.md §5): 360p dropped 37-78 frames with
// ffvpx against 0-23 with libvpx; 480p 855-891 of 900 (unwatchable) against 45-87. Turning ffvpx
// off whole (media.ffvpx.enabled=false) loses FLAC, the one format nothing else decodes, so the
// engine got a narrower switch: with it false ffvpx declines VP8/VP9 and the next module takes them.
pref("media.ffvpx.vpx.enabled", false);

// A <video>'s pictures are shown this far ahead of the sound's clock (engine 0148, the video sink). A frame leaves the
// daemon some 100 ms before it is on the TouchPad's screen (the compositor, the card, the system's compositor): the
// sound was heard 103 to 111 ms BEFORE its picture at the median, hardware and software decoding alike, where
// cavekit-youtube-acceleration.md R1 allows 100 either way; with 110 the median was 1 to 10 ms after the picture and
// the earliest sound 57 ms before (docs/rounds/t695-2026-12-05, hw3 and hw6). 125: the middle a little on the side a
// person notices least (a sound late, not early).
pref("media.jihad.video-lead-ms", 125);

// The decoded pictures the media state machine keeps ahead for a HARDWARE video decoder: upstream 3 (meant for frames
// in GPU memory), the software queue's 10 here. Ours are ordinary images, and three pictures (100 ms) ran out at any
// pause of the reader or the main thread: at 480 rows a 30 s play dropped 146 to 180 frames with 3 and 100 to 112
// with 10, three runs each way (docs/rounds/t695-2026-12-05, hw15; T-695's first review, F-005).
pref("media.video-queue.hw-accel-size", 10);

// The TouchPad's hardware H.264 decoder (engine 0145, cavekit-youtube-acceleration.md R1): off, as the engine's own
// default (MediaPrefs.h) has it, until R1's criteria are met; turning it on by default is a decision of its own. Written
// here so the Settings page's "Hardware video decoding" row (General, Browsing) finds the pref: the engine declares it
// only in code, and a row whose pref has no entry is shown as not available. The value is the engine's, so nothing
// changes. Read when a video loads, so the row applies to the next video with no restart.
pref("media.jihad-omx.enabled", false);

// A page's element in full screen (a <video>'s own button; YouTube's): off in the engine's defaults (a browser's own
// prefs turn it on), and this embedding refused it besides (engine 0149: done inside the card's view, the card told to
// hide its bars; the card's back gesture leaves it). A user's gesture is still needed to ask for it.
pref("full-screen-api.enabled", true);

// WHY AN UNDECODABLE CLIP NEEDS NO WORK FROM US: the GRE degrades visibly and the assets ship.
// videocontrols' error branch shows its status overlay with the label picked off
// video.error.code ("Video format or MIME type is not supported.") — seen on the device for an
// H.264 <video> and, since the 2026-08-16 videocontrols change that stopped suppressing the
// overlay for audio-only content on a real error, for an MP3 <audio> too.
//
// THE CODEC PREFS ARE CONTAINER-SCOPED, NOT TRACK-SCOPED — recorded because it is why a pref was
// never the answer to an audio problem: media.ogg.enabled carries Theora as well as Vorbis and
// media.webm.enabled carries VP8, so audio cannot be turned off without taking video with it.

// FLASH ON/OFF (cavekit-addons-extensions.md R7, owner decision 2026-10-02). One stored value:
// 2 = on, 0 = off. It is given a DEFAULT here for two reasons: the settings page only offers a
// row for a pref that exists (a row for an unknown pref is shown inert), and the card switch
// reads the same value through the variant's Luna service. The plugin itself is not shipped —
// the daemon scans the device's own plugin folder — so with no Flash installed this is a
// switch for something absent, and the card says so rather than hiding it.
pref("plugin.state.flash", 2);

// PROXIES AND webOS's CERTIFICATES (cavekit-proxies-certs.md, the owner, 2026-10-13).
// No proxy by default. The engine's own default, 5 ("use the system proxy"), reads GNOME's
// settings, which this headless build does not have, so it went direct while saying otherwise;
// webOS's own proxy setting is a choice on the settings page (jihad.proxy.mode "webos"), which
// components/jihadProxy.js follows.
pref("network.proxy.type", 0);
pref("jihad.proxy.mode", "none");          // none | webos | relay | webone | manual | pac
pref("jihad.proxy.webone.host", "");
pref("jihad.proxy.webone.port", 8080);
// The Riverstone Relay's CA: trusted only when chosen, and only while the Relay is in use (R2).
pref("jihad.proxy.relay.trust_ca", false);
// Trust the CA certificates webOS has that HP's image did not (a community update, Certificate
// Manager), other than ones Mozilla removed (R4). components/jihadCerts.js.
pref("jihad.security.webos_certs", true);

// --- The modern web on the device (cavekit-modern-web.md R2) ---
// UXP stops a content script after dom.max_script_run_time seconds (15) and asks the user. On the
// TouchPad's 1.2 GHz ARM, pages that finish in 3 s on a desktop take 20-40 s (The Verge's Next.js
// chunk brought the dialog at 15 s on 2026-10-15), so working pages were interrupted. 60 s keeps
// the guard for runaway scripts (render/goanna/test/jihad-busy.html still brings it) and lets slow
// pages finish. Never 0: that removes the guard.
pref("dom.max_script_run_time", 60);

// --- Content blocking (cavekit-content-blocking.md) — components/jihadContentBlocker.js ---
pref("jihad.blocking.enabled", true);      // refuse loads from EasyList/EasyPrivacy hosts
pref("jihad.blocking.cosmetic", true);     // hide the frames adverts leave (EasyList's generic rules)
pref("jihad.blocking.log", false);         // a daemon-log line per refusal (the matched list entry); off: it churns the capped log
pref("jihad.blocking.trace", false);    // a daemon-log line per load asked of the policy, taken or refused, with its type: what a page does while it looks idle; off: hundreds a minute
pref("jihad.blocking.lastUpdate", 0);      // seconds; the lists are refreshed at most every 4 days
pref("jihad.blocking.lastAttempt", 0);     // seconds; a failed attempt waits a day
pref("jihad.blocking.versions", "");       // "<easylist version>/<easyprivacy version>" in use
// What a content policy never sees (inspector F-18): DNS prefetch and speculative connections
// happen before any load is asked for. Off, so a listed host is not contacted at all.
pref("network.dns.disablePrefetch", true);
pref("network.http.speculative-parallel-limit", 0);

// --- Garbage collection on the device (cavekit-modern-web.md R6, performance; 2026-10-15) ---
// The GC log on jihad-jsbench.html showed every page's stalls to be NON-incremental full
// collections at the engine's default allocation threshold (30 MB): five to seven per benchmark
// run, 0.7-3.9 s each, 2.7-3.1 s of stalls a run. Measured on the TouchPad (Mojo, no lists):
//   30 MB: objects 2M 3,862 / 2,940 ms, strings 200k 612 / 510 ms — 5-7 full collections
//   96 MB: objects 972 ms then 9,678 ms (an incremental collection landed inside the test)
//  160 MB: objects 1,584 / 1,012 ms, strings 852 / 522 ms, regex 190 / 204 ms — no full collection
// 160 MB was tried first and ran the device out of memory within one page of the second round
// ("Sorry, too many cards": the Mochi daemon at 214 MB resident — the heap may grow to the
// threshold before a major collection, and three daemons share 1 GB with LunaSysMgr). 64 MB:
// double the engine's default, well under the engine's own 128 MB high-water mark, and the
// daemon's low-memory guardrail (EngineHost.cpp, 48 MB available) stays the safety net. The
// round's per-visit RSS watches it; the benchmark at this value is in the ledger.
pref("javascript.options.mem.gc_allocation_threshold_mb", 64);

// --- The browser's identity (cavekit-modern-web.md R3; the owner, 2026-10-16: "52.9 by default but
// adjust based on the needs of the page") — components/jihadUserAgent.js ---
pref("jihad.ua.learn", true);              // learn a site whose bot check turns the page away (cf-mitigated: challenge)
pref("jihad.ua.modernHosts", "");          // the learned sites (base domains), persisted
pref("jihad.ua.modern", "Mozilla/5.0 (X11; Linux armv7l; rv:128.0) Gecko/20100101 Firefox/128.0");   // the identity they get
// The component's own rules, "site=identity;…", header and script together (the daemon's table in
// EngineHost.cpp sets the header only). youtube.com → a mobile Firefox identity: YouTube then
// serves its mobile site, 3.0 MB of script instead of the desktop watch page's 13.7 MB — on the
// TouchPad the desktop page stalls the main thread for 24 s and is still grey after a minute, the
// mobile home feed renders in 18 s with a 5 s worst stall (T-497, 2026-10-16; the owner: "speed up
// youtube").
pref("jihad.ua.sites", "youtube.com=Mozilla/5.0 (Android 14; Mobile; rv:128.0) Gecko/128.0 Firefox/128.0");

// --- Web compatibility shims (cavekit-modern-web.md R1/R6, 2026-10-16) — components/jihadWebCompat.js:
// the few platform pieces the engine lacks (CSSStyleSheet.replace, the popover and inert
// attributes, Intl.ListFormat, reportError, checkVisibility, AbortSignal.any …), defined on each
// page before its scripts run, only where the engine has none. ---
pref("jihad.compat.enabled", true);
// cavekit-device-headroom.md R4: YouTube offered only H.264, at most 480 rows and 30 fps (components/jihadWebCompat.js)
pref("jihad.youtube.lite", true);
pref("jihad.youtube.maxRows", 480);        // the tallest format the lite setting offers (a 60 s play at 360p dropped 22.7 % of its frames, 2026-11-08)
// cavekit-device-headroom.md R4: on YouTube a video plays only within 30 s of a tap or a key: the next video and the
// feed's previews wait (components/jihadWebCompat.js)
pref("jihad.youtube.stopAutoplay", true);
// cavekit-lowpower-uxp.md R4 (T-558): images marked loading="lazy" load when they come within 300 px of the view
// (upstream's reverted issue #3030, carried with one check per document after a scroll in place of its 250 ms poll
// per image). Measured on the clean profile (2026-11-10, docs/research/lowpower-uxp.md §5 "Chain 4"): nothing gained on
// desktop Wikipedia, and on the long test page the load 17 % slower and PSS 7 % higher; the owner's call of 2026-11-10:
// not carried. Off, the attribute is ignored and every image loads with the page, as before.
pref("jihad.images.lazy", false);
// REDUCED MOTION ON (cavekit-lowpower-uxp.md R4, T-604; the owner's call of 2026-11-10: on by default, with a Settings
// row). Sites that honour prefers-reduced-motion drop or shorten their animations. Measured on the clean profile:
// desktop Wikipedia at rest keeps the main thread busy 8.7 s of 30 instead of 24.8 s (-65 %), its load -9.5 %;
// apple.com's paint -95 % and its memory -15 %; a site that ignores the query is unchanged. 0 lets sites animate.
pref("ui.prefersReducedMotion", 1);
// T-603 (from the Atlas app's "Autoplay media with sound"): false lets a page start media only muted until the user's
// tap reaches it (and pauses one a script unmutes without a tap); true is upstream's behaviour. Off by the owner's
// choice of 2026-11-10 (quieter, and no autoplaying sound eating the CPU). The Settings page's "Autoplay media with
// sound" row.
pref("jihad.media.autoplayWithSound", false);
// T-600: a failed load shows the card's own panel at once. Without error pages the docshell raises the failure as an
// ALERT and waits for it (the daemon parked up to 60 s on the card's answer before the card heard of the failure); with
// them it loads its own error page, which the card's panel covers, and the failure reaches the card straight away.
pref("browser.xul.error_pages.enabled", true);
// the browser's own path rules beside the lists (components/jihadContentBlocker.js): "host/path-prefix;…", refused on
// the page's own host too; empty until a measured lever keeps one (cavekit-device-headroom.md R3)
pref("jihad.blocking.extra", "");
// loads never written to the disk cache (components/jihadContentBlocker.js, the same "host/path-prefix;…" form): a
// video's segments are appended to the player's buffer and read by no one again, and 2026-11-08's stress showed the
// eMMC saturated by the swap and the cache's writes together (cavekit-device-headroom.md R1)
pref("jihad.cache.noDiskPaths", "googlevideo.com/videoplayback");
pref("jihad.compat.trace", false);         // a diagnosis mode: logs which engine call threw an XPCOM result to the page, with the page's stack
// a diagnosis mode (T-721, components/jihadWebCompat.js): the hosts, a comma list ("m.youtube.com"; a name takes its
// subdomains), whose pages' console errors and warnings, uncaught exceptions and media states (the element's error, the
// MediaSource's states, a SourceBuffer's errors) reach the daemon's log as "compat: page [host] ..." lines: an address
// and a script's source cut to scheme and host and its path's length (a source's .js file name kept), a query, an IP
// address, an email address, a run of seven digits or more and a mailto:/tel:/sms:/data:/javascript: address to their
// length, each line at most 300 bytes, at most 50 console lines and 30 media lines a 10 s; the finger tool's on-demand
// probe also runs on these hosts' pages. Empty: off, as it ships.
pref("jihad.compat.consoleHosts", "");

// --- CSS :has() (the owner, 2026-10-16: "enable :has() by default in all 3 variants") — the engine
// implements the selector but ships it off (layout/style/nsCSSPseudoClassList.h gates it on this
// pref; upstream's default is false). A rule whose selector uses it is otherwise dropped whole:
// DuckDuckGo's stylesheets use it 33 times, Etsy's and others too. Watch the style time on heavy
// pages (the round script's worst tick) if a page ever gets slower for it. ---
pref("layout.css.has-pseudo.enabled", true);

// --- The clock hold (T-500, 2026-10-16; the owner: "fix the stall") — the TouchPad's governor
// (Palm's ondemandtcl) ramps the clock on a touch, not on load: a page loading ran at 192-384 MHz
// of the 1188 the chip does. While the engine has work the daemon holds the frequency floor at the
// top and lets it go after two seconds of idle (JihadBrowserServer.cpp). ---
pref("jihad.cpu.hold", true);

// --- The GPU path (T-510, 2026-10-19; cavekit-gpu-rendering R1) — the daemon composites on the GPU
// and makes frames off the engine's main thread by default (the upstart job's JIHAD_GPU_COMPOSITOR
// and JIHAD_GPU_EXPRESS). false here (or in the profile's prefs.js) renders in software instead;
// the daemon reads it as text before the engine starts, so it takes effect at the next start. ---
pref("jihad.gpu.enabled", true);

// --- The layout viewport follows a page's overflow (T-499, 2026-10-16) — a page laid out wider
// than the card (DuckDuckGo: 1000 px in a 768 window) got innerWidth = 768 while the card showed
// all 1000, so what the page parked just past its right edge (its slide-out menu) was on screen.
// Now such a page, once, gets an engine window as wide as its content (up to 1100 px, no meta
// viewport); the card's fit-zoom is unchanged. BrowserPageGoanna.cpp emitGeometry. ---
pref("jihad.viewport.followOverflow", true);

// --- Allow zoom on every page (T-644, 2026-11-11; from Pale Moon for Android's and Fennec's
// browser.ui.zoom.force-user-scalable) — true: a page's `user-scalable=no` and its `maximum-scale` do not stop the
// user's pinch and double tap (the zoom's ceiling is the 4.0 of a page that declares none, or the GPU path's limit).
// false: such a page keeps the scale it asks for, as the stock browser did. On by default: most mobile browsers
// ignore both now, and many pages lock the zoom needlessly on a 9.7" screen. A page that says no and fits the card
// (a map, a game) still gets a finger's moves either way. Read per page in GoannaRenderPage::GetViewport and told
// to the card in the meta viewport message's scale range (no new message); the Settings page's Content row. ---
pref("jihad.zoom.allowEveryPage", true);

// --- The memory guard (cavekit-device-headroom.md R1, EngineHost::CheckMemoryPressure, 2026-11-07/08). Every 5 s:
// under flushKb available the engine's caches are flushed and the heap returned; then, while memory stays short
// (under floorKb, or over swapinPages swapped in or out per poll twice running, or this daemon and its players past budgetKb
// with under twice flushKb left) and this daemon with its players holds shareKb or more, it sheds one step every
// 10 s IN THIS ORDER: its Flash players (one process serves every movie of a daemon's pages, so one step), then its
// most recently navigated page, stopped and shown as about:stopped with a link back. The share is also the browser's as
// a whole: when every shell's daemon and player together hold it, the largest of them sheds (two shells of 175 MB each
// swapped the device into an eMMC stall on 2026-11-08 while neither held its share alone). 0 for shareKb and budgetKb
// means the computed default: the larger of 128 MB and 35 % of the RAM, and half the RAM. An environment word
// (JIHAD_MEM_LOW_KB, _FLOOR_KB, _SWAPIN_PAGES, _SHARE_KB, _BUDGET_KB) wins for a test run. ---
pref("jihad.memory.flushKb", 49152);
pref("jihad.memory.floorKb", 24576);
pref("jihad.memory.swapinPages", 1024);   // 2026-11-08: at 256 a feed page alone shed (the kernel swapping idle daemons out is not a storm); the storms ran 1000-7000
pref("jihad.memory.shareKb", 0);
pref("jihad.memory.budgetKb", 0);
// T-672 (2026-11-19): past budgetKb with MemFree itself under freeFloorKb is critical too, checked also by a thread of
// the guard's own every 2 s, which first stops the running content script (engine patch 0124): EaglercraftX's start, one
// task of minutes, grew the daemon to 621 MB with 30-40 MB free and the GPU, whose driver draws on that free memory, hung
// until a reboot while "available" (with the page cache) stayed over 98 MB. JIHAD_MEM_FREE_FLOOR_KB wins for a test run.
pref("jihad.memory.freeFloorKb", 65536);

// --- jemalloc (T-493, 2026-10-16): the allocator is in the daemon now; every memory-pressure
// notification (the last card's, the low-memory guardrail's, the lists' unload) also returns
// jemalloc's dirty pages to the kernel (AvailableMemoryTracker's watcher; off upstream, on for
// 1 GB devices as Android's and B2G's builds had it) ---
pref("memory.free_dirty_pages", true);

// --- TLS floor: 1.2 (cavekit-certificate-trust.md R6, 2026-10-25) ---------------------------
// The engine's own default is security.tls.version.min = 1 (TLS 1.0; netwerk/base/security-prefs.js,
// UXP keeps it for old sites), and the device loaded tls-v1-0.badssl.com and tls-v1-1.badssl.com
// with it. TLS 1.0 and 1.1 are deprecated (RFC 8996) and every current browser refuses them by
// default; so does Jihad now. Settings -> Connection Security -> Minimum TLS version (a row over
// this pref, packaging/prefsui/content/preferences.js) lets a user lower it for one old site.
// fallback-limit stays at the engine's 3: no insecure version fallback either.
pref("security.tls.version.min", 3);

// --- Saving a login (cavekit-login-autofill.md R1, T-680..T-686): a login that went through is offered for saving by a
// key beside the padlock and a sheet under it (components/jihadLogins.js); nothing stands over the card when the form is
// sent. On since 2026-11-28, once cavekit-site-data.md's login scripts passed with it in the three shells. false brings
// back the engine's question at the submission. ---
pref("jihad.logins.offer", true);
