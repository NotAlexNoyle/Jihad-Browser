# T-708, T-709, T-710: the adversarial review of the email and phone link menus (2026-12-06, 10:40 AM)

One review (ck:inspector on Opus), read only, of the three shells' change: the hold answer's `linkKind`, `linkCopy`,
`linkCopyRefused` carried through every path (Enyo wraps the framework's BasicWebView.eventFired and doMousehold,
which drop unknown fields; Mochi's and Mojo's hold and page-hold paths and replays), the kit's entries (Send Email /
Copy Email Address; Call / Copy Phone Number; Send Message / Copy Phone Number; an image inside keeps its entries),
the copy by each shell's own clipboard call, the open by the tap's own path. The host harness passed 141 of 141.

**Verdict: approve with fixes; no blocker.** Fixed the same hour (harness 166 of 166).

| # | sev | finding | done |
|---|---|---|---|
| F1 | minor | A launch that fails ended in silence in Mochi and Mojo (R1: "never silence") | each shell's shared launch function says "No app on this device opens this link." (Enyo for mailto/tel/sms; Mochi and Mojo for every handoff, which were silent for all) |
| F2 | minor | A worn Persona's popup colours styled the hold menus, against the owner's "Per interface" (2026-11-30) and R1, where cavekit-persona-formats.md R3 still named the link and image menus | the hold menus are kept out of the Persona's popup rules in the three shells (`jihad-hold-menu`); the Persona kit's line reworded to the owner's decision. The app menu, the share menus and the select popups still take the Persona's colours |
| F3 | minor | The Enyo wrapper would fail without a trace on a framework that differs | a log line with no data when it cannot install, and when a hold comes without the hit test |
| F4 | minor (future) | The menu's Send Email opens the link from the card, not through the daemon | T-712's row: the fields R5 does not allow are taken out in the card's launch function too |
| F5 | nit | Mojo's one `this.held` for every submenu: a late replay could make a pick act on another hold | each submenu's choice is bound to its own hold |
| F6 | nit (kit) | The kit did not say a cut link is not opened from the menu | a criterion added to R1 |
| F7 | nit | The "long" refusal's words said "too long" for a short list refused for the reply's size | neutral words: "...cannot be copied: the link is too long." |

**Checked and found sound:** the entries, their order and words (R1 lines 48-52); web link and image menus unchanged
when `linkKind` is absent; only `linkCopy` goes on the clipboard, the refusals leave it as it was, the copied messages
are the kit's; no log line receives a link or a copy; the wrapper's binding and its clearing; the page-hold memory
overwritten whole, so a replay never pairs one hold's link with another's kind.
