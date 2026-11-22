# Adversarial review, 2026-11-21 night (ck:inspector on Fable)

Static review of the evening's code, none reviewed before: Find's step from a text field (`32e2e0f1`), the plugin
lane's beat and the games tools (`ffeb6b04`), engine patch 0128 (`d056e9a55a`). The agent read only (a games round held
the device). No P0 or P1; nine findings, each checked against the code before anything changed. This table is the
record; the agent's hand-back is summarised in it, not kept whole.

| # | sev | finding | checked | done |
|---|---|---|---|---|
| F-001 | P2 | a field's match was recognised only where a script's `selectionStart`/`End` slice equals the typed text: an email field has no script selection (`SupportsTextSelection`), and the finder matches across a run of spaces, a soft hyphen, curly quotes; the in-field step used `indexOf` while the count used the range finder | holds (`HTMLInputElement.h`, `nsFind.cpp`) | `jihadPageCommands.js`: the field's selection is its editor's (`fieldSelection`), compared range for range with the range finder's matches; the in-field step is the range finder's over the editor's root. Test `find-field-two` (an email field among the matches) |
| F-002 | P2 | with no document selection, the first field whose selection equals the text was taken (a selection a person made, or one Done left), and Done looked for the field by the focus it does not have | holds | the count takes, of several such fields, the next from the last match the way the step went, and drops the others' selections; Done drops the selection of the field the last match stood in (`findField`) |
| F-003 | P2 | the in-field step selected with `setSelectionRange`, which scrolls the field's own scroller only: a second match in a tall field could stand under the keyboard | holds | the step selects through the editor's selection and its controller: shown, and scrolled into view with the finder's own flags (the page too) |
| F-004 | P3 | the new branches were mostly unrun: one match in the test's field, forward only; `find-text` still accepted index 0 for a field's match | holds | `find-field-two` (two matches in the field, forward and back, `expect visible`, a shot of the second); the daemon's inject channel gains `findback`; `find-text` wants index 1 |
| F-005 | P3 | finding the field read `selectionStart` of every input and textarea of every frame, which builds an editor for each | holds | no scan: the field is found from the range finder's own matches, and the step uses the field the last count named |
| F-006 | P3 | a letter more with the match in a field started again at the top | holds (same premise) | the daemon asks the component for another word as for a step (mode `n`): from where the match starts, in the field first |
| F-007 | P3 | engine 0128: with the selection drag gone, the event state manager's drag gesture runs on every drag over a movie (the embed serialised, a `dragstart` sent to the page; on the desktop build a native drag could begin) | holds (`EventStateManager::GenerateDragGesture`: the selection's drag state was what stopped it) | engine patch **0129**: a gesture that began on a plugin's frame is dropped there; an `<object>` showing an image is dragged as before |
| F-008 | P3 | `game-round.py`: the "was it read" retry never fired (the device script prints `WIN` with no numbers), and `device_ready` put back the frame reader but not `/tmp/finger` | holds | the retry wants a digit; the finger is pushed too. Applied while the games round ran (its later passes use it) |
| F-009 | P3 | `game-sheets.py` with no `--label`: label `enyo` took `enyo-fixed-<game>` for a game and `--prune` removed its pictures; a window with no numbers shifted the later windows' numbers | holds | a label's games are its json's; a window with no numbers keeps its place in `wins` |

**Found nothing in:** the lane's beat (bounds of the hash, the skip over the plugin's rect, alignment, every close
resetting `byBeat`, the reason strings), the `jihad-find-step` question (nothing of the text logged or on the bus),
patch 0128 against `nsFrame::HandleEvent` (focus, click, context menu and the release are elsewhere; a placeholder is
not a plugin frame), the tools' shell text. Notes, not defects: the beat is judged only when a frame comes (a movie
that stops drawing shows a blind change at its next frame, as before); `byBeat` and the hash outlive a navigation.

**On the device, 2026-11-22** (`docs/rounds/t576-0129-2026-11-22/`, engine 0129 and the reworked daemon in the three
shells): the eleven find scripts pass in each shell, 33 runs, `find-field-two` among them (24 checks: nine matches
forward and round, six back, the field on the screen at its matches; its kept frame shows the second match in the
field drawn selected). The drag games play as on 0128 (Raft Wars 13.0 a second, spacing p90 71 ms; the lane shut for a
page change 3 times in its minute). `flash-input-drag-page` is the suite's script for 0128 and 0129 together: three
long drags on an engaged movie, the page counts no `dragstart` and no selection change.
