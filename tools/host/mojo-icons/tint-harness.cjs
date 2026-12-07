#!/usr/bin/env node
// Copyright 2026 NotAlexNoyle. Apache-2.0.
//
// tint-harness.cjs: the card's own colouring (app-mojo/app/models/jihad-icon-tint.js, run here unchanged in a sandbox)
// applied to the seven icons' grey pictures for the four test Personas of cavekit-mojo-toolbar-icons.md, each result
// drawn as the card draws it (the tinted picture over the Persona's accent circle, jihad-browser.css), and R2's and
// R3's measures applied to what shows (T-723). The PNG pictures are read by a decoder written here (the chunks, zlib's
// inflate from node, the five row filters), so nothing beyond node is needed.
//
//   node tint-harness.cjs [--sdk SDK_IMAGES] [--images DIR] [--page dark|white] [--json OUT] [--dump DIR]
//
// --dump DIR writes each tinted sprite as raw RGBA (DIR/<Persona>-<icon>.rgba, 32x64), for bar-read.py's self-test.
//
// The framework's back, forward and new card are the SDK's copy, read for reference only (the card reads the device's
// own); the four are the package's. The glyph positions are found with no Persona worn, on the framework's circle
// (palm-menu-button.png) over the page, against the bare circle at each pixel (iconlib.py says why), and every measure
// under a Persona reads those positions. Exit 1 when a criterion fails.
"use strict";
const fs = require("fs"), path = require("path"), zlib = require("zlib"), vm = require("vm");

const HERE = __dirname, ROOT = path.resolve(HERE, "..", "..", "..");
const arg = (k, d) => { const i = process.argv.indexOf(k); return i > 0 ? process.argv[i + 1] : d; };
const SDK = arg("--sdk", path.join(process.env.HOME, "eclipse-workspace/webos-sdk-redux/0.4/share/framework/mojo/506/images"));
const IMAGES = arg("--images", path.join(ROOT, "app-mojo", "images"));
const PAGE = arg("--page", "dark") === "white" ? [255, 255, 255] : [24, 24, 24];

// --- PNG -------------------------------------------------------------------------------------------------------------
function png(file) {
	const b = fs.readFileSync(file);
	if (b.readUInt32BE(0) !== 0x89504e47) throw new Error(file + ": not a PNG");
	let p = 8, w = 0, h = 0, depth = 0, type = 0, inter = 0, pal = null, trns = null; const idat = [];
	while (p < b.length) {
		const len = b.readUInt32BE(p), kind = b.toString("ascii", p + 4, p + 8), d = b.subarray(p + 8, p + 8 + len);
		if (kind === "IHDR") { w = d.readUInt32BE(0); h = d.readUInt32BE(4); depth = d[8]; type = d[9]; inter = d[12]; }
		else if (kind === "PLTE") pal = d; else if (kind === "tRNS") trns = d; else if (kind === "IDAT") idat.push(d);
		else if (kind === "IEND") break;
		p += 12 + len;
	}
	if (depth !== 8 || inter !== 0) throw new Error(file + ": only 8-bit, non-interlaced pictures are read here");
	const ch = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[type]; if (!ch) throw new Error(file + ": colour type " + type);
	const raw = zlib.inflateSync(Buffer.concat(idat)), stride = w * ch, out = new Float64Array(w * h * 4);
	let prev = new Uint8Array(stride), cur = new Uint8Array(stride), q = 0;
	for (let y = 0; y < h; y++) {
		const f = raw[q++];
		for (let x = 0; x < stride; x++) {
			const a = x >= ch ? cur[x - ch] : 0, up = prev[x], c = x >= ch ? prev[x - ch] : 0, v = raw[q++];
			let r;
			if (f === 0) r = v; else if (f === 1) r = v + a; else if (f === 2) r = v + up; else if (f === 3) r = v + ((a + up) >> 1);
			else { const pp = a + up - c, pa = Math.abs(pp - a), pb = Math.abs(pp - up), pc = Math.abs(pp - c); r = v + (pa <= pb && pa <= pc ? a : pb <= pc ? up : c); }
			cur[x] = r & 255;
		}
		for (let x = 0; x < w; x++) {
			const o = (y * w + x) * 4, s = x * ch;
			if (type === 6) { out[o] = cur[s]; out[o + 1] = cur[s + 1]; out[o + 2] = cur[s + 2]; out[o + 3] = cur[s + 3]; }
			else if (type === 2) { out[o] = cur[s]; out[o + 1] = cur[s + 1]; out[o + 2] = cur[s + 2]; out[o + 3] = 255; }
			else if (type === 0) { out[o] = out[o + 1] = out[o + 2] = cur[s]; out[o + 3] = 255; }
			else if (type === 4) { out[o] = out[o + 1] = out[o + 2] = cur[s]; out[o + 3] = cur[s + 1]; }
			else { const i = cur[s]; out[o] = pal[i * 3]; out[o + 1] = pal[i * 3 + 1]; out[o + 2] = pal[i * 3 + 2]; out[o + 3] = trns && i < trns.length ? trns[i] : 255; }
		}
		[prev, cur] = [cur, prev];
	}
	return {w, h, data: out};
}

// --- the card's own colouring --------------------------------------------------------------------------------------
const box = {};
vm.runInNewContext(fs.readFileSync(path.join(ROOT, "app-mojo/app/models/jihad-icon-tint.js"), "utf8") + "\nthis.T = JihadIconTint;", box);
const T = box.T;

// --- the circles and what shows (iconlib.py's, in JS) ------------------------------------------------------------
const N = 32, B = 50, BX = 9, BY = 9;
function canvas(rgb) { const c = new Float64Array(B * B * 3); for (let i = 0; i < B * B; i++) { c[i * 3] = rgb[0]; c[i * 3 + 1] = rgb[1]; c[i * 3 + 2] = rgb[2]; } return c; }
function stockButton(btn, page, band) {
	const c = canvas(page);
	for (let y = 0; y < B; y++) for (let x = 0; x < B; x++) {
		const sx = x < 25 ? x : btn.w - 25 + (x - 25), o = ((band + y) * btn.w + sx) * 4, a = btn.data[o + 3] / 255, d = (y * B + x) * 3;
		for (let k = 0; k < 3; k++) c[d + k] = btn.data[o + k] * a + c[d + k] * (1 - a);
	}
	return c;
}
function themedButton(accent, page, pressed) {
	const c = canvas(page), f = accent.map(v => v * (pressed ? 0.78 : 1));
	for (let y = 0; y < B; y++) for (let x = 0; x < B; x++) {
		const cov = Math.min(1, Math.max(0, 25 - Math.hypot(x + 0.5 - 25, y + 0.5 - 25) + 0.5)), d = (y * B + x) * 3;
		for (let k = 0; k < 3; k++) c[d + k] = f[k] * cov + c[d + k] * (1 - cov);
	}
	return c;
}
function shown(sprite, frame, button, opacity) {
	const c = Float64Array.from(button);
	for (let y = 0; y < N; y++) for (let x = 0; x < N; x++) {
		const o = ((frame * N + y) * sprite.w + x) * 4, a = sprite.data[o + 3] / 255 * (opacity === undefined ? 1 : opacity), d = ((BY + y) * B + BX + x) * 3;
		for (let k = 0; k < 3; k++) c[d + k] = sprite.data[o + k] * a + c[d + k] * (1 - a);
	}
	return c;
}
const px = (c, x, y) => { const d = ((BY + y) * B + BX + x) * 3; return [c[d], c[d + 1], c[d + 2]]; };
const light = rgb => (Math.max(...rgb) + Math.min(...rgb)) / 2 / 2.55;
function hsl(rgb) { const r = rgb[0] / 255, g = rgb[1] / 255, b = rgb[2] / 255, mx = Math.max(r, g, b), mn = Math.min(r, g, b), l = (mx + mn) / 2, d = mx - mn;
	if (!d) return {h: 0, s: 0, l: l * 100};
	let h = mx === r ? (g - b) / d + (g < b ? 6 : 0) : mx === g ? (b - r) / d + 2 : (r - g) / d + 4;
	return {h: h * 60, s: (l > 0.5 ? d / (2 - mx - mn) : d / (mx + mn)) * 100, l: l * 100}; }
const spread = rgb => Math.max(...rgb) - Math.min(...rgb);
const hueDiff = (a, b) => { const d = Math.abs(a - b) % 360; return Math.min(d, 360 - d); };
const hex = h => [1, 3, 5].map(i => parseInt(h.substr(i, 2), 16));

function erode(m) {
	const o = new Uint8Array(N * N);
	for (let y = 0; y < N; y++) for (let x = 0; x < N; x++) {
		let all = m[y * N + x];
		for (let dy = -1; dy <= 1 && all; dy++) for (let dx = -1; dx <= 1 && all; dx++) {
			const yy = y + dy, xx = x + dx; if (yy < 0 || xx < 0 || yy >= N || xx >= N || !m[yy * N + xx]) all = 0;
		}
		o[y * N + x] = all;
	}
	return o;
}
function glyph(shownBtn, bare) {
	const m = new Uint8Array(N * N);
	for (let y = 0; y < N; y++) for (let x = 0; x < N; x++) {
		const a = px(shownBtn, x, y), b = px(bare, x, y);
		m[y * N + x] = (Math.abs(a[0] - b[0]) > 8 || Math.abs(a[1] - b[1]) > 8 || Math.abs(a[2] - b[2]) > 8) ? 1 : 0;
	}
	return erode(m);
}
function measure(c, m) {
	let y0 = N, y1 = -1; const sum = [0, 0, 0]; let n = 0, lsum = 0;
	for (let y = 0; y < N; y++) for (let x = 0; x < N; x++) if (m[y * N + x]) { y0 = Math.min(y0, y); y1 = Math.max(y1, y); const p = px(c, x, y); sum[0] += p[0]; sum[1] += p[1]; sum[2] += p[2]; n++; lsum += light(p); }
	const h = y1 - y0 + 1, third = Math.max(1, Math.floor(h / 3));
	let tl = 0, tn = 0, bl = 0, bn = 0;
	for (let y = 0; y < N; y++) for (let x = 0; x < N; x++) if (m[y * N + x]) {
		const L = light(px(c, x, y));
		if (y < y0 + third) { tl += L; tn++; }
		if (y > y1 - third) { bl += L; bn++; }
	}
	const mid = sum.map(v => v / n), c2 = hsl(mid);
	return {n, mid, hue: c2.h, sat: c2.s, light: c2.l, mean: lsum / n, spread: spread(mid), top: tl / tn, bottom: bl / bn, ratio: (tl / tn) / (bl / bn)};
}

// --- the seven and the four Personas -------------------------------------------------------------------------------
const SEVEN = [["back", "back", SDK], ["forward", "forward", SDK], ["home", "jihad-home", IMAGES], ["new", "new", SDK],
	["bookmark", "jihad-bookmark", IMAGES], ["share", "jihad-share", IMAGES], ["find", "jihad-find", IMAGES]];
const PERSONAS = [
	{name: "White", text: "#A000A0", toolbarText: "#F0F0C8", icons: null, accent: "#1E4620"},
	{name: "Black", text: "#141414", toolbarText: null, icons: null, accent: "#F0E68C"},
	{name: "Red", text: "#C01010", toolbarText: null, icons: null, accent: "#A0E0E0"},
	{name: "Blue-icons", text: "#F0D020", toolbarText: null, icons: "#6080FF", accent: "#503000"}];
// the fifth (the review of Tier 103, F2): a dark text colour and no accent, toolbar or icon colour; its circles stay the
// framework's own, its tint does not stand out from them, and the card must leave the seven grey
const INK = {name: "Ink", text: "#3A1010", toolbarText: null, icons: null, accent: null};
const btnPng = png(path.join(SDK, "palm-menu-button.png"));
const grey = {}; for (const [n, , dir] of SEVEN) grey[n] = png(path.join(dir, "menu-icon-" + n + ".png"));

// L_REF: the mean lightness of back's opaque pixels over REF_GREY (the constant jihad-icon-tint.js keeps)
{ const g = grey.back; let s = 0, k = 0;
  for (let y = 0; y < N; y++) for (let x = 0; x < N; x++) { const o = (y * g.w + x) * 4, a = g.data[o + 3]; if (a > 128) { const f = a / 255; s += light([0, 1, 2].map(i => g.data[o + i] * f + T.REF_GREY * (1 - f))); k++; } }
  console.log(`L_REF: back's opaque pixels over grey ${T.REF_GREY}: mean lightness ${(s / k).toFixed(1)} (the module keeps ${T.L_REF})`); }

let fails = 0;
const say = (ok, name, text) => { if (!ok) fails++; console.log(`${ok ? "PASS" : "FAIL"} ${name.padEnd(11)} ${text}`); };
const f1 = v => v.toFixed(1), f3 = v => v.toFixed(3);

// no Persona: the positions, and each icon's own readings (normal, pressed, disabled)
const bare = stockButton(btnPng, PAGE, 0), barePressed = stockButton(btnPng, PAGE, 50);
const pos = {}, base = {};
for (const [n] of SEVEN) {
	const s = shown(grey[n], 0, bare); pos[n] = glyph(s, bare);
	base[n] = {normal: measure(s, pos[n]), pressed: measure(shown(grey[n], 1, barePressed), pos[n]), disabled: measure(shown(grey[n], 0, bare, 0.4), pos[n])};
}
console.log(`-- no Persona, over a ${PAGE[0] > 128 ? "white" : "dark"} page: ` + SEVEN.map(([n]) => `${n} ${base[n].normal.n} px L ${f1(base[n].normal.mean)} ratio ${f3(base[n].normal.ratio)}`).join(", "));

function stateOf(m, own, tint) {
	// R2's two exclusive states: in R1's grey (no hue, within 6 points of its own lightness) or in a tint T
	if (m.spread < 12 && Math.abs(m.light - own.light) <= 6) return "grey";
	if (tint && spread(tint) >= 12 && m.spread >= 12 && m.sat >= 25 && hueDiff(m.hue, hsl(tint).h) <= 8 && ((hsl(tint).l > 50) === (m.light > 50))) return "tint " + tint.join(",");
	return "neither";
}
function alike(name, frac, dark, what, who) {
	// R3: the fractions within 10 % of one another, or under a dark tint the changes within 3 points; and the state shows:
	// back's own reading changes by 5 % or more of itself (3 points or more under a dark tint)
	const v = frac.map(x => dark ? x.change : x.fraction), lo = Math.min(...v), hi = Math.max(...v);
	const ok = dark ? hi - lo <= 3 : hi <= lo * 1.1;
	const b = frac.find(x => x.n === "back"), shows = dark ? Math.abs(b.change) >= 3 : Math.abs(b.fraction - 1) >= 0.05;
	say(ok && shows, name, `${who} ${what}: ` + frac.map(x => `${x.n} ${dark ? (x.change >= 0 ? "+" : "") + f1(x.change) : f3(x.fraction)}`).join(", ") + (dark ? ` (spread ${f1(hi - lo)} points, at most 3; back's change at least 3)` : ` (largest ${f3(hi / lo)} of the smallest, at most 1.100; back's at least 5 % from 1)`));
}
const STATES = {};
// no Persona's own R3 readings
alike("disabled", ["back", "forward", "share"].map(n => ({n, fraction: base[n].disabled.mean / base[n].normal.mean, change: base[n].disabled.mean - base[n].normal.mean})), false, "disabled over enabled", "no Persona");
alike("pressed", SEVEN.map(([n]) => ({n, fraction: base[n].pressed.mean / base[n].normal.mean, change: base[n].pressed.mean - base[n].normal.mean})), false, "pressed over not", "no Persona");
STATES.none = {}; for (const [n] of SEVEN) STATES.none[n] = base[n].normal;

const report = {page: PAGE, personas: {}};
for (const P of PERSONAS) {
	const tintCss = P.icons || P.toolbarText || P.text, tint = hex(tintCss), plan = T.plan(tint), tc = hsl(tint), hued = spread(tint) >= 12, dark = tc.l < 20;
	const accent = hex(P.accent), circ = themedButton(accent, PAGE, false), circP = themedButton(accent, PAGE, true);
	const out = {}, rd = {};
	for (const [n] of SEVEN) {
		const g = grey[n], dst = new Array(g.data.length); T.colourise(g.data, dst, g.w, g.h, plan);
		out[n] = {w: g.w, h: g.h, data: Float64Array.from(dst)};
		if (arg("--dump", "")) fs.writeFileSync(path.join(arg("--dump", ""), P.name + "-" + n + ".rgba"), Buffer.from(Uint8Array.from(dst)));
		const s = shown(out[n], 0, circ);
		rd[n] = {normal: measure(s, pos[n]), pressed: measure(shown(out[n], 1, circP), pos[n]), disabled: measure(shown(out[n], 0, circ, 0.4), pos[n]), shown: s};
	}
	STATES[P.name] = {}; for (const [n] of SEVEN) STATES[P.name][n] = rd[n].normal;
	console.log(`-- ${P.name}: tint ${tintCss} (hue ${f1(tc.h)}, saturation ${f1(tc.s)}, lightness ${f1(tc.l)}${hued ? "" : ", no hue"}${dark ? ", dark" : ""}), accent ${P.accent}; the plan: hue ${f1(plan.h)} saturation ${f1(plan.s * 100)}${plan.dark ? " dark" : " k " + f3(plan.k)}`);
	for (const [n] of SEVEN) {
		const m = rd[n].normal;
		console.log(`   ${n.padEnd(8)} mid-tone ${m.mid.map(v => v.toFixed(0)).join(",")} hue ${f1(m.hue)} sat ${f1(m.sat)} light ${f1(m.light)} spread ${f1(m.spread)} thirds ${f1(m.top)}/${f1(m.bottom)} ratio ${f3(m.ratio)}`);
	}
	if (hued) {
		say(SEVEN.every(([n]) => rd[n].normal.spread >= 12 && rd[n].normal.sat >= 25), "has-hue", `${P.name}: every mid-tone with a hue and saturation 25 or more (lowest saturation ${f1(Math.min(...SEVEN.map(([n]) => rd[n].normal.sat)))}, lowest spread ${f1(Math.min(...SEVEN.map(([n]) => rd[n].normal.spread)))})`);
		const worst = Math.max(...SEVEN.map(([n]) => hueDiff(rd[n].normal.hue, tc.h)));
		say(worst <= 8, "hue", `${P.name}: every mid-tone's hue within 8 degrees of the tint's ${f1(tc.h)} (the farthest ${f1(worst)})`);
		const hs = SEVEN.map(([n]) => rd[n].normal.hue); let span = 0; for (const a of hs) for (const b of hs) span = Math.max(span, hueDiff(a, b));
		say(span <= 4, "one-tint", `${P.name}: the seven hues within 4 degrees of one another (${f1(span)})`);
	} else {
		say(SEVEN.every(([n]) => rd[n].normal.spread < 12), "no-hue", `${P.name}: the tint has no hue, nor does any mid-tone (largest spread ${f1(Math.max(...SEVEN.map(([n]) => rd[n].normal.spread)))})`);
	}
	const above = tc.l > 50;
	say(SEVEN.every(([n]) => (rd[n].normal.light > 50) === above), "side", `${P.name}: every mid-tone ${above ? "above 50" : "at most 50"} as the tint's ${f1(tc.l)} (${SEVEN.map(([n]) => f1(rd[n].normal.light)).join(", ")})`);
	if (P.icons) {
		const th = hsl(hex(P.text)).h, nearest = Math.min(...SEVEN.map(([n]) => hueDiff(rd[n].normal.hue, th)));
		say(nearest > 90, "icons-first", `${P.name}: every mid-tone's hue more than 90 degrees from the text colour's ${f1(th)} (the nearest ${f1(nearest)})`);
	}
	if (P.toolbarText) {
		const bh = hsl(hex(P.toolbarText)).h, th = hsl(hex(P.text)).h;
		say(SEVEN.every(([n]) => hueDiff(rd[n].normal.hue, bh) <= 8 && hueDiff(rd[n].normal.hue, th) > 90), "toolbar-1st", `${P.name}: every hue within 8 degrees of the toolbar text colour's ${f1(bh)} and more than 90 from the text colour's ${f1(th)} (` + SEVEN.map(([n]) => f1(rd[n].normal.hue)).join(", ") + ")");
	}
	say(T.standsOut(plan, hex(P.accent)), "stands-out", `${P.name}: the tint's glyphs at lightness ${f1(plan.glyph)} against the circle's ${f1(hsl(hex(P.accent)).l)} (25 points apart: the card wears it)`);
	const b = rd.back.normal;
	say(SEVEN.every(([n]) => Math.abs(rd[n].normal.top - b.top) <= 6 && Math.abs(rd[n].normal.bottom - b.bottom) <= 6), "one-shade", `${P.name}: thirds within 6 points of back's ${f1(b.top)}/${f1(b.bottom)}: ` + SEVEN.map(([n]) => `${n} ${f1(rd[n].normal.top - b.top)}/${f1(rd[n].normal.bottom - b.bottom)}`).join(", "));
	if (dark) {
		say(SEVEN.every(([n]) => rd[n].normal.top - rd[n].normal.bottom >= 4 && Math.sign(rd[n].normal.top - rd[n].normal.bottom) === Math.sign(base[n].normal.top - base[n].normal.bottom)), "shading", `${P.name} (dark): thirds at least 4 points apart, the same way round as with no Persona: ` + SEVEN.map(([n]) => `${n} ${f1(rd[n].normal.top - rd[n].normal.bottom)}`).join(", "));
	} else {
		say(SEVEN.every(([n]) => Math.abs(rd[n].normal.ratio / base[n].normal.ratio - 1) <= 0.1), "shading", `${P.name}: each light ratio within 10 % of its own with no Persona: ` + SEVEN.map(([n]) => `${n} ${f3(rd[n].normal.ratio / base[n].normal.ratio)}`).join(", "));
	}
	// no second look: the picture's opaque pixels are glyph and its clear ones are not, by the 8-level rule against
	// this Persona's circle, the picture's 1 px outline not judged
	let bad = 0, judged = 0;
	for (const [n] of SEVEN) {
		const g = grey[n], s = rd[n].shown, op = new Uint8Array(N * N);
		for (let i = 0; i < N * N; i++) op[i] = g.data[i * 4 + 3] > 128 ? 1 : 0;
		const inner = erode(op), outer = new Uint8Array(N * N);
		for (let y = 0; y < N; y++) for (let x = 0; x < N; x++) { let any = 0; for (let dy = -1; dy <= 1; dy++) for (let dx = -1; dx <= 1; dx++) { const yy = y + dy, xx = x + dx; if (yy >= 0 && xx >= 0 && yy < N && xx < N && op[yy * N + xx]) any = 1; } outer[y * N + x] = any; }
		const cc = px(circ, 0, 16);
		for (let y = 0; y < N; y++) for (let x = 0; x < N; x++) {
			const i = y * N + x, a = g.data[i * 4 + 3];
			if (outer[i] && !inner[i]) continue;              // the outline's 1 px either side
			if (!(a > 128 || a === 0)) continue;             // between: a soft shadow or an edge's blend, not judged
			const p = px(s, x, y), c0 = px(circ, x, y), diff = Math.max(...[0, 1, 2].map(k => Math.abs(p[k] - c0[k]))) > 8;
			judged++; if ((a > 128) !== diff) bad++;
		}
	}
	say(bad === 0, "one-look", `${P.name}: ${judged} pixels judged in the seven pictures, ${bad} where opaque is not glyph or clear is`);
	// R3 under this Persona
	alike("disabled", ["back", "forward", "share"].map(n => ({n, fraction: rd[n].disabled.mean / rd[n].normal.mean, change: rd[n].disabled.mean - rd[n].normal.mean})), dark, "disabled " + (dark ? "less" : "over") + " enabled", P.name);
	alike("pressed", SEVEN.map(([n]) => ({n, fraction: rd[n].pressed.mean / rd[n].normal.mean, change: rd[n].pressed.mean - rd[n].normal.mean})), dark, "pressed " + (dark ? "less" : "over") + " not", P.name);
	report.personas[P.name] = {tint: tintCss, plan, icons: Object.fromEntries(SEVEN.map(([n]) => [n, rd[n].normal]))};
}
// R3's three changes: after each, every icon in the new state and none in the old
// Ink: the card's own decision (standsOut against the framework's circle, no accent) leaves the seven grey, so its bar is
// the bar with no Persona, every glyph pixel within 8 levels
{
	const tint = hex(INK.text), plan = T.plan(tint), worn = T.standsOut(plan, null);
	if (arg("--dump", "")) for (const [n] of SEVEN) { const d = new Array(grey[n].data.length); T.colourise(grey[n].data, d, grey[n].w, grey[n].h, plan); fs.writeFileSync(path.join(arg("--dump", ""), "Ink-" + n + ".rgba"), Buffer.from(Uint8Array.from(d))); }
	say(!worn, "not-worn", `Ink: the tint's glyphs at lightness ${f1(plan.glyph)} against the framework's circle (lightness 14): ${worn ? "WORN" : "left grey"} (under 25 points apart)`);
	let worst = 0;
	for (const [n] of SEVEN) {
		const g = worn ? (() => { const d = new Array(grey[n].data.length); T.colourise(grey[n].data, d, grey[n].w, grey[n].h, plan); return {w: grey[n].w, h: grey[n].h, data: Float64Array.from(d)}; })() : grey[n];
		const s = shown(g, 0, bare), b0 = shown(grey[n], 0, bare);
		for (let y = 0; y < N; y++) for (let x = 0; x < N; x++) if (pos[n][y * N + x]) { const a = px(s, x, y), c = px(b0, x, y); worst = Math.max(worst, ...[0, 1, 2].map(k => Math.abs(a[k] - c[k]))); }
	}
	say(worst <= 8, "ink-grey", `Ink: every glyph pixel within ${worst.toFixed(0)} levels of the bar with no Persona (8 or less)`);
}
const tintOf = n => n === "none" ? null : hex((PERSONAS.find(p => p.name === n).icons || PERSONAS.find(p => p.name === n).toolbarText || PERSONAS.find(p => p.name === n).text));
for (const [from, to] of [["none", "Red"], ["Red", "Blue-icons"], ["Blue-icons", "none"]]) {
	const want = to === "none" ? "grey" : "tint " + tintOf(to).join(","), old = from === "none" ? "grey" : "tint " + tintOf(from).join(",");
	const st = SEVEN.map(([n]) => [n, stateOf(STATES[to][n], base[n].normal, tintOf(to))]);
	say(st.every(([, s]) => s === want && s !== old), "change", `${from} to ${to}: ` + st.map(([n, s]) => `${n} ${s}`).join(", "));
}
if (arg("--json", "")) fs.writeFileSync(arg("--json", ""), JSON.stringify(report, null, 1));
console.log(`${fails} criterion reading(s) failed`);
process.exit(fails ? 1 : 0);
