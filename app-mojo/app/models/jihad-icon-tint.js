// Copyright 2026 NotAlexNoyle.
// Licensed under the Apache License, Version 2.0; see ../../../LICENSE.
//
// JihadIconTint (Mojo): the bottom bar's seven icons tinted to a worn Persona (cavekit-mojo-toolbar-icons.md R2, R3;
// T-723). With no Persona the bar shows the framework's back, forward and new card and this package's home, bookmark,
// share and find, all in the framework's embossed grey (R1). With one worn, all seven take the theme's tint colour (its
// icon colour, else its toolbar text colour, else its text colour: cavekit-persona-formats.md R3), their light and
// shade kept, as ONE set: the same colouring of the same grey pictures, so no icon can be in a look of its own. A tint
// that would not stand out from the circle under it (25 points of lightness: a dark text colour on the framework's own
// dark circles, a theme with no accent) is not worn: the seven stay grey.
//
// HOW, on this card's WebKit (webOS 3, about 534: no CSS blend modes, no filter to trust for a hue; a -webkit-mask-image
// keeps an icon's outline but paints it one flat colour, losing the gradient and the bevel): each icon's grey picture is
// drawn into a canvas and its pixels coloured by their lightness (colourise below), and the result is the icon's
// background image through a CSS canvas (document.getCSSCanvasContext and `-webkit-canvas(jihad-icon-NAME)` in
// jihad-browser.css, under body.jihad-tinted). The shading survives because only the hue and saturation are replaced:
// a pixel's lightness is mapped, not flattened, so the top highlight, the darker row under it, the gradient down the
// glyph and the pressed frame's glow keep their order and their ratios.
//
// The framework's three are read from the device's own framework at run time, never copied (cavekit-chrome-look.md
// R1): a hidden probe element with the framework's classes (palm-menu-icon back) takes the framework stylesheet's
// background-image, whose URL is the framework's own file (file:///usr/palm/frameworks/mojo/.../menu-icon-back.png);
// the package's four are probed the same way through jihad-browser.css's classes. Both are local file URLs, as this
// card is, so the canvas may read them back. If it may not (a refused getImageData), the bar keeps its grey and one
// line says why.
//
// Everything is drawn before body.jihad-tinted is set or changed, in one task, so a theme change shows all seven in
// the new tint in the same frame (R3). The colouring of one tint is kept (a few tints), so wearing one again redraws
// from the kept pixels.
//
// colourise() and plan() take plain arrays and no DOM, so the host harness (tools/host/mojo-icons/tint-harness.cjs)
// runs this same file on the pictures and applies R2's and R3's measures to its output.
var JihadIconTint = (function () {
	// The framework circle's grey under a glyph (palm-menu-button.png over a dark page, the box's middle rows): the
	// normal frame's grey keeps its shading in its ALPHA (near white, alpha 235 at the top to 160 at the bottom), so
	// its lightness is read as it shows over this grey.
	var REF_GREY = 40;
	// The mean lightness of the framework back's opaque pixels so read (tint-harness.cjs prints it as "L_REF"): a tint's
	// lightness lands on the glyphs' mean.
	var L_REF = 79.0;
	// A normal frame's pixel at alpha 158 or more is the glyph's body (the framework's lowest body alpha is 159): it
	// becomes opaque, so a circle's colour never shows through a tinted glyph; at 97 or less (the outline, the shadow) it
	// keeps its own alpha; between (an edge's blend) it goes from one to the other.
	var FULL_A = 158, EDGE_A = 97;
	var DARK = 20;          // a dark tint (the kit's: lightness under 20) keeps its shading in points, not in ratio
	var DARK_SPREAD = 0.5;  // a dark tint's lightness is its own plus half the grey's distance from L_REF
	var MIN_SAT = 0.30;     // a tint with a hue is never drawn paler than this (R2: a saturation of 25 or more)
	var HUE_SPREAD = 12;    // a colour has a hue at a channel spread of 12 or more (the kit's measure)
	// A tint is worn only where it stands out from the circle under it (the kit's R2, after the review of Tier 103's F2):
	// the icons' mid-tone, tinted, 25 or more points of lightness from the circle's colour. With no toolbar or accent
	// colour the circles are the framework's own dark ones, lightness 14 (palm-menu-button.png's mean in the box over a
	// dark page): a dark text colour there would draw near-black glyphs on near-black circles, so the bar stays grey.
	var STAND_OUT = 25, STOCK_CIRCLE_L = 14;
	var LOAD_MS = 5000;     // a picture that neither loads nor fails in this long is counted as failed
	var NAMES = ["back", "forward", "new", "jihad-home", "jihad-bookmark", "jihad-share", "jihad-find"];

	function clamp(v, lo, hi) { return v < lo ? lo : (v > hi ? hi : v); }

	function hsl(r, g, b) {
		r /= 255; g /= 255; b /= 255;
		var mx = Math.max(r, g, b), mn = Math.min(r, g, b), l = (mx + mn) / 2, d = mx - mn, h = 0, s = 0;
		if (d > 0) {
			s = l > 0.5 ? d / (2 - mx - mn) : d / (mx + mn);
			if (mx === r) { h = (g - b) / d + (g < b ? 6 : 0); } else if (mx === g) { h = (b - r) / d + 2; } else { h = (r - g) / d + 4; }
			h *= 60;
		}
		return {h: h, s: s, l: l};
	}

	function channel(p, q, t) {
		if (t < 0) { t += 1; }
		if (t > 1) { t -= 1; }
		if (t < 1 / 6) { return p + (q - p) * 6 * t; }
		if (t < 1 / 2) { return q; }
		if (t < 2 / 3) { return p + (q - p) * (2 / 3 - t) * 6; }
		return p;
	}

	function rgbOf(h, s, l, out, o) {
		var r, g, b, q, p, k = h / 360;
		if (s === 0) { r = g = b = l; } else {
			q = l < 0.5 ? l * (1 + s) : l + s - l * s; p = 2 * l - q;
			r = channel(p, q, k + 1 / 3); g = channel(p, q, k); b = channel(p, q, k - 1 / 3);
		}
		out[o] = Math.round(r * 255); out[o + 1] = Math.round(g * 255); out[o + 2] = Math.round(b * 255);
	}

	// What a tint colour [r, g, b] does to the grey: its hue and saturation (none for a colour with no hue), and how a
	// grey lightness becomes a tinted one. Not dark: in proportion (the light ratio kept, R2), the glyphs' mean put at the
	// tint's own lightness but kept clear of 50 (at 60 or more for a light tint, 42 or less for a darker one, so every
	// glyph stays on the tint's side of 50 whatever its own mean), and never past white. Dark: the tint's lightness plus
	// a part of the grey's distance from its mean (near black a ratio swings on a level; the points are kept).
	function plan(rgb) {
		var c = hsl(rgb[0], rgb[1], rgb[2]), l = c.l * 100;
		var hued = (Math.max(rgb[0], rgb[1], rgb[2]) - Math.min(rgb[0], rgb[1], rgb[2])) >= HUE_SPREAD;
		var p = {h: c.h, s: hued ? Math.max(c.s, MIN_SAT) : 0, l: l, dark: l < DARK, k: 1};
		if (!p.dark) {
			p.k = Math.min((l > 50 ? Math.max(l, 60) : Math.min(l, 42)) / L_REF, 100 / 98);
		}
		p.glyph = mapLight(p, L_REF);   // the icons' mid-tone lightness, tinted
		return p;
	}

	// Whether plan P stands out from a circle of colour CIRCLE ([r, g, b], or null for the framework's own circle).
	function standsOut(p, circle) {
		var cl = circle ? hsl(circle[0], circle[1], circle[2]).l * 100 : STOCK_CIRCLE_L;
		return Math.abs(p.glyph - cl) >= STAND_OUT;
	}

	function mapLight(p, lin) {
		return clamp(p.dark ? p.l + DARK_SPREAD * (lin - L_REF) : p.k * lin, 0, 100);
	}

	// The grey sprite SRC (RGBA, W x H, the framework's two frames: normal over pressed) coloured into DST by plan P. The
	// normal frame's lightness is the pixel as it shows over REF_GREY (its shading is in its alpha); the pressed frame's
	// is the pixel's own (an opaque white glyph in a white glow).
	function colourise(src, dst, w, h, p) {
		var half = h / 2, y, x, i, r, g, b, a, own, wt, comp, lin, cr, cg, cb, fa;
		for (y = 0; y < h; y++) {
			for (x = 0; x < w; x++) {
				i = (y * w + x) * 4;
				r = src[i]; g = src[i + 1]; b = src[i + 2]; a = src[i + 3];
				if (a === 0) { dst[i] = dst[i + 1] = dst[i + 2] = dst[i + 3] = 0; continue; }
				own = (Math.max(r, g, b) + Math.min(r, g, b)) / 2 / 2.55;
				if (y < half) {
					wt = clamp((a - EDGE_A) / (FULL_A - EDGE_A), 0, 1);
					fa = a / 255;
					cr = r * fa + REF_GREY * (1 - fa); cg = g * fa + REF_GREY * (1 - fa); cb = b * fa + REF_GREY * (1 - fa);
					comp = (Math.max(cr, cg, cb) + Math.min(cr, cg, cb)) / 2 / 2.55;
					lin = wt * comp + (1 - wt) * own;
					a = a + wt * (255 - a);
				} else {
					lin = own;
				}
				rgbOf(p.h, p.s, mapLight(p, lin) / 100, dst, i);
				dst[i + 3] = Math.round(a);
			}
		}
	}

	// --- on the card ------------------------------------------------------------------------------------------------
	// The grey pictures and the colourings are the app's, shared by its cards (the framework's files are the same for
	// every card); what is drawn, and which theme came last, are each card's own (its document): a new card opened
	// while a Persona is worn tints itself without touching the first.
	var sources = null, loading = null, kept = {}, keptOrder = [];

	function log(text) {
		// Mojo.Log.error: info and warn do not reach this framework build's device log
		try { Mojo.Log.error("[Jihad] icon tint: " + text); } catch (e) {}
	}

	// A CSS colour in any form the card accepts, as [r, g, b] (the card resolves it, as isDarkColor does); null when
	// unreadable or fully transparent.
	function resolve(doc, win, css) {
		if (!css) { return null; }
		var d = doc.createElement("div"), m;
		d.style.color = css;
		if (!d.style.color) { return null; }
		doc.body.appendChild(d);
		m = /rgba?\((\d+),\s*(\d+),\s*(\d+)(?:,\s*([\d.]+))?/.exec(win.getComputedStyle(d, null).color || "");
		doc.body.removeChild(d);
		if (!m || (m[4] !== undefined && parseFloat(m[4]) === 0)) { return null; }
		return [+m[1], +m[2], +m[3]];
	}

	// Each icon's grey picture, by the stylesheet that draws it with no Persona: a probe with the icon's classes outside
	// the bar (so no tint rule matches it) gives the background-image URL, then the picture is drawn and read back.
	function load(doc, win, done) {
		if (sources) { done(sources); return; }
		if (loading) { loading.push(done); return; }
		loading = [done];
		var got = {}, left = NAMES.length, failed = [];
		var finish = function () {
			sources = failed.length ? null : got;
			if (failed.length) { log("no picture for " + failed.join(", ") + ": the bar keeps its grey"); }
			var q = loading; loading = null;
			for (var k = 0; k < q.length; k++) { q[k](sources); }
		};
		NAMES.forEach(function (name) {
			var probe = doc.createElement("div"), url, img;
			probe.className = "palm-menu-icon " + name;
			probe.style.position = "absolute"; probe.style.left = "-100px"; probe.style.top = "-100px";
			doc.body.appendChild(probe);
			url = (/url\(\s*["']?([^"')]+)["']?\s*\)/.exec(win.getComputedStyle(probe, null).backgroundImage || "") || [])[1];
			doc.body.removeChild(probe);
			if (!url) { failed.push(name + " (no stylesheet picture)"); if (--left === 0) { finish(); } return; }
			img = doc.createElement("img");
			var settled = false, timer;
			var settle = function (why) {
				if (settled) { return false; }
				settled = true; win.clearTimeout(timer);
				if (why) { failed.push(name + " (" + url + why + ")"); }
				return true;
			};
			timer = win.setTimeout(function () { if (settle(" neither loaded nor failed in " + LOAD_MS + " ms") && --left === 0) { finish(); } }, LOAD_MS);
			img.onload = function () {
				if (!settle("")) { return; }
				try {
					var c = doc.createElement("canvas"), x;
					c.width = img.width; c.height = img.height;
					x = c.getContext("2d");
					x.drawImage(img, 0, 0);
					got[name] = {w: img.width, h: img.height, data: x.getImageData(0, 0, img.width, img.height).data};
				} catch (e) {
					failed.push(name + " (" + url + ": " + e + ")");
				}
				if (--left === 0) { finish(); }
			};
			img.onerror = function () { if (settle(" did not load") && --left === 0) { finish(); } };
			img.src = url;
		});
	}

	// The seven coloured for one tint, kept for the next time it is worn (four tints at most), each in a canvas's own
	// ImageData (a byte buffer the canvas takes as it is, not a plain Array of numbers).
	function coloured(doc, key, p) {
		if (kept[key]) { return kept[key]; }
		var x = doc.createElement("canvas").getContext("2d"), out = {}, n, s;
		for (n in sources) {
			if (sources.hasOwnProperty(n)) {
				s = sources[n];
				out[n] = x.createImageData(s.w, s.h);
				colourise(s.data, out[n].data, s.w, s.h, p);
			}
		}
		kept[key] = out; keptOrder.push(key);
		if (keptOrder.length > 4) { delete kept[keptOrder.shift()]; }
		return out;
	}

	// Draw the seven, then the class on: one task, one frame (R3). A CSS canvas where the card has one; a data URL rule
	// in the tint's own stylesheet where it has not.
	function paint(doc, key, set) {
		var css = [], n, s, ctx, c, x, sheet;
		for (n in set) {
			if (!set.hasOwnProperty(n)) { continue; }
			s = set[n];
			if (doc.getCSSCanvasContext) {
				ctx = doc.getCSSCanvasContext("2d", "jihad-icon-" + n, s.width, s.height);
				ctx.clearRect(0, 0, s.width, s.height);
				ctx.putImageData(s, 0, 0);
			} else {
				c = doc.createElement("canvas"); c.width = s.width; c.height = s.height; x = c.getContext("2d");
				x.putImageData(s, 0, 0);
				css.push("body.jihad-tinted .palm-menu.command-menu.jihad-cmdmenu .palm-menu-icon." + n +
					" { background-image: url(" + c.toDataURL("image/png") + ") !important; }");
			}
		}
		sheet = doc.getElementById("jihad-icon-tint");
		if (!sheet) {
			sheet = doc.createElement("style"); sheet.id = "jihad-icon-tint";
			doc.getElementsByTagName("head")[0].appendChild(sheet);
		}
		sheet.textContent = css.join("\n");
		setClass(doc, key);
	}

	// body.jihad-tinted on (KEY, the tint drawn, also kept as data-jihad-tint for the test hooks) or off (none)
	function setClass(doc, key) {
		var body = doc.body;
		body.className = body.className.replace(/\s*jihad-tinted/g, "") + (key ? " jihad-tinted" : "");
		if (key) { body.setAttribute("data-jihad-tint", key); } else { body.removeAttribute("data-jihad-tint"); }
	}

	// The tint for a theme's colour (any CSS colour) in this card, or none (null or ""): the stock grey back. CIRCLE is
	// the colour the circles wear (the theme's toolbar colour, else its accent), or "" for the framework's own.
	function apply(doc, win, css, circle) {
		var rgb = resolve(doc, win, css), key, mine, p, ring;
		mine = doc.jihadTintSeq = (doc.jihadTintSeq || 0) + 1;
		if (!rgb) { setClass(doc, ""); return; }
		key = "rgb(" + rgb.join(",") + ")";
		p = plan(rgb); ring = resolve(doc, win, circle);
		if (!standsOut(p, ring)) {
			setClass(doc, "");
			log(key + ": left grey, its glyphs " + Math.round(p.glyph) + " against a circle of lightness " +
				Math.round(ring ? hsl(ring[0], ring[1], ring[2]).l * 100 : STOCK_CIRCLE_L) + " (" + STAND_OUT + " points apart wanted)");
			return;
		}
		load(doc, win, function (src) {
			if (doc.jihadTintSeq !== mine) { return; }   // a later theme came to this card while the pictures loaded
			if (!src) { setClass(doc, ""); return; }
			try {
				paint(doc, key, coloured(doc, key, p));
				log(key + ": 7 of 7 drawn (" + (doc.getCSSCanvasContext ? "css canvas" : "data url") + ")");
			} catch (e) {
				setClass(doc, "");
				log(key + ": not drawn (" + e + "): the bar keeps its grey");
			}
		});
	}

	return {apply: apply, plan: plan, standsOut: standsOut, colourise: colourise, NAMES: NAMES, L_REF: L_REF, REF_GREY: REF_GREY};
}());
