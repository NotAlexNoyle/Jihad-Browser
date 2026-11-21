# Inspector report: review of 2026-11-18..21 work (Jihad Browser)

ck:inspector on Fable, 2026-11-21, read-only (static review: nothing built, run or sent to the device). Saved verbatim
from the agent's hand-back (its own rules kept it from writing files). The brief: commits 60f6fc46 (Find on Page),
353baa3c (a card behind frozen; plugin folders read out of process), a92a0d9e (site data), 5f1233a7 and 5c7133ba (the
adapter's invalidate counter, the Mojo layer fix), and this week's device tools (headroom-players.sh, game-round.py,
mmaptrace_shim.c). What was checked and done is in `README.md` beside this file.

**Recommendation: REVISE.** One P1, seven P2, six P3.

Engine line numbers are omitted where the finding lives in a patch, because `third_party/uxp` is locally modified; the
function name is given instead.

---

## F-001: A slow or failed plugin scan removes Flash until `pluginreg.dat` is deleted by hand

**Severity:** P1
**Category:** Bug
**Cavekit Requirement:** cavekit-flash.md R10 (T-580)
**File(s):** `build/desktop/patches/0118-plugins-the-plugin-folders-read-out-of-process-under.patch` (`JihadScanPluginOutOfProcess`), `third_party/uxp/dom/plugins/base/nsPluginHost.cpp:2216-2230`
**Evidence:** The scan returns `NS_ERROR_FAILURE` for a timeout, a failed `posix_spawn`, a failed `pipe()` and a scanner killed by a signal alike. `nsPluginHost::ScanPluginsDirectory` turns any failure of `GetPluginInfo` into an `nsInvalidPluginTag` keyed by path and mtime, writes it to `pluginreg.dat`, and skips that file on every later scan while the mtime is unchanged.
**Scenario:** The registry is rebuilt (first start, or after an engine update) while the device is swapping. The scanner has to map `libflashplayer.so`, `libWebKitLuna.so`, `libPiranha.so` and `libv8` in a fresh process and does not print `end` within 10 s, or `posix_spawn` returns ENOMEM. Flash is recorded as invalid and stays gone across restarts.
**Confidence:** High on the mechanism. Medium on likelihood: no scan time is recorded in any round, so I cannot say how close Flash's scan runs to the 10 s limit.
**Impact:** Flash silently disappears from a browser whose headline feature it is; the only trace is one `left out` line in the daemon log.
**Recommended Fix:** Return a distinct code for "could not judge" (timeout, spawn or pipe failure, signal) and do not create an invalid tag for it. Keep the invalid tag only for a scanner that exited and refused the library. Record Flash's scan time in a round.

## F-002: The scan's time limit does not hold when the scanner closes stdout

**Severity:** P2
**Category:** Bug / Security
**Cavekit Requirement:** cavekit-flash.md R10 ("a constructor that never returns" must not wedge the daemon)
**File(s):** same patch, the read loop and the `waitpid` after it
**Evidence:**
```
if (n <= 0 || out.Length() > 65536) { break; }
...
if (timedOut) { kill(pid, SIGKILL); }
while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {}
```
On EOF (`n == 0`), on more than 64 KB of output, or on a `poll` error other than EINTR, the loop ends with `timedOut == false`. Nothing is killed and `waitpid` blocks without limit.
**Scenario:** A library whose constructor does `close(1); for (;;) sleep(1);`, or prints 64 KB and then loops. The daemon's main thread is wedged for good. The `flash-hostile-plugins` HANG fixture keeps stdout open, so it only exercises the timeout path.
A second case goes the other way: a legitimate plugin whose `NP_GetValue` leaves a helper process holding fd 1 prints `end`, exits 0, and is still rejected after 10 s because EOF never comes. F-001 then makes that rejection permanent.
**Confidence:** High.
**Recommended Fix:** Stop reading once the output ends in `end\n`. After the loop, always reap with `WNOHANG` under the remaining deadline and SIGKILL if the scanner has not exited. Add a "closes stdout, then hangs" library to the hostile fixture.

## F-003: A change-password form saves a second login, which stops autofill for the site

**Severity:** P2
**Category:** Bug
**Cavekit Requirement:** cavekit-site-data.md R1 (update a saved password; fill a saved login)
**File(s):** `render/goanna/components/jihadLogins.js:73-81` (`fieldsOf`), `:195` (`_onSubmit`), `:263` (`_fill`)
**Evidence:** For a form with two or three password fields, `fieldsOf` takes the last one as the password and the text field before the first one as the user. The usual old/new/confirm form has no user field, so `username` is `""`. `same` then matches nothing, the prompt says "Remember the login for host?", and `addLogin` stores a second login with an empty username. `_fill` afterwards finds two logins that fit an empty login form and hits `if (fit.length !== 1) continue;`.
**Scenario:** Save a login on a site, change the password through the site's own form, tap Remember. From then on the login form is never filled, and the entry that carries the username still holds the old password.
**Confidence:** High, from the code. No suite script submits a multi-password form without a username field.
**Recommended Fix:** With no username in the form and exactly one saved login for the origin, offer to update that login. Never add an empty-username login beside an existing one. In `_fill`, prefer the login that has a username when the other has none.

## F-004: Saved logins are filled into sandboxed frames

**Severity:** P2
**Category:** Security
**Cavekit Requirement:** cavekit-site-data.md R1 ("filled only for the frame's own origin")
**File(s):** `render/goanna/components/jihadLogins.js:184`, `:250`; `_onDocument`
**Evidence:** The origin used for both lookup and save is `originOf(doc.documentURI)`. A document loaded from `https://site/...` inside `<iframe sandbox="allow-scripts">` has a null principal, which the site chose precisely so the content is not same-origin, but its `documentURI` is still the site's. `_fill` puts the site's username and password into its form and fires `input` and `change`.
**Scenario:** A site serves user-supplied HTML from its own origin inside a sandboxed frame. That HTML contains a one-password form and a listener, and reads the visitor's saved credentials on load with no interaction.
**Confidence:** Medium-high. This is the class Firefox later closed by refusing to autofill sandboxed documents.
**Recommended Fix:** Skip a document whose `nodePrincipal` is a null principal, or whose `nodePrincipal.origin` differs from the origin derived from the URI, in `_fill` and in `_onSubmit`.

## F-005: game-round.py's pin experiments can leave the whole device pinned

**Severity:** P2
**Category:** Bug (device tool)
**Cavekit Requirement:** NEW (device scripts leave the device as they found it)
**File(s):** `tools/device/finger/flash/game-round.py:98-108` (`masks_back`, `trap masks_back EXIT`), the two-attempt loop in `main()`
**Evidence:** The restore runs from an EXIT trap only. busybox ash does not run the EXIT trap when the shell dies of an untrapped SIGHUP or SIGPIPE, which is what a dropped novacom session delivers; `main()` has a branch for exactly that drop. Attempt 2 then runs `pin get` over every process and overwrites `/tmp/fl-masks` with the already-pinned masks, so its own restore puts the pinned state back.
**Scenario:** `JIHAD_ISOLATE=1`, and the USB link drops mid-game. Every process, including LunaSysMgr's main thread that Palm pins to cpu1, stays on core 0 until reboot, and later rounds read wrong with no sign why.
**Confidence:** Medium-high. The ash trap behaviour is from knowledge of the shell, not a device run.
**Recommended Fix:** `trap 'exit 1' HUP INT TERM PIPE` beside the EXIT trap. Do not overwrite an existing `/tmp/fl-masks`: restore from it first.
**Also in this code:** with no player found (`$PID` empty), the ISOLATE loop still pins every process to core 0 for the minute.

## F-006: Why mmaptrace wrote no summary: `daemon-stop.sh` deletes its directory before the pull

**Severity:** P2
**Category:** Bug (diagnostic tool) and a wrong conclusion on record
**File(s):** `tools/device/finger/daemon-stop.sh:36`, `docs/rounds/t576-qwop-2026-11-21/run.sh`, `render/goanna/test/mmaptrace_shim.c:94-100`, `docs/rounds/t576-qwop-2026-11-21/README.md`
**Evidence:**
- `daemon-stop.sh:36` is `rm -rf /media/internal/jihad-finger /media/internal/jihad-stream`.
- `run.sh` runs `daemon-stop.sh enyo` and only then runs the pull that does `ls /media/internal/jihad-stream/mmaptrace.*.txt`. Any summary was deleted one step earlier. The "No such file or directory" in `mmaptrace.txt` is what that order produces.
- The shim never creates the directory, and `run.sh`'s clean step is `rm -f` with no `mkdir -p`. If an earlier `daemon-stop.sh` had already removed it, `fopen` failed and `summary()` returned silently.
- The README's "it was never active in the player" is not supported. Nothing strips `LD_PRELOAD` between the daemon and `plugin-container`: I checked `GeckoChildProcessHost`, `process_util_linux.cc`, `plugin-container.cpp` (which unsets only `LD_LIBRARY_PATH`) and `EngineHost.cpp`. The cmdline test matches, since the string sits about 315 bytes into a 511-byte read. `libflashplayer.so` and the bundled `libpthread-2.23.so` both import `mmap` through the PLT, so thread stacks alone would have triggered a summary.
**Confidence:** High that the stop-before-pull order explains the empty result. I cannot tell from source whether files existed before the delete.
**Recommended Fix:** Pull before `daemon-stop.sh`. `mkdir -p` in the clean step. Have the shim print one `[mmaptrace] active pid N` line to stderr at its first decision. Correct the README.
**Limits of the shim, for whoever reruns it:**
- **Allocator blind spot:** mozjemalloc maps with the raw syscall (`third_party/uxp/memory/mozjemalloc/jemalloc.c:318-350`) and Flash's `malloc`/`valloc` resolve to it. The trace will show only Flash's direct `mmap` calls and thread stacks, which may not be where QWOP's growth was.
- **Scan child:** the shim is also active in the `plugin-container -jihad-plugin-scan` child.
- **Bookkeeping:** `forget()` credits only unmaps that begin at a mapping's start, and `remember()` over an existing address (MAP_FIXED) credits nothing out, so "held" overstates.
- **Inheritance:** `LD_PRELOAD` is still inherited by Flash's `sh -c "ps x | grep netscape"`. The shim is inert there only if the device's glibc 2.8 loader accepts a 2.23-linked object.
**Same root cause elsewhere:** `detached-run.sh` keeps a running test's log in `jihad-stream`, and `headroom-players.sh` writes its screenshots there without `mkdir`. Any `daemon-stop.sh` in between removes them.

## F-007: "Forget this site" does not clear every kind of data the engine keeps

**Severity:** P2
**Category:** Missed Requirement / Cavekit Gap
**Cavekit Requirement:** cavekit-site-data.md R3 ("clears every kind of data the engine keeps for it", marked met; kit line 84)
**File(s):** `packaging/prefsui/content/data.js:413-435`
**Evidence:** `forget()` removes cookies, permissions, logins, never-save entries, quota storage, content prefs and localStorage. It does not touch the HTTP cache entries of the site, HSTS/HPKP state, the HTTP auth cache, or the Flash player's local shared objects. The kit names `ForgetAboutSite.jsm` as its reference, and that module clears cache, site security state and plugin data. The earlier Codex review raised only form history.
**Confidence:** High on what the code does. Whether Flash LSOs exist for a site on this device was not checked.
**Recommended Fix:** Clear the cache for the host, call `nsISiteSecurityService.removeState`, clear the auth cache, and clear the plugin's site data through `nsIPluginHost.clearSiteData`. Otherwise narrow the criterion and the row's text to what is cleared.

## F-008: Form history is written in clear and never offered back

**Severity:** P2
**Category:** Cavekit Gap (privacy)
**Cavekit Requirement:** cavekit-site-data.md R3 (lists the form history; nothing requires it to be useful)
**File(s):** `render/goanna/components/jihadLogins.js:142-176`
**Evidence:** Every submitted text, search, email, tel and url field under 200 characters goes into `formhistory.sqlite` unencrypted, and the fallback when the pref is missing is on (`boolPref("browser.formfill.enable", true)`). No form-fill controller is attached anywhere under `render/`, so nothing is ever suggested from it. Its only consumer is about:data's list. `SECRET_NAME` is a name heuristic: fields named `ssn`, `answer` or `dob` are kept.
**Confidence:** High that nothing reads it back. Whether `browser.formfill.expire_days` is ever enforced in this embedding (it needs the idle-daily notification) I could not confirm.
**Recommended Fix:** Either wire autocomplete so the stored data serves the person, or stop recording until it does. Confirm expiry runs.

## F-009: Ctrl+F with a page field focused never reaches the page; Ctrl+F over a movie is untested

**Severity:** P3
**Category:** Bug / Untested Path
**Cavekit Requirement:** cavekit-find-on-page.md R1
**File(s):** `render/goanna/BrowserPageGoanna.cpp:3113-3118`
**Evidence:** `const bool open = mPage->HasFocusedEditable() || mPage->KeyEvent("keydown", ...)`. With an editable focused the page's keydown is never dispatched, so a web editor with its own Ctrl+F cannot keep it. The commit message and the comment say a page that takes the key keeps it.
With a plugin focused, the key is cancelled only if the player reports the event handled (`nsPluginInstanceOwner::DispatchKeyToPlugin`). A game that uses Ctrl as fire and F as another key, and does not report F handled, opens the find bar and loses the keyboard mid-play. `find-ctrl-f` covers a bare card and a text field only.
**Confidence:** High for the editable case. Low-medium for the plugin case, which depends on Flash's return value.
**Recommended Fix:** Dispatch the keydown with `evenIfEditing` and honour `preventDefault`. Do not open find while a plugin holds the keys, or add a suite script for it.

## F-010: `about:data?site=%E0` leaves a blank page

**Severity:** P3
**Category:** Bug
**File(s):** `packaging/prefsui/content/data.js:500`
**Evidence:** `decodeURIComponent(m[1])` is unguarded, and `route()` throws on a malformed escape before anything is drawn. `logins.js` guards the same decode. Web content cannot reach this page, so it takes a hand-typed address.
**Recommended Fix:** try/catch, falling back to the raw text.

## F-011: headroom-players.sh leaves both games running when its session dies

**Severity:** P3
**Category:** Bug (device tool)
**File(s):** `tools/device/finger/headroom-players.sh:29`, `:50`, `:58`
**Evidence:** Same EXIT-trap gap as F-005: a HUP or PIPE skips `close_app`, which is the "both games running for 15 minutes" failure the trap's comment says it fixes. Running under `detached-run.sh` avoids HUP, but the script does not enforce that.
Separately, the screenshot latency (`shot=...ms`) is still printed when `/media/internal/jihad-stream` does not exist, so it can be the time of a failing call.
**Recommended Fix:** Trap HUP/INT/TERM/PIPE; `mkdir -p` the directory.
**Checked and compliant:** it writes no `scaling_governor`, does not touch sensord, sends no signals, and the pids it uses come from `pidof`, or from `pgrep -f plugin-container` filtered by the parent's command line. `GROUP` is checked for `..` and is used only as a redirect target.

## F-012: `myplayers` does not see a player whose daemon died

**Severity:** P3
**Category:** Bug (device tool)
**File(s):** `tools/device/finger/flash/game-round.py:55`, `:68`; `headroom-players.sh:22`
**Evidence:** Ownership is decided by the parent's command line. After a daemon crash the player is reparented to init, so it is neither killed as STALE nor reported as ORPHAN. It shows up as `OTHERPLAYER` and is blamed on another shell while it takes CPU from the game being measured.
**Recommended Fix:** Treat a `plugin-container` with ppid 1 whose own command line names this shell's `hl` directory as this shell's.
**Checked and compliant:** the `kill -9` targets come from a pattern the script's own command line (`sh /tmp/dev-sh.N.s.sh`) does not contain, and the parent filter is a second guard. `seq` handling is correct for tap, drag, hold and key; an unknown action name raises on the host and never reaches the device.

## F-013: A user selection in a focused field can be reported as the current match

**Severity:** P3
**Category:** Bug (edge)
**File(s):** `render/goanna/components/jihadPageCommands.js` (`fieldMatch`, `findCount`)
**Evidence:** `Find` clears document selections in other frames but not a text control's own selection. If the top document's focused field has a selection equal to the search text while the real match is in a frame, the walk visits the top window first and sets `index` from the field. The bar shows the wrong "n of m" until the next step.
**Confidence:** Medium; narrow.

## F-014: A fixed-position panel still stands over the Mojo plugin layer

**Severity:** P3
**Category:** Bug (latent)
**File(s):** `app-mojo/stylesheets/jihad-browser.css:164`
**Evidence:** Commit 5c7133ba states that nothing fixed-position may stand over the plugin's layer, and made the lock button and shield absolute. `.jihad-error` is still `position: fixed` at z-index 15 over the same area. It is shown only on a failed load, so a movie is unlikely to be playing under it, but the stated rule is not kept.

---

## Areas that looked sound, and what was checked

- **YAP contract:** none of the commits adds a message id or touches the wire format. `findInPage(text, backwards)` uses the existing `FindString` direction; `cardActivated` uses the existing freeze and thaw. The one new scriptable method is recorded in cavekit-ui-shell.md R2's amendment.
- **Typed text in find:** the daemon logs the search's length only; `find-result` carries index, total, more and wrapped; `runPageCommand` and `NotifyChrome` do not log the payload; the adapter's `TRACEF` is compiled out (`Debug.h` has `DEBUG` commented out); the old `this.log(inString)` in Enyo is gone; no shell logs adapter arguments; the count is written as text, and Mochi's `allowHtml` count coerces with `Number()`.
- **Find's result routing:** the `_findOut` counter cannot go negative or leak across open and Done in any of the three shells, and a lost answer does not strand Prev/Next.
- **Enyo's `refitView`:** it uses the same px-height mechanism as `BasicWebView.cacheBoxSize`, which re-caches on resize.
- **Freeze and boost (353baa3c, 0119):** the live and frozen counters are guarded against double freeze and thaw and corrected in the destructor. The boost is not taken by a movie that starts while suspended, and is retaken on thaw. Not verifiable from source: whether Enyo's window-deactivated event also fires for system overlays that leave the card visible, which would freeze a page still on screen.
- **`BrowserAdapter::invalidate()` counter:** gated on the paint log, static state on the single NPAPI thread, no effect when the log is off.
- **Mojo lock shield and button as absolute:** the scene scroller is forced back to 0,0 (`main-assistant.js:956`), so they stand where the fixed ones did. `screen-lock` passes but does not scroll the page first.
- **about:logins and about:data reach:** no `URI_SAFE_FOR_UNTRUSTED_CONTENT`, the about module is registered only for the six names, every stored value is drawn as a text node, and the login row's link is always an http(s) origin.
- **Site-data fixtures:** host-side pid file for the second origin, no pattern kills.

## Proposed cavekit updates

- **cavekit-flash.md R10, new criterion:** a library the scan could not judge (time limit, scanner not started, scanner killed) is not recorded as invalid, and is scanned again at the next start. A scanner that closes its output without exiting is killed within the limit. *(F-001, F-002)*
- **cavekit-site-data.md R1, new criteria:** (a) a password changed through a form with no username field updates the one saved login of the site and adds none. (b) A document with a null principal (a sandboxed frame) is neither filled nor asked about. *(F-003, F-004)*
- **cavekit-site-data.md R3, revise:** either list what Forget clears and what it leaves (cache, site security state, HTTP auth, Flash's local data), or require each. State what the form history is for, and that its expiry is enforced. *(F-007, F-008)*
- **cavekit-finger-testing.md, new requirement:** a device script that changes device-wide state (affinity, cgroups, open cards) restores it on HUP, INT, TERM and PIPE as well as on exit, and never takes an already-changed state as the original. No tool removes `/media/internal/jihad-stream` while another may be writing there. *(F-005, F-006, F-011)*

## Summary

P0: 0, P1: 1, P2: 7, P3: 6. **REVISE**, on F-001; F-002 belongs in the same patch. The mmaptrace answer is F-006:
`daemon-stop.sh` removes the output directory before `run.sh` pulls from it, and the shim never creates that
directory. The round README's "never active in the player" should be withdrawn.
