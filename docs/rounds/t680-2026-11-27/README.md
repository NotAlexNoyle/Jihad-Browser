# T-680, host side: the daemon's half of the login offer, written and kept as a patch (2026-11-27)

**In the tree since `f16d0751` (2026-11-27 15:00), behind the pref `jihad.logins.offer`, off by default**: with it off the
card is asked at the submission as before (`_askNow`). Built for ARM; not run on the device with the pref on.

Written while the Flash round held the device (a builder agent on Fable, host only). As first kept, not in the tree: `t680-host-side.patch` (five files: `jihadLogins.js`, `BrowserPageGoanna.{h,cpp}`,
`JihadBrowserServer.{h,cpp}`). It is kept out of the tree on purpose: it takes the modal question away at a
submission, and until a shell has its key and sheet (T-682 to T-684) a build carrying it can save no login at all and
fails the eight `site-logins-*` scripts. Apply it (`git apply docs/rounds/t680-2026-11-27/t680-host-side.patch`, made
against `4135383d`) when T-680 is taken up in its turn; `BrowserPageGoanna.cpp` has not been through a compiler.

Checked on the host: `node --check`; `check-yap-contract.sh` (73 commands, 58 messages, unchanged);
`g++ -fsyntax-only` on `JihadBrowserServer.cpp`; the suite's lint; `node harness.cjs
<path>/jihadLogins.js` with the patch applied (the engine's services mocked, the clock by hand: 46 checks of the
offer's states, and no test username or password in any log line or word told).

## The wire (no new YAP message; the comment block above `LoginOffer` in the patch is the authority)

- Daemon to card: the adapter's `actionData("jihad-login-offer", "save" | "update" | "none")` (YAP msgActionData,
  0x200F, a message of the frozen contract this browser had no use for), to the page's own card on its own socket,
  not on the variant's Luna channel. The word is the card's state: the same word again is the same offer; a card that
  sends `pageFocused(true)` is told a standing offer again.
- Card to daemon: `selectPopupMenuItem("jihad-login-offer", 0 | 1 | 2)` (Save or change the saved password, Never for
  this site, Not now). After 0 and 1 the card is told "none"; after 2 nothing (the offer stands, the key stays: R1).
- Component to daemon: the observer topic `jihad-login-offer` (the top window, the word); back,
  `jihad-login-offer-answer` (`save`, `never`, `later`). The inject channel answers as a card: `popupsel
  jihad-login-offer N`.
- Where the shells hook in: Enyo `app/source/JihadWebView.js` (as for downloads), Mochi's kind in
  `app-mochi/source/JihadWebView.js`, Mojo's `hookDownloads` in `main-assistant.js`. Enyo must add the
  `selectPopupMenuItem` literal first (Mojo's set stays a subset), with an amendment line in `cavekit-ui-shell.md` R2
  and `cavekit-mojo-ui.md` R3.

## The readings taken where the kit leaves room (the builder's, to be confirmed or changed when the task is done)

- "Site" is the registrable domain, the host for an address or a one-word host: on the bench ports 8077 and 8079 are
  one site. A login in a frame of another site than its page's is not offered.
- "Within five seconds": the wait is 4 s; a page begun and not loaded gets 4 s more; an offer made early is taken
  back if its page then shows the same form.
- "The same form": the action without its query and fragment, and the two fields' names, in the first document that
  follows. `render/goanna/test/jihad-login.html` submits to itself and so reads as a refused login: T-686's pages
  need an accepting one.
- A login is held only when a finger's press or Enter was seen on that document within 2 s, or a person typed (or
  this component filled) its password: a script's own submission holds nothing (R4).
- A newer login replaces a standing offer only when it is itself held; Never drops that origin's offers in every
  card; Save with the key store locked stores nothing and keeps the offer; Save looks at the store again when
  answered.
- In `_onSubmit` the sent-as-saved branch now comes before the never-list check ("used last" is noted there too), and
  a private context returns at once.

## To prove on the device (none done)

The file compiles for ARM and the desktop; the daemon logs `the card is told "save"` after an accepted login's next
page and nothing at the submission; `actionData` reaches each shell's listener and a shell without the method is
unharmed; `selectPopupMenuItem` reaches the daemon from each shell; Save, Update, Never by `about:logins`; a refused
login tells nothing; no page: told after 4 s; two cards on one site: the submitting one alone; the card closed, the
site left (Back to a cached page too): "none"; a probe-filled form sent by a tap is held, `form.submit()` at load is
not; the bench's address as a site; `timesUsed` and `timeLastUsed` in `logins.json`; the log and the Luna channel
searched for the test logins.
