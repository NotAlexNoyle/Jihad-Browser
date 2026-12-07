#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0 (the shapes are the project's own; no Palm picture is copied).
#
# make.py -- home, the library's bookmark, share and find for Mojo's bottom bar, drawn in the webOS embossed grey of
# the framework's back, forward and new card (cavekit-mojo-toolbar-icons.md R1, T-722): the framework's icon canvas
# (32x64, two frames: normal, then pressed), its grey gradient and bevel, its outline and drop shadow, its pressed white
# with a glow. The glyphs are simple vector shapes (below); the look is a model MEASURED from the framework's three and
# kept in model.json, so the four can be drawn again without the SDK.
#
#   make.py --fit SDK_IMAGES        measure the framework's back, forward and new (the SDK's copy, for reference only:
#                                   it is never shipped) and write model.json beside this file
#   make.py [--out DIR]             draw the four from model.json into DIR (default app-mojo/images)
#   make.py --sheet PNG [--sdk SDK_IMAGES]   the contact sheet: the seven on the framework's circle, normal and pressed
#
# The model, as measured (2026-12-07, Mojo 506's images; t runs 0 at the glyph's top row to 1 at its bottom, so the
# light is spread over each glyph's own height as the framework's is: back and new card, 17 and 24 rows tall, have the
# same alpha at the same t, not at the same row):
#   body       near white (value V(t), 238 at the top rising to 253 two thirds down) whose ALPHA falls from about 235 at
#              the top to 160 at the bottom (A(t)): over the dark circle that is the grey gradient
#   bevel      the top edge row a highlight (value and alpha near 250), the row under it darker (value about -10), the
#              bottom edge row lifted (alpha about +20), the side edge columns a little more opaque and darker
#   outline    a 1 px ring round the body, alpha 97 (57 where it touches the body only at a corner), dark grey going from
#              60 at the ring's top to 0 at its bottom
#   shadow     black under the ring, the body's shape moved down and blurred
#   pressed    the body pure white and opaque, a white glow round it (the body's shape blurred)
import json, os, sys
import numpy as np
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
sys.path.insert(0, HERE)
import iconlib as IL

MODEL = os.path.join(HERE, "model.json")
SS = 8                       # supersampling per pixel for the shapes' coverage
N = 32


# --- the shapes (32x32 frame coordinates, pixel corners at integers) -------------------------------------------------
def shape(name):
    im = Image.new("L", (N * SS, N * SS), 0)
    d = ImageDraw.Draw(im)
    s = lambda pts: [(x * SS, y * SS) for x, y in pts]
    def circle(cx, cy, r, fill=255):
        d.ellipse([(cx - r) * SS, (cy - r) * SS, (cx + r) * SS, (cy + r) * SS], fill=fill)
    def bar(x0, y0, x1, y1, w):
        # a straight stroke of width w with round ends
        v = np.array([x1 - x0, y1 - y0], float); v /= np.hypot(*v); n = np.array([-v[1], v[0]]) * w / 2
        d.polygon(s([(x0 + n[0], y0 + n[1]), (x1 + n[0], y1 + n[1]), (x1 - n[0], y1 - n[1]), (x0 - n[0], y0 - n[1])]), fill=255)
        circle(x0, y0, w / 2); circle(x1, y1, w / 2)
    if name == "home":
        # a house: the roof's triangle over the walls, a door cut in them
        d.polygon(s([(16, 3.5), (3.5, 15.5), (28.5, 15.5)]), fill=255)
        d.rectangle(s([(7.5, 14), (24.5, 26)]), fill=255)
        d.rectangle(s([(13.5, 18.5), (18.5, 26)]), fill=0)
    elif name == "bookmark":
        # a ribbon bookmark, the notch at its foot (21 x 23: the framework's three are 21 to 24 wide), its edges on
        # whole pixels as the framework's are: a half-covered row or column is a grey fringe that reads as shade
        d.polygon(s([(5, 4), (26, 4), (26, 27), (15.5, 22), (5, 27)]), fill=255)
    elif name == "share":
        # three nodes, the left one joined to the two on the right (strokes as heavy as the framework's allow the
        # light to read the same over a white page as over a dark one)
        bar(8.5, 16, 22.5, 9, 4); bar(8.5, 16, 22.5, 23, 4)
        circle(8.5, 16, 5); circle(22.5, 9, 5); circle(22.5, 23, 5)
    elif name == "find":
        # a magnifying glass: the lens's ring, the handle to the lower right; a heavy ring and a small lens, since the
        # lens shows the circle's dark outline and shadow inside it, which over a white page read as the glyph's shade
        circle(12.5, 12.5, 8.8); circle(12.5, 12.5, 4, fill=0)
        bar(18.7, 18.7, 24.7, 24.7, 5.5)
    else:
        raise SystemExit("make.py: no shape " + name)
    a = np.asarray(im, dtype=np.float64) / 255.0
    return a.reshape(N, SS, N, SS).mean(axis=(1, 3))


# --- neighbourhoods ---------------------------------------------------------------------------------------------------
def shifted(m, dy, dx):
    out = np.zeros_like(m)
    ys = slice(max(0, dy), N + min(0, dy)); yd = slice(max(0, -dy), N + min(0, -dy))
    xs = slice(max(0, dx), N + min(0, dx)); xd = slice(max(0, -dx), N + min(0, -dx))
    out[ys, xs] = m[yd, xd]
    return out


def nb(m, dy, dx):
    # m's value at the neighbour (y+dy, x+dx) of each pixel (outside the frame: False)
    return shifted(m, -dy, -dx)


def classes(B):
    up, dn, lf, rt = nb(B, -1, 0), nb(B, 1, 0), nb(B, 0, -1), nb(B, 0, 1)
    up2 = nb(B, -2, 0)
    top = B & ~up
    second = B & up & ~up2
    bottom = B & ~dn & up
    side = B & up & dn & (~lf | ~rt)
    inner = B & up & dn & lf & rt & up2
    return top, second, bottom, side, inner


def dilate(B):
    out = B.copy()
    for dy in (-1, 0, 1):
        for dx in (-1, 0, 1):
            out |= nb(B, dy, dx)
    return out


def ring4(B):
    return (nb(B, -1, 0) | nb(B, 1, 0) | nb(B, 0, -1) | nb(B, 0, 1)) & ~B


def gauss(m, sigma):
    r = int(np.ceil(sigma * 3))
    k = np.exp(-(np.arange(-r, r + 1) ** 2) / (2 * sigma * sigma)); k /= k.sum()
    p = np.pad(m.astype(np.float64), r)
    p = np.apply_along_axis(lambda v: np.convolve(v, k, mode="same"), 0, p)
    p = np.apply_along_axis(lambda v: np.convolve(v, k, mode="same"), 1, p)
    return p[r:-r, r:-r]


def tmap(B):
    ys = np.nonzero(B.any(axis=1))[0]
    top, bot = ys.min(), ys.max()
    t = (np.arange(N)[:, None] - top) / float(max(1, bot - top)) * np.ones((1, N))
    return np.clip(t, 0, 1), top, bot


# --- the fit (the framework's three, measured) ---------------------------------------------------------------------
def fit(sdk):
    frames = [np.asarray(Image.open(os.path.join(sdk, "menu-icon-%s.png" % n)).convert("RGBA"), dtype=np.float64)
              for n in ("back", "forward", "new")]
    ti, ai, vi = [], [], []
    deltas = {k: ([], []) for k in ("top", "second", "bottom", "side")}
    ot, ov, o4, od = [], [], [], []
    for sp in frames:
        f = sp[:N]; v, a = f[..., 0], f[..., 3]
        B = (v > 200) & (a > 150)
        t, top, bot = tmap(B)
        cl = dict(zip(("top", "second", "bottom", "side", "inner"), classes(B)))
        flat = nb(B, 0, -1) & nb(B, 0, 1)
        ti += list(t[cl["inner"]]); ai += list(a[cl["inner"]]); vi += list(v[cl["inner"]])
        for k in deltas:
            m = cl[k] & (flat if k != "side" else True)
            deltas[k][0].append(np.c_[t[m], a[m], v[m]])
        R = dilate(B) & ~B
        r4 = ring4(B)
        to = np.clip((np.arange(N)[:, None] - (top - 1)) / float(bot - top + 2) * np.ones((1, N)), 0, 1)
        pure = R & (np.abs(a - 97) <= 2)    # the ring's own pixels, not those the body's edge blends into
        ot += list(to[pure]); ov += list(v[pure])
        o4 += list(a[r4]); od += list(a[R & ~r4])
    pa = np.polyfit(ti, ai, 2); pv = np.polyfit(ti, vi, 2)
    model = {"alpha": list(pa), "value": list(pv)}
    for k, (rows, _) in deltas.items():
        x = np.vstack(rows)
        model[k] = {"da": float(np.mean(x[:, 1] - np.polyval(pa, x[:, 0]))), "dv": float(np.mean(x[:, 2] - np.polyval(pv, x[:, 0])))}
    model["outline"] = {"value": list(np.polyfit(ot, ov, 1)), "alpha4": float(np.median(o4)), "alphad": float(np.median(od))}
    # the shadow: black, the body grown by 1 px, moved down DY, blurred SIGMA, times K; read outside the ring only
    best = None
    for dy in (1, 2, 3):
        for sg in (0.6, 0.8, 1.0, 1.2, 1.4):
            num = den = 0.0
            for sp in frames:
                f = sp[:N]; v, a = f[..., 0], f[..., 3]
                B = (v > 200) & (a > 150); D = dilate(B)
                g = gauss(shifted(D, dy, 0).astype(float), sg)
                m = ~D & (v < 20)
                num += (g[m] * a[m]).sum(); den += (g[m] ** 2).sum()
            k = num / max(den, 1e-9)
            err = 0.0
            for sp in frames:
                f = sp[:N]; v, a = f[..., 0], f[..., 3]
                B = (v > 200) & (a > 150); D = dilate(B)
                g = gauss(shifted(D, dy, 0).astype(float), sg) * k
                m = ~D & (v < 20)
                err += ((g[m] - a[m]) ** 2).sum()
            if best is None or err < best[0]:
                best = (err, dy, sg, k)
    model["shadow"] = {"dy": best[1], "sigma": best[2], "k": float(best[3])}
    # the pressed glow: white, the body blurred SIGMA times K, outside the body
    best = None
    for sg in (1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 5.0):
        num = den = 0.0
        rows = []
        for sp in frames:
            f = sp[N:]; a = f[..., 3]
            B = a > 250
            g = gauss(B.astype(float), sg); m = ~dilate(B)
            rows.append((g[m], a[m]))
        num = sum((g * a).sum() for g, a in rows); den = sum((g * g).sum() for g, a in rows)
        k = num / max(den, 1e-9)
        err = sum(((g * k - a) ** 2).sum() for g, a in rows)
        if best is None or err < best[0]:
            best = (err, sg, k)
    model["glow"] = {"sigma": best[1], "k": float(best[2])}
    json.dump(model, open(MODEL, "w"), indent=1)
    print(json.dumps(model, indent=1))


# --- the drawing ------------------------------------------------------------------------------------------------------
def draw(name, model):
    c = shape(name)
    B = c >= 0.5
    t, top, bot = tmap(B)
    pa, pv = model["alpha"], model["value"]
    A = np.polyval(pa, t); V = np.polyval(pv, t)
    tp, sec, btm, sd, _inner = classes(B)
    for m, k in ((sd, "side"), (btm, "bottom"), (sec, "second"), (tp, "top")):
        A = np.where(m, A + model[k]["da"], A); V = np.where(m, V + model[k]["dv"], V)
    # an edge pixel outside B (the shape covers under half of it) takes the look of the edge it lies on
    part = (c > 0) & ~B
    below, above = nb(B, 1, 0), nb(B, -1, 0)
    for m, k in ((part & ~below & ~above, "side"), (part & above, "bottom"), (part & below, "top")):
        A = np.where(m, np.polyval(pa, t) + model[k]["da"], A); V = np.where(m, np.polyval(pv, t) + model[k]["dv"], V)
    A = np.clip(A, 0, 255); V = np.clip(V, 0, 255)
    body_a = A * c
    # the outline under the body
    R = dilate(B) & ~B; r4 = ring4(B)
    to = np.clip((np.arange(N)[:, None] - (top - 1)) / float(bot - top + 2) * np.ones((1, N)), 0, 1)
    ov = np.clip(np.polyval(model["outline"]["value"], to), 0, 255)
    oa = np.where(r4, model["outline"]["alpha4"], np.where(R, model["outline"]["alphad"], 0.0))
    # the shadow under both
    sh = model["shadow"]
    D = dilate(B)
    sa = np.clip(gauss(shifted(D, sh["dy"], 0).astype(float), sh["sigma"]) * sh["k"], 0, 255) * ~D
    normal = layer(layer(np.dstack([np.zeros((N, N)), sa]), np.dstack([ov, oa])), np.dstack([V, body_a]))
    # pressed: white, opaque by coverage, over its glow
    gl = model["glow"]
    ga = np.clip(gauss(B.astype(float), gl["sigma"]) * gl["k"], 0, 255) * ~dilate(B)
    pressed = layer(np.dstack([np.full((N, N), 255.0), ga]), np.dstack([np.full((N, N), 255.0), 255.0 * c]))
    sprite = np.zeros((2 * N, N, 4))
    for i, f in enumerate((normal, pressed)):
        sprite[i * N:(i + 1) * N, :, 0:3] = f[..., 0:1]
        sprite[i * N:(i + 1) * N, :, 3] = f[..., 1]
    return np.clip(np.round(sprite), 0, 255).astype(np.uint8)


def layer(under, over):
    # grey + alpha layers (value, alpha 0..255): OVER drawn on UNDER
    ua, oa = under[..., 1] / 255.0, over[..., 1] / 255.0
    a = oa + ua * (1 - oa)
    v = np.where(a > 0, (over[..., 0] * oa + under[..., 0] * ua * (1 - oa)) / np.maximum(a, 1e-9), 0)
    return np.dstack([v, a * 255.0])


NAMES = ("home", "bookmark", "share", "find")


def main():
    args = sys.argv[1:]
    if args[:1] == ["--fit"]:
        fit(args[1]); return
    if args[:1] == ["--sheet"]:
        sdk = args[args.index("--sdk") + 1] if "--sdk" in args else os.path.expanduser("~/eclipse-workspace/webos-sdk-redux/0.4/share/framework/mojo/506/images")
        sheet(args[1], sdk, os.path.join(ROOT, "app-mojo", "images")); return
    out = args[args.index("--out") + 1] if "--out" in args else os.path.join(ROOT, "app-mojo", "images")
    model = json.load(open(MODEL))
    for n in NAMES:
        p = os.path.join(out, "menu-icon-%s.png" % n)
        Image.fromarray(draw(n, model), "RGBA").save(p, optimize=True)
        print("drawn: " + p)


def sheet(path, sdk, images):
    # the seven side by side as the card shows them with no Persona, on the framework's own circle over a white page
    # and over a dark one, normal and pressed, at 1:1 and at 4x (the framework's three are the SDK's copy, for reference)
    btn = IL.load(os.path.join(sdk, "palm-menu-button.png"))
    files = [os.path.join(sdk, "menu-icon-back.png"), os.path.join(sdk, "menu-icon-forward.png"),
             os.path.join(images, "menu-icon-home.png"), os.path.join(sdk, "menu-icon-new.png"),
             os.path.join(images, "menu-icon-bookmark.png"), os.path.join(images, "menu-icon-share.png"),
             os.path.join(images, "menu-icon-find.png")]
    rows = []
    for page in ((255, 255, 255), (24, 24, 24)):
        for pressed in (0, 1):
            circ = IL.stock_button(btn, page, band=50 if pressed else 0)
            bar = np.empty((54, 7 * 54, 3)); bar[...] = page
            for i, f in enumerate(files):
                b = IL.shown(IL.frame(IL.load(f), pressed), circ)
                bar[2:52, i * 54 + 2:i * 54 + 52] = b
            rows.append(bar)
    one = np.vstack(rows).astype(np.uint8)
    big = np.asarray(Image.fromarray(one).resize((one.shape[1] * 4, one.shape[0] * 4), Image.NEAREST))
    canvas = np.full((big.shape[0] + one.shape[0] + 12, big.shape[1], 3), 128, np.uint8)
    canvas[:one.shape[0], :one.shape[1]] = one
    canvas[one.shape[0] + 12:, :] = big
    Image.fromarray(canvas).save(path, optimize=True)
    print("sheet: " + path)


if __name__ == "__main__":
    main()
