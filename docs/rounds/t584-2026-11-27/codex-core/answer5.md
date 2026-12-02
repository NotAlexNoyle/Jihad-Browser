**Neither residual is established as a limit.** Both have reachable experiments; neither has a demonstrated fix meeting every-event R14.

1. **First tap: plausibly fixable in Jihad’s scope through focus-path scheduling.**

   [`ProcessMouseDown`](/home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/third_party/uxp/dom/plugins/base/nsPluginInstanceOwner.cpp:1654) focuses the element before delivering the press. I would test making the Palm focus notification asynchronous, ordered with the pen events on the child’s existing non-reentrant queue. Preserve observable DOM focus/input ordering; move only unnecessary blocking and repaint work off the press’s critical path.

   Simply sending gain-focus earlier is already implemented at [startup](/home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/third_party/uxp/dom/plugins/ipc/PluginInstanceChild.cpp:4166). Suppressing its repetition requires correct page-visibility/focus restoration: [probe11](/home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/docs/rounds/t584-2026-11-27/README.md:245) regressed playback. A warm-up should initialize measured lazy allocations, geometry and dispatch machinery without focusing the movie or synthesizing an activating tap. Changing `FocusedIsPlugin` alone would not undo DOM focus’s effects.

   Measure focus entry/exit, child receipt/handler completion, reaction-frame show, publish and panel flip on one clock; also allocation/page-fault and runnable-wait time. Compare repeated fresh loads across all shells, including keys before engagement. The target is the **worst complete tap**, ≤250 ms, with sound also inside R14. The evidence makes improvement plausible, but does not establish enough savings for 340 ms.

2. **H.264: potentially fixable in Jihad’s scope through timing control; success remains uncertain.**

   The [shim](/home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/render/goanna/JihadAlsaShim.c:129) **delays audio** by 220 ms. A fixed adjustment cannot fit −148…+206 into −45…+125: that needs simultaneously ≥103 ms more delay and ≥81 ms less. The [delay-report correction](/home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/render/goanna/JihadAlsaShim.c:475) advances the player’s picture clock but saturates at zero. ALSA delay describes audio latency, not video lateness ([ALSA reference](https://www.alsa-project.org/alsa-doc/alsa-lib/group___p_c_m.html)).

   Before adaptation, instrument decoder submission/completion and presentation timestamps, PCM sample positions, raw/reported delay, queue occupancy, startup and underruns. Decoder-open polling every 500 ms is not a synchronization signal. Normal show cadence likewise cannot identify a stale picture.

   If timestamps expose the mismatch before output commitment, test coordinated, bounded audio/picture scheduling and startup alignment. Changing queued audio needs continuity-preserving correction; reacting after an audible event cannot repair that event.

   Also trace **all decoder/helper threads**, wait reasons and wakeups. Main-thread sleep does not exclude a starved producer or Jihad’s [4/16-ms GLib pumping](/home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/third_party/uxp/dom/plugins/ipc/PluginInstanceChild.cpp:4544). Change priority only where runnable delay is demonstrated.

   A limit requires evidence that the missed deadline originates beyond reachable scheduling, buffering or decoder controls, with no viable fallback. [Probe56](/home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/docs/rounds/t584-2026-11-27/README.md:535) localizes the problem; it does not establish that boundary.
