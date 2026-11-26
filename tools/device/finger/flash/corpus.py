#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# corpus.py -- a corpus title as a script of the finger suite (cavekit-flash.md R13, T-582). A suite script with a header
#   corpus: game ID [hw]
# has no steps of its own: finger-run.py hands it to game-round.py (the game's minute as tools/host/flash-games.json
# plays it, on the shell's own job daemon, as shipped) and reads the minute here into the suite's CHECK lines, one a
# rule, so that the report says which rule a title failed and not only that it did. The rules are game-report.py's
# (cavekit-flash.md R6 and R3), with the stock browser's minute and the software path's taken from the stored baseline
# (tools/host/flash-baseline.json) instead of being played again, and one rule more, R13's: the content rate against
# the stored middle of the title's minutes, a fall of more than 10 % a failed check.
#   full   (a game played by taps, drags or holds) every rule
#   react  (a keys game on the system keyboard) the reaction and the process rules; its rate is shown, not judged: the
#          keyboard drawn over the card costs the player's core (the owner, 2026-11-19)
#   rate   (a keys game from the emulated hardware keyboard, `hw`: fixture kernel-kbd) every rule
# A game with a "limit" in flash-games.json that fails is a limit, the reason beside it.
#
#   corpus.py --self     the stored baseline's own minutes read through these rules against game-report.py's verdicts:
#                        the two must agree title by title (a keys game: its two scripts together)
# HOST side. Run with python3 -I.
import importlib.util, json, os, sys

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(HERE))))
_spec = importlib.util.spec_from_file_location("game_report", os.path.join(HERE, "game-report.py")); GR = importlib.util.module_from_spec(_spec); _spec.loader.exec_module(GR)
BASELINE = os.path.join(ROOT, "tools", "host", "flash-baseline.json")


def baseline():
    return json.load(open(BASELINE))["games"] if os.path.exists(BASELINE) else {}


# The device's player is Flash 10.3: SWF 12 at most by Adobe's table. A title of a later SWF version is a control of
# R12 ("each title newer than the player is recorded as drawn or not drawn, with its frame kept").
PLAYER_SWF = 12


def is_control(id_):
    try: return int(GR.M[id_].get("swf_version") or 0) > PLAYER_SWF
    except ValueError: return False


def mode_of(id_, hw):
    return ("rate" if hw else "react") if GR.uses_keys(id_) else "full"


def game_checks(id_, r, label, mode, base):
    """The minute `r` (game-round.py's result for one game) as CHECK lines. base: the baseline's entry of this game."""
    t = GR.M[id_]; fps = t.get("fps") or 24.0; L = []
    def check(ok, name, text): L.append("CHECK %s %s: %s" % ("ok" if ok else "FAIL", name, text))
    if r is None:
        check(False, "minute", "the game's minute was not read (game-round.py gave no result: the run's text says why)"); return L
    st, sf = base.get("stock"), base.get("soft")
    check(0 <= r.get("ref", -1) < 8, "first-screen", "the first screen %.1f off its reference (under 8)" % r.get("ref", -1))
    check(r["windows"] > 0 and r["reacted"] >= r["windows"], "reacted", "pictures the control never showed in %d of %d windows under input" % (r["reacted"], r["windows"]))
    if mode != "react":
        kind, b = GR.bar_of(id_, st, sf)
        if kind == "none": L.append("NOTE rate: %.1f/s; no bar (a keys game, and the software path's minute is not in the baseline)" % r["content"])
        else:
            bar = 0.9 * min(fps, b["content"]) if b else 0.9 * fps
            check(r["content"] >= bar, "rate", "content %.1f/s; the bar %.1f (nine tenths of the lower of %g authored and %s)" % (r["content"], bar, fps, ("the %s's %.1f" % (kind, b["content"])) if b else "nothing measured"))
        p90_ok = r["p90"] <= 2 * 1000.0 / fps or bool(b and b.get("p90") and r["p90"] <= 1.1 * b["p90"])
        check(p90_ok, "spacing", "shown frames' p90 %d ms (at most %d, twice the authored period%s)" % (r["p90"], round(2 * 1000.0 / fps), (", or within a tenth of the %s's %d" % (kind, b["p90"])) if b and b.get("p90") else ""))
        # What a run is held to is the middle of the title's stored minutes (the three shells', which do not differ by
        # shell, and any rerun's), not this shell's one minute: one title's good minutes differ by more than a tenth
        # for one title in five (flash-baseline.py; the review of 2026-11-24b, G-009). Where the stored minutes
        # themselves lie more than a tenth under their middle, the lowest of them is the bar: a title's own spread is
        # not a fall.
        mid = base.get("mid-hw" if label.endswith("-hw") else "mid") or base.get(label)
        if mid and mid.get("content"):
            wide = mid.get("low", mid["content"]) < 0.9 * mid["content"]; bar = 0.9 * (mid["low"] if wide else mid["content"])
            check(r["content"] >= bar, "baseline", "content %.1f/s against the stored %s %.1f%s (a fall of more than a tenth fails)" % (r["content"], "lowest of %d minutes," % mid["n"] if wide else ("middle of %d minutes," % mid["n"] if mid.get("n") else "minute's"), mid["low"] if wide else mid["content"], (", their middle %.1f" % mid["content"]) if wide else ""))
            # the spacing has a stored number too, and `known:` covers the spacing's own rule for a game that fails it
            # already: its p90 doubled is new, whatever the game (the review of 2026-11-24b, G-013)
            if mid.get("p90"):
                top = 2 * mid["p90"] + 20
                check(r["p90"] <= top, "baseline-p90", "shown frames' p90 %d ms against the stored middle %d (over twice it and 20 ms, %d, fails)" % (r["p90"], mid["p90"], top))
        else: L.append("NOTE baseline: no stored rate for %s" % ("the hardware keyboard's minutes" if label.endswith("-hw") else "the title"))
    else:
        L.append("NOTE rate: %.1f/s, p90 %d ms on the system keyboard (shown; judged on the hardware keyboard's minute)" % (r["content"], r["p90"]))
    check(r.get("colours", 99) >= 8, "drawn", "%d colours in the movie's rectangle at the end (8 or more)" % r.get("colours", 0))
    check(bool(r["same_player"]), "player", "plugin-container the same process throughout" if r["same_player"] else "plugin-container changed or gone")
    # a card that left the game (a movie's link taken in the same card: on Mojo a new window is a scene pushed on it) is
    # closed by the round itself, which ends the minute there: said as that, not as a card that went by itself
    check(bool(r.get("card", True)), "card", "the card open at the end" if r.get("card", True) else ("the card left the game for another page and the round closed it" if r.get("away") else "the card closed"))
    check(r["faults"] <= 0 and r["faults"] != -1, "faults", "%d faults in the daemon's log" % r["faults"])
    check(not r.get("orphan"), "orphan", "no player outlived its card" if not r.get("orphan") else "the player outlived its card")
    if r.get("away"): L.append("NOTE away: the card left the game for %s" % r["away"][:120])
    return L


# A limit is what the title cannot do in this player (it does not draw, it does not take the input, it is slow in the
# stock browser too). A minute that was not read, a player or a card that went, a fault, an orphan are never a
# title's limit: game-report.py calls any failure of a limit game a limit, and a lost device or a new crash in one of
# the seven read as that (the review of 2026-11-24b, G-011).
NOT_A_LIMIT = ("CHECK FAIL minute:", "CHECK FAIL player:", "CHECK FAIL card:", "CHECK FAIL faults:", "CHECK FAIL orphan:")


def verdict_of(id_, lines):
    fails = [l for l in lines if l.startswith("CHECK FAIL")]
    if not fails: return "pass", ""
    lim = GR.G.get(id_, {}).get("limit")
    if lim and not any(l.startswith(NOT_A_LIMIT) for l in fails): return "limit", str(lim)[:200]
    return "fail", ""


def self_test():
    B = baseline(); bad = 0; tally = {}
    if not B: print("no baseline (flash-baseline.py --from DIR)"); return 1
    for id_ in sorted(k for k in GR.G if k != "_"):
        base = B.get(id_, {}); st, sf = base.get("stock"), base.get("soft")
        for sh in ("enyo", "mochi", "mojo"):
            r, rh = base.get(sh), base.get(sh + "-hw")
            want, why = GR.verdict(id_, r, st, sf, rh if GR.uses_keys(id_) else None)
            if r is None: continue
            if GR.uses_keys(id_):
                # the two scripts together are the report's one verdict
                lines = game_checks(id_, r, sh, "react", base) + (game_checks(id_, rh, sh + "-hw", "rate", base) if rh else ["CHECK FAIL minute: the hardware-keyboard minute not run"])
                if not GR.usable(sf): lines.append("CHECK FAIL rate: the software path's minute is not usable as a bar")
            else:
                lines = game_checks(id_, r, sh, "full", base)
            # the baseline's rule is not game-report.py's, and a stored minute may fail it (flash-baseline.py leaves a
            # minute far from the title's others out of the middle): left out of this comparison of the SHARED rules
            lines = [l for l in lines if not l.startswith(("CHECK FAIL baseline:", "CHECK FAIL baseline-p90:"))]
            got, _ = verdict_of(id_, lines)
            tally[got] = tally.get(got, 0) + 1
            # the one place the two differ by design: a limit game whose player, card or daemon failed
            if want == "limit" and got == "fail" and any(l.startswith(NOT_A_LIMIT) for l in lines): continue
            if got != want:
                bad += 1; print("DIFFERS %s %s: these rules %s, game-report.py %s (%s) | %s" % (id_, sh, got, want, "; ".join(why), " / ".join(l for l in lines if "FAIL" in l)))
    print(", ".join("%s %d" % kv for kv in sorted(tally.items())) + "; %d differ from game-report.py" % bad)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(self_test() if "--self" in sys.argv else 0)
