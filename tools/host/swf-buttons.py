#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# swf-buttons.py XML: each DefineButton2's hit area on the stage, through the chain of sprites that places it
# (translate and scale only; a rotated placement is flagged). Reads JPEXS's swf2xml output, as data: a game's play
# points (tools/host/flash-games.json) taken from the movie's own buttons, not guessed from pictures (T-705, samorost).
#   ffdec.sh -swf2xml game.swf game.xml; python3 -I tools/host/swf-buttons.py game.xml [--stage WxH]
# --stage: the stage the movie plays in when another movie loaded it into level 0 (that one's stage stays, the loaded
# one's at its top left: samorost's scenes play in the intro's 950x750); the fractions are of that stage.
import sys, xml.etree.ElementTree as ET

root = ET.parse(sys.argv[1]).getroot()
dr = root.find("displayRect")
SW, SH = int(dr.get("Xmax")) / 20.0, int(dr.get("Ymax")) / 20.0
if "--stage" in sys.argv:
    SW, SH = (float(v) for v in sys.argv[sys.argv.index("--stage") + 1].lower().split("x"))


def mat(e):
    m = e.find("matrix") if e is not None else None
    if m is None:
        m = e.find("placeMatrix") if e is not None else None
    if m is None:
        return (1.0, 1.0, 0.0, 0.0, False)
    sx = sy = 1.0
    if m.get("hasScale") == "true":
        sx, sy = float(m.get("scaleX")), float(m.get("scaleY"))   # JPEXS writes them as floats
    rot = m.get("hasRotate") == "true"
    return (sx, sy, int(m.get("translateX", 0)) / 20.0, int(m.get("translateY", 0)) / 20.0, rot)


def comp(outer, inner):   # outer(inner(p))
    osx, osy, otx, oty, orot = outer
    isx, isy, itx, ity, irot = inner
    return (osx * isx, osy * isy, osx * itx + otx, osy * ity + oty, orot or irot)


bounds = {}       # shape id -> (x0, y0, x1, y1) px
buttons = {}      # button id -> [(char id, matrix)] of hit-test records
places = {}       # char id -> [(parent sprite id or 0, frame, depth, matrix, name)]


def walk_tags(tags, parent):
    frame = 1
    for t in tags.findall("item"):
        ty = t.get("type", "")
        if ty.startswith("DefineShape") or ty.startswith("DefineMorphShape"):
            sid = t.get("shapeId") or t.get("characterId")
            r = t.find("shapeBounds")
            if r is None:
                r = t.find("startBounds")
            if sid and r is not None:
                bounds[sid] = tuple(int(r.get(k)) / 20.0 for k in ("Xmin", "Ymin", "Xmax", "Ymax"))
        elif ty == "DefineSpriteTag":
            walk_tags(t.find("subTags"), t.get("spriteId"))
        elif ty in ("DefineButton2Tag", "DefineButtonTag"):
            recs = []
            for c in t.find("characters").findall("item"):
                if c.get("buttonStateHitTest") == "true":
                    recs.append((c.get("characterId"), mat(c)))
            buttons[t.get("buttonId")] = recs
        elif ty in ("PlaceObject2Tag", "PlaceObject3Tag", "PlaceObjectTag") and t.get("characterId"):
            places.setdefault(t.get("characterId"), []).append((parent, frame, t.get("depth"), mat(t), t.get("name")))
        elif ty == "ShowFrameTag":
            frame += 1


walk_tags(root.find("tags"), "0")


def chains(cid, depth=0):   # every way from the root to this character: (matrix to the stage, path)
    if depth > 8:
        return []
    out = []
    for parent, frame, d, m, name in places.get(cid, []):
        if parent == "0":
            out.append((m, ["root f%d" % frame]))
        else:
            for pm, path in chains(parent, depth + 1):
                out.append((comp(pm, m), path + ["%s f%d%s" % (parent, frame, (" '" + name + "'") if name else "")]))
    return out


for bid in sorted(buttons, key=int):
    box = None
    for cid, m in buttons[bid]:
        b = bounds.get(cid)
        if not b:
            continue
        sx, sy, tx, ty, _ = m
        bb = (b[0] * sx + tx, b[1] * sy + ty, b[2] * sx + tx, b[3] * sy + ty)
        box = bb if box is None else (min(box[0], bb[0]), min(box[1], bb[1]), max(box[2], bb[2]), max(box[3], bb[3]))
    for pm, path in chains(bid)[:3]:
        if box is None:
            print("button %s: no hit shape bounds; via %s" % (bid, " > ".join(path)))
            continue
        sx, sy, tx, ty, rot = pm
        x0, y0, x1, y1 = box[0] * sx + tx, box[1] * sy + ty, box[2] * sx + tx, box[3] * sy + ty
        print("button %s: stage %.0f,%.0f-%.0f,%.0f px = (%.3f-%.3f, %.3f-%.3f), centre (%.3f, %.3f)%s; via %s" % (
            bid, x0, y0, x1, y1, x0 / SW, x1 / SW, y0 / SH, y1 / SH, (x0 + x1) / 2 / SW, (y0 + y1) / 2 / SH,
            " ROTATED" if rot else "", " > ".join(path)))
print("stage %.0fx%.0f" % (SW, SH))
