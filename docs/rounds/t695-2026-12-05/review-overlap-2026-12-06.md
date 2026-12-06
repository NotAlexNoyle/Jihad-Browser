# T-697: the adversarial review of the overlap of the frame turnaround (2026-12-06, 12:35 PM)

One review (ck:inspector on Opus), read only, of the daemon's change behind `JIHAD_GPU_OVERLAP` (off by default): a
second band job posted while the first is composed, while a <video> plays. **Verdict: revise; nothing published wrong,
no deadlock; two majors.** Fixed by the builder the same afternoon (built 1:29 PM; the first measurement, hw14, ran the
version before the fixes).

| # | sev | finding | fixed |
|---|---|---|---|
| F1 | major | Every overlapped job copied the whole frame (some 4 MB) from the job before's slot: 5-21 ms on the compositor thread, which under overlap is the period | the job builds on its own slot in place, reading besides the rows the last eight frames changed; at the job before's poll its changed rows are handed over and the job is kept only if it read them all (else dropped, one frame). The exact engine fix (the engine reads the previous composite's changed rows itself, a flag 256) is written down, not made |
| F2 | major | The overlap ignored the express lane's rules: a pan or pinch on a video page got main-lane frames at tick pace | it stands aside while the express lane leads, has a frame in flight or a card waits |
| F3 | minor | The overlap's layer paint held the frame lock | painted with the lock released, then everything re-checked |
| F4 | minor | A dropped first job left the second to a drain (a busy wait, every slot record lost) | the second's slot becomes the active key and its own poll takes it |
| F5 | minor | No overlap on pages with CPU parts (a fixed header) | gone with F1's design |
| F6 | minor | Failed overlap posts counted toward turning the GPU path off | not counted; not retried for the same job |
| F7 | minor | The video test looked at the top document only (no YouTube embed) | a walk of every docshell for the overlap's test |
| F8-F10 | nits | a stale overlay flag; one value for two meanings; verify's late reference on the wrong tree | gone, a token, no late reference while a job is queued |

**Checked and found sound:** off is a strict no-op; job order (the read finishes inside the compositor's task); the
express lane's lock; buffers (never the shown one, the unreturned one, the job's own); the bookkeeping on publish,
drop and drain; freeze, thaw and navigation drain both jobs.
