# Adversarial review, 2026-11-22 afternoon (ck:inspector on Fable)

Static review of code none had reviewed: Find's rework inside a text field (`1d986388`), engine patch 0129
(`de3021d5e9`), and the plugin lane's wait after a change of the page's (not yet committed then). The agent read only
(a round held the device). Eight findings, each checked against the code before anything changed. This table is the
record; the agent's hand-back is summarised in it, not kept whole.

| # | sev | finding | checked | done |
|---|---|---|---|---|
| F-001 | P0 (its word; a picture stale for up to 5 s, nothing lost) | the lane now opens again one frame after a change of the page's, and for its first tenth of a second a lane cannot see a change (the compositor's count is taken afresh at its end). A second change close behind the first (a transition's last frames, two updates in a row) fell in that blind time and stayed off the card until the beat, 5 s on. The old half second had kept the blind time away from the change | holds: the hole was there before, 500 to 600 ms after a change; at 0 to 100 ms it is where second changes are | the lane that opens after a change has a short beat, a look: one whole frame 300 ms on (`JIHAD_PLUGIN_LANE_LOOK_MS`). A look that finds the page other than its base is followed by another; one that finds it the same goes back to the first beat |
| F-002 | P1 | "the lane lasted" was 150 ms from its opening, 100 of them the blind time: a page changing every 100 to 150 ms never doubled the wait up to the half second | holds | counted from the blind time's end (250 ms) |
| F-003 | P2 | "damage outside the plugin" is a change of the page's too and took the half second; and any close set the doubling's start to 500 | holds | it is one of the page-change reasons; the beat's own close leaves the doubling alone |
| F-004 | P2 | an attempt that does not open was retried after 120 ms where it had been 500: with an animation beside the movie "the proof says -4" was logged eight times a second | holds | a proof that says no waits the half second as before |
| F-005 | P1 | Find: the field a match stands in was known only from the count, and the count stops at 300 ms or a thousand matches. A match in a field past that: index 0, the next step began again at the top, Done left the field's selection | holds | the finder gives its field the focus: the focused field holding the word is taken when the count stopped short (`find-field-many`, new) |
| F-006 | P2 | with no last index (a first search, another word) and two fields holding a matching selection, the first in the page was taken | holds | the focused field among them is the finder's; the last index decides only without one |
| F-007 | P2 | a letter too many with the match in a field ("zebrax"): the field's selection dropped and the document's parked after the field, so the letter taken back found the match after the field | holds | for another word with no hit the finder looks from just before the field |
| F-008 | P2 | no script for another word in a field (mode `n`), for Done from a field's match, for the pick among fields | held | answered 2026-11-23: `find-field-many`, `find-field-word`, `find-field-pick` and `find-field-done` pass in the three shells (`verify3`, `verify6`, below); `find-field-word` found one more defect on the way (the field forgotten after a word that was not found) |

**Found nothing in:** engine patch 0129 (`StopTrackingDragGesture` is the exit the checks beside it use; the gesture's
content is held by a strong reference and a frame gone or changed falls to the stock path; a plugin in a frame has its
own event state manager; windowed plugins never come here; only a press whose content is the plugin is touched), the
YAP contract (`check-yap-contract.sh`: 73 commands, 58 messages; `findback` is the debug inject's alone), the lane's
other reasons (the half second as before), `openMs` (set on the one path that opens), a bad
`JIHAD_PLUGIN_LANE_RETRY_MS`.

The earlier review's Find findings (`docs/rounds/review-2026-11-21b/`): F-001, F-003, F-005 and F-006 answered; F-002
and F-004 in part, closed by F-005, F-006 and F-008 here but for the three unrun paths.

## The fixes on the device

**`verify.sh`, 2026-11-22: 40 of 45** (`verify.log`, `verify/finger-report.md`, `verify/kept/`): the ten older find
scripts in the three shells but one run, `flash-input-drag-page`, `flash-video-h264-360` and `flash-video-spark-360`
in the three shells. Five failures:

- **`find-field-many` in the three shells** (F-005's own script): a step back from the field's match went to the
  match under the field again, a step forward to the top of the page: the field was still not known past the
  count's stop. The fix had read the focused field. `verify2.sh` put a line of flags and lengths in the count
  (`verify2/find-diag.txt`): with the finder's match standing selected in the field, **the page has no focused
  element** (the find bar has the keyboard; `nsWebBrowserFind`'s `SetFocus` on the field does not take). The count
  now reads the fields' own selections when it stops short of its match (`findCount`: a bounded walk of the page's
  and its frames' text fields; the field whose selected text is the word; of several, the one the last count named,
  the focused one, the first the way the step went). The focus only settles a choice among fields now.
- **Mojo `find-reopen` once** (the third Next searched nothing) and **Enyo `flash-input-lock` once** (the last drag
  scrolled 25 px, 97 in other runs): each three times more, all pass (`verify2/again-*`): one run in four, not
  explained, not seen again.

**The look** (F-001's fix) cost the loud video a fifth of its frames at a third of a second; at 0.8 s it costs
nothing (`docs/rounds/t578-lane-2026-11-22/README.md`, section 5).

**`verify3.sh`, 2026-11-23: 44 of 45** (`verify3.log`, `verify3/finger-report.md`): the count's new reading, the
twelve find scripts and three new ones for F-008 in the three shells. `find-field-many` passes in the three shells,
and so do `find-field-pick` (two fields that each hold a selection that is a match: the first field's going forward,
the second one's going back, the other's dropped) and `find-field-done` (Done with the match in a field, through each
shell's own bar: the field's selection dropped). **`find-field-word` failed its last step in the three shells**, and
it was the browser: with the match at the field's second "zebra", a letter too many ("zebrax", nothing found) and
that letter taken back, the word came back at the field's first match. F-007's fix parks the search before the field
after such a miss, which is right for a field with the word once. `findStepInField` now looks for another word from
the field's own caret first when the document's selection is so parked. 

**`verify4.sh`, 2026-11-23: 18 of 21** (`verify4.log`): the same last step of `find-field-word` again in the three
shells; every other script that steps in a field passes. The caret was not there to look from: when the engine's
finder goes round every frame and finds nothing it clears each window's selection on the way
(`nsWebBrowserFind::OnStartSearchFrame`), the one parked before the field among them. `findStepInField` now keeps
the missed match's place itself (`findMiss`, a range in the field's own text, dropped at the next step).

**`verify5.sh`, 2026-11-23: 17 of 21** (`verify5.log`): `find-field-word`'s last step a third time, and Mochi's
`find-field-done` once read another test's log line as its probe's answer (the reader's, not the browser's: it
passed in verify3 and verify4 and in the other two shells here). The real cause was neither the caret nor the
parked selection: **the count's handler forgot the field whenever a word was not found** (`findCount`'s caller,
`st.findField = null`), so the step for the word with its letter taken back had no field to look in and went to the
engine's finder, which began at the field's first match. Two fixes were written to the wrong cause before the
handler was read. The field is now kept while a missed match's place stands (`findMiss`), and Done drops both.

**`verify6.sh`, 2026-11-23: 21 of 21** (`verify6.log`, `verify6/finger-report.md`): the seven scripts that step in
a field, in the three shells, `find-field-word` among them. With `verify3`'s other find scripts (all passing there,
and untouched since) every find script passes in the three shells, and F-008's three paths each have their script:
**F-008 is answered.**
