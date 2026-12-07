#!/usr/bin/env python3
# Copyright 2026 NotAlexNoyle. Apache-2.0.
#
# iconlib.py -- how an icon of Mojo's bottom bar is read (cavekit-mojo-toolbar-icons.md, "How an icon is read"), shared
# by the host checker (check.py), the generator (make.py) and the device round's reader (bar-read.py). Every function
# takes plain numpy arrays: an icon's picture as RGBA (0..255, float), a shown button or bar as RGB.
#
# The words, as the kit defines them:
#   box        the 32x32 area the icon fills on its button: one frame of the framework's 32x64 two-frame canvas. On the
#              card a button is 50x50 (jihad-browser.css) and its icon box stands at 9,9 in it (global-menus.css:
#              .palm-menu-icon is 32x32 at left -16px of the button's 25px left border, top 9px)
#   glyph      the box's pixels whose colour differs from the circle's own (read on the same row, 2 px left of the box)
#              by more than 8 levels in any channel, less that region's outermost 1 px ring (a pixel of the region with
#              any of its 8 neighbours outside the region or outside the box)
#   opaque     a pixel of the picture with alpha over 128; clear: alpha 0
#   lightness, saturation, hue   HSL's (0..100, 0..100, 0..360); a hue difference the shorter way round
#   spread     a colour's largest channel less its smallest; a colour has a hue when its spread is 12 or more
#   mid-tone   the mean colour of the glyph's pixels
#   thirds     the top and bottom thirds of the glyph's own height (its rows from its topmost to its bottommost)
#   light ratio  the top third's mean lightness over the bottom third's
#   bevel side   of the four sides, the one whose outermost glyph pixels are lightest on average
import numpy as np
from PIL import Image

FRAME = 32
BUTTON = 50
BOX_X, BOX_Y = 9, 9          # the icon box inside its 50x50 button
CIRCLE_DX = 2                # the circle's own colour: 2 px left of the box, the same row
DIFF = 8                     # the glyph rule's levels
HUE_SPREAD = 12              # a colour has a hue at a spread of 12 or more


def load(path):
    return np.asarray(Image.open(path).convert("RGBA"), dtype=np.float64)


def frame(sprite, i):
    return sprite[i * FRAME:(i + 1) * FRAME]


def over(fg, bg, opacity=1.0):
    # fg RGBA over bg RGB (same shape), fg's alpha times opacity (CSS opacity on the icon: disabled is 0.4)
    a = fg[..., 3:4] / 255.0 * opacity
    return fg[..., :3] * a + bg * (1.0 - a)


# --- the circles ---------------------------------------------------------------------------------------------------
def stock_button(button_png, page_rgb, band=0):
    # the framework's circle as the card draws it with no Persona: palm-menu-button.png's band (0 normal, 50 pressed,
    # 200 disabled) through `-webkit-border-image: ... 0 25 200 25` with 25 px side borders on a 50 px button: the left
    # slice's 25 columns and the right slice's 25 (the 1 px middle column is the content box, 0 wide), over the page
    img = button_png[band:band + BUTTON]
    cols = list(range(0, 25)) + list(range(img.shape[1] - 25, img.shape[1]))
    img = img[:, cols]
    page = np.empty((BUTTON, BUTTON, 3)); page[...] = page_rgb
    return over(img, page)


def themed_button(accent_rgb, page_rgb, pressed=False):
    # a worn Persona's circle (jihad-browser.css "Theme on the command row"): the accent fills a 50 px circle (25 px
    # radius), pressed darkens it by an inset shadow of black at 22 %; the 1 px light inset ring at its edge is left out
    # (it stands outside every icon box)
    yy, xx = np.mgrid[0:BUTTON, 0:BUTTON]
    d = np.hypot(xx + 0.5 - 25, yy + 0.5 - 25)
    cov = np.clip(25.0 - d + 0.5, 0, 1)[..., None]
    fill = np.array(accent_rgb, dtype=np.float64)
    if pressed:
        fill = fill * 0.78
    page = np.empty((BUTTON, BUTTON, 3)); page[...] = page_rgb
    return fill * cov + page * (1 - cov)


def shown(icon_frame, button_rgb, opacity=1.0):
    # the button with its icon frame drawn in its box (what a frame of the bar shows of one button)
    out = button_rgb.copy()
    out[BOX_Y:BOX_Y + FRAME, BOX_X:BOX_X + FRAME] = over(icon_frame, button_rgb[BOX_Y:BOX_Y + FRAME, BOX_X:BOX_X + FRAME], opacity)
    return out


# --- colour --------------------------------------------------------------------------------------------------------
def lightness(rgb):
    rgb = np.asarray(rgb, dtype=np.float64)
    return (rgb.max(axis=-1) + rgb.min(axis=-1)) / 2.0 / 255.0 * 100.0


def hsl(rgb):
    r, g, b = [float(x) / 255.0 for x in rgb]
    mx, mn = max(r, g, b), min(r, g, b)
    l = (mx + mn) / 2.0
    if mx == mn:
        return 0.0, 0.0, l * 100.0
    d = mx - mn
    s = d / (2.0 - mx - mn) if l > 0.5 else d / (mx + mn)
    if mx == r:
        h = (g - b) / d + (6.0 if g < b else 0.0)
    elif mx == g:
        h = (b - r) / d + 2.0
    else:
        h = (r - g) / d + 4.0
    return h * 60.0, s * 100.0, l * 100.0


def spread(rgb):
    return float(max(rgb) - min(rgb))


def has_hue(rgb):
    return spread(rgb) >= HUE_SPREAD


def hue_diff(a, b):
    d = abs(a - b) % 360.0
    return min(d, 360.0 - d)


def hex_rgb(h):
    h = h.lstrip("#")
    return (int(h[0:2], 16), int(h[2:4], 16), int(h[4:6], 16))


# --- the glyph -----------------------------------------------------------------------------------------------------
def glyph_mask(button_rgb, box=(BOX_X, BOX_Y), bare=None):
    # the kit's rule on one shown button: differs from the circle's own colour by more than 8 levels in a channel, less
    # the region's outermost 1 px ring. The circle's own colour is read on the same row, 2 px left of the box, as the kit
    # words it, where the circle is flat (a Persona's accent). The framework's own circle is not: its rim and its gloss
    # cross the box's top and bottom seven rows (palm-menu-button.png: at the box's first row the sample 2 px left of it
    # is the rim, 254 over a white page against 122 at the box's middle), so the literal sample makes those whole rows
    # "glyph". With BARE (the same button drawn with no icon: the framework's button picture over the page) the circle's
    # own colour is read at each pixel instead; on a flat circle the two readings agree.
    bx, by = box
    b = button_rgb[by:by + FRAME, bx:bx + FRAME]
    if bare is not None:
        circle = bare[by:by + FRAME, bx:bx + FRAME]
    else:
        circle = button_rgb[by:by + FRAME, bx - CIRCLE_DX][:, None, :]
    region = (np.abs(b - circle) > DIFF).any(axis=-1)
    return erode(region)


def erode(region):
    h, w = region.shape
    p = np.zeros((h + 2, w + 2), dtype=bool); p[1:-1, 1:-1] = region
    out = region.copy()
    for dy in (-1, 0, 1):
        for dx in (-1, 0, 1):
            out &= p[1 + dy:1 + dy + h, 1 + dx:1 + dx + w]
    return out


def box_pixels(button_rgb, box=(BOX_X, BOX_Y)):
    bx, by = box
    return button_rgb[by:by + FRAME, bx:bx + FRAME]


def measure(button_rgb, mask, box=(BOX_X, BOX_Y)):
    # every reading R1-R3 use, of one shown button, on the glyph positions MASK (found with no Persona worn)
    px = box_pixels(button_rgb, box)
    ys, xs = np.nonzero(mask)
    if len(ys) == 0:
        return None
    y0, y1, x0, x1 = ys.min(), ys.max(), xs.min(), xs.max()
    h = y1 - y0 + 1
    third = max(1, h // 3)
    L = lightness(px)
    top = mask.copy(); top[y0 + third:, :] = False
    bot = mask.copy(); bot[:y1 - third + 1, :] = False
    mid = px[mask].mean(axis=0)
    sides = {}
    for name in ("left", "right", "top", "bottom"):
        vals = []
        if name in ("left", "right"):
            for y in range(32):
                row = np.nonzero(mask[y])[0]
                if len(row):
                    vals.append(L[y, row[0] if name == "left" else row[-1]])
        else:
            for x in range(32):
                col = np.nonzero(mask[:, x])[0]
                if len(col):
                    vals.append(L[col[0] if name == "top" else col[-1], x])
        sides[name] = float(np.mean(vals))
    hh, ss, ll = hsl(mid)
    return {
        "pixels": int(mask.sum()),
        "width": int(x1 - x0 + 1), "height": int(h),
        "centre": ((x0 + x1) / 2.0, (y0 + y1) / 2.0),
        "mid": [float(v) for v in mid], "spread": spread(mid), "hue": hh, "sat": ss, "light": ll,
        "mean_light": float(L[mask].mean()),
        "top": float(L[top].mean()), "bottom": float(L[bot].mean()),
        "ratio": float(L[top].mean() / max(1e-6, L[bot].mean())),
        "sides": sides, "bevel": max(sides, key=sides.get),
    }


def opaque_mask(icon_frame):
    return icon_frame[..., 3] > 128


def clear_mask(icon_frame):
    return icon_frame[..., 3] == 0


def ring(mask):
    # the 1 px at an outline: pixels within one step of the boundary on either side
    h, w = mask.shape
    p = np.zeros((h + 2, w + 2), dtype=bool); p[1:-1, 1:-1] = mask
    dil = np.zeros_like(mask)
    for dy in (-1, 0, 1):
        for dx in (-1, 0, 1):
            dil |= p[1 + dy:1 + dy + h, 1 + dx:1 + dx + w]
    return dil & ~erode(mask)


def same_shape(a_frame, b_frame):
    # R1: "the same shape": their pixels of alpha over half the same, within 1 px at the outline
    a, b = opaque_mask(a_frame), opaque_mask(b_frame)
    diff = a ^ b
    return not (diff & ~(ring(a) | ring(b))).any(), int(diff.sum())
