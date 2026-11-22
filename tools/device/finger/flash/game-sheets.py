#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
# game-sheets.py DIR [--label L,L] [--only id,id] [--prune]
# One picture per game of a round played with `game-round.py --winshots`: the first screen, then the frame the card
# showed at the end of each window, each named with its window's numbers (json "wins": cells changed under input /
# cells changed in the control read before it) and its content rate. A window that did not react has a red border.
# A minute's numbers describe whatever the game did in it: this is where to look before reading them
# (docs/rounds/t576-qwop-2026-11-21b/README.md). --prune removes the window pictures the sheet was made of.
# Needs ImageMagick's `montage` on the host.
import argparse, glob, json, os, re, subprocess, sys

ap = argparse.ArgumentParser()
ap.add_argument("dir"); ap.add_argument("--label", default=""); ap.add_argument("--only", default=""); ap.add_argument("--prune", action="store_true")
o = ap.parse_args()
labels = [l for l in o.label.split(",") if l] or sorted({os.path.basename(p)[:-5] for p in glob.glob(os.path.join(o.dir, "*.json"))})
only = [i for i in o.only.split(",") if i]
for lab in labels:
    jp = os.path.join(o.dir, lab + ".json")
    res = json.load(open(jp)) if os.path.exists(jp) else {}
    # a game of this label: one its json names (label "enyo" must not take "enyo-fixed-qwop" for a game "fixed-qwop" and
    # prune its pictures: the review 2026-11-21b, F-009); with no json, whatever the names say
    ids = sorted({re.match(re.escape(lab) + r"-(.+)-w0\.jpg$", os.path.basename(p)).group(1) for p in glob.glob(os.path.join(o.dir, lab + "-*-w0.jpg"))})
    if res: ids = [i for i in ids if i in res]
    for id_ in ids:
        if only and id_ not in only: continue
        r = res.get(id_, {}); wins = r.get("wins", []); rates = r.get("rates", [])
        shots = sorted(glob.glob(os.path.join(o.dir, f"{lab}-{id_}-w[0-9]*.jpg")), key=lambda p: int(re.search(r"-w(\d+)\.jpg$", p).group(1)))
        # a soak's 90 windows: every sixth (one a minute), and every window that did not react
        idx = [int(re.search(r"-w(\d+)\.jpg$", p).group(1)) for p in shots]
        dead = lambda i: i < len(wins) and not (wins[i][1] and wins[i][0] * 2 >= wins[i][1])
        if len(shots) > 24: keep = [k for k, i in enumerate(idx) if i % 6 == 0 or dead(i)]
        else: keep = list(range(len(shots)))
        cmd = ["montage", "-background", "white", "-geometry", "256x200+4+2", "-tile", "5x", "-pointsize", "11"]
        first = os.path.join(o.dir, f"{lab}-{id_}-first.jpg")
        if os.path.exists(first): cmd += ["-label", "first", first]
        for k in keep:
            i = idx[k]; t = f"w{i}"
            if i < len(wins): t += f" {wins[i][0]}/{wins[i][1]}"
            if i < len(rates): t += f" {rates[i]}/s"
            cmd += ["("] + (["-bordercolor", "red", "-border", "4"] if dead(i) else ["-bordercolor", "white", "-border", "4"]) + ["-label", t + (" NO REACTION" if dead(i) else ""), shots[k], ")"]
        out = os.path.join(o.dir, f"{lab}-{id_}-windows.jpg")
        subprocess.run(cmd + ["-quality", "62", out], check=True)
        print(out, f"{len(keep)} of {len(shots)} windows", "no reaction in: " + ",".join(f"w{i}" for i in idx if dead(i)) if any(dead(i) for i in idx) else "")
        if o.prune:
            for p in shots: os.remove(p)
