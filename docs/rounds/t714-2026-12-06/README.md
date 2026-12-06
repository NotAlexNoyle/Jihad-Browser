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
