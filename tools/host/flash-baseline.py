#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# flash-baseline.py -- the stored numbers a corpus run is compared with (cavekit-flash.md R13: "the report compares each
# number with the stored baseline, and a content rate fallen by more than 10 % is a failed check").
#
#   flash-baseline.py --from DIR [--also DIR ...] [--to FILE]
#                                    tools/host/flash-baseline.json (or FILE) from a games round's DIR/<label>.json
#                                    (game-round.py's: stock, soft, enyo, mochi, mojo and the three -hw), the minute's
#                                    numbers only. A label DIR does not hold (a corpus round of the suite plays neither
#                                    the stock browser nor the software path) is carried over from the stored file.
#                                    --also: more minutes of the same build (reruns), for the middle only
#   flash-baseline.py --from DIR --only ID[,ID...]
#                                    those titles only, from DIR's labels (each label DIR holds for a title replaces the
#                                    stored one, and its middle is taken again when DIR holds a shell's minute); every
#                                    other title, and every label DIR does not hold, stays as stored. For a title whose
#                                    play changed, or a stock minute read later (a round a person has read, as above)
#   flash-baseline.py --show [ID]    what is stored
#
# The stock browser's minute and the software path's are in it too: they are R3's bars (game-report.py's bar_of), read
# once and kept, so that a corpus run needs neither the stock browser's bench nor a second daemon. A baseline is
# replaced by a round a person has read (its sheets, its report), never by a run's own numbers as they come: a rate
# that fell would become the bar it is measured by.
#
# What a run is held to is the MIDDLE of a title's minutes, not one minute (the review of 2026-11-24b, G-009; measured
# on the round of 2026-11-25, docs/rounds/t582-2026-11-25/README.md): the three shells run one engine and one daemon
# and their rates do not differ by shell (each shell's rate over the middle of the three: 1.00, 1.00, 1.01 at the
# median title), while one title's minutes differ by 5 % at the median and by more than a tenth for one title in five.
# Against a single stored minute the 10 % rule failed 11 of that round's pairs of minutes; against the middle, one
# title's (a game of random enemies). So "mid" (a game played by touch or on the system keyboard) and "mid-hw" (on the
# hardware keyboard) hold the median content rate and p90 of the good minutes, with the lowest rate and the highest p90
# among them; a minute is not good when it took the input in under half its windows while another did, lost its card or
# its player, had a fault, or lies far from the others (middle()). Where a title's own good minutes spread more than a
# tenth below their middle, corpus.py holds a run to the lowest of them instead: the title's own spread is not a fall.
# Run with python3 -I.
import argparse, json, os, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PATH = os.path.join(ROOT, "tools", "host", "flash-baseline.json")
LABELS = ("stock", "soft", "enyo", "mochi", "mojo", "enyo-hw", "mochi-hw", "mojo-hw")
KEYS = ("ref", "windows", "reacted", "content", "p90", "colours", "same_player", "faults", "card", "orphan", "away")


def load():
    return json.load(open(PATH)) if os.path.exists(PATH) else {"from": "", "games": {}}


def good(r, rs):
    """A minute that can stand for the title's rate: the card and the player kept, no fault and no player left
    behind, and the input taken in half the windows or more unless no sound minute of the title did (a limit title is
    its own bar)."""
    sound = lambda x: x.get("card", True) and x.get("same_player", True) and not x.get("faults") and not x.get("orphan")
    if not sound(r) or (not r.get("content") and any(x.get("content") for x in rs if sound(x))): return False
    took = lambda x: x.get("windows", 0) > 0 and 2 * x.get("reacted", 0) >= x["windows"]
    return took(r) or not any(took(x) for x in rs if sound(x))


def middle(rs):
    """The median rate and p90 of the title's good minutes. A minute far from the others is not one of them (the
    review of 2026-11-25, finding 1): a rate under three quarters of the others' middle, or a p90 over twice theirs
    and 20 ms, is another kind of minute (a game that ended up elsewhere), and as the lowest of the pool it would have
    been the bar: paper-airplane's 5.0 beside 9.6 made a halved rate a pass. So the lowest stored rate is never under
    three quarters of the middle, and the bar never under two thirds of it."""
    med = lambda v: v[len(v) // 2] if len(v) % 2 else (v[len(v) // 2 - 1] + v[len(v) // 2]) / 2.0
    rs = [r for r in rs if good(r, rs)]; out = 0
    while len(rs) > 1:
        c = med(sorted(r.get("content", 0) for r in rs)); p = med(sorted(r.get("p90", 0) for r in rs))
        far = [r for r in rs if r.get("content", 0) < 0.75 * c or r.get("p90", 0) > 2 * p + 20]
        if not far: break
        # the farthest one goes, and the middle is taken again: two minutes that disagree leave the faster one
        worst = min(far, key=lambda r: (r.get("content", 0) / c if c else 1.0) - (r.get("p90", 0) / (2.0 * p + 20) if p else 0))
        rs = [r for r in rs if r is not worst]; out += 1
    if not rs: return None
    c = sorted(r.get("content", 0) for r in rs); p = sorted(r.get("p90", 0) for r in rs)
    m = {"content": round(med(c), 2), "p90": int(round(med(p))), "low": c[0], "p90_high": p[-1], "n": len(rs)}
    if out: m["left_out"] = out
    return m


def main():
    ap = argparse.ArgumentParser(); ap.add_argument("--from", dest="from_", default=""); ap.add_argument("--also", action="append", default=[]); ap.add_argument("--to", default=PATH); ap.add_argument("--show", nargs="?", const="*", default=""); ap.add_argument("--only", default="")
    o = ap.parse_args()
    if o.from_:
        games = {}; had = set(); pool = {}
        for n, d in enumerate([o.from_] + o.also):
            for label in LABELS:
                p = os.path.join(d, label + ".json")
                if not os.path.exists(p): continue
                for id_, r in json.load(open(p)).items():
                    m = {k: r[k] for k in KEYS if k in r}
                    if n == 0: games.setdefault(id_, {})[label] = m; had.add(label)
                    if label in ("enyo", "mochi", "mojo"): pool.setdefault((id_, "mid"), []).append(m)
                    elif label.endswith("-hw"): pool.setdefault((id_, "mid-hw"), []).append(m)
        if not games: sys.exit("no <label>.json in " + o.from_)
        old = load(); kept = []
        if o.only:
            ids = [x for x in o.only.split(",") if x]
            missing = [x for x in ids if x not in games]
            if missing: sys.exit("not in " + o.from_ + ": " + ", ".join(missing))
            for (id_, key), rs in pool.items():
                m = middle(rs)
                if m and id_ in ids: games[id_][key] = m
            src = os.path.relpath(o.from_, ROOT)
            for id_ in ids:
                old["games"].setdefault(id_, {}).update(games[id_])
                print("%s: %s from %s" % (id_, ", ".join(sorted(games[id_])), src))
            old.setdefault("updated", []).append({"ids": ids, "from": src, "labels": sorted(set(l for i in ids for l in games[i]))})
            json.dump(old, open(o.to, "w"), indent=1, sort_keys=True)
            print("written: %s (%d games; %s updated)" % (os.path.relpath(o.to, ROOT), len(old["games"]), ", ".join(ids)))
            return 0
        for label in LABELS:
            if label in had: continue
            for id_, g in old["games"].items():
                if label in g and id_ in games: games[id_][label] = g[label]; kept.append(label)
        for (id_, key), rs in pool.items():
            m = middle(rs)
            if m and id_ in games: games[id_][key] = m
        src = os.path.relpath(o.from_, ROOT); out = {"from": src, "games": games}
        if o.also: out["also"] = [os.path.relpath(d, ROOT) for d in o.also]
        if kept: out["carried"] = {l: old.get("carried", {}).get(l, old["from"]) for l in sorted(set(kept))}
        json.dump(out, open(o.to, "w"), indent=1, sort_keys=True)
        print("written: %s (%d games, from %s%s%s)" % (os.path.relpath(o.to, ROOT), len(games), src, "".join(" and " + x for x in out.get("also", [])), ("; carried over: " + ", ".join("%s from %s" % kv for kv in out["carried"].items())) if kept else ""))
        return 0
    b = load()
    print("from", b["from"] or "(none)", "".join("; also " + x for x in b.get("also", [])), "".join("; %s carried from %s" % kv for kv in b.get("carried", {}).items()),
          "".join("; %s (%s) from %s" % (",".join(u["ids"]), ",".join(u["labels"]), u["from"]) for u in b.get("updated", [])))
    for id_ in sorted(b["games"]):
        if o.show not in ("*", id_): continue
        g = b["games"][id_]
        print(id_ + ": " + "; ".join("%s %.1f/s p90 %d %d/%d" % (l, r.get("content", 0), r.get("p90", 0), r.get("reacted", 0), r.get("windows", 0)) for l, r in sorted(g.items()) if not l.startswith("mid"))
              + "".join(" | %s %.1f/s (lowest %.1f) p90 %d (highest %d) of %d%s" % (l, g[l]["content"], g[l]["low"], g[l]["p90"], g[l]["p90_high"], g[l]["n"], (", %d left out" % g[l]["left_out"]) if g[l].get("left_out") else "") for l in ("mid", "mid-hw") if l in g))
    return 0


if __name__ == "__main__":
    sys.exit(main())
