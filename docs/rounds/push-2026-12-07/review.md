# tools/host/push.sh: the adversarial review (2026-12-07, 12:40 PM to 1:20 PM)

The owner's push, made one script that runs the same every time (their word: "update the push script so we can run it
every time and it will do what is needed to push uxp also"; "the push script should be adversarially reviewed by a
cavekit 3.1 backup inspector agent via opus and have its issues resolved before being considered usable"). One
review by ck:inspector on Opus, its tests in a throwaway fixture with local bare repositories as remotes, never the
real ones. **First verdict: reject; after the fixes: all twelve fixed, three new small issues, fixed and tested.**

| # | sev | finding | fixed |
|---|---|---|---|
| 1 | blocker | `git log ... \| head -n 40` under pipefail: past about 42 engine commits the commit list's pipe broke and the script stopped silently at step 3, the engine already pushed | `log -n 40 --reverse`, no pipe; tested over 3000 commits |
| 2 | major | the gitlink took whatever the engine was on at commit time, not the checked tip | the engine checked unmoved before the commit, the fork pushed `$TIP` exactly, main's gitlink checked before its push |
| 3 | minor | a failed commit left the gitlink staged and the re-run stopped | `git commit -- third_party/uxp` without `git add` |
| 4 | minor | an uncommitted patch file passed the queue's check | untracked patch files stop it |
| 5 | minor | SRCREV, the branch against UXP_TAG, the user agents unchecked | build/engine/check-engine-pins.sh after the gitlink step |
| 6 | minor | a move to a new UXP release's branch could never pass | accepted when the branch changed and UXP_BASE is in the tip's history |
| 7 | minor | the remote names were the only guard against GitHub; the engine's `origin` is GitHub with a push URL | both push URLs must be on git.trueog.net; the engine's `origin` given a no_push push URL |
| 8 | minor | the old handoff script still ran the old way | .cavekit/handoff-2026-11-0{3,8}/push.sh now run this |
| 9 | minor | older unpushed gitlinks unchecked | each must be in the tip's history (stricter than needed for a release move: noted) |
| 10-12 | nit | counts with no remote branch, a merge or cherry-pick under way, the branch's reading | fixed |
| N1 | major | any argument but `--dry-run` (`--dryrun`) started a live run | anything but no argument or `--dry-run` stops with the usage |
| N2 | minor | `git push origin main` read main after the passphrase: a commit made meanwhile went out unchecked | main pushed as the commit checked (`$H:refs/heads/main`) |
| N3 | nit | the test override could weaken the Gitea guard | it accepts a local path only |

Checked and sound: only `fork` and `origin` on git.trueog.net are pushed, explicit refspecs, no force; the engine
before main; the dry run changes nothing (HEAD, index, engine, remotes, configs, stash); a re-run after any stop and a
second run right after a full one are safe; no secret is read or printed. On the real repo the dry run passes step 1
(the 152 patches reproduce 9d923367) and stops at the fork's read with Gitea's 403 from the agent's shell, as it must
without the owner's passphrase.
