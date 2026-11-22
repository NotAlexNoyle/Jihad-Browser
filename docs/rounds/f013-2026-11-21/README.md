# Find: a match inside a text field, and the review's F-013 (2026-11-21, the daemon and components of that evening)

The inspector's F-013 (docs/rounds/review-2026-11-21): a field's own selection equal to the search text could be
reported as the current match while the real match stood in a frame. Its test, written first
(`find-field-then-frame`: jihad-find.html?field=zebra, "zebra" seven times, the fifth in a text field, the sixth in
the page under it, the seventh in a frame), failed in the three shells for a larger reason:

- **A match in a text field read "0 of 7".** The count looked for the field by the document's focus, and the field
  does not keep it here (the find bar has the keyboard; the daemon lets no field keep a focus the keyboard does not
  serve).
- **Next from that match went back to the page's first match.** The engine's finder goes on from a field's own
  selection only while the field has the focus. Without it the finder read the document's selection, found none and
  started at the top: the walk went 1, 2, 3, 4, the field, 1, 2 … and the matches after a field (the rest of the page,
  every frame) were never reached going forward.

**The change.** `jihadPageCommands.js`: the field holding the match is found by its selection (`fieldWithMatch`),
and counts only while no document of the page has a selection (F-013). Before each step the daemon asks the component
(`GoannaRenderPage::FindStepInField`, topic `jihad-find-step`, the answer read back from the question's string): the
field's next match that way is selected, or the field's selection is dropped and the document's put just past the
field, where the engine's finder goes on. Nothing of the search text is logged.

**The round** (`finger-report.md`): every find test in the three shells, 30 runs, all passing; `find-field-then-frame`
reads 1 … 7 of 7 and round to 1, the field's selection on the fifth, the frame's on the seventh.
