#!/bin/bash
# Copyright 2026 NotAlexNoyle.
# Licensed under the Apache License, Version 2.0 (see ../../LICENSE).
#
# Cross-build libxul for the webOS-3 TouchPad (ARMv7 softfp). Runs in the
# jihad-goanna-build container (host build tools) with the crosstool-NG toolchain
# and the Jessie armel GTK/X sysroot mounted.
#
# Mounts:
#   /src/uxp  UXP source (RW; shared with desktop build — patches already applied)
#   /tc       crosstool-NG toolchain root (.../x-tools/arm-webos-linux-gnueabi)
#   /sysroot  Debian-Jessie armel sysroot (GTK/X/cairo/pango headers + libs)
#   /cfg      build/desktop (for patches/)      /armcfg  build/webos-oe (mozconfig-arm)
#   /out      ARM object dir + artifacts
#
# Usage: /armcfg/build-goanna-arm.sh [configure|build|all] [jobs] [mozconfig] [gen|use]
set -euo pipefail
SRC=/src/uxp
STAGE=${1:-all}
# $2: parallel jobs for mach build (default: the mozconfig's -j8). Two engine builds at once on a 32 GB host
# with ZFS's cache counted as used had earlyoom kill cc1plus at 1.5 GB each (2026-11-03): run one, fewer jobs.
JOBS=${2:+-j$2}
# $3: another mozconfig in build/webos-oe (default mozconfig.goanna-arm): a build variant in an objdir of its own —
# cavekit-lowpower-uxp.md R2's -O2 against -Os (mozconfig.goanna-arm-O2, T-556) — without touching the main one.
export MOZCONFIG=/armcfg/${3:-mozconfig.goanna-arm}
# $4: gen|use, the PGO phase for mozconfig.goanna-arm-pgo (T-556): UXP's own switches, read by config/config.mk at
# make time, so configure is the same in both phases (gen: -fprofile-generate, objects as .i_o; use: -fprofile-use)
case "${4:-}" in
  gen) export MOZ_PROFILE_GENERATE=1 ;;
  use) export MOZ_PROFILE_USE=1 ;;
  "") ;;
  *) echo "unknown PGO phase: $4 (gen or use)" >&2; exit 2 ;;
esac
OBJDIR=$(sed -n 's/^mk_add_options MOZ_OBJDIR=//p' "$MOZCONFIG" | head -1)
OBJDIR=${OBJDIR:-/out/obj-jihad-goanna-arm}

# --- cross environment ---
export PATH=/tc/bin:$PATH
# Export CC/CXX so in-tree gyp checks (e.g. NSS freebl.gyp's __SOFTFP__ probe that
# runs `${CC:-cc} ${CFLAGS}`) use the cross compiler, not the host `cc` (which
# rejects -mfloat-abi=softfp). mozbuild still reads target CC/CXX from the mozconfig.
export CC="/tc/bin/arm-webos-linux-gnueabi-gcc"
export CXX="/tc/bin/arm-webos-linux-gnueabi-g++"
export PKG_CONFIG=pkg-config
export PKG_CONFIG_SYSROOT_DIR=/sysroot
export PKG_CONFIG_LIBDIR=/sysroot/usr/lib/arm-linux-gnueabi/pkgconfig:/sysroot/usr/share/pkgconfig:/sysroot/usr/lib/pkgconfig
export PKG_CONFIG_PATH=$PKG_CONFIG_LIBDIR

echo "== Jihad Goanna ARM cross-build =="
echo "cross gcc: $(/tc/bin/arm-webos-linux-gnueabi-gcc -dumpversion 2>&1) ($(/tc/bin/arm-webos-linux-gnueabi-gcc -dumpmachine))"
echo "sysroot gtk: $(PKG_CONFIG_SYSROOT_DIR=/sysroot pkg-config --modversion gtk+-2.0 2>&1)"
echo "sysroot glib: $(PKG_CONFIG_SYSROOT_DIR=/sysroot pkg-config --modversion glib-2.0 2>&1)"

# Patches + branding strip are idempotent and normally already applied by the
# desktop build on the shared source tree; re-run for standalone safety.
if [ -d /cfg/patches ]; then
  for p in /cfg/patches/*.patch; do
    [ -e "$p" ] || continue; name=$(basename "$p")
    # A patch that comes off cleanly is in the tree: asked FIRST. A forward dry run alone is no test of that: a patch
    # that only adds lines between two lines of context applies a second time just as well (2026-11-22: 0129's block
    # stood twice in EventStateManager.cpp after a build on the branch that already holds it).
    if patch -p1 -d "$SRC" --reverse --dry-run < "$p" >/dev/null 2>&1; then
      echo "patch already applied/skipped: $name"
    elif patch -p1 -d "$SRC" --forward --dry-run < "$p" >/dev/null 2>&1; then
      patch -p1 -d "$SRC" --forward < "$p" && echo "applied patch: $name"
    else echo "patch already applied/skipped: $name"; fi
  done
fi

cd "$SRC"
# Check each stage EXPLICITLY rather than trusting `set -e` to catch it. Measured 2026-08-02:
# `./mach configure` failed here (the CLOBBER file had been updated after the appcompat-guid
# configure change, and AUTOCLOBBER was off), and this script still printed "done" and exited 0 —
# so a caller, and the log, both reported a successful engine build that had not happened. That is
# the same fail-open class this project has been bitten by repeatedly; a build step must never be
# able to report success it did not achieve.
run_stage() { "$@" || { echo "ERROR: $* failed" >&2; exit 1; }; }
case "$STAGE" in
  configure) run_stage ./mach configure ;;
  build)     run_stage ./mach build $JOBS ;;
  all)       run_stage ./mach configure; run_stage ./mach build $JOBS ;;
  *)         echo "unknown stage: $STAGE"; exit 2 ;;
esac
# Believe the filesystem, not the exit status: for a stage that produces libxul, assert the artifact
# exists AND is newer than the newest applied patch, so a silently-skipped rebuild cannot pass.
if [ "$STAGE" = build ] || [ "$STAGE" = all ]; then
  XUL=$OBJDIR/dist/bin/libxul.so
  [ -e "$XUL" ] || { echo "ERROR: build reported success but $XUL does not exist" >&2; exit 1; }
  if [ -d /cfg/patches ]; then
    # Only patches that touch COMPILED sources can move libxul's mtime. A patch that changes
    # only loose JS resources (.js/.jsm — they are copied to dist, never linked in) leaves
    # libxul untouched no matter how correctly it was rebuilt, so including those here made
    # the guard fail permanently and unfixably (measured 2026-08-03 with the XPI patch).
    # Those patches are checked below instead, against the artifact they DO affect.
    newest=""
    for p in /cfg/patches/*.patch; do
      [ -e "$p" ] || continue
      # A JS-only patch touches nothing but .js/.jsm files.
      if grep -qE '^\+\+\+ b/.*\.(js|jsm)$' "$p" && \
         ! grep -qE '^\+\+\+ b/.*\.(cpp|h|c|cc|mm|build|configure|in)$' "$p"; then
        continue
      fi
      [ -z "$newest" ] || [ "$p" -nt "$newest" ] && newest="$p"
    done
    if [ -n "$newest" ] && [ "$newest" -nt "$XUL" ]; then
      echo "ERROR: $XUL is OLDER than $newest — the engine was not rebuilt against current patches" >&2
      exit 1
    fi
    # JS-only patches: assert the dist actually carries the patched file, which is what the
    # device bundle copies. Same "believe the artifact" rule, applied to the right artifact.
    for p in /cfg/patches/*.patch; do
      [ -e "$p" ] || continue
      # `|| true`: a patch with no JS hunks makes grep exit 1, which pipefail+errexit
      # would promote into silently killing the script before "done" ever prints —
      # 27 of 29 patches have no JS, so this fired on EVERY run until 2026-08-15.
      { grep -E '^\+\+\+ b/.*\.(js|jsm)$' "$p" || true; } | sed 's|^+++ b/||' | while read -r f; do
        base=$(basename "$f")
        found=$(find "$OBJDIR"/dist/bin -name "$base" 2>/dev/null | head -1)
        if [ -n "$found" ] && [ "/src/uxp/$f" -nt "$found" ]; then
          echo "ERROR: $found is OLDER than /src/uxp/$f — patched JS did not reach the dist" >&2
          exit 1
        fi
      done
    done
  fi
fi
echo "== ARM build stage '$STAGE' done; artifacts under /out =="
