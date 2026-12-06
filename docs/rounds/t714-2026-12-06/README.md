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
