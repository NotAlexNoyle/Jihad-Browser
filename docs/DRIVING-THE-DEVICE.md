# Driving the browser on the device

Moved here from `context/kits/cavekit-overview.md` on 2026-11-07 (a kit holds requirements; these are how-tos).
The finger suite (`tools/device/finger/`, cavekit-finger-testing.md) is the current way to drive the card; the
inject channel below is what it stands on.

### Working on the card UIs
`build/webos-oe/push-card-js.sh <enyo|mochi|mojo> <files…>` is the card-JS loop: it stamps the
push, md5-verifies it on both sides, closes the card by its real `processid`, restarts LunaSysMgr
(the WebAppMgr JS cache is real), relaunches, and **fails unless the new stamp appears in the
device log**. A screenshot is not proof a card is alive (fb1 holds the last painted frame) and an
on-disk md5 is not proof a card reloaded — the stamp is. Hold stdin open on every `novacom run`
whose output matters (`sleep 4 | novacom run …`).

### Driving the browser without a human
Most acceptance criteria here are reachable without anyone touching the screen, but only if you
know the four traps below. All of this is gated on `$JIHAD_INJECT`, which stays OFF unless set.

**`jsurl` does NOT execute in a chrome document.** It loads a `javascript:` URL with the system
principal, which works in content — and in `about:addons` it does nothing at all:
`LoadURIWithOptions` returns NS_OK, so the inject line prints **`ok=1`**, and no code runs, no
error is raised, nothing reaches the console. Measured 2026-08-04 three ways (setting
`document.title`, `Components.utils.reportError`, a `gViewController` call). Treat `ok=1` from
`jsurl` as "the load was issued", never as "the script ran".

**So click the real control.** `rect`/`clickid` resolve an element and click its own centre in
viewport space, which is also zoom- and scroll-independent. Three forms:
`<id>` (getElementById) · `sel:<css>` (querySelector — an about:addons row is
`richlistitem[value="<addon id>"]`) · `anon:<css>|<anonid>` (XBL **anonymous** content, which is
where a row's `enable-btn`/`disable-btn`/`remove-btn` live — no id reaches them). Clicking the
real button is also the more honest test: it exercises the same command path a finger does.

**`clickid` is not a tap.** `clickid`/`dblclickid`/`clickoff` resolve an element and call the
engine's `ClickAt` DIRECTLY, skipping the input QUEUE — so anything `pump()` does after a click
does not happen: no link-clicked message, no click-nav re-drive, no `<select>` popup emission.
That is fine for reaching a chrome control, and wrong for anything about content navigation
semantics, where `click <x> <y> <n>` (card coordinates, the path a finger takes) is the one to
use. Measured 2026-08-04: the same anchor tap emitted nothing and ended `NS_BINDING_ABORTED`
through `clickid`, and emitted `linkClicked` and navigated through `click`.

**A dialog must be answered the way a PERSON would.** The daemon blocks on a reply FIFO with a
60 s deadline; a harness that answers in 300 ms proves almost nothing about the human path, and
one that never answers takes the default. `JIHAD_DIALOG_MS` shortens the deadline for tests that
WANT the default fast. When a test's whole point is the human path, **answer late on purpose** —
that is what caught the 5 s deadline that had been silently denying every real dialog
(cavekit-browser-services.md R3).

**On device, the card creates no engine page until it navigates.** The supervised upstart job
deliberately does not set `JIHAD_INJECT`, so driving the device means stopping the job and
running an ad-hoc daemon with the same environment plus `JIHAD_INJECT=1` — then launching the
card **at a URL**: `palm-launch -p '{"target":"…"}' <appid>`. Launch it bare and every inject
command answers `inject: no page`, because the start page is card-side HTML and no
`BrowserPageGoanna` exists yet. Kill the ad-hoc daemon with **SIGTERM** (not `-9`) when you are
done, or the add-on database and prefs never flush, and restart the job. Its process name is
`ld-2.23.so`, so `killall jihad-browserserver` matches nothing.

**The daemon's log holds no web address's query.** Since T-686 (2026-11-28) every address the daemon logs (openUrl,
link clicked, load done, `titleAndUrl`) is cut at its query and fragment, their lengths kept, an `about:` address
alone whole (`render/goanna/JihadLogUri.h`); since T-711 a `mailto:`, `tel:` or `sms:` address is its scheme and length
only. A check that reads the address
from the log (the finger suite's `expect url`, `wait url`) cannot see a query: read the page's own `location` through
the compat component's probe (`tools/device/finger/README.md`, "A probe inside a page").

### Device scripts: the bench's traps (2026-12-06/07)

Each of these cost a round or the bench itself; none is visible from the source.

**The device's shell is BusyBox 1.17.3.** It has no `mkfifo` (the app watcher's FIFO came out a plain empty file and
its watcher read the end of its stdin at once, t714 m2b) and no `grep -x` (the finger suite's device check printed
grep's usage on every run from 2026-11-28 to 2026-12-07 and saw no leftover script). Join processes by a pipe, compare
whole lines with `case` in a loop, and declare a function's variables `local`.

**dev-sh ends what the host has left, a subshell included.** `build/webos-oe/dev-sh.sh` removes its script file when a
call is done, and the next call's device wrapper (`dev-sh-wrap.sh`) ends every process whose command line names a
`/tmp/dev-sh.N` file that is gone, with everything under it (this is what ends the loops of a lost novacom link). A
`( … ) &` subshell is a fork of the script's shell and keeps its command line, so it dies at the next call. Something
that must outlive its call starts as a plain background pipeline of commands that exec their own command lines, each
writing its pid for the call that ends it (the app watcher: `sh -c "echo \$\$ > holder; exec sleep 4300" | sh watch.sh &`).

**Never signal a placeholder pid.** On 2026-12-06 the agent, debugging the app watcher by hand, gave it `1` as its pipe
holder's pid; the watcher's exit ended its holder with `kill`, and SIGTERM went to init. The TouchPad's upstart 0.3.8
re-executes itself on SIGTERM and loses every job's state: `status` then says stop/waiting for LunaSysMgr, novacomd
and the jihad jobs while their processes run (it re-executed twice that day). A script ends only a process it
started, by the number that process wrote, after checking that the number is above 1 and its `/proc/N/cmdline` is
still the one it started; never a number given on a command line or read from a file unchecked, and never by a
pattern (memory: never kill by your own pattern). Recovery: a reboot by the power service
(`palm://com.palm.power/shutdown/machineReboot`); after it the host's novacomd may not list the device again until it
is restarted (`pkexec`, the owner's password) or the cable is replugged. Then check the charger's `currentlimit` and
the battery, `status LunaSysMgr` (running) and the three jihad jobs before any round.

**Another app's card and the way back.** When a test opens the system's Email, Phone or Messaging app and closes it,
the system may go straight back to the browser's card instead of the card view, so a tap in the middle of the screen
lands on the page; or the closing app's card is still in the middle of the card view, and the tap opens it again
with the browser's card frozen behind. Wait until the app is off the running list
(`palm://com.palm.applicationManager/running`), and tap only when the daemon has not logged `card thawed` since the
close (the finger suite's `card-back`). On this device Email, Phone and Messaging were found running in the
background at every script's start (t714 m2): a test that counts an app's opening closes them first (the `app-watch`
fixture). A launch of the browser with no target is not a way back: it opens a new card.
