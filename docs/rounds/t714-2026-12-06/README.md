# T-714: the email and phone links on the device

## m1 (2026-12-06, 12:50 to 1:25 PM): the hold menus

The adapter, daemon and shells with T-707..T-710 (pushed by t695's hw13). The ten scripts (`email-menu-*`,
`phone-menu-*`, page `render/goanna/test/jihad-links.html`, made-up addresses and 555-01xx numbers only) in Enyo,
Mochi and Mojo: **30 of 30 pass.** Each menu's frame is kept (`m1/kept/`): Enyo's popup, Mochi's sheet (titled with
the link's words, the link below), Mojo's submenu, each with the kit's two entries (Send Email / Copy Email Address;
Call / Copy Phone Number; Send Message / Copy Phone Number); an image inside a link adds the image's entries; a web
link's menu as before; a page that handles the hold gets no menu, one that only listens gets the email menu; with a
Persona worn the menus keep the interface's own look (the bar takes the Persona). The clipboard holds exactly the
addresses (three recipients, a name's address, an escaped non-ASCII one, one from `?To=`) or the numbers; each
refusal (none, unsafe, long) says its word and leaves the clipboard as it was; neither the daemon's log nor the
system's holds an address or a number after the run.

## m2, m2b: the ways in, first run (2:43 to 3:15 PM)

T-711/T-713 deployed by t695's hw19 (the daemon, its content component, the adapter, the three shells' card JS). m2
ran the eleven `links-way-*` scripts in the three shells and was stopped after two Enyo scripts:
- **What works:** a `mailto:`, `MAILTO:`, `tel:` and `sms:` typed in Enyo's bar and entered, and a whole `mailto:`
  pasted with Ctrl+V on the emulated keyboard, each opened its app (Email, Phone & Video Calls, Messaging: kept
  screens), with no load, no failed load and no card; the page's and the bar's pictures equal to before; no draft,
  no history entry, no call; the drafts, history and call state read each time.
- **Two faults of the test's own:** (1) the app watcher never counted an opening: Email, Phone and Messaging run in the
  background on this device, so each was "running" at the start and its opening was not a change; the watcher now
  closes one running at its start. (2) After Phone closed, the system went straight back to the browser card instead
  of the card view, and card-back's tap in the middle of the screen hit the page's "Redirect to Text" link (the
  daemon: `clickAt (385,430) <A> href=...:8087/r/sms`): the page's controls are now clear of x 384.
- m2b (the fixes, Enyo) came up with no watcher at all (its folder held only `hold`, as a plain file, `pids` and
  `watch.sh`); stopped to debug it. While debugging it by hand the agent gave the watcher `1` as its holder's pid:
  its exit's `kill` sent SIGTERM to init, upstart 0.3.8 re-executed itself twice and lost every job's state
  (LunaSysMgr, novacomd and jihad read "stop/waiting" while running). The bench was rebooted (`machineReboot`, 3:16 PM).

## After the reboot: m4, m5 (2026-12-07, 2:56 AM on)

The bench came back clean (owner's reboot and replug, 2:55 AM): upstart's jobs consistent, `current1400ma`, 591 mA
in. **The device's BusyBox 1.17.3 has no `mkfifo`**: m2b's watcher read an empty plain file as its stdin. m4 deployed
T-712 (d17cb6e6) and stopped after one script: the watcher, started in a `( )` subshell, kept up.sh's `/tmp/dev-sh.N`
command line, and the next dev-sh call's cleanup ended it and its holder. Now a plain background pipeline; proven on
the device (it outlives the next call, counts an Email opening and its close, reads the drafts after it).

m5, Enyo: **8 of 11 pass** (the bar typed and pasted, forms, frames, a new card's target, a frame's redirect, a link's
redirect, window.open). The three failures were the test's: `tap-phone` waited for "tel to com.palm.app.phone" where
the daemon said "tel to the card" (no rule of the card's took it; both open the app, and it opened); `redirect-typed`
and `script`: card-back's tap in the middle re-opened the Email card still closing there, or left the browser card
frozen behind. card-back now waits for the other app to leave the running list and taps only when the card has not
come back by itself (the daemon's "card thawed"); the scripts take either handoff line (f8ee3725).

## m6: R5 on the device, the Email app's new message (4:54 to 5:27 AM)

The mail bench up (dovecot and mailpit on 192.168.1.245), a throwaway account added (`com.palm.imap`, the bench's
made-up user; its sync manual, notifications off), the five `links-r5-*` scripts in each shell, then the account
deleted (its mail account gone in 4 s) and the bench down. **Every new message is as the rule means, in the three
shells alike** (kept frames `m6/kept/<shell>-links-r5-<kind>_-screen.jpg`):
- full: To `ann…com; bert…org; cid…net` (two from the address part, one from `to=`), Cc and Bcc in their places, the
  subject `zandavel café €12 ▯C++` (the emoji a box: the device's font has none), the body's CRLF breaks, four leading
  spaces, a tab, five spaces, `<b>not bold</b>` and `&lt;` shown as written, `1+1` kept.
- hostile: `<img onerror>`, `<script>`, `<style>`, `<iframe>` shown as text, nothing ran (the card's title kept), the
  unknown fields gone, the subject's escaped line break one space.
- bare: an empty new message. split: only the good recipient (the one holding an escaped comma left out).
- long: the 12 000-character body arrives line by line; its cut is below the first screen (not seen).

**Failures, all the test's:** each script's check of the account's record wanted an id starting with a letter or digit
(db8's start `++`): fixed. In Mochi (1) and Mojo (3) the Email app's Inbox stayed in front after card-back: with an
account the app stays resident and its main window came up; card-back then could not reach the browser card. Open.
