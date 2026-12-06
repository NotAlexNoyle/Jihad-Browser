#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# hw-page-compare.py (T-695, suite4 and suite5): the frames kept by a hardware script (hw-*) against its software twin's (the same clip paused on
# the same picture under the same page: at rest, scrolled, zoomed, in a landscape, in full screen).
#   hw-page-compare.py ROUND_DIR [SHELL]
# Per kept page: the sizes, the mean difference of the samples and the share of 16x16 blocks whose means differ by
# more than 8 of 255. The same picture under the same page gives 0 and 0 but for what moves by itself (a caret, the
# time printed in #info: the page's own text below the video).
import glob, os, sys
import numpy as np
from PIL import Image
d = sys.argv[1]; shell = sys.argv[2] if len(sys.argv) > 2 else "*"
# the pairs: frames named with A set against those named with B (default "-hw-" and "-sw-")
A = sys.argv[3] if len(sys.argv) > 3 else "-hw-"; B = sys.argv[4] if len(sys.argv) > 4 else "-sw-"
bad = 0
for hw in sorted(glob.glob(os.path.join(d, "kept", "%s%s*.jpg" % (shell, A)))):
    sw = hw.replace(A, B, 1)
    name = os.path.basename(hw)[:-4]
    if not os.path.exists(sw): print("%-34s no software page beside it" % name); bad += 1; continue
    a = np.asarray(Image.open(hw).convert("RGB"), np.int16); b = np.asarray(Image.open(sw).convert("RGB"), np.int16)
    if a.shape != b.shape: print("%-34s sizes %s against %s" % (name, a.shape[:2], b.shape[:2])); bad += 1; continue
    e = np.abs(a - b).mean(axis=2)
    h, w = e.shape[0] // 16 * 16, e.shape[1] // 16 * 16
    blocks = e[:h, :w].reshape(h // 16, 16, w // 16, 16).mean(axis=(1, 3))
    share = float((blocks > 8).mean())
    ok = share <= 0.02
    bad += 0 if ok else 1
    print("%-34s %dx%d  mean difference %.2f of 255, blocks that differ %.1f %%: %s" % (name, a.shape[1], a.shape[0], e.mean(), share * 100, "the same page" if ok else "DIFFERS"))
sys.exit(1 if bad else 0)
