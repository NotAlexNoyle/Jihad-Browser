**Recommend the proposed hold: five seconds after the last plugin pen-down**, restricted to a foreground card with the screen on. Each touch refreshes the deadline. Five seconds is a reasonable starting policy; the measurements establish the need for protection, not an optimal timeout. Nothing changed.

Use **touch-active OR playback-active** to drive the existing shared hold:

- Keep the ≥8 fps trigger and its three-second grace.
- Release only when both reasons expire; backgrounding, screen-off, navigation or plugin removal must invalidate the relevant activity.
- Refreshing a touch deadline must not toggle MPD or spawn another request per tap.

Five seconds already bridges taps less than five seconds apart. **10–15 seconds buys protection across longer pauses**, while extending unnecessary holding after isolated touches. Adopt that only if measured pauses justify it. Bringing the core online alone leaves the 270 ms offlining risk; leaving interactive apps unchanged retains the demonstrated defect.

For sustained tapping, five seconds effectively means **holding throughout the session**. Battery and heat costs therefore accumulate for the whole session, not merely five seconds. An online core can still enter idle states, but the device-specific energy penalty remains unmeasured. [Linux CPU-idle documentation](https://www.kernel.org/doc/html/latest/admin-guide/pm/cpuidle.html) A constantly tapped game already satisfying the playback trigger adds essentially no steady-state holding—principally startup protection and a longer tail.

Two implementation details need attention:

- **Acquire promptly at pen-down and bring the core online promptly.** Currently, initial acquisition requests MPD-off, but online enforcement waits for another call. Asynchronous acquisition and hot-plug mean the first tap after expiry can still be late.
- The [current backoff counter](/home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/render/browserserver/JihadLunaService.cpp:1043) counts initial wakeups across separate holds. Four ordinary reacquisitions within 30 seconds can trigger its 60-second suppression. Distinguish normal acquisition from unexpected offlining during a confirmed hold; preserve thermal backoff.

Retain holder records and recovery, and serialize release/reacquisition so an outstanding release cannot undo a renewed hold. Validate hundreds of taps, including pauses just beyond five seconds, plus sustained-session energy and temperature measurements.
**Recommend the proposed hold: five seconds after the last plugin pen-down**, restricted to a foreground card with the screen on. Each touch refreshes the deadline. Five seconds is a reasonable starting policy; the measurements establish the need for protection, not an optimal timeout. Nothing changed.

Use **touch-active OR playback-active** to drive the existing shared hold:

- Keep the ≥8 fps trigger and its three-second grace.
- Release only when both reasons expire; backgrounding, screen-off, navigation or plugin removal must invalidate the relevant activity.
- Refreshing a touch deadline must not toggle MPD or spawn another request per tap.

Five seconds already bridges taps less than five seconds apart. **10–15 seconds buys protection across longer pauses**, while extending unnecessary holding after isolated touches. Adopt that only if measured pauses justify it. Bringing the core online alone leaves the 270 ms offlining risk; leaving interactive apps unchanged retains the demonstrated defect.

For sustained tapping, five seconds effectively means **holding throughout the session**. Battery and heat costs therefore accumulate for the whole session, not merely five seconds. An online core can still enter idle states, but the device-specific energy penalty remains unmeasured. [Linux CPU-idle documentation](https://www.kernel.org/doc/html/latest/admin-guide/pm/cpuidle.html) A constantly tapped game already satisfying the playback trigger adds essentially no steady-state holding—principally startup protection and a longer tail.

Two implementation details need attention:

- **Acquire promptly at pen-down and bring the core online promptly.** Currently, initial acquisition requests MPD-off, but online enforcement waits for another call. Asynchronous acquisition and hot-plug mean the first tap after expiry can still be late.
- The [current backoff counter](/home/notalexnoyle/eclipse-workspace/Jihad/Jihad-Browser/render/browserserver/JihadLunaService.cpp:1043) counts initial wakeups across separate holds. Four ordinary reacquisitions within 30 seconds can trigger its 60-second suppression. Distinguish normal acquisition from unexpected offlining during a confirmed hold; preserve thermal backoff.

Retain holder records and recovery, and serialize release/reacquisition so an outstanding release cannot undo a renewed hold. Validate hundreds of taps, including pauses just beyond five seconds, plus sustained-session energy and temperature measurements.
