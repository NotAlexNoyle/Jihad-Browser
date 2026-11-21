# T-679: the form history offered back (2026-11-21, engine 0127, the three shells)

cavekit-site-data.md R5, the owner's "Wire suggestions". `finger-report.md`: the six `site-forms-offer*` scripts in
Enyo, Mochi and Mojo, 18 runs, all pass. `kept/` holds the pictures the scripts keep (`offered`, `over-link`,
`one-left`, `framed`, `over`, `scrolled`, `zoomed`, each in each shell).

## What was built

- **The list** is drawn by the engine in the page's top document as native anonymous content
  (`Document.insertAnonymousContent`), `position: fixed` under the field (over it where more rows have room there), a
  row 44 px tall on the screen at any zoom, with a × at its end. A page's script cannot find it, read it, style it or
  get an event from it (`render/goanna/components/jihadLogins.js`, `Offer`).
- **It is a picture only.** The daemon asks the component, before every press, touch, tap and long press of a finger,
  whether the point is on the list (`GoannaRenderPage::FormFillTap`: a point in, a digit out), keeps such a press from
  the page, and has the tap act: the value into the field with one `input` and one `change`, or the entry out of the
  history. No value crosses to the card or to any log.
- **Only typing raises it:** the daemon names the field a key just changed (`jihad-formfill-typed`); no event of a
  page's, and none of the browser's own (a login filled in), does.

## The review (ck:inspector on Fable, before the first device run)

Fourteen findings, all answered in the code and the scripts:

- **P0, F-001:** the first build drew the list in the document's own coordinates, where it added to the document's
  scrollable size: a page could count the values kept for a name and a prefix of its choosing from `scrollHeight`.
  Now `position: fixed`, inside the view, its size depending on no value; the test page watches its own scrollable
  size (`grew=0` in every state).
- **P1, F-002:** any trusted `input` raised the list (the login fill's own among them), and a tap took a value the
  instant the list appeared. Now only typing raises it and a tap counts after 0.4 s; a frame of another origin gets
  its list inside its own box.
- **P1, F-003:** values nobody typed were kept (a field's default, a read-only field). Not kept now
  (`site-forms-offer-kept`).
- **P1, F-011 and F-012:** the scripts' negative checks watched the log after the line would have been written, and
  no tap on the list lay over anything that counts clicks. The checks are now what a tap does where the first row
  would stand, and the page counts every pointer event (`ptr=0` after a pick over a link, and after a long press).
- **P2:** a long press on a row reached the page (F-004); a press swallowed on a list that then went became a click
  on the page (F-005); Enter did not cancel a search not yet answered (F-006); a throw while drawing left the list up
  (F-007); the list did not go with a field that moved or left (F-008: a scroll, a resize and a look at the field four
  times a second now); the page's inherited styles could bend the picture away from the hit test (F-009: `all:
  initial`).

## Found on the device

- **A framed field's list never took a tap.** The daemon focuses the top window at the start of every tap
  (`ActivateContent`), which takes the focus from a field in a frame, and the list goes with its field's focus: the tap
  then landed on the page under it. The list is asked before that now (`ClickAt`, `MouseEvent`).
- **The harness scrolls a tall frame into view before a tap**, which closes the list as any scroll does: the frame
  page takes `?h=N`.
- **The Enyo shell wrote every page's address and title to the system's log**, with the launch's parameters and the
  search typed in the address field (`Browser.js`, `BrowserApp.js`, `URLSearch.js`: isis's own `this.log` calls). Found
  when `site-forms-offer-never` read `/var/log/messages` and met a value an earlier script had sent by GET
  (`LunaSysMgrJS: … Browser.pageTitleChanged(): http://…?city=…`). The four calls are gone; the Mojo shell's download
  lines carry the address without its query. `site-forms-offer-kept` reads the log after a GET.
- **The view with the keyboard up** is 768 × 651 px in Enyo, 655 in Mochi and 705 in Mojo (the list's bounds in the
  `geometry` lines of the scripts' output).

## Limits

- The list stands inside the engine's view in the page's own pixels. On a page zoomed in, part of that view is off the
  screen: the list is by its field, and the card pans to it as to the rest of the page.
- A list is not offered under a field in a frame that has a CSS transform (its place cannot be told from its rect).
