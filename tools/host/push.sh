#!/bin/bash
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# The owner's push, the same every time (Gitea only; GitHub mirrors Gitea by itself and is never pushed):
#
#   bash tools/host/push.sh            check, push the engine, bump the gitlink if the engine moved, push main
#   bash tools/host/push.sh --dry-run  every check and what would be pushed and committed; nothing pushed or committed
#
# In order, stopping at the first thing that is not right:
#   1. the state: main checked out, no merge, cherry-pick, revert or rebase under way, nothing staged, nothing changed but
#      the engine's gitlink; the engine (third_party/uxp) on the branch .gitmodules names, nothing changed in it; no patch
#      file left uncommitted; build/engine/engine-version.env's UXP_PIN the engine's tip; the tip following main's
#      gitlink (or, on a move to a new UXP release's branch, built on UXP_BASE); every gitlink main is about to push
#      inside the engine's history; the patch queue reproducing the tip (build/engine/patch-queue.sh --check); both push
#      remotes on git.trueog.net
#   2. the engine fork: its branch pushed to `fork` (git.trueog.net UXP-Jihad) first, so the gitlinks main carries resolve
#   3. the gitlink: when main pins another engine commit, third_party/uxp committed at the tip, the message naming the
#      engine commits it brings; then every engine pin in the repo agreeing (build/engine/check-engine-pins.sh)
#   4. main pushed to `origin` (git.trueog.net Jihad-Browser), its gitlink checked to be the pushed tip first
#   5. both read back against the local heads
#   6. every submodule pin fetchable from its public remote (tools/host/check-pins.sh third_party/uxp)
#
# Running it again after any stop is safe: each step sees what is done already. The Gitea credential is the owner's:
# git asks its helper, which asks for the passphrase on the desktop; nothing here prints, stores or reads a secret.
# Every push is a fast-forward (no force). (2026-12-07: replaces .cavekit/handoff-2026-11-08/push.sh, which now runs
# this; reviewed adversarially the same day, its findings fixed.)
set -euo pipefail
cd "$(dirname "$0")/../.."
E=third_party/uxp
# the prefix every push remote must have; a test fixture's local path alone may replace it (an absolute path: a URL there
# would weaken the guard, so anything else in the variable is refused)
GITEA=https://git.trueog.net/
case "${JIHAD_PUSH_TEST_REMOTE_PREFIX:-}" in '') ;; /*) GITEA=$JIHAD_PUSH_TEST_REMOTE_PREFIX ;; *) echo "STOPPED: JIHAD_PUSH_TEST_REMOTE_PREFIX is for a test fixture's local path only" >&2; exit 1 ;; esac
DRY=0
case "$#:${1:-}" in 0:) ;; 1:--dry-run) DRY=1 ;; *) echo "usage: bash tools/host/push.sh [--dry-run]" >&2; exit 2 ;; esac
say() { echo; echo "##### $*"; }
die() { echo "STOPPED: $*" >&2; exit 1; }
run() { if [ $DRY = 1 ]; then echo "(dry run) $*"; else "$@"; fi; }

BR=$(git config -f .gitmodules "submodule.$E.branch" || true)
[ -n "$BR" ] || die ".gitmodules names no branch for $E"

say "1/6 the state"
[ "$(git branch --show-current)" = main ] || die "main is not checked out"
GD=$(git rev-parse --git-dir)
for f in MERGE_HEAD CHERRY_PICK_HEAD REVERT_HEAD rebase-merge rebase-apply; do
  [ ! -e "$GD/$f" ] || die "a merge, cherry-pick, revert or rebase is under way in main ($f)"
done
[ -z "$(git diff --cached --name-only)" ] || die "something is staged; commit it or unstage it first"
dirty=$(git status --porcelain --untracked-files=no | grep -v " $E\$" || true)
[ -z "$dirty" ] || die "changes not committed (commit or put them away first):
$dirty"
loose=$(git ls-files -o --exclude-standard build/desktop/patches)
[ -z "$loose" ] || die "patch files not committed (the queue would pass without them):
$loose"
[ "$(git -C $E symbolic-ref -q --short HEAD || echo detached)" = "$BR" ] || die "the engine is not on its branch $BR"
[ -z "$(git -C $E status --porcelain --untracked-files=no)" ] || die "the engine has changes not committed"
TIP=$(git -C $E rev-parse HEAD)
PINNED=$(git ls-tree HEAD $E | awk '{print $3}')
ENV_PIN=$(sed -n 's/^UXP_PIN=//p' build/engine/engine-version.env)
UXP_BASE=$(sed -n 's/^UXP_BASE=//p' build/engine/engine-version.env)
echo "the engine's tip   $TIP ($BR)"
echo "main's gitlink     $PINNED"
echo "engine-version.env $ENV_PIN"
[ "$ENV_PIN" = "$TIP" ] || die "engine-version.env's UXP_PIN is not the engine's tip: run build/engine/update-engine.sh --pins and commit it"
if [ "$PINNED" != "$TIP" ] && ! git -C $E merge-base --is-ancestor "$PINNED" "$TIP" 2>/dev/null; then
  # a new UXP release puts the engine on a new rebased branch: the old pin is not in it, the new base is
  PREV_BR=""
  if git rev-parse -q --verify "@{u}" >/dev/null; then
    PREV_BR=$(git show "@{u}:.gitmodules" 2>/dev/null | git config -f /dev/stdin "submodule.$E.branch" 2>/dev/null || true)
  fi
  if [ -n "$PREV_BR" ] && [ "$PREV_BR" != "$BR" ] && git -C $E merge-base --is-ancestor "$UXP_BASE" "$TIP" 2>/dev/null; then
    echo "a move to a new release's branch ($PREV_BR -> $BR): the tip is built on UXP_BASE ${UXP_BASE:0:8}"
  else
    die "the engine's tip does not follow main's gitlink (not a fast-forward, and no move to a new release's branch)"
  fi
fi
if git rev-parse -q --verify "@{u}" >/dev/null; then
  for c in $(git rev-list "@{u}..HEAD" -- $E); do
    p=$(git ls-tree "$c" $E | awk '{print $3}')
    [ -z "$p" ] || git -C $E merge-base --is-ancestor "$p" "$TIP" 2>/dev/null \
      || die "commit ${c:0:8} pins an engine commit ${p:0:8} that is not in the tip's history: pushing the tip would not publish it"
  done
fi
for r in "$(git -C $E remote get-url --push fork 2>/dev/null || echo none)" "$(git remote get-url --push origin 2>/dev/null || echo none)"; do
  case "$r" in "$GITEA"*) ;; *) die "a push remote is not on Gitea: $r";; esac
done
# the engine's `origin` is GitHub: make it unable to take a push, as main's `github` is (the owner, 2026-11-03)
if [ "$(git -C $E remote get-url origin 2>/dev/null || true)" != "" ] && \
   [ "$(git -C $E config --get remote.origin.pushurl || true)" != "no_push: GitHub is Gitea's mirror (the owner, 2026-11-03)" ]; then
  run git -C $E config remote.origin.pushurl "no_push: GitHub is Gitea's mirror (the owner, 2026-11-03)"
fi
echo "the patch queue against the tip:"
build/engine/patch-queue.sh --check || die "the patch queue does not reproduce the engine's tip (build/engine/patch-queue.sh --check)"

say "2/6 the engine fork: $BR -> fork"
REMOTE_E=$(git -C $E ls-remote fork "refs/heads/$BR") || die "the fork cannot be read (the Gitea passphrase, or the network)"
REMOTE_E=${REMOTE_E%%$'\t'*}
if [ "$REMOTE_E" = "$TIP" ]; then
  echo "the fork has it already"
else
  if [ -n "$REMOTE_E" ]; then
    git -C $E merge-base --is-ancestor "$REMOTE_E" "$TIP" 2>/dev/null \
      || die "the fork's $BR ($REMOTE_E) is not behind the local tip: fetch it and look before pushing"
    echo "$(git -C $E rev-list --count "$REMOTE_E..$TIP") commit(s) to push"
  else
    echo "the fork has no $BR yet: $(git -C $E rev-list --count "$TIP" --not --remotes=fork) commit(s) not on any of its branches"
  fi
  run git -C $E push fork "$TIP:refs/heads/$BR"
fi

say "3/6 the gitlink"
if [ "$PINNED" = "$TIP" ]; then
  echo "main pins the engine's tip already"
else
  if git -C $E merge-base --is-ancestor "$PINNED" "$TIP" 2>/dev/null; then
    N=$(git -C $E rev-list --count "$PINNED..$TIP")
    LIST=$(git -C $E log -n 40 --reverse --format='- %s' "$PINNED..$TIP")
  else
    N=$(git -C $E rev-list --count "$UXP_BASE..$TIP")
    LIST=$(git -C $E log -n 40 --reverse --format='- %s' "$UXP_BASE..$TIP")
  fi
  MSG="third_party/uxp: the engine to ${TIP:0:8} ($N commit(s) on $BR)

$LIST"
  [ "$N" -le 40 ] || MSG="$MSG
- and $((N - 40)) older"
  echo "$MSG"
  [ "$(git -C $E rev-parse HEAD)" = "$TIP" ] || die "the engine moved while this ran (now $(git -C $E rev-parse --short HEAD)): run it again"
  if [ $DRY = 0 ]; then
    git commit -q -m "$MSG" -- $E || die "the gitlink commit failed (nothing is staged; fix the cause and run this again)"
    echo "committed $(git log -1 --format=%h)"
  else
    echo "(dry run) the gitlink commit above"
  fi
fi
echo "every engine pin in the repo:"
if pins=$(build/engine/check-engine-pins.sh 2>&1); then
  echo "agreeing"
else
  fails=$(printf '%s\n' "$pins" | grep '^ *FAIL' || true)
  if [ $DRY = 1 ] && [ "$PINNED" != "$TIP" ]; then fails=$(printf '%s\n' "$fails" | grep -v '^ *FAIL gitlink is ' || true); fi
  [ -z "$fails" ] || die "the engine's pins disagree (build/engine/check-engine-pins.sh):
$fails"
  echo "agreeing but for the gitlink the dry run did not commit"
fi

say "4/6 main -> origin (Gitea)"
# main pushed as the commit checked here, not whatever main is when the passphrase has been typed
H=$(git rev-parse HEAD)
if [ $DRY = 0 ]; then
  [ "$(git ls-tree "$H" $E | awk '{print $3}')" = "$TIP" ] || die "main's gitlink is not the pushed engine tip"
fi
AHEAD=$(git rev-list --count "@{u}..HEAD" 2>/dev/null || echo '?')
[ $DRY = 1 ] && [ "$PINNED" != "$TIP" ] && [ "$AHEAD" != '?' ] && AHEAD="$((AHEAD + 1)) (the gitlink commit included)"
echo "$AHEAD commit(s) ahead of origin/main as last fetched"
run git push origin "$H:refs/heads/main"

if [ $DRY = 1 ]; then say "DRY RUN: nothing pushed or committed"; exit 0; fi

say "5/6 read back"
got_e=$(git -C $E ls-remote fork "refs/heads/$BR") || die "the fork cannot be read back"
got_e=${got_e%%$'\t'*}
want_j=$H
got_j=$(git ls-remote origin refs/heads/main) || die "Gitea's main cannot be read back"
got_j=${got_j%%$'\t'*}
echo "fork $BR remote $got_e  local $TIP  $([ "$got_e" = "$TIP" ] && echo OK || echo MISMATCH)"
echo "Gitea main      remote $got_j  pushed $want_j  $([ "$got_j" = "$want_j" ] && echo OK || echo MISMATCH)"
[ "$(git rev-parse HEAD)" = "$H" ] || echo "main has moved on since (now $(git rev-parse --short HEAD)): those commits are for the next push"
[ "$got_e" = "$TIP" ] && [ "$got_j" = "$want_j" ] || die "a remote does not hold what was pushed"

say "6/6 every submodule pin reachable from its public remote"
tools/host/check-pins.sh $E

say "DONE (GitHub's main follows by Gitea's mirror; check later: git ls-remote github refs/heads/main)"
