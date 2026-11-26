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
    """{(shell, script id): test} and {label: {game: minute}}, a later round replacing an earlier one's same run."""
    tests, minutes, dates = {}, {}, []
    for d in dirs:
        r = json.load(open(os.path.join(d, "finger-report.json"))); dates.append((os.path.relpath(d, ROOT), r.get("first_date") or r["date"]))
        for t in r["tests"]: tests[(t["shell"], t["id"])] = t
        c = os.path.join(d, "corpus")
        for f in sorted(os.listdir(c)) if os.path.isdir(c) else []:
            if f.endswith(".json"): minutes.setdefault(f[:-5], {}).update(json.load(open(os.path.join(c, f))))
    return tests, minutes, dates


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


def game_rows(tests, minutes):
    rows = []
    for id_ in sorted(k for k in GR.G if k != "_"):
        t = GR.M[id_]; keys = GR.uses_keys(id_); cells = []; ev = []; wins = []
        for sh in SHELLS:
            a, b = tests.get((sh, "flash-title-" + id_)), tests.get((sh, "flash-title-%s-hw" % id_)) if keys else None
            m, mh = minutes.get(sh, {}).get(id_), minutes.get(sh + "-hw", {}).get(id_)
            if not a: cells.append("not run"); continue
            vs = [x["verdict"] for x in (a, b) if x]; v = min(vs, key=WORST.index)
            if keys: cells.append("**%s** %s kbd, %s hw" % (v, ("%.1f" % m["content"]) if m else "-", ("%.1f (p90 %d)" % (mh["content"], mh["p90"])) if mh else "-"))
            else: cells.append("**%s** %s" % (v, ("%.1f (p90 %d)" % (m["content"], m["p90"])) if m else "-"))
            for x in (a, b):
                if x and x["verdict"] in ("fail", "known"): ev.append("%s%s: %s%s" % (sh, " hw" if x is b else "", ("known %s: " % known_of(x["id"])) if x["verdict"] == "known" else "", fails(x)))
            wins += [w for r in (mh if keys else m,) if r for w in r.get("rates", [])]
        lim = GR.G.get(id_, {}).get("limit")
        if lim and any("**limit**" in c for c in cells): ev.insert(0, "limit: " + str(lim))
        # the same evidence in two shells is said once
        seen = {}
        for e in ev:
            sh, _, what = e.partition(": ") if not e.startswith("limit: ") else ("", "", e)
            seen.setdefault(what, []).append(sh)
        ev = [("%s: %s" % (", ".join(s), w)) if s[0] else w for w, s in seen.items()]
        rows.append("| %s | %s | %g | %s | %s | %s |" % (id_, t.get("kind", ""), float(t.get("fps") or 0), " | ".join(cells), ("%.1f to %.1f" % (min(wins), max(wins))) if wins else "-", "<br>".join(ev).replace("|", "/")))
    return rows


def control_rows(tests, minutes, dirs):
    """R12's controls: the titles of a SWF version newer than the player's (12), drawn or not by the minute's own check
    (the colours in the movie's rectangle at its end, 8 or more), the player and the daemon through it, a frame kept."""
    rows = []
    for id_ in sorted(k for k in GR.G if k != "_"):
        try: v = int(GR.M[id_].get("swf_version") or 0)
        except ValueError: v = 0
        if v <= 12: continue
        cells = []; frames = []
        for sh in SHELLS:
            m = minutes.get(sh, {}).get(id_); t = tests.get((sh, "flash-title-" + id_))
            if not m: cells.append("not run"); continue
            ok = m.get("same_player") and not m.get("faults") and not m.get("orphan")
            cells.append("%s (%d colours), %s" % ("drawn" if m.get("colours", 0) >= 8 else "NOT drawn", m.get("colours", 0), "the player and the daemon through it" if ok else "**the player or the daemon failed**"))
            for k in (t or {}).get("kept", []):
                if k.endswith("-play.jpg"):
                    d = next((d for d in reversed(dirs) if os.path.exists(os.path.join(d, k))), None)
                    if d: frames.append("`%s`" % os.path.relpath(os.path.join(d, k), ROOT))
        rows.append("| %s | %d | %s | %s |" % (id_, v, " | ".join(cells), "<br>".join(frames) or "none kept"))
    return rows


def script_rows(tests, prefix, titles):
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
        item = next((tests[(sh, sid)]["item"] for sh in SHELLS if (sh, sid) in tests), "")
        rows.append("| %s | %s | %s | %s | %s |" % (sid, title or "-", " | ".join(cells), re.sub(r"\s+", " ", item)[:150].replace("|", "/"), "<br>".join(ev).replace("|", "/")))
    return rows, named


def build(dirs):
    dirs = [os.path.abspath(d) for d in dirs]; tests, minutes, dates = read_rounds(dirs)
    T = {t["id"]: t for t in json.load(open(os.path.join(ROOT, "tools", "host", "flash-corpus.json")))["titles"]}
    apps = {i for i, t in T.items() if t.get("class") == "app"}; vids = {i for i, t in T.items() if t.get("class") == "video"}
    c = control_rows(tests, minutes, dirs); g = game_rows(tests, minutes); a, an = script_rows(tests, "flash-app-", apps); v, vn = script_rows(tests, "flash-video-", vids)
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
