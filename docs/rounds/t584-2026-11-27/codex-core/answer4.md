**I found no Mochi JS gate that must release a received frame.** Deferred host repaint/presentation is plausible, but the current measurements do not locate that wait precisely.

- **The adapter requests paint immediately.** [BrowserAdapter.cpp:msgPainted](/home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/render/adapter/BrowserAdapter.cpp:4576) selects the received buffer and calls `NPN_InvalidateRect`; [AdapterBase.cpp:NPN_InvalidateRect](/home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/render/adapter/AdapterBase.cpp:1217) directly invokes WebKit’s callback. There is no JS acknowledgment, timer, or requestAnimationFrame dependency. [BrowserAdapter.cpp:handlePaint](/home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/render/adapter/BrowserAdapter.cpp:1359) subsequently blits through `PGContext`. Concrete suppression cases worth recording are `mFrozen`, an empty clipped damage rectangle, and the stale-width guard.

- **Gesture timers are weak suspects for this output delay.** [JihadWebView.js:touchHandler](/home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/app-mochi/source/JihadWebView.js:144) is empty; registration enables native touch delivery. [BrowserAdapter.cpp:handlePenDown](/home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/render/adapter/BrowserAdapter.cpp:1716) engages Flash and sends its press immediately. `handlePenClick` bypasses its click timer when that press was already forwarded. Enyo 2’s `gesture.drag.beginHold/endHold` starts/cancels a 200-ms hold interval, but nothing connects it to adapter painting.

- **Mochi has a concrete focus/geometry transition to test.** Its document `mouseup` listener calls `doPageTap`; [JihadBrowser.js:pageTapped](/home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/app-mochi/source/JihadBrowser.js:1214) blurs an active input and hides the login sheet. Keyboard/layout changes can then reach [JihadWebView.js:resizeHandler/updateViewportSize](/home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/app-mochi/source/JihadWebView.js:259). Record whether those actually occur on failing taps. The plugin’s `translate3d(0,0,0)` is also present in Enyo 1, so layer promotion alone is not a demonstrated Mochi difference.

**First measurement:** identify the actual reaction frame, then timestamp:

`publish → YapClient::ioCallback → msgPainted → invalidate entry/return → handlePaint entry/blit completion → fbstream change`

Include PID/TID, buffer key, existing frame sequence, damage/clip rectangles, and skipped-paint reasons. Use a small buffered trace. Sample the executing thread’s `wchan`/stack during the gap: sleeping in `poll` differs materially from blocking in a mutex or graphics call.

Crucially, [legs.py:after](/home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/docs/rounds/t584-2026-11-27/legs.py:26) pairs the **next** show/publish, not a verified reacting frame. Match a small reaction-region pixel signature too; otherwise player latency can be attributed to “card out.”

If receipt is prompt but drawing waits, A/B full-plugin invalidation against partial damage, then isolate the observed focus/resize transition. If blitting finishes promptly, investigate host compositor presentation. Preserve buffer ownership throughout. No changes made.
