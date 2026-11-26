#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# flash-table.py [ROUND] [--also ROUND ...] [--out FILE] [--check]
#   The Flash corpus as one table a person can trust (cavekit-flash.md R12: "one table, generated from the last report
#   and kept in the docs, gives each title's verdict in each shell with its measured rates and, for a limit, the
#   evidence"), from a corpus round of the finger suite: ROUND/finger-report.json (the verdicts and each check's line)
#   and ROUND/corpus/<shell>.json (game-round.py's minutes). Written to docs/FLASH-TITLES.md, or FILE.
#   --also: a later round whose runs replace the same shell's same script (the reruns of a round's failures, and the
#           scripts a round did not hold yet); the table names each round it was read from.
#   --check: exit 1 when the stored table is not what the rounds give (a table edited by hand, or a round read since).
#   With no ROUND, the rounds are the ones the stored table names: `flash-table.py --check` alone checks it, and
#   `flash-table.py` alone writes it again (after a script's `known:` header or a limit's text changed).
#   The rate's spread (R14: "game feel is the stream's numbers ... the content rate's spread per title") is the lowest
#   and the highest five-second window of the title's minutes in the three shells.
# A title of the manifest (tools/host/flash-corpus.json) that no script of the round names is listed as not run: the
# table cannot be shorter than the corpus. HOST side. Run with python3 -I.
import argparse, importlib.util, json, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SUITE = os.path.join(ROOT, "tools", "device", "finger", "suite")
_spec = importlib.util.spec_from_file_location("game_report", os.path.join(ROOT, "tools", "device", "finger", "flash", "game-report.py")); GR = importlib.util.module_from_spec(_spec); _spec.loader.exec_module(GR)
SHELLS = ("enyo", "mochi", "mojo"); WORST = ("fail", "known", "limit", "pass")


def read_rounds(dirs):
    """{(shell, script id): its LAST run}, {(shell, script id): [(round, verdict) of every run]}, {round: {label: {game:
    minute}}} and the rounds' dates. A later round's run of a script replaces an earlier one's in the cell, never in
    the history: a script whose runs disagree says so in its row (the review of 2026-11-25, finding 4). A run's
    minute is its own round's, so that a cell never shows one round's verdict beside another's rate."""
    tests, hist, mins, dates = {}, {}, {}, []
    for d in dirs:
        r = json.load(open(os.path.join(d, "finger-report.json"))); name = os.path.relpath(d, ROOT); dates.append((name, r.get("first_date") or r["date"]))
        c = os.path.join(d, "corpus"); mins[name] = {f[:-5]: json.load(open(os.path.join(c, f))) for f in sorted(os.listdir(c)) if f.endswith(".json")} if os.path.isdir(c) else {}
        for t in r["tests"]:
            t = dict(t, _round=name); tests[(t["shell"], t["id"])] = t; hist.setdefault((t["shell"], t["id"]), []).append((name, t["verdict"]))
    return tests, hist, mins, dates


def minute_of(mins, t, label, id_):
    return mins.get(t["_round"], {}).get(label, {}).get(id_) if t else None


def runs_note(hist, sh, sid):
    h = hist.get((sh, sid), [])
    return "%s: %s over %d runs (the last is shown)" % (sh, ", ".join(v for _, v in h), len(h)) if len({v for _, v in h}) > 1 else ""


def fails(t, n=3):
    out = []
    for l in t["checks"]:
        if not l.startswith("CHECK FAIL"): continue
        name, _, text = l[11:].partition(": "); name = re.sub(r"^\d+-", "", name)
        out.append("%s (%s)" % (name, re.sub(r"\s+", " ", text)[:70].rstrip()))
    return "; ".join(out[:n]) + (" and %d more" % (len(out) - n) if len(out) > n else "")


def known_of(script):
    """The open defects a script's `known:` headers name (T-NNN), in order."""
    p = os.path.join(SUITE, script + ".test"); ids = []
    for l in open(p) if os.path.exists(p) else []:
        if l.startswith("known:"): ids += re.findall(r"T-\d+", l)
    return ", ".join(sorted(set(ids), key=ids.index))


def game_rows(tests, hist, mins):
    rows = []
    for id_ in sorted(k for k in GR.G if k != "_"):
        t = GR.M[id_]; keys = GR.uses_keys(id_); cells = []; ev = []; wins = []; lims = []
        for sh in SHELLS:
            a, b = tests.get((sh, "flash-title-" + id_)), tests.get((sh, "flash-title-%s-hw" % id_)) if keys else None
            m, mh = minute_of(mins, a, sh, id_), minute_of(mins, b, sh + "-hw", id_)
            if not a and not b: cells.append("not run"); continue
            rate = lambda x, p: (("%.1f (p90 %d)" if p else "%.1f") % ((x["content"], x["p90"]) if p else (x["content"],))) if x else "-"
            if keys and not (a and b):
                # one of a keys game's two scripts did not run: its verdict is not a verdict of the game
                cells.append("**half run** %s" % ("%s kbd (%s), the hardware keyboard's minute not run" % (rate(m, 0), a["verdict"]) if a else "%s hw (%s), the system keyboard's minute not run" % (rate(mh, 1), b["verdict"])))
            elif keys: cells.append("**%s** %s kbd, %s hw" % (min((a["verdict"], b["verdict"]), key=lambda v: WORST.index(v) if v in WORST else 0), rate(m, 0), rate(mh, 1)))
            else: cells.append("**%s** %s" % (a["verdict"], rate(m, 1)))
            for x in (a, b):
                if not x: continue
                if x["verdict"] in ("fail", "known"): ev.append("%s%s: %s%s" % (sh, " hw" if x is b else "", ("known %s: " % known_of(x["id"])) if x["verdict"] == "known" else "", fails(x)))
                # a limit's evidence is what the round itself recorded with the verdict, not what the games file says today
                if x["verdict"] == "limit" and " limit: " in " " + x.get("note", ""): lims.append((" " + x["note"]).split(" limit: ", 1)[1].strip())
                n = runs_note(hist, sh, x["id"])
                if n: ev.append(n + (" (hw)" if x is b else ""))
            wins += [w for r in (mh if keys else m,) if r for w in r.get("rates", [])]
        for l in dict.fromkeys(lims): ev.insert(0, "limit: " + l)
        # the same evidence in two shells is said once
        seen = {}
        for e in ev:
            sh, _, what = e.partition(": ") if not e.startswith("limit: ") else ("", "", e)
            seen.setdefault(what, []).append(sh)
        ev = [("%s: %s" % (", ".join(s), w)) if s[0] else w for w, s in seen.items()]
        rows.append("| %s | %s | %g | %s | %s | %s |" % (id_, t.get("kind", ""), float(t.get("fps") or 0), " | ".join(cells), ("%.1f to %.1f" % (min(wins), max(wins))) if wins else "-", "<br>".join(ev).replace("|", "/")))
    return rows


def control_rows(tests, mins, dirs):
    """R12's controls: the titles of a SWF version newer than the player's (12), drawn or not by the minute's own check
    (the colours in the movie's rectangle at its end, 8 or more), the player and the daemon through it, a frame kept.
    A minute whose card had left the game reads the wallpaper there, not the movie (the review of 2026-11-25, finding
    3): it is said as not read."""
    rows = []
    for id_ in sorted(k for k in GR.G if k != "_"):
        try: v = int(GR.M[id_].get("swf_version") or 0)
        except ValueError: v = 0
        if v <= 12: continue
        cells = []; frames = []
        for sh in SHELLS:
            t = tests.get((sh, "flash-title-" + id_)); m = minute_of(mins, t, sh, id_)
            if not m: cells.append("not run"); continue
            ok = m.get("same_player") and not m.get("faults") and not m.get("orphan")
            if not m.get("card", True): cells.append("not read (the card had left the game%s), %s" % ((" for " + m["away"][:60]) if m.get("away") else "", "the player and the daemon through it" if ok else "**the player or the daemon failed**")); continue
            cells.append("%s (%d colours), %s" % ("drawn" if m.get("colours", 0) >= 8 else "NOT drawn", m.get("colours", 0), "the player and the daemon through it" if ok else "**the player or the daemon failed**"))
            for k in t.get("kept", []):
                if k.endswith("-play.jpg") and os.path.exists(os.path.join(ROOT, t["_round"], k)): frames.append("`%s`" % os.path.join(t["_round"], k))
        rows.append("| %s | %d | %s | %s |" % (id_, v, " | ".join(cells), "<br>".join(frames) or "none kept"))
    return rows


def script_rows(tests, hist, prefix, titles):
    """The scripts named prefix*, each beside the manifest title its page plays (the id in the script's page line)."""
    rows = []; named = set(); ids = sorted({i for _, i in tests if i.startswith(prefix)})
    for sid in ids:
        p = os.path.join(SUITE, sid + ".test"); page = ""
        for l in open(p) if os.path.exists(p) else []:
            if l.startswith("page:"): page = l
        of = [t for t in sorted(titles, key=len, reverse=True) if "/" + t in page]
        title = of[0] if of else ""; named.add(title); cells = []; ev = []
        for sh in SHELLS:
            t = tests.get((sh, sid))
            if not t: cells.append("not run"); continue
            rate = [float(m.group(1)) for l in t["checks"] for m in [re.search(r"flash-rate:.*changes \d+ \(([\d.]+)/s\)", l)] if m]
            cells.append("**%s**%s" % (t["verdict"], (" %.1f" % min(rate)) if rate else ""))
            if t["verdict"] in ("fail", "known"): ev.append("%s: %s%s" % (sh, ("known %s: " % known_of(sid)) if t["verdict"] == "known" else "", fails(t)))
            n = runs_note(hist, sh, sid)
            if n: ev.append(n)
        item = next((tests[(sh, sid)]["item"] for sh in SHELLS if (sh, sid) in tests), "")
        rows.append("| %s | %s | %s | %s | %s |" % (sid, title or "-", " | ".join(cells), re.sub(r"\s+", " ", item)[:150].replace("|", "/"), "<br>".join(ev).replace("|", "/")))
    return rows, named


def build(dirs):
    dirs = [os.path.abspath(d) for d in dirs]; tests, hist, mins, dates = read_rounds(dirs)
    T = {t["id"]: t for t in json.load(open(os.path.join(ROOT, "tools", "host", "flash-corpus.json")))["titles"]}
    apps = {i for i, t in T.items() if t.get("class") == "app"}; vids = {i for i, t in T.items() if t.get("class") == "video"}
    c = control_rows(tests, mins, dirs); g = game_rows(tests, hist, mins); a, an = script_rows(tests, hist, "flash-app-", apps); v, vn = script_rows(tests, hist, "flash-video-", vids)
    moved = sorted("%s %s" % k for k, h in hist.items() if len({x for _, x in h}) > 1)
    count = {}
    for (sh, i), t in tests.items():
        if i.startswith(("flash-title-", "flash-app-", "flash-video-")): count[(sh, t["verdict"])] = count.get((sh, t["verdict"]), 0) + 1
    L = ["# The Flash corpus, title by title", "",
         "Generated by `tools/host/flash-table.py` from " + "; ".join("`%s` (%s)" % d for d in dates) + ". Not edited by hand:",
         "`python3 -I -B tools/host/flash-table.py --check` fails when it is not what those rounds give.", "",
         "A cell is the title's verdict in that shell and its content rate, the pictures a second that differ from the one",
         "before (with the p90 of the time between shown frames, in ms). A game played with keys has two minutes: on the system",
         "keyboard (`kbd`: it must react; its rate is shown, the keyboard drawn over the card costs the player's core) and on",
         "the emulated hardware keyboard (`hw`: its rate is the one judged). The rules are `tools/device/finger/flash/corpus.py`'s",
         "(cavekit-flash.md R3, R6, R13). **limit**: what the title cannot do in the device's own Flash 10.3, with the evidence;",
         "**known**: an open defect, named; **fail**: neither.", "",
         "| shell | pass | limit | known | fail |", "|---|---|---|---|---|"]
    L += ["| %s | %d | %d | %d | %d |" % (sh, count.get((sh, "pass"), 0), count.get((sh, "limit"), 0), count.get((sh, "known"), 0), count.get((sh, "fail"), 0)) for sh in SHELLS]
    L += ["", "A verdict is the round's own, as its report holds it, and a limit's evidence the text the round recorded with it.",
          "A script run in more than one of the rounds is counted and shown by its last run" + (("; %d of them changed verdict between runs, named in their rows." % len(moved)) if moved else "; none changed verdict between runs.")]
    L += ["", "## Games (%d)" % len(g), "", "The window rates are the lowest and the highest five-second window of the title's judged minutes in the three shells.", "",
          "| title | kind | authored /s | Enyo | Mochi | Mojo | window rates /s | evidence |", "|---|---|---|---|---|---|---|---|"] + g
    L += ["", "## The controls: titles newer than the player (%d)" % len(c), "",
          "The device's player is Flash 10.3, SWF 12 at most by Adobe's table. What it makes of a later SWF, by the minute's",
          "own check of the movie's rectangle at its end; the verdict and the rate are in the table above.", "",
          "| title | SWF | Enyo | Mochi | Mojo | frames |", "|---|---|---|---|---|---|"] + c
    L += ["", "## Apps (%d scripts)" % len(a), "", "| script | title | Enyo | Mochi | Mojo | what the script holds it to | evidence |", "|---|---|---|---|---|---|---|"] + a
    L += ["", "## Videos (%d scripts)" % len(v), "", "The rate beside a verdict is the lowest content rate the script read while the clip played.", "",
          "| script | title | Enyo | Mochi | Mojo | what the script holds it to | evidence |", "|---|---|---|---|---|---|---|"] + v
    missing = sorted((apps | vids) - an - vn)
    L += ["", "## Titles of the manifest no script of these rounds names", "", (", ".join("`%s`" % m for m in missing) if missing else "None.")]
    return "\n".join(L) + "\n"


def main():
    ap = argparse.ArgumentParser(); ap.add_argument("round", nargs="?"); ap.add_argument("--also", action="append", default=[]); ap.add_argument("--out", default=os.path.join(ROOT, "docs", "FLASH-TITLES.md")); ap.add_argument("--check", action="store_true")
    o = ap.parse_args(); dirs = ([o.round] if o.round else []) + o.also
    if not dirs:
        # no round named: the rounds the stored table says it was read from, in its order
        head = next((l for l in open(o.out) if l.startswith("Generated by")), "") if os.path.exists(o.out) else ""
        dirs = [os.path.join(ROOT, d) for d in re.findall(r"`(docs/rounds/[^`]+)` \(", head)]
        if not dirs: sys.exit("no round named, and %s names none" % os.path.relpath(o.out, ROOT))
    text = build(dirs)
    if o.check:
        same = os.path.exists(o.out) and open(o.out).read() == text
        print("%s: %s" % (os.path.relpath(o.out, ROOT), "as the rounds give it" if same else "NOT what the rounds give (run without --check)")); return 0 if same else 1
    open(o.out, "w").write(text); print("written: %s (%d lines)" % (os.path.relpath(o.out, ROOT), text.count("\n")))
    return 0


if __name__ == "__main__":
    sys.exit(main())
