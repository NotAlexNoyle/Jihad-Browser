# T-711, T-713: the adversarial review of email, phone and SMS links from every way in (2026-12-06, 2:30 PM)

One review (ck:inspector on Opus), read only, of the change that makes every way in for `mailto:`, `tel:` and `sms:`
(the address bar typed or pasted, a tap, a script with or without a tap, a form, a meta refresh, same- and
other-origin frames, a new-card target, window.open, a server's redirect) end in the system's app or a word, the page
left as it was. **Verdict: revise; three majors.** Fixed by the builder the same afternoon (harnesses 122/0, 166/0).

| # | sev | finding | fixed |
|---|---|---|---|
| F1 | major | Nothing limited launches: a script loop, a refresh or redirect loop, many frames or popups could open Email or Phone over and over | a gate every way passes through: a tap or key on the page in the last second lets its own launch through; without one, one launch in 3 s; a script's new window one launch a tap; a dropped launch still stops the load (the kit's R7 gains this criterion) |
| F2 | major | Sandboxed frames were ignored (an ad in `sandbox="allow-scripts"` could open Phone) | a frame allowed neither popups nor top navigation is refused, in the daemon and the content component (R7) |
| F3 | major | A redirect's handoff reset the page's scroll and zoom and closed a movie's lane | the view kept at the reset and put back when the load is handed off (unless the person moved it since) (R7) |
| F4 | minor | about:blank and repeats recorded as visits | not recorded in Enyo and Mochi (Mojo already did not); a card whose first load hands off is not closed (the shells cannot tell a first load, and a close could swallow the "no app" word) |
| F5 | minor (R7) | The error page's log line held the failed address after `&u=`; a 300 not handed off | the line stops at `&u=`; 300 added |
| F6 | minor | Bookmarks, the launch target and start links not routed; `sms:` became a web search (its number and body sent to the search provider) | routed in the three shells; `sms` in both scheme lists |
| F7 | nit | Typed `MAILTO:` and spaces passed raw | the scheme lower-cased, spaces `%20` |
| F8 | nit | beforeunload asks "leave this page?" before a handoff | not cheap without an engine patch: recorded |

**Checked and found sound:** the blocked-popup listener (trusted events only, the three schemes exactly, the system
group), the redirect watcher (3xx for documents only; confusable schemes pass by; cancels only what it handed off), the
load's end with no document (no history entry), no double launch, the page's load in progress untouched, every LogUri
caller shortened, plain http(s), downloads and the other app schemes unchanged.
