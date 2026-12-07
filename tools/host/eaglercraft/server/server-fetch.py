#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# server-fetch.py -- cavekit-eaglercraft.md R5 (T-669): each file of server.json fetched into the host cache
# (<root>/dl/<id>/), its size and SHA-256 checked against server.json (the upstream's published digest; an entry without
# one fails, nothing is trusted on first use and server.json is never written), Mojang's sha1 too, then placed in the
# server's directory (<root>/run/<dest>) and checked again there.
# Paper's paperclip then patches Mojang's jar into cache/patched_1.12.2.jar with -Dpaperclip.patchonly=true, which exits
# before the server's main (no Minecraft code runs, no EULA is read), and the patched jar is checked against paperclip's
# own hash. --check fetches nothing and fails on anything missing or different. Run with python3 -I.
#   server-fetch.py [--root DIR] [--java PATH] [--check]
# <root> defaults to $JIHAD_EAGLER_CACHE/server, else ~/.cache/jihad-eaglercraft/server (beside the clients' cache).
import argparse, hashlib, json, os, re, shutil, subprocess, sys, urllib.request

HERE = os.path.dirname(os.path.abspath(__file__))
MANIFEST = os.path.join(HERE, "server.json")


def digest(path, algo):
    h = hashlib.new(algo)
    with open(path, "rb") as f:
        for b in iter(lambda: f.read(1 << 20), b""): h.update(b)
    return h.hexdigest()


def inside(root, rel):
    t = os.path.realpath(os.path.join(root, rel))
    if not t.startswith(os.path.realpath(root) + os.sep): raise SystemExit("unsafe dest in server.json: %s" % rel)
    return t


def main():
    cache = os.environ.get("JIHAD_EAGLER_CACHE") or os.path.join(os.path.expanduser("~"), ".cache", "jihad-eaglercraft")
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=os.path.join(cache, "server"))
    ap.add_argument("--java", default="")
    ap.add_argument("--check", action="store_true")
    o = ap.parse_args()
    m = json.load(open(MANIFEST))
    java = o.java or os.path.join(os.path.expanduser("~"), ".sdkman", "candidates", "java", m["java"], "bin", "java")
    # Every digest is pinned in server.json before anything is fetched: a missing or malformed one is an error.
    pins = [(c["id"], c.get("sha256", "")) for c in m["files"]] + [("patched", m["patched"].get("sha256", ""))]
    unpinned = [i for i, h in pins if not re.fullmatch(r"[0-9a-f]{64}", h or "")]
    if unpinned: raise SystemExit("FAIL server.json: no SHA-256 pinned for %s; add the upstream's digest" % ", ".join(unpinned))
    run = os.path.join(o.root, "run"); os.makedirs(run, exist_ok=True)
    bad = 0
    for c in m["files"]:
        d = os.path.join(o.root, "dl", c["id"]); os.makedirs(d, exist_ok=True)
        z = os.path.join(d, os.path.basename(c["url"]))
        if not os.path.exists(z) or os.path.getsize(z) != c["size"]:
            if o.check: print("FAIL %s: not fetched (%s)" % (c["id"], z)); bad += 1; continue
            req = urllib.request.Request(c["url"], headers={"User-Agent": "jihad-eaglercraft-fetch"})
            with urllib.request.urlopen(req, timeout=300) as r, open(z + ".part", "wb") as f:
                shutil.copyfileobj(r, f, 1 << 16)
            os.replace(z + ".part", z)
        size = os.path.getsize(z); h = digest(z, "sha256")
        if size != c["size"]: print("FAIL %s: %d bytes, %d wanted" % (c["id"], size, c["size"])); bad += 1; continue
        if c["sha256"] != h: print("FAIL %s: sha256 %s, %s recorded" % (c["id"], h, c["sha256"])); bad += 1; continue
        if c.get("sha1") and digest(z, "sha1") != c["sha1"]: print("FAIL %s: sha1 differs from %s" % (c["id"], c["sha1"])); bad += 1; continue
        t = inside(run, c["dest"]); os.makedirs(os.path.dirname(t), exist_ok=True)
        if not os.path.exists(t) or digest(t, "sha256") != h:
            if o.check: print("FAIL %s: not placed at %s" % (c["id"], t)); bad += 1; continue
            shutil.copyfile(z, t + ".part"); os.replace(t + ".part", t)
            if digest(t, "sha256") != h: print("FAIL %s: placed copy differs" % c["id"]); bad += 1; continue
        print("%-14s %-56s %9d bytes  sha256 %s..  -> %s" % (c["id"], c["release"], size, h[:12], c["dest"]))
    p = m["patched"]; pt = inside(run, p["dest"])
    if not bad and (not os.path.exists(pt) or digest(pt, "sha256") != p["sha256"]):
        if o.check: print("FAIL patched: %s missing or different (run server-fetch.py)" % pt); bad += 1
        else:
            src = inside(run, next(c["dest"] for c in m["files"] if c["id"] == p["from"]))
            if not os.access(java, os.X_OK): raise SystemExit("no java at %s (sdkman %s, or --java)" % (java, m["java"]))
            # -Dpaperclip.patchonly=true: paperclip checks cache/mojang_1.12.2.jar against its originalHash, patches, and
            # calls System.exit(0) before it looks up the server's main class.
            r = subprocess.run([java, "-Dpaperclip.patchonly=true", "-jar", src], cwd=run, stdin=subprocess.DEVNULL,
                               stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=600)
            for line in r.stdout.splitlines(): print("  paperclip: " + line)
            if r.returncode != 0: print("FAIL patched: paperclip exited %d" % r.returncode); bad += 1
    if not bad:
        h = digest(pt, "sha256") if os.path.exists(pt) else "missing"
        if h != p["sha256"]: print("FAIL patched: sha256 %s, paperclip's %s" % (h, p["sha256"])); bad += 1
        else: print("%-14s %-56s %9d bytes  sha256 %s..  -> %s" % ("patched", "Paper 1.12.2 patched by paperclip", os.path.getsize(pt), h[:12], p["dest"]))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
