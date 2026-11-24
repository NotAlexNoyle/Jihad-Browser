#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# flash-baseline.py -- the stored numbers a corpus run is compared with (cavekit-flash.md R13: "the report compares each
# number with the stored baseline, and a content rate fallen by more than 10 % is a failed check").
#
#   flash-baseline.py --from DIR     tools/host/flash-baseline.json from a games round's DIR/<label>.json (game-round.py's:
#                                    stock, soft, enyo, mochi, mojo and the three -hw), the minute's numbers only
#   flash-baseline.py --show [ID]    what is stored
#
# The stock browser's minute and the software path's are in it too: they are R3's bars (game-report.py's bar_of), read
# once and kept, so that a corpus run needs neither the stock browser's bench nor a second daemon. A shell's own entry
# is what its next run is held to. A baseline is replaced by a round a person has read (its sheets, its report), never
# by a run's own numbers as they come: a rate that fell would become the bar it is measured by.
# Run with python3 -I.
import argparse, json, os, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PATH = os.path.join(ROOT, "tools", "host", "flash-baseline.json")
LABELS = ("stock", "soft", "enyo", "mochi", "mojo", "enyo-hw", "mochi-hw", "mojo-hw")
KEYS = ("ref", "windows", "reacted", "content", "p90", "colours", "same_player", "faults", "card")


def load():
    return json.load(open(PATH)) if os.path.exists(PATH) else {"from": "", "games": {}}


def main():
    ap = argparse.ArgumentParser(); ap.add_argument("--from", dest="from_", default=""); ap.add_argument("--show", nargs="?", const="*", default="")
    o = ap.parse_args()
    if o.from_:
        games = {}
        for label in LABELS:
            p = os.path.join(o.from_, label + ".json")
            if not os.path.exists(p): continue
            for id_, r in json.load(open(p)).items():
                games.setdefault(id_, {})[label] = {k: r[k] for k in KEYS if k in r}
        if not games: sys.exit("no <label>.json in " + o.from_)
        json.dump({"from": os.path.relpath(o.from_, ROOT), "games": games}, open(PATH, "w"), indent=1, sort_keys=True)
        print("written: %s (%d games, from %s)" % (os.path.relpath(PATH, ROOT), len(games), os.path.relpath(o.from_, ROOT)))
        return 0
    b = load()
    print("from", b["from"] or "(none)")
    for id_ in sorted(b["games"]):
        if o.show not in ("*", id_): continue
        print(id_ + ": " + "; ".join("%s %.1f/s p90 %d %d/%d" % (l, r.get("content", 0), r.get("p90", 0), r.get("reacted", 0), r.get("windows", 0)) for l, r in sorted(b["games"][id_].items())))
    return 0


if __name__ == "__main__":
    sys.exit(main())
