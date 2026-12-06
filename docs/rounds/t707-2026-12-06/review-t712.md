# T-712: the adversarial review of the handoff's cleaning (2026-12-06, 3:50 PM)

One review (ck:inspector on Opus), read only, of the rule that cleans every mailto:, sms: and tel: before it reaches
the system's app (JihadLinkParts.h CleanPersonalLink and its three JavaScript copies). **Verdict: approve; four minor,
three nits.** The cause: the Email app puts a link's body into its compose as HTML (a RichText's innerHTML, not
sanitized), so a page's markup would run inside it; the rule rebuilds the link (addresses only, the first subject on
one line, the first body HTML-escaped with `<br>`, cut at a whole token).

| # | sev | finding | fixed |
|---|---|---|---|
| F1 | minor | recipients read without a bound before the refusal: a 4 MB `mailto:` cost 88 MB and 180 ms in the daemon | read under the bound, refused past it |
| F2 | minor | the "too long" word reached the card in front for a background card's script | said only after the page's own tap |
| F3 | minor | a recipient holding ',' or ';' arrives in the Email app as two | left out of the handoff (kit R5) |
| F4 | minor | runs of spaces, leading spaces and tabs collapse in the compose | written as `&nbsp;` |
| F5 | nit | the HTML form assumes com.palm.app.email | written in the kit |
| F6 | nit | a refused window.open logged as handed off | its own word |
| F7 | nit | the diff held the engine gitlink | left out (the owner bumps it) |

**Checked and sound:** one cleaning on every way in (tap, script, frame, window.open, a blocked popup, a card's rule,
form GET and POST, the bar, paste, bookmark, launch, start page), never twice; the hold menu's fallback refused too;
C++ and JavaScript identical on 60 000 fuzzed inputs; no cut splits an escape, entity, `<br>` or character, recipients
never cut; the subject and recipients go through Enyo's escaping setContent; Messaging never reads a launch's target
(SDK and Lunacy copies); logs and the notification name the scheme only.
