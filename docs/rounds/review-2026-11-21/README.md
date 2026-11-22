# Adversarial review, 2026-11-21 (ck:inspector on Fable)

Static review of the work no earlier review had covered: Find on Page (`60f6fc46`), a card behind frozen and the
plugin folders read out of process (`353baa3c`), site data beyond its logins (`a92a0d9e`), the adapter's invalidate
counter and the Mojo layer fix (`5f1233a7`, `5c7133ba`), and this week's device tools. The full report:
`inspector-report.md` (saved from the agent's hand-back). Each finding was checked against the code before anything
changed. Nothing below has run on the device yet: the TouchPad left USB at about 05:10 that morning.

| # | sev | finding | checked | done |
|---|---|---|---|---|
| F-001 | P1 | a plugin scan that times out, does not start or is killed becomes an invalid entry in `pluginreg.dat`: Flash gone until the file is deleted | holds (`JihadScanPluginOutOfProcess` returned `NS_ERROR_FAILURE` for all; `ScanPluginsDirectory` caches every failure) | engine patch **0127**: "not judged" is `NS_ERROR_ABORT`, left out of that scan only; a library that timed out is not tried again in the same process. The ARM engine builds |
| F-002 | P2 | the scan's limit does not hold when the scanner closes its output and keeps running (`waitpid` blocks) | holds | 0127: reading stops at the `end` line; the scanner is reaped within the limit and killed at its end; a child reaped by someone else is never signalled. The hostile fixture gains a library that closes its output and hangs (`MUTE`) |
| F-003 | P2 | a password-change form with no username field saves a second, empty-username login, and every later fill refuses to choose | holds | `jihadLogins.js`: with no username field, the site's one named login is updated; with several, nothing is asked; the fill prefers the one named login. New test `site-logins-change` |
| F-004 | P2 | a sandboxed frame (null principal, the site's address) is filled with the site's login | holds | the login's origin is the document principal's (`loginOrigin`): no fill, no question, no form data for a null, system or non-codebase principal. New test `site-logins-sandbox` (the frame page's `sandbox=1`) |
| F-005 | P2 | `game-round.py`'s pin experiments restore the masks on EXIT only (not on a dropped session's HUP/PIPE), and a second attempt takes the pinned masks for the original | holds | `trap 'exit 1' HUP INT TERM PIPE`; masks a lost run left are put back before any are read; ISOLATE pins nothing without a player |
| F-006 | P2 | the mmaptrace run pulled its summary after `daemon-stop.sh` deleted the directory; the QWOP README's "never active" is unsupported | holds | `run.sh` pulls first and makes the directory; the shim makes it too and says `[mmaptrace] active pid N`; the README corrected. The QWOP memory reading stands (from `/proc`) |
| F-007 | P2 | Forget this site leaves the HTTP cache, the auth cache, HSTS and the plugin's site data | holds (the kit's criterion was marked met) | `data.js` clears those (the cache and the auth cache whole, as ForgetAboutSite does); the criterion reopened until `site-data-page` runs again |
| F-008 | P2 | form history kept in clear, never offered back, its expiry never run | holds: nothing in this embedding sends `idle-daily`, so `browser.formfill.expire_days` (a Settings field) did nothing | expiry applied by the component a minute after the start and daily; more secret field names (ssn, social security, answer, dob, birth); no form data from a document without its own origin. **Offered back or not kept: the owner's to decide** |
| F-009 | P3 | Ctrl+F with a field focused never reaches the page; over a movie it opens the find bar | holds | the keydown goes to the page even in a field (`evenIfEditing`; a keydown only: nothing is typed), and a focused running plugin gets the key as any other (`FocusedIsPlugin`). The daemon builds |
| F-010 | P3 | `about:data?site=%E0` is a blank page | holds | the decode guarded |
| F-011 | P3 | `headroom-players.sh` keeps its cards on a HUP/PIPE; writes screenshots to a directory that may not exist | holds | the same trap; the directory made |
| F-012 | P3 | a player whose daemon died (init's child) is not this shell's to the round tools | holds | `myplayers` / `players`: its own command line decides when its parent is init |
| F-013 | P3 | a field's own selection equal to the search text can be reported as the current match | plausible, narrow | fixed 2026-11-21 evening with the larger defect its test found (a step from a match in a text field went back to the page's first match): `jihadPageCommands.js` (`fieldWithMatch`, `findStepInField`), `GoannaRenderPage::FindStepInField`, test `find-field-then-frame`; docs/rounds/f013-2026-11-21 |
| F-014 | P3 | Mojo's error panel is still `position: fixed` over the plugin's layer | holds | `absolute` (the scene does not scroll); to be seen on the device on a refused address |

**On the device** (it came back at about 06:05, rebooted; engine 0127, the daemon, its components and the Mojo stylesheet
pushed): `finger/` holds the round, **48 runs in the three shells, all passing** — `flash-hostile-plugins` with five
bad libraries, `site-logins-change`, `site-logins-sandbox`, every `site-logins-*` and `site-data-*` test, `find-ctrl-f`,
`appmenu-find`. Two needed a rerun:

- `site-logins-sandbox` failed first in every shell: no fill (the fix held), but the framed page never reported its
  state. A sandboxed document may not touch `document.cookie`, and `jihad-login.html`'s cookie writes were unguarded,
  so its script stopped. The writes are guarded now, and the test frames the page under a query of its own, because
  the engine's cache still held the old copy.
- Mojo's `site-logins-switches` lost one probe answer (30 s with no reply from the daemon on a page that had loaded and
  filled); it passed on its rerun.

Flash's own scan reads 0.63-0.95 s in the three shells (the daemons' logs), a tenth of the 10 s limit at rest. The form
data's expiry ran in the three daemons a minute after their start ("form data older than 180 days removed"). Mojo's
error panel, now absolute, covers the page area under the bar on a refused address, as before. (Its text calls
`http://…:9/` "not understood": the engine blocks that port, and the shell has no words for a blocked port. Minor.)

**The owner's answer to F-008 (2026-11-21): "Wire suggestions"** — cavekit-site-data.md R5, the build site's T-679.
