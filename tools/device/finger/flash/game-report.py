#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# game-report.py DIR -- the minute's verdicts (cavekit-flash.md R6) from game-round.py's DIR/<shell>.json, as one markdown table on stdout.
# A game passes in a shell when: its first screen matched its reference (griddiff under 8), every five-second window under input showed
# pictures the no-input control never did (half the reads or more), the content rate is at least 90 % of the lower of its authored rate
# and the stock browser's in the same minute (R3; where the stock browser could not play it, drawn and taking the input in at least one
# window, of its authored rate and this browser's software path's in the same minute, DIR/soft.json; where neither was measured, of its
# authored rate, and the table says so), the shown-frame spacing's p90 is at most twice the authored period or within 10 % of the bar's
# browser's, the movie is drawn
# at the end, and plugin-container, the card and the daemon lived through it. A game the stock browser fails the same way is a limit, with
# the reason from tools/host/flash-games.json. HOST side. Run with python3 -I.
# A game played with keys (the owner, 2026-11-19): the stock browser cannot raise the system keyboard over a movie, so its minute is
# an idle game, and the system keyboard drawn over the card costs LunaSysMgr ~17 ms a shown frame on the player's core. Its rate and
# spacing are read on a minute played from the emulated hardware keyboard (DIR/<shell>-hw.json, game-round.py JIHAD_KERNEL_KEYS=1
# with suite/fixtures/kernel-kbd.sh up), held to the software path's minute played the same way (DIR/soft.json); the minute on the
# system keyboard (DIR/<shell>.json) must still react in every window and keep the player, the card and the daemon, its rate shown.
import json, os, sys

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(HERE))))
M = {t["id"]: t for t in json.load(open(os.path.join(ROOT, "tools", "host", "flash-corpus.json")))["titles"]}
G = json.load(open(os.path.join(ROOT, "tools", "host", "flash-games.json")))


def uses_keys(id_):
    g = G.get(id_, {}); return g.get("input") == "keys" or any(a[0] == "key" for a in g.get("seq", []))


def usable(m):
    # a minute fit to be a bar: played (it reacted in every window), its picture there at the end, its player the same one
    # throughout, no fault: a failed software minute's rate of 0 would otherwise make the bar 0 (the review of 2026-11-20)
    return bool(m and m.get("windows") and m.get("reacted", 0) >= m["windows"] and m.get("colours", 0) >= 8
                and m.get("same_player", True) and not m.get("faults") and m.get("card", True))


def bar_of(id_, st, sf):
    # which minute the game is held to: the stock browser's where it played the game, else the software path's, else none;
    # a game played with keys: the software path's only (above): without a usable one its rate is not judged (verdict says so)
    if uses_keys(id_): return ("software path", sf) if usable(sf) else ("none", None)
    # a stock minute that never left a menu is no reading of the game (flash-games.json "stock_idle", with its reason and
    # frame): the stock browser has no gesture lock, so a drag pans its page (R3: "cannot be measured")
    if st and st.get("windows") and st.get("reacted") and st.get("colours", 0) >= 8 and not G.get(id_, {}).get("stock_idle"): return "stock", st
    if usable(sf): return "software path", sf
    return "authored", None


def verdict(id_, r, st, sf=None, rh=None):
    t = M[id_]; fps = t.get("fps") or 24.0; why = []
    if r is None: return "not run", why
    if uses_keys(id_):
        # the rate, the spacing, the picture and the process checks of the hardware-keyboard minute; the reaction of the system keyboard's
        if rh is None: why.append("the hardware-keyboard minute not run")
        elif rh["windows"] == 0 or rh["reacted"] < rh["windows"]: why.append("hardware keys reacted in %d of %d windows" % (rh["reacted"], rh["windows"]))
        if rh is not None:
            for k in ("faults", "orphan"):
                if rh.get(k): why.append("hardware-keyboard minute: %s" % k)
            if not rh["same_player"]: why.append("hardware-keyboard minute: plugin-container changed or gone")
            if not rh.get("card", True): why.append("hardware-keyboard minute: the card closed")
            if rh.get("colours", 99) < 8: why.append("hardware-keyboard minute: blank at the end")
            if rh.get("ref", -1) < 0 or rh["ref"] >= 8: why.append("hardware-keyboard minute: first screen %.1f off its reference" % rh.get("ref", -1))
        if not usable(sf): why.append("the software path's minute %s" % ("not run" if not sf else "not usable (it must react in every window, healthy)"))
        rr = dict(r); rr.update({k: rh[k] for k in ("content", "p90")} if rh else {"content": 0.0, "p90": 10 ** 6})
        r = rr
    if r["ref"] < 0 or r["ref"] >= 8: why.append("first screen %.1f off its reference" % r["ref"])
    if r["windows"] == 0 or r["reacted"] < r["windows"]: why.append("reacted in %d of %d windows" % (r["reacted"], r["windows"]))
    kind, b = bar_of(id_, st, sf)
    bar = 0.9 * min(fps, b["content"]) if b else 0.9 * fps
    if kind != "none" and r["content"] < bar: why.append("content %.1f/s under the bar %.1f" % (r["content"], bar))
    p90_ok = r["p90"] <= 2 * 1000.0 / fps or (b and b.get("p90") and r["p90"] <= 1.1 * b["p90"])
    if not p90_ok: why.append("spacing p90 %d ms" % r["p90"])
    if r.get("colours", 99) < 8: why.append("blank at the end")
    if not r["same_player"]: why.append("plugin-container changed or gone")
    if not r.get("card", True): why.append("the card closed")
    if r["faults"] > 0: why.append("%d faults in the daemon's log" % r["faults"])
    if r.get("orphan"): why.append("the player outlived its card")
    if not why: return "pass", why
    return ("limit" if G.get(id_, {}).get("limit") else "fail"), why


def main():
    d = sys.argv[1]; R = {}
    for sh in ("stock", "soft", "enyo", "mochi", "mojo", "enyo-hw", "mochi-hw", "mojo-hw"):
        p = os.path.join(d, sh + ".json")
        if os.path.exists(p): R[sh] = json.load(open(p))
    shells = [s for s in ("enyo", "mochi", "mojo") if s in R]
    print("| game | input | authored | stock in play | software path | bar | " + " | ".join(shells) + " |")
    print("|---|---|---|---|---|---|" + "---|" * len(shells))
    tally = {}
    for id_ in sorted(k for k in G if k != "_"):
        st = R.get("stock", {}).get(id_); sf = R.get("soft", {}).get(id_); cells = []
        for sh in shells:
            r = R[sh].get(id_); rh = R.get(sh + "-hw", {}).get(id_); v, why = verdict(id_, r, st, sf, rh); tally[v] = tally.get(v, 0) + 1
            if r is None: cells.append("not run"); continue
            hw = ("; hardware keys %d/%d, %.1f/s, p90 %d" % (rh["reacted"], rh["windows"], rh["content"], rh["p90"])) if uses_keys(id_) and rh else ""
            cells.append("**%s** %d/%d, %.1f/s, p90 %d%s%s" % (v, r["reacted"], r["windows"], r["content"], r["p90"], hw, (": " + "; ".join(why)) if why else ""))
        one = lambda x: ("%d/%d, %.1f/s, p90 %d" % (x["reacted"], x["windows"], x["content"], x["p90"])) if x and x.get("windows") else "-"
        idle = G[id_].get("stock_idle")
        sp = one(st) + ((" (not in play: %s)" % idle) if idle else "") + " | " + one(sf) + " | " + bar_of(id_, st, sf)[0]
        lim = G[id_].get("limit")
        print("| %s%s | %s | %g fps | %s | %s |" % (id_, (" (limit: %s)" % lim) if lim else "", G[id_]["input"], M[id_].get("fps") or 0, sp, " | ".join(cells)))
    print("\n" + ", ".join("%s %d" % kv for kv in sorted(tally.items())))


if __name__ == "__main__":
    main()
