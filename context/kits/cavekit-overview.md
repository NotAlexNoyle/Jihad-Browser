---
created: "2026-06-30"
last_edited: "2026-12-07"
---

# Cavekit Overview

## Project
Jihad Browser — port the UXP/Goanna web engine into the isis-browser webOS 3
(HP TouchPad) shell, replacing QtWebKit while keeping the
BrowserAdapter↔BrowserServer YAP IPC command/message contract byte-identical.
Phase 1 brings the engine up on desktop x86_64; Phase 2 cross-compiles for the
device. Jihad ships **self-contained, coexisting with the stock browser** — its
own MIME/adapter/daemon/upstart job, nothing system-level replaced (Atlas model;
see `jihad-self-contained-arch.md`). The adapter carries a two-line rebrand (MIME
string + YAP server name) for coexistence; the YAP command/message interface it
speaks is unchanged.

**Three independent front-ends (user decision 2026-07-31).** Enyo 1.0 (`app/`), Enyo 2 + Mochi
(`app-mochi/`), and Mojo (`app-mojo/`) each ship as a complete, standalone browser with its own
MIME / adapter shim + impl / YAP name / socket / upstart job / daemon process — installing or
removing one cannot affect another (cavekit-device-build.md **R7**). Each package runs its engine
in place from its own cryptofs `deviceroot` and writes nothing to the user's `/media/internal`
storage (**R8**).

Grounding: `context/refs/refs-overview.md`, `docs/IPC-CONTRACT.md`,
`render/goanna/PORT-MAP.md`.

### Target platform

The TouchPad runs **webOS CE 3.1.0** since 2026-09 (it ran HP webOS 3.0.5 before). A kit's "device-verified" dated
before 2026-09-27 is 3.0.5 evidence; cavekit-device-build.md R4 lists them for re-verification. The kit files are
authoritative; the table below is counted from them.

## Domain Index
Status legend: ✅ complete · 🟢 mostly (80 % or more met) · 🟡 partial · ⬜ not started. Counted from the kit files
(2026-12-07, 11:30 AM: each kit's `- [x]` met, `- [~]` partial and `- [ ]` open lines; the README's totals by area are
`python3 -I tools/readme-progress.py --print`). The last column is the build site's status column for the kit's rows
(rows of the older tiers without that column are read from `.cavekit/task-status.json`); "deferred" is the owner's
2026-11-13 order, finish the browser and optimise after. What each status means in detail, and what is next, is in
the kit itself, `docs/PICKUP.md` (the current handoff) and `../plans/build-site.md` (the tasks).

| Domain | Cavekit File | Requirements | Status | Description | Build site (2026-12-07) |
|--------|--------------|--------------|--------|-------------|------------|
| GPU Rendering (the pick: 2 + 4) | cavekit-gpu-rendering.md | 12 | 🟢 48 met / 3 partial / 1 open | The page composited on the Adreno 220 by the engine's OpenGL compositor in the daemon and read back into the YAP buffer (option 4), then WebGL through EGL (option 2); the software path the fallback; Tier 87 | T-605, T-606 in progress; T-715, T-719 pending (found in Tier 100); T-505, T-656 deferred (optimisation after the browser is finished) |
| The Modern Web | cavekit-modern-web.md | 6 | 🟢 27 met / 3 partial / 1 open | Site-by-site compatibility ledger on the device and the configuration fixes it drives: the slow-script guard sized for the CPU, Cloudflare's challenge (UA), GitHub's deferred parts (diagnosed), Wikipedia's layout | T-655 in progress (Etsy's segfault, not reproduced); T-629 (the scoreboard) deferred |
| Content Blocking | cavekit-content-blocking.md | 8 | 🟢 30 met / 1 partial / 1 open | An ad and tracker blocker in the engine for all three interfaces: EasyList + EasyPrivacy (GPLv3+), host blocking by nsIContentPolicy, generic element hiding by a user sheet, 4-day updates, Settings → Privacy rows, device budget | rows done |
| UI Shell (Enyo) | cavekit-ui-shell.md | 9 | ✅ 40 met / 0 partial / 0 open | Forked/rebranded Enyo-1.0 app (`app/`) using the unchanged adapter contract | rows done |
| Mochi UI Variant | cavekit-mochi-ui.md | 7 | ✅ 40 met / 0 partial / 0 open | Second front-end on Enyo-2/Mochi (`app-mochi/`), same contract, separate .ipk | rows done |
| Mojo UI Variant | cavekit-mojo-ui.md | 7 | 🟢 41 met / 2 partial / 0 open | Third front-end on the system Mojo framework (`app-mojo/`), same contract, own independent .ipk | rows done |
| IPC Contract Preservation | cavekit-ipc-contract.md | 5 | ✅ 16 met / 0 partial / 0 open | Frozen YAP command/message interface, shmem framebuffer, daemon, LunaService | rows done |
| Engine Embedding & Build | cavekit-engine-embedding.md | 4 | ✅ 15 met / 0 partial / 0 open | Out-of-tree Goanna build, embedding runtime, event-loop integration | rows done |
| Offscreen Rendering | cavekit-offscreen-rendering.md | 9 | 🟢 35 met / 0 partial / 1 open | Headless render → shared buffer → paint protocol + geometry events + orientation-correct composite + engine-popup delivery | rows done |
| Input Bridging | cavekit-input-bridging.md | 8 | ✅ 47 met / 0 partial / 0 open | webOS pointer/key/touch/gesture → DOM events | rows done |
| Navigation, Loading & Events | cavekit-navigation-events.md | 7 | ✅ 20 met / 0 partial / 0 open | Nav commands + load/location/title/history message stream | rows done |
| Add-ons & Extensions | cavekit-addons-extensions.md | 10 | 🟢 50 met / 1 partial / 1 open | `about:addons` + classic XPI + NPAPI plugin support | rows done |
| Browser Services | cavekit-browser-services.md | 5 | ✅ 22 met / 0 partial / 0 open | Settings, cookies/cache, JS dialogs, downloads, TLS | rows done |
| Desktop Build & PoC Harness | cavekit-desktop-build.md | 4 | ✅ 11 met / 0 partial / 0 open | Phase-1 x86_64 build + YAP test client + end-to-end gate | rows done |
| Device Build & Packaging | cavekit-device-build.md | 11 | 🟢 71 met / 4 partial / 0 open | Phase-2 ARM cross-toolchain; self-contained packaging via bitbake; TouchPad + TouchPad Go | T-652 (memory under the stock browser's) deferred |
| GRE Widget Bindings | cavekit-gre-widgets.md | 7 | 🟢 25 met / 5 partial / 0 open | Widgets the engine already gives us, used or explicitly declined | rows done |
| In-Browser Preferences | cavekit-preferences-ui.md | 9 | 🟢 39 met / 2 partial / 1 open | An engine-side settings page the three shells can share | rows done |
| Licensing & Branding | cavekit-licensing-branding.md | 5 | ✅ 12 met / 0 partial / 0 open | Apache+MPL headers, NOTICE, trademark stripping (cross-cut) | rows done |
| Tabbed Browsing | cavekit-tabbed-browsing.md | 6 | ⬜ 0 met / 0 partial / 27 open | Several pages per card with a tab strip; pages held in the daemon, tab commands over the variant's own Luna service, YAP contract untouched | groundwork only (Tier 71): not built until the owner says |
| Personas UI | cavekit-personas-ui.md | 9 | ✅ 46 met / 0 partial / 0 open | about:addons → Personas, about:personas, a licensed bundled set | rows done |
| Look of Jihad's pages | cavekit-chrome-look.md | 4 | 🟡 11 met / 4 partial / 0 open | Settings, about:personas and about:addons as part of each card | rows done |
| Engine Update Readiness | cavekit-engine-update.md | 9 | 🟢 25 met / 1 partial / 0 open | Make the UXP/Goanna interaction modular and maintainable so an engine update is a procedure, not an excavation | rows done |
| More Persona Formats | cavekit-persona-formats.md | 4 | 🟢 20 met / 3 partial / 0 open | Colour-only themes, layered pictures, more colour slots (owner's choice after the format survey) | rows done |
| Add-on Site | cavekit-addons-site.md | 13 | 🟢 57 met / 2 partial / 0 open | addons.riverstonerelay.org on Phoebus: Personas first, owner-only, Palm-era skin; about:personas reads its feed | rows done |
| Proxies & Certificates | cavekit-proxies-certs.md | 6 | 🟢 24 met / 2 partial / 0 open | Settings → Proxy (none, webOS's setting, the Relay, WebOne, own, PAC); webOS's added and patched CAs trusted; a proxy's CA asked when opened; the Relay's CA an option, off | rows done |
| Certificate Trust | cavekit-certificate-trust.md | 7 | ✅ 20 met / 0 partial / 0 open | Which certificates the browser trusts: the device's own store and the user's choices | rows done |
| Finger Emulation | cavekit-finger-emulation.md | 4 | 🟢 13 met / 2 partial / 0 open | An emulated finger that sends the touch panel's own datagrams to LunaSysMgr, and the round of finger tests it drives. | rows done (the round's method is the finger-testing kit's since 2026-11-03) |
| Device Headroom and YouTube | cavekit-device-headroom.md | 5 | ✅ 12 met / 0 partial / 0 open | The device kept reachable whatever a page does; YouTube measured, lighter, cheap to play | T-651 in progress (Atlas's frame-buffer leak, a fix staged in atlas-wpe-backend); its YouTube rows moved to Tier 101 |
| Flash, Finished | cavekit-flash.md | 14 | 🟢 66 met / 1 partial / 12 open | The device's Flash Player proven on real games, apps and videos in every shell, by the emulated finger | T-576, T-583, T-584, T-706 in progress; T-699 pending |
| Autonomous Finger Testing | cavekit-finger-testing.md | 7 | 🟢 24 met / 0 partial / 1 open | The finger round judged by instruments a machine reads, not by an eye on a still | rows done |
| Low-Power Engine Tuning | cavekit-lowpower-uxp.md | 6 | ✅ 20 met / 0 partial / 0 open | Each candidate lever (JS helper threads for two cores, -O2, the allocator's retained memory, memory prefs, reduced motion, lazy images, decoders, omni.ja) measured on the TouchPad against one baseline, kept only where it gains | T-604, T-628 deferred |
| The Engine's Next Release | cavekit-engine-release-2026-10.md | 4 | 🟢 11 met / 1 partial / 0 open | The engine moved to UXP's next release with the update procedure: the queue rebased, the roots re-audited, the device re-checked where the new commits touch | rows done |
| The webOS SDK at Its Latest | cavekit-webos-sdk-update.md | 4 | 🟢 10 met / 0 partial / 1 open | The SDK submodule and its novacom built from it at the latest release, proven on the bench; the machine's own SDK refreshed | rows done |
| Saved Logins and Site Data | cavekit-site-data.md | 5 | ✅ 35 met / 0 partial / 0 open | about:logins and about:data in all three interfaces; logins saved and filled (the password manager connected); the form history offered back under a field (R5, the owner 2026-11-21; T-679) | Tier 97's T-661 to T-664 done |
| Eaglercraft | cavekit-eaglercraft.md | 7 | 🟡 3 met / 0 partial / 18 open | Eaglercraft 1.5.2 and EaglercraftX 1.8.8 load, play by touch, keep a world, join a server, in every shell | Tier 97: T-665, T-672 done; T-666 to T-671 pending; T-673 deferred |
| Find on Page, in Each Interface | cavekit-find-on-page.md | 6 | ✅ 19 met / 0 partial / 0 open | Find on Page in Enyo, Mochi and Mojo: opened from the menus and Ctrl+F, found as you type, Next and Previous, "n of m" and none, Done leaving the page as it was | Tier 98 done |
| Password Autofill and the Offer by the Padlock | cavekit-login-autofill.md | 5 | ✅ 37 met / 0 partial / 0 open | The owner, 2026-11-23: a login is offered for saving after it went through, by a key beside the padlock (the modal question at the submission goes); the login used last is filled and a site's others are listed under the username field; logins a script sends without a form; in the three interfaces | Tier 99 done |
| The Image's Menu | cavekit-image-menu.md | 7 | 🟢 29 met / 0 partial / 4 open | The owner, 2026-11-23: a hold on an image offers Copy Image, Copy Image Address, Copy To Photos and Set Wallpaper in each interface's own menu, and each does it; by calls webOS 3.0.5, CE 3.1.0 and LuneOS all have (3.0.5 and LuneOS wait for real devices) | Tier 100: T-687 to T-693 done on CE 3.1.0; T-694 (stock 3.0.5, LuneOS) blocked-external |
| YouTube Acceleration | cavekit-youtube-acceleration.md | 4 | 🟡 4 met / 0 partial / 22 open | The owner, 2026-11-23: H.264 video decoded by the TouchPad's own hardware (software the fallback by itself), YouTube at 480p under 5 % of its frames dropped, its feed, search and watch page faster by levers each measured; takes over the headroom kit's open YouTube criteria | Tier 101: T-695, T-696, T-697, T-611 in progress; T-698 pending; T-592 pending, deferred as an optimisation until this kit's rows |
| Email and Phone Links | cavekit-email-phone-links.md | 7 | 🟢 44 met / 0 partial / 7 open | The owner, 2026-11-30: a hold on an email link offers Send Email and Copy Email Address (a phone link: Call or Send Message, Copy Phone Number) in each interface's own menu; `mailto:` opens the system's Email app from every way in with the message whole; `tel:` and `sms:` reach the system's apps | Tier 102: T-707 to T-713 done; T-714 in progress |
| Mojo Toolbar Icons | cavekit-mojo-toolbar-icons.md | 4 | ⬜ 0 met / 0 partial / 33 open | The owner, 2026-12-07: the seven icons of Mojo's bottom bar in one look, the webOS embossed grey of the framework's back, forward and new card, tinted as one set to a worn theme's icon colour, else its text colour; proven by instruments on the bench | not yet planned |
| Global Jihad (after Jihad Browser) | cavekit-global-jihad.md | 3 | ⬜ 0 met / 0 partial / 11 open | Goanna in place of WebKit and Chromium for every app across the webOS family, replacing the system engine, never beside it; CE OTA updates blocked while installed. Will support: TouchPad (stock 3.0.x, CE), the 1.x/2.x phones, LuneOS, webOS OSE. Won't: Lunacy, LG TVs, Open webOS, Android/iOS generally | begins when Jihad Browser is finished |
| The Atlas References, Current | cavekit-atlas-references.md | 3 | ✅ 9 met / 0 partial / 0 open | The Atlas reference checkouts tracking their real upstreams, one update command, what moved weighed for Jihad | rows done |

### Driving the device

How-tos for the card-JS loop and the inject channel: `docs/DRIVING-THE-DEVICE.md`. It also holds the device
scripts' traps (2026-12-06/07): the device's BusyBox 1.17.3 has no `mkfifo` and no `grep -x`; dev-sh's cleanup ends a
`( )` subshell at the next call; a placeholder pid of 1 given to a script that ends its argument signalled init, and
upstart 0.3.8 lost every job's state until a reboot.

## Cross-Reference Map
| Domain A | Interacts With | Interaction Type |
|----------|----------------|------------------|
| UI Shell (Enyo) | IPC Contract | uses contract (client) |
| UI Shell (Enyo) | Navigation/Events | drives navigation, observes events |
| Mochi UI Variant | IPC Contract / UI Shell | same contract; parity with Enyo UI |
| Mochi UI Variant | Device Build | second .ipk packaged + on both TouchPad models |
| Mojo UI Variant | IPC Contract / UI Shell | same contract; behavioral baseline is the Enyo shell |
| Tabbed Browsing | IPC Contract / all three shells / Browser Services / Preferences | adds Luna methods on the own service (R4 precedent), never YAP; strips in each shell; held dialogs via the dialog sink; prefs on the settings page |
| Mojo UI Variant | Device Build | third independent .ipk (own MIME/adapter/socket/upstart/daemon) |
| IPC Contract | Offscreen Rendering | framebuffer + paint protocol |
| IPC Contract | Engine Embedding | page lifecycle / page manager |
| IPC Contract | Browser Services | LunaService surface |
| Engine Embedding | Offscreen Rendering | provides instance + event loop for painting |
| Engine Embedding | Navigation/Events | provides event loop for load progress |
| Offscreen Rendering | Input Bridging | shared transform (zoom/scroll ↔ coordinate mapping) |
| Offscreen Rendering | Navigation/Events | geometry/viewport events |
| Navigation/Events | Browser Services | redirects, MIME handoff, downloads |
| Browser Services | Device Build | device cert store / Luna integration |
| Licensing & Branding | UI / IPC / Engine / Services | cross-cutting compliance |
| Desktop Build | Engine/Render/Nav/Input | integrates them into the Phase-1 PoC |
| Device Build | Engine Embedding / Desktop Build | reuses integration, cross-compiles + packages |

## Dependency Graph
Implementation order (earlier enables later):

```
Tier 0 (foundations, parallel):
  IPC Contract Preservation
  Licensing & Branding (cross-cutting; applied throughout)

Tier 1:
  Engine Embedding & Build     (needs: build host per docs/TOOLCHAIN.md)

Tier 2 (the integration core, co-developed on Engine Embedding + IPC):
  Offscreen Rendering          (needs: IPC R2, Engine Embedding R2/R3)
  Navigation, Loading & Events (needs: IPC R1, Engine Embedding R3)
  Input Bridging               (consumes Offscreen transform)
  Browser Services             (needs: IPC R4, Engine Embedding R3, Navigation R6)

Tier 3:
  Desktop Build & PoC Harness  (Phase-1 acceptance: needs IPC + Engine + Tier 2)

Tier 4 (Phase 2):
  Device Build & Packaging     (needs: Tier 2/3 + cross-toolchain gate;
                                produces THREE independent UI .ipks, each running
                                on both TouchPad models)

Parallel UI track (depends only on the contract; packaged by Device Build):
  UI Shell (Enyo)   — forked/rebranded; live on device
  Mochi UI Variant  — Enyo-2/Mochi rewrite to parity; live on device (uses
                      Navigation/Services contracts as its behavioral reference)
  Mojo UI Variant   — built on the device's own Mojo framework; live on device
```

Notes:
- The graph is acyclic. Tier-2 domains are tightly coupled (the paint loop needs
  both the engine event loop and the buffer protocol) so they are co-developed,
  but each depends only on Tier-0/Tier-1 — bidirectional links between them are
  conceptual (see each kit's Cross-References), not build-order dependencies.
- The cross-toolchain (Device Build R1) has no engine dependency and can be
  stood up in parallel with Phase-1 integration to de-risk Phase 2.
- The three UI variants share the BrowserAdapter contract and were built in parallel with the engine work.

## Changelog
- 2026-12-07 (later): cavekit-mojo-toolbar-icons.md added at the owner's word ("new kit: make all the mojo toolbar
  icons in the exact same style and color so that when themes change them no buttons look out of place"; four answers
  the same day: webOS embossed grey for every icon, tinted to the theme, the bottom command bar only, the icon colour
  else the text colour), revised after its review: 4 requirements, 32 criteria open, not yet planned.
  cavekit-mojo-ui.md R6 and cavekit-persona-formats.md R3 carry notes on the met criteria it supersedes for the bar's
  seven icons when built; their counts are unchanged.
- 2026-12-07: the table recounted from the kit files at 11:30 AM and a column added for the build site's word on each kit's rows (Tiers 97 to 102 and the rows deferred until the browser is finished). Moved since 2026-11-29: the image's menu (Tier 100 done on CE 3.1.0, 3.0.5 and LuneOS blocked on devices), email and phone links (T-707 to T-713 done, T-714 in progress), YouTube acceleration (its first criteria met, T-695 to T-697 in progress), GPU rendering (T-718's rotated video and canvas, the readback), Flash, the device headroom kit, content blocking, navigation, persona formats, preferences and finger emulation (R3 read through the finger-testing kit). The driving how-tos' new traps named.
- 2026-11-30: cavekit-email-phone-links.md added at the owner's word ("new kit: copy email address. plus support mailto urls"; three answers the same day: the email link's menu is Send Email and Copy Email Address only, phone links too, a script's `mailto:` always opens Email). Tier 102, T-707 to T-714.
- 2026-11-29: counts from the kit files: cavekit-login-autofill.md complete (37 of 37, Tier 99 done); cavekit-flash.md 64 met (T-704, T-705 limits recorded, R14's first sound); cavekit-navigation-events.md 19; the private context of login-autofill worded as site-data's; the login sheet themed per interface (the owner).
- 2026-11-23: cavekit-youtube-acceleration.md added at the owner's word ("new kit: youtube acceleration"); six open
  criteria of cavekit-device-headroom.md moved into it.
- 2026-11-23: cavekit-image-menu.md added at the owner's word ("new kit: hold on an image to copy, or set desktop
  background, in a way that works with webos and webos CE and luneos").
- 2026-11-23: cavekit-login-autofill.md added at the owner's word ("new kit: password autofill, with suggestions in
  the address bar by the certificate for saving after logging in, like a desktop browser").
- 2026-11-19: the table recounted from the kits for the handoff (site data, find on page, finger testing, input
  bridging and the UI shell complete; Flash and Eaglercraft moved; three kits' requirement counts corrected).
- 2026-11-07: swept (the owner: "do a sweep to remove irrelevant or duplicate information in readme and kits"): the
  table recounted from the kits, the superseded state and the changelog to `archive/overview-history.md` verbatim,
  the driving how-tos to `docs/DRIVING-THE-DEVICE.md`.
