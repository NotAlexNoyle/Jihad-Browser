#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# The README's "Status" section, counted from the records: each kit's acceptance criteria
# (context/kits/cavekit-*.md, "- [x]" met, "- [ ]" open, "- [~]" partial, counted as open) grouped into the browser's areas, the
# emulated finger's tests (docs/FINGER-TESTS.md, generated from the suite and its last report).
#
#   tools/readme-progress.py          rewrite the section between the README's progress markers
#   tools/readme-progress.py --check  exit 1 when the README's section is not what the records say
#   tools/readme-progress.py --print  print the section only
#
# Nothing in the section is typed by hand: change a kit (a criterion met) or the finger-test list
# and run this again.
import datetime
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
README = os.path.join(ROOT, "README.md")
START, END = "<!-- progress:start -->", "<!-- progress:end -->"

# (the area as a reader knows it, its kits, what it covers)
AREAS = [
    ("Engine and page drawing", ["engine-embedding", "offscreen-rendering", "ipc-contract", "gre-widgets",
                                 "navigation-events"], "Goanna inside the webOS card, frames to the card, the card's messages"),
    ("Drawing on the GPU", ["gpu-rendering"], "the Adreno 220 composes the page; WebGL; pan and zoom speed"),
    ("The modern web", ["modern-web"], "today's sites: TLS, missing features filled in, video"),
    ("YouTube on the TouchPad's decoder", ["youtube-acceleration"],
     "H.264 video through the TouchPad's own hardware decoder; YouTube at 480p without dropped frames"),
    ("Speed and memory", ["lowpower-uxp", "device-headroom"],
     "the engine tuned for the TouchPad (the optimization work, PGO included); no page can starve the device"),
    ("The three interfaces", ["ui-shell", "mochi-ui", "mojo-ui", "chrome-look", "find-on-page", "image-menu", "email-phone-links", "mojo-toolbar-icons"], "Enyo, Mochi and Mojo"),
    ("Touch and keyboard", ["input-bridging"], "taps, gestures, the on-screen keyboard"),
    ("Settings and services", ["preferences-ui", "browser-services"], "the settings panes, downloads, history, printing"),
    ("Add-ons and Personas", ["addons-extensions", "addons-site", "persona-formats", "personas-ui"],
     "XPI add-ons, plugins, Personas, the add-on site"),
    ("Flash, finished", ["flash"], "the device's own Flash Player proven on real games, apps and videos in every shell"),
    ("Eaglercraft", ["eaglercraft"], "Minecraft's web port: loads, plays by touch, keeps a world, joins a server"),
    ("Privacy and security", ["content-blocking", "proxies-certs", "certificate-trust", "site-data", "login-autofill"],
     "the ad and tracker blocker, proxies, certificates, saved logins and site data"),
    ("Building and updating", ["desktop-build", "device-build", "engine-update", "licensing-branding", "engine-release-2026-10",
                               "webos-sdk-update", "atlas-references"],
     "one repository builds every package; engine updates; the SDK; licences"),
    ("Testing on the device", ["finger-emulation", "finger-testing"],
     "an emulated finger and screen checks that test the browser on the TouchPad unattended"),
    ("Tabs", ["tabbed-browsing"], "groundwork only, held by the owner's decision"),
]
# The order the work goes in (the owner, 2026-12-07: "the last 3 items should be eaglercraft, optimization (including
# pgo), then tabs. everything else should be ordered in terms of what makes the most chronological sense"; docs/PICKUP.md):
# the open rows oldest first (Flash, the engine, YouTube's decoder, the GPU, the modern web, the interfaces, the rest),
# then Eaglercraft, then the optimization work (speed and memory), then tabs (held). An area's ETA is reached in this
# order, at the project's own pace.
ORDER = ["Flash, finished", "Engine and page drawing", "YouTube on the TouchPad's decoder", "Drawing on the GPU",
         "The modern web", "The three interfaces", "Privacy and security", "Settings and services", "Add-ons and Personas",
         "Building and updating", "Touch and keyboard", "Eaglercraft", "Speed and memory"]
GPU_KITS = {"gpu-rendering"}
HELD_KITS = {"tabbed-browsing"}
BAR = 20
PACE_DAYS = 14   # the window an area's pace is read over (2026-12-07, the owner: "add etas")


# an open criterion that waits on the owner's decision, or one that waits on tabs: the rest is work still to build
# (2026-11-16: no test is a person's, cavekit-finger-testing.md R7; the kits carry no such criterion now and this count reads 0)
# (2026-11-07: a bare "finger" no longer counts; the finger-testing and Flash kits mean the emulated one that runs unattended)
OWNER = re.compile(r"\[human|human-only|\[OWNER\]|DEFERRED by the owner|\[decision\]|judged by eye|owner'?s|a person's finger|real finger|"
                   r"BLOCKED-EXTERNAL|a person at the device", re.I)
TABS = re.compile(r"waits on tabbed|tabbed-browsing\.md R", re.I)


def count_kit(name):
    """(met, open, open for a person, open waiting on tabs)"""
    path = os.path.join(ROOT, "context", "kits", "cavekit-%s.md" % name)
    text = open(path, encoding="utf-8").read()
    opens = re.findall(r"^- \[[ ~]\](.*)$", text, re.M)   # a partial one is not met (2026-11-07: they were left out of both counts)
    owner = sum(1 for o in opens if OWNER.search(o))
    tabs = sum(1 for o in opens if not OWNER.search(o) and TABS.search(o))
    return (len(re.findall(r"^- \[x\]", text, re.M)), len(opens), owner, tabs)


def git(*args):
    return subprocess.run(["git", "-C", ROOT] + list(args), capture_output=True, text=True).stdout.strip()


def met_at(rev, name):
    """the kit's met criteria at a past revision (0 when the kit did not exist then)"""
    if not rev:
        return 0
    text = git("show", "%s:context/kits/cavekit-%s.md" % (rev, name))
    return len(re.findall(r"^- \[x\]", text, re.M))


def pace_base():
    """(the day the estimate is made from, the revision PACE_DAYS before it): the last commit that touched a kit, not
    the clock, so the section is the same for the same records (--check stays true from one day to the next)"""
    t = git("log", "-1", "--format=%ct", "--", "context/kits")
    if not t:
        return None, None
    base = int(t)
    rev = git("rev-list", "-1", "--before=%d" % (base - PACE_DAYS * 86400), "HEAD")
    return base, rev


def day_after(base, days):
    when = datetime.datetime.fromtimestamp(base, datetime.timezone.utc).date() + datetime.timedelta(days=round(days + 0.5))
    return "%s %d" % (when.strftime("%b"), when.day) + ("" if when.year == 2026 else ", %d" % when.year)


def count_finger():
    text = open(os.path.join(ROOT, "docs", "FINGER-TESTS.md"), encoding="utf-8").read()
    return (len(re.findall(r"^- \[x\]", text, re.M)), len(re.findall(r"^- \[ \]", text, re.M)))


def bar(met, total):
    if total <= 0:
        return "`" + "░" * BAR + "`"
    full = BAR * met // total   # a full bar only when every one is met
    return "`" + "█" * full + "░" * (BAR - full) + "`"


def pct(met, total):
    return "%d %%" % (100 * met // total) if total else "—"


def unassigned():
    """kits no area counts: the section would silently leave their criteria out (it did, 2026-11-07: nine kits)"""
    named = {k for _, kits, _ in AREAS for k in kits}
    have = {f[len("cavekit-"):-3] for f in os.listdir(os.path.join(ROOT, "context", "kits"))
            if f.startswith("cavekit-") and f.endswith(".md") and f != "cavekit-overview.md"}
    # Global Jihad is a later project of its own (it begins when the browser is finished): not this README's count
    return sorted(have - named - {"global-jihad"})


def section():
    missing = unassigned()
    if missing:
        raise SystemExit("readme-progress: kits in no area: " + ", ".join(missing))
    rows, everything = [], [0, 0]
    complete, owner_only, working = [], [], []
    base, then_rev = pace_base()
    all_work, all_then = 0, 0
    for label, kits, what in AREAS:
        c = [count_kit(k) for k in kits]
        met, open_ = sum(x[0] for x in c), sum(x[1] for x in c)
        owner, tabs = sum(x[2] for x in c), sum(x[3] for x in c)
        work = open_ - owner - tabs
        total = met + open_
        held = bool(set(kits) & HELD_KITS)
        then = sum(met_at(then_rev, k) for k in kits)
        rows.append([label, met, total, what, work, owner, tabs, held, then])
        if held:
            continue
        if label != "Testing on the device":
            all_work += work
            all_then += then
        everything[0] += met
        everything[1] += total
        if open_ == 0:
            complete.append(label)
        elif work == 0:
            owner_only.append(label)
        else:
            working.append((label, met, total, work))
    f_met, f_open = count_finger()
    f_total = f_met + f_open
    held = [r for r in rows if r[7]][0]
    readers = [r for r in rows if not r[7] and r[0] != "Testing on the device"]
    # the project's pace: the met criteria the readers' areas gained in PACE_DAYS, per day; each area's ETA is the day its
    # open criteria are done when the areas are worked in ORDER at that pace (an area done before reads "done")
    gained = sum(r[1] for r in readers) - all_then
    rate = gained / PACE_DAYS if base is not None and gained > 0 else 0
    missing_order = [r[0] for r in readers if r[0] not in ORDER]
    if missing_order:
        raise SystemExit("readme-progress: areas not in ORDER: " + ", ".join(missing_order))
    done_by, eta_of = 0, {}
    for label in ORDER:
        r = [x for x in readers if x[0] == label][0]
        if r[4] <= 0:
            eta_of[label] = "done"
            continue
        done_by += r[4]
        eta_of[label] = day_after(base, done_by / rate) if rate else "no pace yet"
    for r in rows:
        r.append("held" if r[7] else eta_of.get(r[0], ""))
    all_eta = day_after(base, done_by / rate) if rate and done_by else ("done" if not done_by else "no pace yet")

    def left(work, owner, tabs, held_area):
        if held_area:
            return "held"
        parts = []
        if work:
            parts.append("%d to do" % work)
        if owner:
            parts.append("%d for a person" % owner)
        if tabs:
            parts.append("%d with tabs" % tabs)
        return ", ".join(parts) if parts else "done"

    out = []
    out.append("## Status")
    out.append("")
    out.append("**%s %s done** (everything but tabs, which are on hold); at the last %d days' pace, finished about **%s**."
               % (bar(*everything), pct(*everything), PACE_DAYS, all_eta))
    out.append("")
    out.append("| Area | Progress | ETA | What it covers |")
    out.append("|---|---|---|---|")
    for label, met, total, what, work, owner, tabs, held_area, then, when in rows:
        # the README is for readers of the browser: the test rig's own row and the counts stay in the kits
        if label == "Testing on the device":
            continue
        out.append("| %s | %s %s | %s | %s |" % (label, bar(met, total), "held" if held_area else pct(met, total), when, what))
    out.append("")
    out.append("<sub>Generated by `tools/readme-progress.py`; don't edit it by hand. The ETAs: the areas worked one after another in "
               "the owner's order (the open work oldest first, then Eaglercraft, then the optimization work, then tabs) at the pace the kits gained met criteria in the %d days before their last change (%.1f a day, %d "
               "left); a guess from the records, not a promise. The optimization work that follows Eaglercraft (the PGO retrain, "
               "the scoreboard against the stock browser, pan speed, lighter YouTube pages; the build site's deferred rows) is "
               "not yet written as open criteria, so its dates are not in this table.</sub>" % (PACE_DAYS, rate, done_by))
    return "\n".join(out)


def main(argv):
    text = open(README, encoding="utf-8").read()
    body = section()
    if "--print" in argv:
        print(body)
        return 0
    if START not in text or END not in text:
        print("readme-progress: the README has no %s ... %s markers" % (START, END), file=sys.stderr)
        return 2
    i, j = text.index(START) + len(START), text.index(END)
    new = text[:i] + "\n" + body + "\n" + text[j:]
    if "--check" in argv:
        if new != text:
            print("readme-progress: the README's progress section is out of date (run tools/readme-progress.py)")
            return 1
        print("readme-progress: up to date")
        return 0
    if new != text:
        open(README, "w", encoding="utf-8").write(new)
        print("readme-progress: README updated")
    else:
        print("readme-progress: already up to date")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
