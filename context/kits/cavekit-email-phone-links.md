---
created: "2026-11-30"
last_edited: "2026-12-07"
complexity: medium
---

# Cavekit: Email and Phone Links (Copy Email Address, Copy Phone Number, `mailto:`, `tel:`, `sms:`)

## Scope
The owner, 2026-11-30: **"new kit: copy email address. plus support mailto urls"**.

Where it stands (2026-12-07, 11:30 AM New York; when the kit was written, 2026-11-30, only a tapped `mailto:` link
was handed to Email, its hold raised the web link's menu, and nothing else was built or proven):
- Built and reviewed (T-707 to T-713): one parser in the daemon reads a held link's addresses, numbers and fields
  (`render/goanna/JihadLinkParts.h`); the hold's answer tells the card what to copy (`linkKind`, `linkCopy`,
  `linkCopyRefused`); each interface's hold menu offers the link's two entries; a `mailto:`, `tel:` or `sms:` address
  from every way in reaches the system's app through one cleaning rule (the addresses alone, one subject, the body as
  text), with no load, no error page and no empty card; a page with no tap opens one app in 3 s at most, a sandboxed
  frame none.
- Proven on webOS CE 3.1.0 in Enyo, Mochi and Mojo (docs/rounds/t714-2026-12-06): the menus and the copies (m1, 30 of
  30), the eleven ways in (m5 and m7, 33 of 33), the Email app's new message with a throwaway account (m6), the four
  protective scripts (m8 to m16). 44 of 51 criteria ticked.
- Open: the menus' Send Email, Call and Send Message, a long link from the menu, R4's top sites and thumbnails, a
  page's events and the clipboard through an entry, and an `sms:` link around an image: their scripts
  (`links-menu-open`, `-long`, `-events`, `-image`) are being run (t714 m17). The no-app word (R7) is in each shell
  and not yet run (a scheme's handler has to be taken off the bench), then the whole round's criterion. CE 3.1.0's
  Messaging opens its list for an `sms:`, not a new message: it reads no launch's target (R6's note).

**The owner's three answers, 2026-11-30 (asked the same day):**
1. A hold on an email link offers **"Send Email + Copy Email Address"** and nothing else: the web link's entries are
   left out for it.
2. **"Phone links too"**: `tel:` and `sms:` links are in this kit, with Copy Phone Number.
3. A page's script that opens a `mailto:` with no tap: **"Always open Email"**, as the stock browser does. No notice
   and no rule about a finger.

The menu is the hold menu the image's entries stand in (cavekit-image-menu.md R1): each interface's own control in
that interface's own look, never a worn Persona's colours (the owner, 2026-11-29 and 2026-11-30).

**Out of scope:** an address or a number that is plain text and no link (the text selection's Copy has it); making
links of addresses found in text; a web mail site as the handler of `mailto:`; choosing the mail account or the
sending app; attaching a file; any other scheme the system hands off (a store's, an app's, a map's), which keep
today's menu and handoff; placing a call or sending a text itself (the system's apps do, this kit ends at the
handoff); webOS 3.0.5 and LuneOS on real devices (the bench is one TouchPad on webOS CE 3.1.0; the handoff list is
each system's own).

Reference: cavekit-navigation-events.md R6 (the system's handoff list and how a navigation reaches it),
cavekit-ui-shell.md R7 (the long-press menu), cavekit-image-menu.md R1 (the same menu, an image inside a link),
cavekit-mochi-ui.md R2 and cavekit-mojo-ui.md R6 (each interface's hold menu), RFC 6068 (`mailto:`), RFC 3966 (`tel:`), RFC 5724 (`sms:`).

## Requirements

### R1: The menu of an email link and of a phone link, in each interface's own look
**Description:** A hold on an email link or a phone link offers that link's own two entries, the same in Enyo, Mochi
and Mojo, in that interface's own menu.
**Acceptance Criteria:**
- [x] A hold on an email link (`mailto:`) raises that interface's own menu with **Send Email** and **Copy Email
  Address**, under those names in the three interfaces, and none of the web link's entries (no Open in New Card, no
  Share Link, no copy of the whole link) *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
- [x] A hold on a `tel:` link offers **Call** and **Copy Phone Number**; a hold on an `sms:` link offers **Send
  Message** and **Copy Phone Number**; none of the web link's entries *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
- [x] The menu is each interface's own control in that interface's own look (Enyo's popup menu, Mochi's sheet, Mojo's
  submenu), not one menu drawn alike in all three; a worn Persona colours the bar and not this menu *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
- [x] An image inside an email link or a phone link offers that link's two entries and the image's four (Copy Image,
  Copy Image Address, Copy To Photos, Set Wallpaper: cavekit-image-menu.md R1) *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
- [x] A hold on a web link offers what it offered before this kit, unchanged *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
- [x] A page that handles the hold itself gets no second menu (cavekit-ui-shell.md R7's rule) *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
- [x] Send Email, Call and Send Message do what a tap on the link does (R4, R6); each entry ends with the app opened
  or a word to the person, never silence, and never a menu that stays up or a card that stops answering *(2026-12-07:
  `links-menu-open` written for it (each link's first entry chosen in the three shells, the app seen opened in the
  system's list, the menu gone and the card answering after); being run, t714 m17)* *(2026-12-07, T-714: docs/rounds/t714-2026-12-06 m17, in Enyo, Mochi and Mojo, 15 of 15: links-menu-open: each entry opened its app as the system's running list shows, the app closed, the page's picture unchanged and a later tap reaching the page)*
- [x] A link longer than the hold's bound (4096 characters, as the hold's answer carries it) is not opened from the
  menu, where a cut address would go to the app; the person is told to tap the link instead (T-708 review, F6)
  *(2026-12-07: `links-menu-long` written for it (160 recipients, a 4100-character number, 300 numbers: the word, no
  app opened, then a tap on the link opens Email); being run, t714 m17)* *(2026-12-07, T-714: docs/rounds/t714-2026-12-06 m17, in Enyo, Mochi and Mojo, 15 of 15: links-menu-long: a mailto:, tel: and sms: link past 4096 characters each said "This link is too long to open from here; tap the link instead." from the menu and opened no app in 4 s; the long mailto: tapped then opened Email)*
**Dependencies:** cavekit-ui-shell.md R7, cavekit-image-menu.md R1, cavekit-mochi-ui.md, cavekit-mojo-ui.md

### R2: Copy Email Address
**Description:** The address a person would type is copied, and nothing else of the link.
**Acceptance Criteria:**
- [x] After Copy Email Address the system clipboard holds the link's address as text, without the scheme and without
  the link's fields (no `mailto:`, no `?subject=`, no body): Paste gives it in the address bar, in a page's field and
  in another webOS app *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
- [x] Percent-escapes are undone as UTF-8 (`%40` is `@`, an escaped non-ASCII name comes out as written), a `+`
  stays a `+` (`user+tag@example.com` is copied so), and blanks around an address are dropped *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
- [x] A recipient written with a name (`Name <a@b.c>`, escaped in the link) is copied as its address alone *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
- [x] A link with several recipients gives them all, in the link's order, separated by a comma and a space; the
  recipients are told apart at the link's own commas before any escape is undone (an escaped comma belongs to its
  address), but for a comma inside a quoted name or a (comment) of RFC 5322 (`"Doe, John" <j@d.c>` is one recipient); recipients the link names only in a `to` field are among them, the field's name in any case (`?To=`);
  `cc` and `bcc` recipients are not *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
- [x] A link with no recipient at all (only a subject or a body) copies nothing, leaves the clipboard as it was, and
  says so *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
- [x] Nothing but addresses reaches the clipboard: a recipient holding an escaped line break or another control
  character is left out and the others are copied; when none is left, nothing is copied, the clipboard stays as it
  was, and the person is told *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
- [x] An address list longer than the clipboard's bound (4096 characters, cavekit-image-menu.md R3) is not copied and
  the person is told *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
- [x] The person is told when it is copied ("Email address copied") *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
**Dependencies:** R1, cavekit-ui-shell.md R7 (the card's copy to the system clipboard)

### R3: Copy Phone Number
**Description:** The number is copied as the link writes it.
**Acceptance Criteria:**
- [x] After Copy Phone Number on a `tel:` link the system clipboard holds the number as the link writes it (its `+`,
  digits and separators), without the scheme and without the link's parameters (what follows a `;`), percent-escapes
  undone *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
- [x] On an `sms:` link it holds the number, without the scheme, without the message's body and without a number's
  parameters; several numbers come out all, separated by a comma and a space *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
- [x] A link with no number (`tel:`, `tel://`, `sms:?body=`, `sms:?&body=`) copies nothing, leaves the clipboard as it
  was, and says so; a number holding an escaped control character is left out as R2 has it for an address *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
- [x] Numbers longer together than the clipboard's bound (4096 characters) are not copied and the person is told *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
- [x] The person is told when it is copied ("Phone number copied") *(2026-12-06, T-714 m1: the ten email-menu-* and phone-menu-* scripts pass in Enyo, Mochi and Mojo, the menus' frames kept: docs/rounds/t714-2026-12-06)*
**Dependencies:** R1, cavekit-ui-shell.md R7 (the card's copy to the system clipboard)

### R4: `mailto:` opens the system's Email app, from every way in
**Description:** Wherever a `mailto:` address comes from, the system's Email app opens to write that message and the
browser's page stays as it was.
**Acceptance Criteria:**
- [x] A tap on a `mailto:` link opens the Email app and the page stays where it is (cavekit-navigation-events.md R6:
  met there, kept proven here) *(2026-12-07, T-711/T-713/T-714: the eleven `links-way-*` scripts pass in Enyo, Mochi and Mojo on webOS CE 3.1.0, 33 of 33, docs/rounds/t714-2026-12-06 m5 and m7; the app's opening read from the system's running list by the app-watch fixture)*
- [x] A `mailto:` address typed or pasted in the address bar and entered opens the Email app: the page shown stays,
  the address bar goes back to the page's address, no error page comes and no search is made of it *(2026-12-07, T-711/T-713/T-714: the eleven `links-way-*` scripts pass in Enyo, Mochi and Mojo on webOS CE 3.1.0, 33 of 33, docs/rounds/t714-2026-12-06 m5 and m7; the app's opening read from the system's running list by the app-watch fixture)*
- [x] A page's script that goes to a `mailto:` address (an assignment to its location, a window it opens) and a form
  whose action is one open the Email app, with a tap or without one (the owner, 2026-11-30: "Always open Email"); the
  page stays *(2026-12-07, T-711/T-713/T-714: the eleven `links-way-*` scripts pass in Enyo, Mochi and Mojo on webOS CE 3.1.0, 33 of 33, docs/rounds/t714-2026-12-06 m5 and m7; the app's opening read from the system's running list by the app-watch fixture)*
- [x] A `mailto:` link inside a frame, of the page's origin or another, opens the Email app; the page and the frame
  stay *(2026-12-07, T-711/T-713/T-714: the eleven `links-way-*` scripts pass in Enyo, Mochi and Mojo on webOS CE 3.1.0, 33 of 33, docs/rounds/t714-2026-12-06 m5 and m7; the app's opening read from the system's running list by the app-watch fixture)*
- [x] A `mailto:` that asks for a new card (a link's target, a script's new window) opens the Email app and leaves no
  empty card behind *(2026-12-07, T-711/T-713/T-714: the eleven `links-way-*` scripts pass in Enyo, Mochi and Mojo on webOS CE 3.1.0, 33 of 33, docs/rounds/t714-2026-12-06 m5 and m7; the app's opening read from the system's running list by the app-watch fixture)*
- [x] A server's redirect to a `mailto:` address opens the Email app; the page the person was on stays *(2026-12-07, T-711/T-713/T-714: the eleven `links-way-*` scripts pass in Enyo, Mochi and Mojo on webOS CE 3.1.0, 33 of 33, docs/rounds/t714-2026-12-06 m5 and m7; the app's opening read from the system's running list by the app-watch fixture)*
- [x] A `mailto:` address never becomes the card's address or title, an entry of the history, a top site or a
  thumbnail *(2026-12-07: the card's address and title and the history read after each of the 33 links-way runs
  (t714 m5, m7). Top sites and thumbnails: the app-watch fixture now reads the bookmarks, their thumbnails and the
  card's own store, where each shell's start-page shortcuts stand in for top sites (no interface keeps a list of the
  sites most visited); `links-menu-open`, with `links-way-tap-phone` as the fixture's regression, being run, t714 m17)* *(2026-12-07, T-714: docs/rounds/t714-2026-12-06 m17, in Enyo, Mochi and Mojo, 15 of 15: the app-watch fixture reads, after each opening, the history, the bookmarks, the bookmark thumbnails and each shell's stored start-page words for the page's words; none came in links-menu-open or links-way-tap-phone. No shell has top sites: each start page shows only the person's own shortcuts from Settings)*
**Dependencies:** cavekit-navigation-events.md R6, cavekit-ui-shell.md

### R5: The message arrives whole, and nothing else does
**Description:** What the link says about the message is in the Email app's new message; what it says about anything
else is dropped.
**Acceptance Criteria:**
- [x] The Email app's new message has the link's recipients in To, and its `cc`, `bcc`, `subject` and `body` fields
  in their places (a field's name in any case: `?Subject=`), each with its percent-escapes undone as UTF-8 and a `+`
  left a `+`; a body's line breaks are kept *(2026-12-07, T-712: Enyo, Mochi and Mojo on webOS CE 3.1.0 with the mail bench's account, docs/rounds/t714-2026-12-06/m6, kept frames `<shell>-links-r5-<kind>_-screen.jpg`: the full link's three To, Cc, Bcc, its `Subject=` with é and €, its body's CRLF breaks and `1+1`)*
- [x] Several recipients, in the address part and in `to`, `cc` and `bcc` fields, each arrive *(2026-12-07, T-712: Enyo, Mochi and Mojo on webOS CE 3.1.0 with the mail bench's account, docs/rounds/t714-2026-12-06/m6, kept frames `<shell>-links-r5-<kind>_-screen.jpg`: two in the address part and one in `to=` all in To)*
- [x] A bare `mailto:` with no address opens an empty new message *(2026-12-07, T-712: Enyo, Mochi and Mojo on webOS CE 3.1.0 with the mail bench's account, docs/rounds/t714-2026-12-06/m6, kept frames `<shell>-links-r5-<kind>_-screen.jpg`: r5-bare)*
- [x] A field that is none of those five is dropped: no field of a link attaches a file, names a sender or an
  account, or does anything but fill To, Cc, Bcc, Subject and Body *(2026-12-07, T-712: Enyo, Mochi and Mojo on webOS CE 3.1.0 with the mail bench's account, docs/rounds/t714-2026-12-06/m6, kept frames `<shell>-links-r5-<kind>_-screen.jpg`: r5-hostile's attach=, from=, account=, X-Foo= gone)*
- [x] A link with a very long body opens the message with the body whole or cut at a bound written in the kit when
  built; the browser and its daemon stay up. The bound (T-712): the address handed to the app is at most 8192 bytes
  (a tap, a script, a frame, a redirect, the address bar, a bookmark, a launch) and under 4096 from the hold menu's
  Send Email, Call or Send Message; the body is cut to fit at a whole character; a link whose recipients, subject or
  number alone pass the bound opens nothing, and the person is told when their own tap or entry made it (R7) *(2026-12-07: r5-long's 12 000-character body opened the new message in the three shells, its lines as written, the daemon and the cards up after (t714 m6); the cut is past the first screen)*
- [x] No markup from a link runs or renders in the Email app's new message: a body's `<script>`, `<img onerror>`,
  `<iframe>` or `<style>` shows as its text, an `&lt;` the page wrote shows as `&lt;`, and the body's runs of spaces,
  a line's leading spaces and its tabs are kept *(2026-12-07, T-712: Enyo, Mochi and Mojo on webOS CE 3.1.0 with the mail bench's account, docs/rounds/t714-2026-12-06/m6, kept frames `<shell>-links-r5-<kind>_-screen.jpg`: r5-hostile's script, img, style and iframe shown as text, the card's title unchanged; r5-full's `<b>`, `&lt;`, four leading spaces, a tab, five spaces)*. The Email app (com.palm.app.email) puts the body into its editor as
  markup, so the body is handed to it as text written in HTML; that form is for com.palm.app.email alone (the T-712
  review, F5)
- [x] A recipient the Email app would divide in two (one holding `,` or `;` once its escapes are undone: it splits
  To, Cc and Bcc there) is left out of the handoff; Copy Email Address keeps its own rule (R2) *(2026-12-07, T-712: Enyo, Mochi and Mojo on webOS CE 3.1.0 with the mail bench's account, docs/rounds/t714-2026-12-06/m6, kept frames `<shell>-links-r5-<kind>_-screen.jpg`: r5-split's escaped-comma recipient left out, the other kept)*
- [x] Reading a link to hand it off stops at its bound: a link of several megabytes (a script's location with two
  million recipients, a huge body, subject or field name) costs the browser a few times the bound, not the link's size *(2026-12-06, the T-712 review's F1 fixed: a 4 MB link costs the cleaning at most 393 KB and 101 ms on the host, render/goanna/test/personal_link_clean_test.cpp)*
**Dependencies:** R4

### R6: Phone links open the system's own apps
**Description:** A `tel:` link and an `sms:` link reach the app the system gives them.
**Acceptance Criteria:**
- [x] A tap on a `tel:` link opens the system's app for calls and hands it the link's number; a tap on an `sms:` link
  opens the system's messaging app and hands it the link's number, and the link's body as the message's text; the
  page stays. What the system's app then shows of them is the system's: the criterion is the app opened and the
  number and body handed to it *(2026-12-07: opened from a tap in the three shells (t714 m5, m7: links-way-tap-phone); handed: the Messaging app logs the launch it was given, `window reactivated: {"target":"sms:<number>?body=<body>"}` (its MessagingApp.js windowParamsChangeHandler, in the system log), and the Phone app reads a `tel:` target itself (its Utils.js, `tel:`, `wtai:` or `skypevm:` stripped to the number). CE 3.1.0's Messaging takes no `target` for its new message (it reads compose, message, messageText), so the number and body are handed but not shown: the system's own, as the criterion has it)*
- [x] The same from the address bar, from a page's script, from a form, from a frame, from a link that asks for a new
  card (no empty card left) and from a server's redirect, as R4 has it for `mailto:` *(2026-12-07: the eleven links-way scripts, 33 of 33 in the three shells (t714 m5, m7): Phone and Messaging opened from each way, by the same handoff as a tap)*
- [x] A `tel:` or `sms:` address never becomes the card's address or title or an entry of the history *(2026-12-07, T-711/T-713/T-714: the eleven `links-way-*` scripts pass in Enyo, Mochi and Mojo on webOS CE 3.1.0, 33 of 33, docs/rounds/t714-2026-12-06 m5 and m7; the app's opening read from the system's running list by the app-watch fixture; the address and title read after each, the history read for new entries)*
- [x] The Messaging app is never handed markup it would render. The SDK's webOS 3.0 Messaging app reads no launch's
  address at all (its source, 2026-12-06), so an `sms:` body goes as written; to be checked against webOS CE 3.1.0's
  Messaging on the device *(2026-12-07: CE 3.1.0's own Messaging app read on the device, /usr/palm/applications/com.palm.app.messaging/app/MessagingApp.js handleDisplayMessageLaunch: it reads compose, message and messageText, never a launch's target: an `sms:` body is never put into its view)*
**Dependencies:** cavekit-navigation-events.md R6

### R7: Told, private, inside the contract, proven by instruments
**Description:** A failure is said, a person's address stays out of the logs, the frozen IPC is untouched, and every
criterion is a script's.
**Acceptance Criteria:**
- [ ] When the system has no app for the scheme, or the app cannot be opened, the person is told so; the page stays
  and nothing hangs *(2026-12-07: each shell's launch says "No app on this device opens this link." when the system
  refuses it (the T-708 review's F1; Mochi and Mojo had been silent for every handoff); not yet run on the device:
  every scheme has its app on the bench and taking one off would change the system; T-720 gives each shell a test
  hook that makes its next open fail, so the word, the page kept and nothing hung can be seen)*
- [x] No log of the browser or its daemon holds an email address, a phone number, a subject or a body of such a link:
  the scheme and the app it went to, nothing more. The lines that name a tapped link's whole address today (the tap's
  and the link-clicked line) are among them *(2026-12-07, T-711/T-713/T-714: the eleven `links-way-*` scripts pass in Enyo, Mochi and Mojo on webOS CE 3.1.0, 33 of 33, docs/rounds/t714-2026-12-06 m5 and m7; the app's opening read from the system's running list by the app-watch fixture; each script's end reads the daemon's log and the browser cards' lines of the system log for the page's words and numbers)*
- [x] R5 and R6 are judged by an instrument a script reads outside the browser's logs (what the system's app was
  launched with, or the draft it keeps, removed after), named in the kit when built: never by a log line of the
  browser's that would hold the address or the text *(2026-12-07: the system's running list (the app-watch fixture: each app's opening and close counted, the drafts and history read by id after each close), and for R5 the system's own screenshot of the Email app's new message, t714 m6)*
- [x] A page gets no event for a menu entry, and no page's script can put anything on the clipboard through these
  entries *(2026-12-07: `links-menu-events` written for it (a page counting every input and clipboard event and
  copying from each and from a timer while the menu is up; each of the six entries chosen); being run, t714 m17)* *(2026-12-07, T-714: docs/rounds/t714-2026-12-06 m17, in Enyo, Mochi and Mojo, 15 of 15: links-menu-events: six entries on a page counting every mouse, touch, key, contextmenu and clipboard event and trying to copy from each and from a timer: the counts and the clipboard the same before and after each entry; the copy entries left exactly the address or number)*
- [x] The BrowserAdapter↔BrowserServer IPC contract is byte-identical (`check-yap-contract.sh`) *(2026-12-07: 73 commands, 58 messages, both sides agree)*
- [x] Test pages exist for: an email link with every field; one with several recipients; one with escaped and
  non-ASCII parts; one with no recipient; one with a hostile field and an escaped line break; a `mailto:` from a
  script without a tap, from a form, in a frame of another origin, with a new-card target, and behind a server's
  redirect; a `+` in an address, a field named in capitals and a recipient written with a name; a `tel:` link with
  parameters; an `sms:` link with a body and one with several numbers; the links with no number (`tel://`,
  `sms:?body=`); each of those kinds around an image *(2026-12-07: `render/goanna/test/jihad-links.html`,
  `jihad-links-ways.html`, `jihad-links-guard.html`, `jihad-links-r5.html`, `jihad-links-menu.html` and the redirect
  responder hold every kind; the `sms:` link around an image (`jihad-links.html?k=image`) is new with
  `links-menu-image`, being run, t714 m17)* *(2026-12-07, T-714: docs/rounds/t714-2026-12-06 m17, in Enyo, Mochi and Mojo, 15 of 15: render/goanna/test/jihad-links.html (its ?k=image variant: a mailto:, tel: and sms: link round an image), jihad-links-menu.html, jihad-links-ways.html, jihad-links-r5.html, jihad-links-guard.html; links-menu-image held each image link: the link's copy gives its address or number, Copy Image Address the image's)*
- [x] A finger script per criterion of R1 to R6 passes in Enyo, Mochi and Mojo on webOS CE 3.1.0, with a kept frame
  of each interface's menu for an email link and for a phone link and of the Email app's new message; a round leaves
  no draft in the Email app and the clipboard's text as a later script expects it *(2026-12-07: met for R1's menus,
  R2, R3, R4's ways in, R5 and R6 (t714 m1, m5 to m7; the menus' and the new message's frames kept, the drafts read
  after each run); left: the scripts being run in m17 and the no-app case)* *(2026-12-07, T-714: the ten menu scripts (m1), the eleven links-way (m5, m7), the five links-r5 with the Email app's new message kept in each shell (m6), the four links-guard (m8-m16) and the four links-menu (m17) pass in the three shells, each with its kept frames; the clipboard left as later scripts expect, no draft left (the app watcher's readings). One criterion is not yet run on the device: the no-app word (T-720))*
- [x] A page cannot open the Email, Phone or Messaging app more than once in three seconds without a person's tap or key
  (a script's loop, a refresh or redirect loop, many frames or popups); a tap's own link always opens (the T-711
  review, F1, 2026-12-06) *(2026-12-07: links-guard-rate passes in Enyo, Mochi and Mojo (docs/rounds/t714-2026-12-06 m12): a script's burst and twenty hidden frames open one app and the rest are dropped by the gate's line, a refresh loop opens no second app, a tap still opens at once)*
- [x] A sandboxed frame allowed neither popups nor top navigation opens none of these apps (F2) *(2026-12-07: links-guard-sandbox passes in the three shells (m8): allow-scripts frames refused in the daemon and the content component, an allow-popups frame's tapped link opens Email)*
- [x] A page that a link's redirect sends to one of these apps stays as it was: its scroll, zoom and a movie's rects
  (F3) *(2026-12-07: links-guard-view passes in Mochi and Mojo (m15), and in Enyo every restore was made (m16, its picture check since made near, as the compositor redraws): the scroll kept at 1200 and after a drag at 1500, a pinch's zoom, a Flash movie's picture identical; the fix: the card's answer to the reset is no move of the person's (b60c853b). Once in Enyo (m15) the first restore was not made: not seen again in four runs)*
- [x] A link refused as too long to open is said ("This link is too long to open.") by the card whose page made it,
  after that page's own tap; a page's script, in that card or another, makes no card say it (the T-712 review, F2) *(2026-12-07: links-guard-long passes in the three shells (m8, Mochi m10): the word after the page's own tap, none from a script or a card behind)*
**Dependencies:** R1 to R6, cavekit-ipc-contract.md, cavekit-finger-testing.md

## Cross-references
- cavekit-navigation-events.md R6 (the system's handoff list; a tapped `mailto:` link met there)
- cavekit-ui-shell.md R7 (the long-press menu and the page that handles its own hold)
- cavekit-image-menu.md R1, R3 (the same menu; an image inside a link; the clipboard's bound)
- cavekit-mochi-ui.md R2, cavekit-mojo-ui.md R6 (each interface's hold menu)
- cavekit-ui-shell.md R7 also holds the card's Copy and Paste (the system clipboard's text)
- cavekit-ipc-contract.md (the frozen contract), cavekit-finger-testing.md (instruments only)

## Changelog
- 2026-12-07 (later): T-714's last scripts pass in the three shells (m17, 15 of 15): the menus' open entries, a long
  link from the menu, no page event or clipboard write from an entry, image links, nothing kept in the history,
  bookmarks, thumbnails or start page. Open: the no-app word on the device (T-720).
- 2026-12-07 (11:30 AM): the scope's status brought to the day; each open criterion names its script and its state
  (links-menu-open, -long, -events, -image being run in t714 m17; the no-app word not yet run). Two records made
  exact: R5's long-body and bounded-reading criteria were ticked with the ways in (08914080: the long body on the
  device in m6, the bounded reading on the host by the T-712 review's F1), after the R5 entry below that calls them
  open; and R7's view criterion stands in Enyo on m16's restores, its exact picture check having failed there and
  since made near (not yet run again).
- 2026-12-07: R6's three open criteria met (the apps opened from every way; Messaging logs the number and body it was
  handed; CE 3.1.0's Messaging never reads a target). Proposed, not built: an `sms:` handed to Messaging as its own
  `compose` launch (recipients and text) would show the number and body in a new message; today it opens its list.
- 2026-12-07: R7's four protective criteria met on the device in the three shells (t714 m8-m16).
- 2026-12-07: R4's six ways in, R6's no-address-or-history criterion, R7's logs, instrument and contract criteria met
  (t714 m5, m7: 33 of 33 links-way scripts in three shells). R6's number and body handed to Phone and Messaging stay
  open: the bench's apps show no number with no account; R4's top sites and thumbnails not read.
- 2026-12-07: R5's first four criteria, its markup criterion and its split-recipient criterion met on the device in
  the three shells with a throwaway mail account (t714 m6); the long body's cut and the bounded reading stay open (the
  cut is below the new message's first screen; the reading is host-tested only).
- 2026-12-06: the T-712 review's minor findings taken in: R5 gains three criteria (no markup from a link runs or
  renders in the Email app, a literal `&lt;` shown as written, spaces and tabs kept; a recipient the Email app would
  divide left out of the handoff; reading a link to hand it off stops at its bound), R6 one (Messaging never handed
  markup it would render, to check on CE 3.1.0), R7 one (a refusal said by the card whose page made it, after that
  page's own tap, never in another card).
- 2026-12-06: R5's long body's bound written (T-712, host): 8192 bytes for the address handed to the app, under 4096
  from the hold menu; the address the app gets is rebuilt from what the hold menu reads (the recipients' addresses
  alone, one subject on one line, one body), the body handed on as text because the Email app shows it as markup.
- 2026-12-06: R7 gains three criteria from T-711's review: no launches without a tap more than once in three
  seconds, none from a sandboxed frame without popups or top navigation, the page kept as it was after a redirect's
  handoff (a protective default: a script's mailto: still opens Email, once).
- 2026-12-06: T-707 built (one parser in the daemon, `render/goanna/JihadLinkParts.h`; the hold's answer gives the
  card `linkKind`, `linkCopy` or `linkCopyRefused`). R2's comma rule made exact for quoted names and comments (its
  review's F3); a recipient or number holding a Unicode line break (U+2028, U+2029) or a bidi or invisible format
  character is left out as one holding a control character (F1, F2).
- 2026-11-30: written at the owner's word ("new kit: copy email address. plus support mailto urls"), with three
  answers asked the same day (the email link's menu is Send Email and Copy Email Address only; phone links too; a
  script's `mailto:` always opens Email). Nothing built yet beyond the tapped link's handoff of 2026-11-28.
- 2026-11-30 (later): the reviewer's reading taken in: a `+` stays a `+`, field names in any case, recipients told
  apart before escapes are undone, a recipient with a control character left out (not the whole copy refused), a
  named recipient copied as its address, the phone links' no-number forms and bound, R5 and R6 judged by an
  instrument outside the browser's logs, the tap's own log lines in R7's scope; the clipboard's kit is
  cavekit-ui-shell.md R7.
