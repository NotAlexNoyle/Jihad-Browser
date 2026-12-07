# The engine: how Jihad uses UXP/Goanna, and how to update it

Jihad Browser renders with **Goanna**, the web engine of the **UXP** platform (Pale Moon's). This
document is for the person who has to change or update that engine. Read it before touching
`third_party/uxp`, `render/goanna/` or the engine parts of `build/`.

Status (2026-12-07): **the engine is on UXP's release `RB_20261027`** (`6b18be9`), since 2026-11-03:
12 upstream commits past `RB_20261006`, one overlapping our queue (`certdata.txt`, byte-identical,
so that patch was dropped; `docs/ENGINE-SOURCE.md`, "The move to RB_20261027"). The move before it,
on 2026-10-12, took the engine from master `b2594a4` of 2026-06-30 to `RB_20261006`, five releases
and about 170 upstream changes. Both were made with the procedure in §6, which is two commands
(`build/engine/update-engine.sh`). Our branch `jihad/uxp-RB_20261027` is at `9d923367` with **152
patches** (0001 to 0152); `patch-queue.sh --check` reproduces it exactly (2026-12-07). The device
build is a release build in Thumb-2 at `-O2` with PGO (§4.5).

---

## 1. Where the engine is

| What | Where |
|---|---|
| Upstream | `https://repo.palemoon.org/MoonchildProductions/UXP`, pristine, at the release tag `UXP_TAG` (`UXP_BASE`) |
| Our branch | fork `NotAlexNoyle/UXP-Jihad`, branch **`jihad/uxp-<UXP_TAG>`** (one per release; `jihad-engine-mods` is the old one, on `b2594a4`), at `UXP_PIN` |
| In this repo | the submodule `third_party/uxp` (gitlink = `UXP_PIN`) |
| The OE (device image) build | `build/webos-oe/recipes-jihad/goanna/goanna_1.0.bb`, `SRCREV` = `UXP_PIN` |
| Pins and version strings | **`build/engine/engine-version.env`** — the one file to edit |

`build/engine/check-engine-pins.sh` fails when the gitlink, the recipe's `SRCREV`, the user
agent (`render/goanna/JihadUserAgent.h`), the three start pages or the bundler's ICU data file
name disagree with `engine-version.env`.

## 2. The rule: the branch is the source of truth

Every change to the engine is **a commit on the engine branch**, one commit per patch. The patch
queue (`build/desktop/patches/0001…`, git mails) is *generated* from those commits, for builds that
start from pristine UXP (the desktop test build, the MPL source record `docs/ENGINE-SOURCE.md`) and
to carry the changes to the next release (§6):

```bash
build/engine/patch-queue.sh --add <commit>   # after committing an engine change: next patch
build/engine/patch-queue.sh --check          # the queue applied to UXP_BASE == UXP_PIN's tree?
```

`--check` applies the whole queue to `UXP_BASE` in a scratch git index and compares the result
with `UXP_PIN`'s tree (about a minute, no checkout). It passes (2026-12-07): the 152 patches
reproduce the pin exactly. (Until 2026-10-08 the queue had drifted: eight commits and part of the
squashed series were missing, so the desktop build lacked, among others, the switch that turns the Flash child's
own repaint timer off.)

Never author an engine change as a patch file by hand, and never edit `third_party/uxp`
without committing there: the device build compiles the committed tree.

## 3. What our branch changes (the delta)

One commit per patch, 0001–0152 (until 2026-10-12 the first 31 were one squashed commit; they
were split when the engine moved to `RB_20261006`, so each carries across on its own; the 0060 of
before 2026-11-03, the built-in roots, was dropped at the move to `RB_20261027` and the patches
after it moved up one number). The list with files: `docs/ENGINE-SOURCE.md` (to 0074 as of
2026-12-07; the patch files' own messages say what each later one does).

| Area | Patches | What and why |
|---|---|---|
| Toolchain | 0001, 0002, 0106 | GCC 9 `-Wformat-overflow`; ICU's `<typeinfo>` with default visibility before `gcc_hidden.h` (GCC 12 on ARM EABI) |
| Offscreen rendering | 0003, 0005, 0012 | Paint into memory with no window: `JIHAD_DISABLE_OMTC`, gfx started inside `XRE_InitEmbedding2`, the PuppetWidget offscreen path and its `jihad_offscreen_*` exports, damage tracking, popups |
| GPU: the Adreno 220 | 0041 | whole-texture uploads on the Adreno 2xx (`CanUploadSubTextures`), BGRA uploads on EGL, a shared pbuffer context for a readback thread |
| GPU compositor (T-502 on) | 0040, 0042, 0044–0050, 0052–0058, 0062, 0064, 0066–0077, 0085, 0086, 0090–0092, 0094, 0095, 0104, 0105, 0107, 0108, 0116, 0150, 0151 | `JIHAD_GPU_COMPOSITOR`: an in-process OpenGL compositor on an EGL pbuffer behind the offscreen widget, pulled a frame at a time by the daemon (`jihad_offscreen_compose_*`), band readbacks from the layer tree's diff, the card's scroll applied in the compositor as APZ would (0042). Then: tile textures converted at 1x1 and pooled (0044), overscan (0046), a job's bound and the test stalls (0047, 0107), the frame's paint and its compose apart for the express lane, a composite acknowledged after its widget is gone (0048, 0049), column reads and kept rects (0052–0054), regions in one composite and tiles culled (0055, 0056), diagnostics behind one gate (0057), a tall band surface (0062), the frame's fixed and stuck rects (0067), the overview for a zoom back (0068), frames without their parts and the parts' pictures by part (0069–0073, 0090–0092, 0094), the band frames composed on the CPU from the tiles, the default since 0077, scaled layers there too (0086) and a video's planar YCbCr by libyuv (0150, `JIHAD_GPU_CPU_VIDEO`, off), RGB565 frames under a drag and Palm native-pixmap tiles (0104, 0105, switches), nothing on the main thread waiting on a compositor (0108), a refused pbuffer context as the software path (0116), no edge antialiasing on the GPU path (0045 for an axis-aligned scale, 0151 for every layer: rotated canvas and video drawn whole); `docs/RENDERING-OPTIONS.md` |
| Layout and paint on the GPU path | 0059, 0061, 0063, 0065 | the root's displayport and clip at a zoom's resolution, the daemon's displayport base kept by the paint, a layer paint with nothing pending skipped and done again after a change of resolution |
| WebGL | 0051, 0120–0122, 0125 | contexts on the device's GPU in one share group, zero copy to the compositor (0051); `"webgl"` as the context's name in this build (0120); a WebIDL object that is not nsISupports as a WeakMap key (0121); ANGLE's function-like macros expanded again, with a bounded budget (0122, 0125). The last three for EaglercraftX 1.8.8 |
| Headless toolkit | 0004, 0006, 0008, 0009 | Run with no X server: GTK guards, `MOZ_WIDGET_TOOLKIT=headless`, plugin IPC types |
| Embedding without a browser window | 0007, 0013, 0014, 0015, 0019, 0036, 0039, 0149 | NSS start-up on the main thread, add-on installs and certificate errors reach the embedder, null guards, `.xpi` links, AppCompat matching, a page's full screen finished inside the embedding's own window (0149, `jihad.fullscreen.in-window`) |
| Branding | 0010, 0011 | Pale Moon / Basilisk branding removed; the AppCompat GUID |
| Security | 0060 | a certificate error is never retried at a lower TLS version (the TLS floor) |
| JavaScript, DOM and layout speed | 0087, 0097–0102, 0109–0111, 0123, 0124, 0138 | the JS helper threads sized and placed from the environment (0087), switches from the low-power research (0097–0101: source compression, TenFourFox's GC timers, text-frame property flags, short Latin-1 strings inline, bidi skipped for left-to-right text), the ARM assembler's fast paths (0102), helper-thread starvation fixed (0109–0111), the cores the system has, not the ones awake (0123), the embedder's stop of a running content script for the slow-script guard (0124), a synthesized key's name (0138) |
| Images | 0084, 0088 | lazy loading for `<img>` (UXP Issue #3030), deferred lazy images checked on scroll behind a pref |
| NPAPI / Flash | 0016–0018, 0020–0029, 0031, 0037, 0038, 0043, 0078–0082, 0103, 0112–0115, 0117–0119, 0126–0137, 0139–0141, 0143, 0144 | Palm's NPAPI host: the `NPEvent` union, input, the child loader, compositing without ImageBridge, frame pull and pacing, CPU boost, the PmLog semaphore shim. Then: the plugin lane (frames without the wait, the child's own surface, off the main thread: 0078–0080, 0130, 0143), `<param name="movie">` (0081), keys and the arrows (0082), pen events, clicks and drags as the stock browser's (0112, 0128, 0129, 0131, 0133), a movie's new-window link to a new card (0113), the plugin folders scanned out of process (0118, 0127), the CPU boost and webOS's app CPU group (0119, 0126), the Flash guard's hold (0134), focus as Palm's (0135, 0136, 0144), a computing player not taken for a hung one (0137), Adobe's signed runtime libraries (0139), the ALSA shim told of movies and teardowns (0140, 0141), no further tick of a movie before the draw it asked for (0114), switches and counters (0103, 0115, 0117, 0132) |
| IPC | 0142 | the waits on an answer counted for the daemon (`jihad_ipc_waits`) |
| Media | 0030, 0032–0035, 0083, 0089, 0093, 0096, 0145–0148, 0152 | Pulse sink and stream count for webOS audio; video controls fixes (0083: the bar stays while paused); a YCbCr copy fix; autoplay with sound as a pref (0089); VP8/VP9 to libvpx (0093); FFmpeg audio in S16 (0096). The TouchPad's hardware H.264 decoder: a decoder module on the device's OpenMAX core (0145, `media.jihad-omx.enabled`, off by default, the Settings row "Hardware video decoding"), a shared planar image that says what it is (0146), the decoder given back after a pause or behind another card and a watcher for a stuck worker (0147), the video sink's lead (0148, `media.jihad.video-lead-ms`, 125 ms by the platform's prefs), its own threshold for skipping to a key picture (0152, `media.jihad-omx.skip-behind-ms`, 400) |

## 4. Where Jihad touches the engine (touchpoints)

Ordered by how likely an update is to break them. "Silent" means a break would not stop the
build — those are what `check-engine-api.py` exists for.

### 4.1 Our own engine exports — `render/goanna/EngineCompat.h`
The daemon calls `jihad_*` C functions that only our branch defines (offscreen paint, the GPU
compositor's jobs, popups, plugin pacing and the plugin lane, NSS start-up, audio, the IPC wait
count). They are declared **only** in `EngineCompat.h`: seven required (a libxul without them fails
to load) and, as of 2026-12-07, 34 optional (weak; the feature falls back). At start-up the daemon
names each optional one the running libxul lacks and logs `[jihad-bs] engine: N of M optional
jihad_* exports present`. A rebase that drops one is otherwise **silent**.

### 4.2 Engine internals the daemon calls — `render/goanna/*.cpp`
The daemon is built "frozen-API" style (external strings, `libxpcomglue_s.a`, `-lxul`), but it
also uses internals. The positional calls below go through **`render/goanna/EngineCalls.h`**
(since 2026-10-12): one wrapper each, every argument named, the daemon's fixed values set once — a
signature change upstream is one edit there. Headers can move too: since `RB_20261006`,
`mozilla/StyleSheet.h` (reached through `nsIPresShell.h`) holds a `RefPtr<nsIDocument>` with inline
users, so `GoannaRenderPage.cpp` includes `nsIDocument.h` first — the daemon did not build without.
- **High:** `nsIDOMWindowUtils` with long positional argument lists (`sendMouseEventToWindow` 13
  args, `sendKeyEvent`, `sendTouchEventToWindow`, `getViewportInfo`, `nodesFromRect`);
  `nsIPresShell::ResizeReflowIgnoreOverride` (60 app units per pixel assumed); `GetPresShell` /
  `GetContentViewer`; `nsIWidget` into `InitWindow`.
- **High, silent:** `JihadAppInfo` implements all of `nsIXULAppInfo` / `nsIXULRuntime` /
  `nsIPlatformInfo` (`EngineHost.cpp`) — a new attribute upstream breaks it; `nsIClipboardHelper`
  is redeclared by hand with a copied IID (`EngineHost.cpp`).
- **Medium:** `nsIWebNavigation::LoadURIWithOptions` (8 arguments); `XRE_InitEmbedding2` /
  `XRE_NotifyProfile` / `XRE_TermEmbedding`; the directory provider's keys; the prompter,
  `nsITransfer` and helper-app dialog we implement; ~30 `nsIDOM*` interfaces.
- **Low:** observer topics (`http-on-modify-request`, `memory-pressure`).

### 4.3 Engine JavaScript our components depend on — `render/goanna/components/`
- `jihadPersonas.js`: `LightweightThemeManager` (`parseTheme`, `previewTheme`, `currentTheme`,
  `usedThemes`, the pref `lightweightThemes.usedThemes`), `imgITools`, `nsIZipReader`, and the
  **markup of about:addons** (ids, XBL `anonid`s, `gViewController`, the `ViewChanged` event) that
  the Personas pane decorates.
- `jihadInstallPrompt.js`: overrides `amIWebInstallPrompt`; reads `addon-install-*` topics.
- `jihadBundledAddons.js`: `AddonManager.getInstallForFile` / `getAddonByID`.
- All use `Cu.import` of `Services.jsm` / `XPCOMUtils.jsm` (would need porting if UXP moves to
  ES modules).

### 4.4 Engine prefs we set — `packaging/prefs/*.js`, `make-device-bundle.sh`, `EngineHost.cpp`
A renamed pref is **silently** ignored. Two prefs have no engine default on purpose (listed in
the checker): DNT (UXP dropped it; `EngineHost.cpp` sends the header) and `plugin.state.flash`.

### 4.5 The build — `build/desktop/`, `build/webos-oe/`
- mozconfigs (`mozconfig.goanna*`): `--enable-application=xulrunner`, `cairo-headless` (our
  patch 0006), audio options; the device's `mozconfig.goanna-arm` is a **release** build
  (`--enable-release --enable-gold`: per-function sections, the linker's dead-code removal and
  identical-code folding, all off in "developer" mode) in **Thumb-2** (`--with-thumb=yes`). The
  engine the device bundle takes is the PGO build (`mozconfig.goanna-arm-pgo`, its use phase, at
  `-O2`, the profile trained on the TouchPad: `build/webos-oe/engine-dist.sh` picks it when it
  exists and no plain build is newer; an engine change builds incrementally on the old profile);
  the plain `mozconfig.goanna-arm` build is at `-Os`. (`--disable-npapi-gtk2` went with
  `RB_20261006`: upstream no longer offers GTK2 NPAPI to a headless toolkit.)
- `build-daemon-arm.sh` assumes the dist layout (`dist/{bin,include,sdk/lib}`).
- `make-device-bundle.sh` reads the ICU data file's name from `engine-version.env` (`ICU_DATA`) and
  hard-codes the dlopened NSS and ffvpx libraries, the GRE file list, and the component manifests.
- `push-engine-update.sh` pushes the engine's loose files our branch changes (script modules,
  components, chrome bindings), derived from the branch's diff by `engine-loose-files.py` (since
  2026-10-18, T-387); a file the release itself changed still needs a full push (§6).

### 4.6 Version strings
`engine-version.env` holds them; `check-engine-pins.sh` checks the user agent and start pages
say the same. `extensions.guid.appCompatVersion` (56.9, `jihad-addon-prefs.js`) is the Firefox
version add-ons are judged against — it follows the engine's compatibility level, not its commit.

## 5. The tools

| Tool | What it tells you |
|---|---|
| `build/engine/update-engine.sh [TAG] / --finish / --abort / --pins` | moves the engine to an upstream release: the queue carried across with a three-way merge, the overlaps listed, the API checked, every pin rewritten (§6) |
| `build/engine/check-engine-pins.sh` | every pin and version string agrees with `engine-version.env` |
| `render/goanna/modules/JihadEngine.jsm` | the engine's JS surface the components use (modules, about:addons markup), in one place; `check-engine-api.py` checks its SURFACE block and that no component imports an engine module around it |
| `build/install-components.sh DEST REPO` | Jihad's components (every `render/goanna/components/*.manifest` with the files it names) and the engine shim into an engine dist: the device bundle and the desktop dist use it alike |
| `build/engine/engine-loose-files.py` | the engine's loose files our branch changes (the branch's diff mapped by the objdir's install records): what `push-engine-update.sh` sends beside libxul |
| `build/engine/check-engine-calls.sh` | the positional engine calls go through `render/goanna/EngineCalls.h` only (the wrapped methods are read from the header; a direct call anywhere in `render/` fails it) |
| `build/engine/patch-queue.sh --check` | the patch queue reproduces the engine branch exactly |
| `build/engine/check-engine-api.py [--uxp TREE]` | what in TREE no longer matches what Jihad uses: our exports (§4.1), IDL signatures and implemented interfaces (§4.2) against `engine-api-baseline.json`, the engine JS and about:addons markup (§4.3), prefs (§4.4), mozconfig options and the ICU file (§4.5). Run it on a candidate before building. |

## 6. Updating the engine (procedure)

Do not update the engine casually: it is a full rebuild (an hour or more), a full device push and
a regression pass. When it is time (the owner decides):

1. **Carry the changes across:** `build/engine/update-engine.sh [TAG]` (default: the newest
   `RB_*` release). It refuses unless `third_party/uxp` is at `UXP_PIN` and the queue reproduces
   it (an engine commit not yet in the queue would be left behind: `patch-queue.sh --add` it, then
   `--pins`). It fetches upstream, lists the files upstream **also** changed since our base,
   applies the queue to TAG in a worktree beside this repository with `git am -3`, and runs
   `check-engine-api.py` on the result (a FAIL stops it). A conflict stops it too: resolve in the
   worktree, `git add`, `git am --continue`, until done; `--finish` runs the API check then.
   (`--abort` gives up, until `--finish` has checked the branch out.)
2. **Read the overlaps** it lists: `git -C third_party/uxp diff UXP_BASE TAG -- <file>` against
   what our commit does there. A clean merge can still meet code that now behaves differently
   (2026-10-12: upstream moved the GTK2 NPAPI option under GTK toolkits; our mozconfig named it).
   Fix in the worktree with a new commit, or fold the fix into the commit it belongs to:
   `git commit --fixup <that commit>`, then `git rebase -i --autosquash <TAG>` (`--amend` only
   reaches the last one).
3. **Finish:** `build/engine/update-engine.sh --finish` checks the worktree (the API check too) and
   that `third_party/uxp` has no local changes before it changes anything; then it checks the
   branch out there, writes the queue again from it (so it applies to the new base next time),
   brings every pin along (`engine-version.env`, the OE recipe, the user agent, the three start
   pages and `.gitmodules`' branch) and runs `patch-queue.sh --check` and `check-engine-pins.sh`
   (the gitlink check passes once committed). Stopped part-way, it can be run again.
   Bump `JIHAD_APP_BUILD_ID` in `render/goanna/JihadUserAgent.h` so add-on data is checked again.
4. **Build and test on the desktop:** the desktop engine and the tests in §7
   (`build/desktop/build-*-test.sh`); they guard the touchpoints the device checklist does not
   reach one by one.
5. **Build** for ARM: the engine (`build/webos-oe/build-goanna-arm.sh all` in the build container,
   `docs/DEVICE-BUILD.md`), then the daemon, `make-device-bundle.sh`, and
   `build-variant-ipk.sh` for each variant. Keep the old object directory for a rollback (on ZFS a
   `cp -a` costs nothing).
6. **On the device:** a **full** variant push (`push-variant.sh <variant>`, each in turn) — not
   `push-engine-update.sh`, which sends libxul but not the engine's loose JS, CSS and chrome that
   the release changed with it. Then the checklist in §7. The daemon's start-up line must say all
   optional exports are present.
7. Re-write the checker's baseline (`check-engine-api.py --write-baseline`) once the desktop
   tests and the device checks pass; update `docs/ENGINE-SOURCE.md`; commit the queue, the pins and the gitlink
   together. Pushing the fork branch and the repository is the owner's.

## 7. What guards what

Desktop tests (`build/desktop/build-*-test.sh`, against the desktop engine build):

| Touchpoint | Tests |
|---|---|
| Engine start, page load | `embed-smoke`, `embed-load` |
| Page driving, window utils | `page-driver`, `coordmap`, `link`, `redirect`, `fail`, `rules`, `geo`, `find`, `focus`, `input2` |
| Input, reflow, offscreen zoom (0005) | `input`, `touch`, `coord`, `zoom`, `scroll`, `resize`, `xul` |
| Dialogs, downloads | `dialog`, `download`, `download2` |
| Profile, NSS (0014) | `cookie`, `tls` |
| Prefs, settings page | `services`, `settings2`, `prefsui` |
| Personas and the about:addons pane (the component, the theme manager through `JihadEngine.jsm`) | `personas` |
| Video controls (videocontrols.xml, which our branch changes) and the media paths (VP8, Theora, VP9 to the end) | `media` |
| App info, AppCompat (0011, 0039) | `xpi-mismatch` |
| History, lifecycle | `nav`, `history`, `leak` |
| Popups (0012) | `popup-probe`, `menupopup-probe` |
| Headless + offscreen exports | `headless-daemon`, `headless-roundtrip` |
| The whole daemon / NPAPI | `adapter-roundtrip`, `test-plugin` |

**Not covered by any desktop test** (device only): audio (the container has no sound server: the
media test skips its Vorbis case unless `JIHAD_MEDIA_SOUND=1` finds PulseAudio), the Pulse/cubeb
path, the YCbCr fix, `.xpi` link handling, Palm NPAPI/Flash.

Device checklist after an engine change (each shell): a page loads and paints; taps and
long-press land; pinch and double-tap zoom; an https page shows TLS 1.3 (howsmyssl.com); a
Flash movie plays with sound; a video plays with sound; an XPI installs (Palefill is
enabled); a Persona installs and paints the toolbar; about:addons, about:config and
about:settings open; printing finds the test sink (`render/goanna/test/ipp-sink.py`).

## 8. Next steps (not done yet)

- `docs/ENGINE-SOURCE.md`, the MPL record, names patches 0001 to 0074; 0075 to 0152 are to be
  written into it with their files (2026-12-07).

- The rest of the desktop suite (§7) re-run on the `RB_20261006` desktop engine: `prefsui`, `personas`
  and `media` were (2026-10-18, T-387); the others were last run on the old base.
