---
created: "2026-11-23"
last_edited: "2026-11-28"
complexity: medium
---

# Cavekit: Password Autofill, and the Offer to Save by the Padlock

## Scope
The owner, 2026-11-23: **"new kit: password autofill, with suggestions in the address bar by the certificate for
saving after logging in, like a desktop browser"**.

Logins are saved and filled already (cavekit-site-data.md R1, 2026-11-18), in the plainest way that could work: the
form's submission **stops on a modal question** in the card ("Remember the login?") before anyone knows whether the
password was right, and a site's form is filled at its load with the one saved login, or left alone when there are
several. A desktop browser does neither. It lets the login go through and then shows a key beside the site's
certificate in the address bar, with a small sheet that offers to save and blocks nothing; and where a site has
several accounts it fills the one used last and lists the others under the field. This kit is those two things, and
the logins that never submit a form at all.

**The owner's three decisions, 2026-11-23:**
1. **The offer by the padlock replaces the modal question.** It is the only way a login is saved or updated; the
   question at the submission is removed in the three interfaces (cavekit-site-data.md R1's first and third criteria
   are rewritten to point here when R1 below is met).
2. **Several saved logins: the one used last is filled, the others are listed** under the username field, and
   picking one fills both fields.
3. **The offer stays until it is answered or the site is left.** Its sheet opens once by itself; dismissed, the key
   stays beside the padlock while the card is on that site.

"The padlock" is the address bar's certificate button of cavekit-ui-shell.md R8, in each interface. "The list" is the
list under a field that cavekit-site-data.md R5 made for the form history, with its rules (nothing a page can read or
press, never logged).

**Out of scope:** generating passwords; a master password's set-up (as in cavekit-site-data.md); syncing and
importing; HTTP authentication dialogs (cavekit-browser-services.md R4: their own prompt); filling anything but a
username and a password (addresses, cards); breach or weak-password warnings.

Reference: `render/goanna/components/jihadLogins.js` (the component that watches submissions and fills),
UXP `toolkit/components/passwordmgr/` (`nsILoginManager`, `LoginManagerContent.jsm`'s formless capture,
`LoginManagerParent.jsm`'s doorhanger logic, `nsLoginManagerPrompter.js`), cavekit-ui-shell.md R8 (the padlock),
cavekit-site-data.md R1, R2, R5.

## Requirements

### R1: The offer to save comes after the login, beside the padlock
**Description:** A login that went through is offered for saving by a key beside the padlock and a sheet under it;
nothing stops the login on its way.
**Acceptance Criteria:**
- [x] Submitting a login form asks nothing: the submission leaves at once, and no dialog stands over the card at any
  time for a login *(2026-11-28, T-686, the sweep: docs/rounds/t686-2026-11-27/sweep, 72 runs in Enyo, Mochi and Mojo, 0 failed: `site-logins-offer-save`, no dialog 4 s after the tap and the sent page shown; the same pair in the nine site-data scripts)*
- [x] When the page the submission brought has loaded, a key shows beside the padlock and its sheet opens by itself,
  once: it names the site and offers **Save**, **Never for this site** and **Not now** *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: offer-save 17-19, offer-open 18-20 and 27-31 (the sheet once), two-cards; docs/rounds/t686-2026-11-27/criteria.md)*
- [x] The page under the sheet works while the sheet is open (it scrolls, its links are followed); a tap on the page
  closes the sheet and the key stays *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: offer-open: the link followed with the sheet open, the page scrolled under it, a tap closing it, the key staying; Mojo's frames read; docs/rounds/t686-2026-11-27/criteria.md)*
- [x] **Save** saves the login (username, password, the page's origin, the form's action origin): `about:logins`
  lists it and the site's form is filled at its next load; the key goes *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: offer-save 20-27, action-origin 18-27 (the form's action origin kept and filled by), several; docs/rounds/t686-2026-11-27/criteria.md)*
- [x] **Never for this site** saves nothing and puts the site on the never-save list (cavekit-site-data.md R2); the key
  goes, and a later login there offers nothing *(2026-11-28, T-686, the sweep: docs/rounds/t686-2026-11-27/sweep, 72 runs in Enyo, Mochi and Mojo, 0 failed: `site-logins-offer-never`)*
- [x] **Not now** closes the sheet and the key stays; a tap on the key opens the sheet again *(2026-11-28, T-686, the sweep: docs/rounds/t686-2026-11-27/sweep, 72 runs in Enyo, Mochi and Mojo, 0 failed: `site-logins-offer-later`, the sheet opened again pictured in each shell)*
- [x] The key stays through further pages of the same site and goes, the login forgotten, when the card loads another
  site, when the card is closed, and when the daemon ends; a new login on the same site replaces a standing offer *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: offer-later, offer-open, offer-ends (the card closed, the daemon ended), refuse-update; docs/rounds/t686-2026-11-27/criteria.md)*
- [x] A known username sent with another password is offered as **Update the saved password**: Save changes the saved
  login and adds none; a new username on a site that has saved logins is offered as a new login beside them *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: refuse-update 38-46 (the update sheet pictured), several, sent-as-saved; docs/rounds/t686-2026-11-27/criteria.md)*
- [x] A login sent exactly as it is saved offers nothing (its last use is noted, which is what R2 fills by) *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: sent-as-saved 37-43 (its use noted, nothing told); docs/rounds/t686-2026-11-27/criteria.md)*
- [x] **A refused password is not offered**: when the page that follows holds the same login form again (its action
  and its fields' names), no key shows *(2026-11-28, T-686, the sweep: docs/rounds/t686-2026-11-27/sweep, 72 runs in Enyo, Mochi and Mojo, 0 failed: `site-logins-offer-refused`, the offer dropped and no "save" for 6 s)*
- [x] The offer is the card's own: another card on the same site shows no key, and a card in the background shows its
  key when it comes to the front, the sheet not opened by itself more than once *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: two-cards (inject commands one at a time, 9cfc8e06); docs/rounds/t686-2026-11-27/criteria.md)*
- [x] A submission that brings no page (an empty answer, a download) is offered within five seconds all the same *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: offer-nopage (204), offer-download (an attachment); docs/rounds/t686-2026-11-27/criteria.md)*
- [x] With Settings' "Remember logins for sites" off, for a site on the never-save list, with a master password set
  and not entered, in a private context and for a document without an origin of its own, no key shows
  (cavekit-site-data.md R1's rules, unchanged). (A private context: this browser has no private mode yet; the engine's
  own flag is asked before anything is offered, so one that comes is covered, as cavekit-site-data.md R5 words it.) *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: switches, offer-never, offer-locked (master locked; a sandboxed frame); the private context worded above; docs/rounds/t686-2026-11-27/criteria.md)*
**Dependencies:** cavekit-site-data.md R1, R2; cavekit-ui-shell.md R8

### R2: A site's saved logins fill its form, and the others are a tap away
**Description:** The login used last is filled when the form appears; every other saved login for the site is listed
under the username field.
**Acceptance Criteria:**
- [x] With one saved login the form is filled as it is today (cavekit-site-data.md R1); with several, the one used
  last is filled (the last one filled into a form that was then sent, or picked from the list, or saved) *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: save, several, sent-as-saved, script-filled; docs/rounds/t686-2026-11-27/criteria.md)*
- [x] A tap in the username field of a login form lists the site's saved usernames under it, the last used first,
  whether the field is empty or filled; letters typed narrow the list to the usernames that begin with them *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: several, list-more (the empty field; letters narrowing), autocomplete-off; docs/rounds/t686-2026-11-27/criteria.md)*
- [x] Picking a username fills it and its password, and the page's own input events fire as if typed; that login is
  then the one used last *(2026-11-28, T-686, the sweep: docs/rounds/t686-2026-11-27/sweep, 72 runs in Enyo, Mochi and Mojo, 0 failed: `site-logins-several`, the pick fills both, the page's event count moves, the next load fills the pick)*
- [x] The list shows usernames only, never a password or its length, and marks its rows as saved logins apart from the
  form history's values (cavekit-site-data.md R5), which follow them in the same list without a username twice *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: several, list-more, autocomplete-off (the rows and their marks pictured); docs/rounds/t686-2026-11-27/criteria.md)*
- [x] A form with a password field and no username field: a tap in the password field lists the usernames, and a
  pick fills the password *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: pwonly (the emptied field listed, the pick filling it); docs/rounds/t686-2026-11-27/criteria.md)*
- [x] With "Fill in logins automatically" off nothing is filled at the load, and the list is offered all the same *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: list-more, switches; docs/rounds/t686-2026-11-27/criteria.md)*
- [x] A login form that a page's script adds after the load (a sign-in sheet opened by a button) is filled and listed
  like one that was there from the start *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: late (filled and listed); docs/rounds/t686-2026-11-27/criteria.md)*
- [x] The rules of the fill stand: a frame of another origin only with its own origin's logins, a document without an
  origin never, a private context never, a field marked `autocomplete=off` is still filled (as desktop browsers do
  for logins) but its form history is not offered. (A private context: no private mode yet; the engine's flag is asked
  before a fill, as above.) *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: frame, sandbox, autocomplete-off; the private context worded above; docs/rounds/t686-2026-11-27/criteria.md)*
- [x] The list is the form history's list in every way a page could tell (cavekit-site-data.md R5): no event, no
  growth of the document, only a finger's tap takes a row *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: list-more: no element, event or height of the page's; the page's own press at a row takes nothing; docs/rounds/t686-2026-11-27/criteria.md)*
**Dependencies:** R1 (what "used last" means), cavekit-site-data.md R1, R5

### R3: A login sent without a form's submission is offered too
**Description:** Many sites send the login from a script and never submit a form. Those logins are offered the same
way.
**Acceptance Criteria:**
- [x] A password a person typed (or R2 filled and the person sent by a tap or Enter) on a page that then goes to
  another page of the site with no form submitted, is offered as in R1 when that page has loaded *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: script-nav, script-enter (Enter, no form), script-filled (filled, sent by a tap and by Enter); docs/rounds/t686-2026-11-27/criteria.md)*
- [x] The same when the page does not load anew but changes its address (the history API) or takes its password
  field out of the document after the tap or Enter *(2026-11-28, T-686, the sweep: docs/rounds/t686-2026-11-27/sweep, 72 runs in Enyo, Mochi and Mojo, 0 failed: `site-logins-script-history`, `site-logins-script-remove`, after a tap)*
- [x] The username is the text-like field before the password field, in a form or without one *(2026-11-28, T-686, the sweep: docs/rounds/t686-2026-11-27/sweep, 72 runs in Enyo, Mochi and Mojo, 0 failed: `site-logins-script-nav` (no form), `site-logins-save` (a form with a text field after the password))*
- [x] R1's rule for a refused password holds: the password field still there, or there again, five seconds after the
  tap or Enter means no offer *(2026-11-28, T-686, the sweep: docs/rounds/t686-2026-11-27/sweep, 72 runs in Enyo, Mochi and Mojo, 0 failed: `site-logins-script-refused`, `site-logins-script-again`)*
- [x] A password typed and then deleted, and a page left by the address bar, the back gesture or a bookmark with a
  password still typed and nothing pressed on the page, offer nothing *(2026-11-29, T-686: script-deleted; script-left2 (the shell's Back; an address typed into the bar, Enter); script-bookmark (a bookmark added from the share menu, the list's first row tapped); the three shells; nothing offered in eight seconds each time; docs/rounds/t686-2026-11-27/criteria.md)*
- [x] Nothing is offered twice for one login (a form submitted is R1's, not this requirement's as well) *(2026-11-29, T-686: the closing sweep, the 39 login scripts in the three shells, 117 of 117: sent-as-saved (the first offer left standing, nothing told again in 8 s); docs/rounds/t686-2026-11-27/criteria.md)*
**Dependencies:** R1

### R4: In all three interfaces, and nothing of a login where it does not belong
**Description:** The key and its sheet exist in Enyo, Mochi and Mojo in each one's own look, and a login's username
and password stay inside the daemon until Save.
**Acceptance Criteria:**
- [x] Enyo, Mochi and Mojo each show the key beside the padlock and the sheet under it, in that interface's own
  controls and look (the sheet is themed per interface, not per Persona: the owner, 2026-11-29; the bar keeps its
  Persona's colours, cavekit-chrome-look.md); on a page with no padlock (plain http) the key stands where the padlock
  would *(2026-11-29, T-686: site-logins-look in the three shells, four frames each: the key and the sheet under the
  Carbon Light Persona (the bar themed, the sheet in the interface's own look) and on an https page (the padlock, the
  key beside it, the sheet under them); offer-open's and offer-save's http frames (the key at the field's start); the
  closing sweep, 117 of 117; docs/rounds/t686-2026-11-27/criteria.md)*
- [x] The sheet's three answers are each reachable with a finger at the keyboard up and down, in portrait and
  landscape, and the sheet never covers the address field's text while it is being edited *(2026-11-29, T-686: site-logins-offer-keyboard (a login sent by Enter; the sheet opening by itself over the focused field, the screen pictured: the keyboard is down whenever the sheet stands, so its answers never meet a keyboard; a tap in a field closes the sheet, R1.3), reach (the address being edited; the landscape sheet answered by a finger); the three shells; docs/rounds/t686-2026-11-27/criteria.md)*
- [x] An offer's username and password are held in the daemon's memory only, are dropped when the offer goes, and are
  in no log (the daemon's, the system's, a shell's console) and in no message on the variant's Luna channel: the card
  learns that an offer stands, its kind (save or update) and no more *(2026-11-28, T-686, docs/rounds/t686-2026-11-27/logs2.log, 5:57-7:45 PM: on the daemon with the logged addresses cut (`jihad::LogUri`, 57edab79), the 24 login scripts in Enyo and the GET logins (`site-logins-switches`) in Enyo, Mochi and Mojo, 26 runs passed; after each run every daemon log and its kept copy searched for each of the scripts' 56 usernames and passwords, then the system log (where the shells' consoles go): the system log 0 lines; the daemons' only lines the test's own probe echoing what it typed (`jihad.compat.trace`, a test pref) and the inject channel's reads of the page, none the browser's. The wire carries a word only: msgActionData "save"/"update"/"none" on the card's own socket, the answer a number in selectPopupMenuItem (components/jihadLogins.js, THE WIRE); the login stays in LoginOffer, dropped with it)*
- [x] No page can raise, read or answer an offer: the sheet is the shell's own, a page's script sees no event for it,
  and a script that submits a form by itself gets an offer only where a person typed or filled the password in that
  page *(2026-11-29, T-686: page-blind (the page's own presses where the sheet stands answer nothing), offer-keyboard (the page's events watched from before the sheet's first opening: none as it opened and closed, nothing changed); the three shells; docs/rounds/t686-2026-11-27/criteria.md)*
- [x] The BrowserAdapter↔BrowserServer IPC contract is byte-identical (`check-yap-contract.sh`) *(2026-11-28, T-686, at 5b5f1949: "YAP contract OK: 73 commands (incl. the 0x1600 Jihad addition), 58 messages, both sides agree"; the offer travels in messages the contract had: the daemon's word in msgActionData, the card's answer in selectPopupMenuItem)*
**Dependencies:** R1, cavekit-ipc-contract.md, cavekit-chrome-look.md

### R5: Proven by instruments in the three interfaces
**Description:** Every criterion above has a finger script that passes in Enyo, Mochi and Mojo, and the scripts that
proved the modal question are rewritten.
**Acceptance Criteria:**
- [x] Test pages exist for: a login that is accepted, one that is refused (the form again), a login sent by a script
  that then goes to another page, one that changes the address and removes the form, a form added after the load, a
  password-only form, a submission that brings no page *(2026-11-29, T-686: render/goanna/test/jihad-login.html (accepted,
  refused, the sheet's pages) and jihad-login-script.html's modes nav, formnav, history, remove, refuse, again, late,
  pwonly, nopage and download, served by the test pages' server; each used by the closing sweep's scripts)*
- [x] A finger script per criterion of R1 to R4 passes in the three interfaces, the key and the sheet judged by what
  is on the screen (a kept frame of each interface's sheet) and the saved state by `about:logins` *(2026-11-29, T-686:
  the 41 site-logins scripts of the finger suite; the closing sweep (39 scripts, 117 of 117), keyboard.sh
  (site-logins-offer-keyboard) and bookmark.sh (site-logins-script-bookmark) in Enyo, Mochi and Mojo; each criterion's
  scripts, lines and frames in docs/rounds/t686-2026-11-27/criteria.md)*
- [x] cavekit-site-data.md's login scripts (`site-logins-save`, `site-logins-refuse-update`, `site-logins-switches`,
  `site-logins-change`, `site-logins-frame`, `site-logins-persist`, `site-logins-sandbox`, `site-logins-master`) pass
  with the offer in the modal question's place, and that kit's R1 names this kit for how a login is asked about
  *(2026-11-28, T-686: the eight and `site-logins-page`, rewritten for the offer (its key and sheet answered by a finger,
  `about:logins` read), pass in Enyo, Mochi and Mojo: docs/rounds/t686-2026-11-27/rewritten (eight, 11:52 AM-12:50 PM)
  and frame3 (`site-logins-frame`, 1:41-1:47 PM; its first run failed on the test servers' shared port 8079, not on
  the offer). site-data R1 names this kit. The offer is on by default since (593492f8).)*
- [x] The log and the Luna channel are searched for the test logins' usernames and passwords after the round: none
  *(2026-11-29, T-686: logs2 (11-28: each login script in Enyo, the daemon's log and the system log searched after each
  run) and the closing sweep (the 39 login scripts in the three shells, every daemon log searched after each of the 117
  runs, each file's count printed): no test login in a browser line; the daemon tells the card one word of an offer,
  never a login (msgActionData over YAP), so the card's Luna channel carries none)*
**Dependencies:** R1, R2, R3, R4, cavekit-finger-testing.md

## Cross-references
- cavekit-site-data.md R1 (saved and filled; its modal question is replaced by R1 here), R2 (`about:logins`, the
  never-save list), R5 (the list under a field)
- cavekit-ui-shell.md R8 (the padlock), cavekit-mochi-ui.md, cavekit-mojo-ui.md (each interface's address bar)
- cavekit-chrome-look.md (the look of the browser's own controls)
- cavekit-ipc-contract.md (the frozen contract), cavekit-finger-testing.md (every test an instrument's)
- cavekit-tabbed-browsing.md (when tabs come, an offer is its page's, not its card's)

## Changelog
- 2026-11-29: **complete: all 37 criteria met.** The 19 scripts written for the first reading's gaps (suite6, suite7) and two more (`site-logins-offer-keyboard`, `site-logins-script-bookmark`) joined the finger suite: 41 login scripts. The closing sweep ran the 39 then in the three shells on one build, 117 of 117, every daemon log searched after each run (no test login in a browser line); a verifier read R1-R4 twice (`docs/rounds/t686-2026-11-27/criteria.md`). Fixed on the way: Enter reaches a page's key handlers (engine 0138, the daemon's HandleEnter), Mojo's key and padlock taps start no edit (90a604ed), a dead weak reference failed a page's web-compat shims (5401b230), Mojo's lists hid their newest row (d6fc71e9). R4.1 worded by the owner: the sheet is themed per interface, never per Persona. The private context worded as cavekit-site-data.md R5 does.
- 2026-11-28 evening: logs2 (26 runs, every log searched after each) proves R4.3: no login in any log or on the wire.
- 2026-11-28: The sweep (24 login scripts, three shells, 72 runs, 0 failed) proves eight criteria: R1's first, Never, Not now and the refused password; R2's pick; R3's history API and field removed, the username's field, the refused password. The other R1-R4 criteria are partly proven or not yet scripted (the verifier's table in docs/rounds/t686-2026-11-27/criteria.md).
- 2026-11-23: written at the owner's word, with the three decisions asked the same day (replace the modal question;
  fill the last used and list the rest; the offer stays until answered or the site is left). Nothing built yet.
- 2026-11-28: R5's third criterion met (site-data's nine login scripts pass with the offer in the three shells); the
  offer is on by default (`jihad.logins.offer`, false asks as before). R1-R4's criteria wait for one sweep of every
  login script in the three shells on the default.
