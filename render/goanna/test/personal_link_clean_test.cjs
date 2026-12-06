// personal_link_clean_test.cjs: each shell's cleanPersonalLink (T-712, cavekit-email-phone-links.md R5) against the
// shared cases (personal-link-clean.json, which the daemon's CleanPersonalLink passes too: personal_link_clean_test.cpp),
// the Email app's own reader (MailtoURIParser.js, as its Composition reads a launch's mailto:) on each cleaned mailto:,
// and the ways each shell opens these addresses (a refused one said and nothing opened, a long body handed on cut).
//
//   node render/goanna/test/personal_link_clean_test.cjs . [path/to/MailtoURIParser.js]
//
// (from Jihad-Browser/; the parser defaults to the Lunacy tree's copy of the Email app). Exits 0 when every check passes.
"use strict";
const fs = require("fs");
const vm = require("vm");
const path = require("path");
const ROOT = path.resolve(process.argv[2] || ".");
const PARSER = process.argv[3] || path.resolve(ROOT, "../../Lunacy/CoreApps/com.palm.app.email/util/Mailto/MailtoURIParser.js");
let fails = 0, passes = 0;
function ok(cond, msg) { if (cond) { passes++; } else { fails++; if (fails <= 40) { console.log("FAIL " + msg); } } }
const text = (t) => (typeof t === "string" ? t : t.map((p) => (typeof p === "string" ? p : p[0].repeat(p[1]))).join(""));
const cases = JSON.parse(fs.readFileSync(path.join(ROOT, "render/goanna/test/personal-link-clean.json"), "utf8")).cases;
const run = (ctx, file) => vm.runInContext(fs.readFileSync(path.join(ROOT, file), "utf8"), ctx, {filename: file});
const WORD = "This link is too long to open.";
const HOLD_WORD = "This link is too long to open from here; tap the link instead.";

// ================= each shell's rule on the cases =================
const shells = {};
{
	const ctx = {enyo: {}};
	vm.createContext(ctx);
	run(ctx, "app/source/util.js");
	shells.enyo = (u, b) => ctx.enyo.uri.cleanPersonalLink(u, b);
}
{
	const kinds = {}, ctx = {enyo: {kind: (d) => { kinds[d.name] = d; }}};
	ctx.window = ctx;
	vm.createContext(ctx);
	run(ctx, "app-mochi/source/JihadWebView.js");
	shells.mochi = (u, b) => kinds.JihadWebView.cleanPersonalLink(u, b);
}
{
	const ctx = {};
	vm.createContext(ctx);
	run(ctx, "app-mojo/app/models/jihad-url.js");
	const JU = vm.runInContext("JihadUrl", ctx);
	shells.mojo = (u, b) => JU.cleanPersonalLink(u, b);
}
const utf8 = (s) => Buffer.byteLength(s, "utf8");
// an address without its body field (always the last)
const head = (u) => { const q = u.indexOf("?"); if (q < 0) { return u; } const m = /[?&]body=/.exec(u.slice(q)); return m ? u.slice(0, q + m.index) : u; };
for (const c of cases) {
	const input = text(c.input), want = c.other ? "" : c.refused ? null : text(c.expected);
	for (const [name, clean] of Object.entries(shells)) {
		const got = clean(input, c.bound);
		ok(got === want, name + " " + c.name + ": got " + JSON.stringify(got && got.slice(0, 200)) + " (" + (got ? utf8(got) : "-") +
			" bytes), want " + JSON.stringify(want && want.slice(0, 200)) + " (" + (want ? utf8(want) : "-") + " bytes)");
		if (want) {
			// cleaned again (as nothing does: the sinks open it as given) never refused, the same but a mailto:'s body
			const again = clean(got, c.bound), shell = clean(got, 8192);
			ok(utf8(got) <= c.bound && again !== null && shell !== null && head(again) === head(got) && head(shell) === head(got) &&
				(/^mailto:/.test(got) || again === got),
				name + " " + c.name + ": inside the bound; cleaned again not refused, the same but a mailto:'s body");
		}
	}
}

// ================= the Email app's reader on each cleaned mailto: =================
let threw = 0;
const appCtx = {decodeURIComponent: (s) => { try { return decodeURIComponent(s); } catch (e) { threw++; throw e; } }, encodeURIComponent};
vm.createContext(appCtx);
vm.runInContext(fs.readFileSync(PARSER, "utf8"), appCtx, {filename: "MailtoURIParser.js"});
const Parser = vm.runInContext("MailtoURIParser", appCtx);
// as Composition._setFromURL: To, Cc and Bcc split at ',' and ';' (an empty one skipped by _addRecipients; the blanks a
// split leaves trimmed here), the subject trimmed (_setSubject), the body as decoded
function appReads(u) {
	threw = 0;
	const p = new Parser(u), list = (s) => s.split(/[,;]/).map((x) => x.trim()).filter((x) => x);
	return {threw, to: list(p.getDecodedTO()), cc: list(p.getDecodedCC()), bcc: list(p.getDecodedBCC()),
		subject: p.getDecodedSubject().trim(), body: p.getDecodedBody()};
}
let mailtos = 0, oldThrew = 0, oldCut = 0;
const same = (a, b) => JSON.stringify(a) === JSON.stringify(b);
for (const c of cases) {
	if (!c.expected || !/^mailto:/.test(text(c.expected))) { continue; }
	const out = text(c.expected), r = appReads(out);
	mailtos++;
	ok(r.threw === 0, "email app " + c.name + ": decodes without a throw");
	// the body as the Email app's RichText gets it: text alone (no '<' but a <br>'s, no '&' but an entity's), no space the
	// RichText would fold (two together, one starting a line) and no tab, the subject one line
	ok(/^(?:[^<>&\r\n\t]|<br>|&(?:amp|lt|gt|quot|#39|nbsp);)*$/.test(r.body) && !/  |^ |<br> /.test(r.body) && !/[\r\n]/.test(r.subject),
		"email app " + c.name + ": the body is text in markup, the subject one line " + JSON.stringify(r.body.slice(0, 120)));
	const names = out.indexOf("?") < 0 ? [] : out.slice(out.indexOf("?") + 1).split("&").map((f) => f.slice(0, f.indexOf("=")));
	ok(names.every((n) => ["to", "cc", "bcc", "subject", "body"].indexOf(n) >= 0) &&
		names.filter((n) => n === "subject").length <= 1 && names.filter((n) => n === "body").length <= 1,
		"email app " + c.name + ": only to, cc, bcc, one subject and one body handed on " + JSON.stringify(names));
	if (c.parts) {
		const want = {to: c.parts.to, cc: c.parts.cc, bcc: c.parts.bcc, subject: text(c.parts.subject).trim(), body: text(c.parts.body)};
		for (const k of ["to", "cc", "bcc", "subject"]) { if (c.app && c.app[k] !== undefined) { want[k] = c.app[k]; } }
		const got = {to: r.to, cc: r.cc, bcc: r.bcc, subject: r.subject, body: r.body};
		ok(same(got, want), "email app " + c.name + ": reads " + JSON.stringify(got).slice(0, 300) + ", want " + JSON.stringify(want).slice(0, 300));
	}
	// fault (1) before T-712: the daemon's raw cut at the bound (jihadBoundedUri), the bytes read back as the card would
	if (/cut at the bound/.test(c.name)) {
		const raw = Buffer.from(text(c.input), "utf8").subarray(0, c.bound).toString("utf8");
		oldCut++;
		if (appReads(raw).threw) { oldThrew++; }
	}
}
ok(mailtos > 300, "the Email app read " + mailtos + " cleaned mailto: addresses");
console.log("the raw cut before T-712: " + oldThrew + " of " + oldCut + " long mailto: bodies made the Email app's decode throw (the whole body shown escaped)");

// ================= each shell's ways to these addresses =================
// A raw address is cleaned once where it enters (the daemon; the card's bar, bookmark, launch); the sink opens what it
// is given and refuses only one too long; the hold menu re-checks the hit test's address at its 4095 bytes.
const LONG = "mailto:a@b.c?subject=Hi&attach=x&body=%3Cb%3E%0A" + "%E2%82%AC".repeat(1000);   // the body cut at 8192
const LONG_CLEAN = shells.enyo(LONG, 8192), HOLD_CLEAN = shells.enyo(LONG, 4095);
const REFUSED = "mailto:" + "a".repeat(9000) + "@b.c?body=x";
const CUT = "mailto:" + "a".repeat(4089);                                         // the hit test's cut, 4096 bytes
// whole in the hold's answer (3007 bytes) but too long at 4095 once each '%' is written %25: refused by the card too
const EXPANDS = "mailto:" + "%".repeat(3000);
// too long at 4095 (each '+' written %2B), not at 8192, its body markup: the hold must refuse it, never open it raw
const INJECT = "mailto:a@b.c?subject=" + "+".repeat(1500) + "&body=%3Cimg%20src%3Dx%20onerror%3Dalert(1)%3E";
const said = [];
ok(LONG_CLEAN && utf8(LONG_CLEAN) <= 8192 && LONG_CLEAN.indexOf("attach") < 0 && LONG_CLEAN.indexOf("body=%26lt%3Bb%26gt%3B%3Cbr%3E%E2%82%AC") > 0 &&
	/%E2%82%AC$/.test(LONG_CLEAN) && utf8(HOLD_CLEAN) <= 4095, "the long address cleaned (8192 and the hold's 4095)");
ok(shells.enyo(INJECT, 4095) === null && shells.enyo(INJECT, 8192) !== null && shells.enyo(EXPANDS, 4095) === null, "the hold's refused cases");
const secret = (l) => /a@b\.c|aaaa|%E2%82%AC|subject|body=|onerror/.test(l);
// each way: [the way, what it is given, what is launched (null: nothing), the word said ("" none)]
const WAYS = [
	["daemon", LONG_CLEAN, LONG_CLEAN, ""],          // the daemon's cleaned handoff: opened as given, never escaped twice
	["bar", LONG, LONG_CLEAN, ""],
	["launch", LONG, LONG_CLEAN, ""],
	["hold", HOLD_CLEAN, HOLD_CLEAN, ""],
	["bar", REFUSED, null, WORD],
	["launch", REFUSED, null, WORD],
	["daemon", REFUSED, null, WORD],                 // never sent so by the daemon; refused all the same
	["hold", CUT, null, HOLD_WORD],
	["hold", EXPANDS, null, HOLD_WORD],
	["hold", INJECT, null, HOLD_WORD],
	["daemon", "rtsp://a.example/v", "rtsp://a.example/v", ""],
];
function wayChecks(shell, go, notify) {
	for (const [way, given, want, word] of WAYS) {
		const r = go(way, given);
		said.push(...r.words);
		ok(same(r.launched, want === null ? [] : [want]) && same(r.words, word ? [word] : []),
			shell + " " + way + " " + JSON.stringify(given.slice(0, 40)) + ": launched " + JSON.stringify(r.launched.map((u) => u.slice(0, 60))) + ", said " + JSON.stringify(r.words));
	}
	for (const front of [true, false]) {   // the daemon's "link-refused": said by the card in front only
		const words = notify(front);
		said.push(...words);
		ok(same(words, front ? [WORD] : []), shell + " link-refused, " + (front ? "in front: said" : "behind: not said") + " " + JSON.stringify(words));
	}
}

(function enyo() {
	const kinds = {}, words = [], launched = [];
	const enyo = {kind: (d) => { kinds[d.name] = d; }, string: {trim: (s) => String(s).replace(/^\s+|\s+$/g, ""), escapeHtml: (s) => s},
		windowParams: {}, log() {}, json: {parse: JSON.parse, stringify: JSON.stringify}, PalmService: "P", palmServices: {application: "a"},
		jihadToast: {show: (k, w) => words.push(w)}};
	const ctx = {enyo, $L: (s) => s, console, setTimeout, clearTimeout, Date, JSON, document: {activeElement: {blur() {}, tagName: "INPUT"}}};
	ctx.window = ctx;
	vm.createContext(ctx);
	for (const f of ["util.js", "AddressInput.js", "URLSearch.js", "Browser.js", "BrowserApp.js"]) { run(ctx, "app/source/" + f); }
	const A = kinds["enyo.BrowserApp"], B = kinds.Browser;
	const go = (way, u) => {
		launched.length = 0; words.length = 0;
		const app = Object.create(A), browser = Object.create(B);
		app.$ = {launchApplicationService: {call: (p) => launched.push(p.target)}, printDialog: {isOpen: false}};
		app.url = "http://page.example/";
		app.isBrowserShowing = () => true; app.gotoView = () => {}; app.browserShown = () => {}; app.closeToaster = () => {};
		browser.doUrlRedirected = (x) => A.openResource.call(app, browser, x);   // the event's handler (onUrlRedirected)
		browser.setUrl = () => { throw new Error("loaded"); };
		if (way === "daemon") { A.openResource.call(app, null, u); }
		else if (way === "bar") { B.goClick.call(browser, null, u); }
		else if (way === "launch") { app.url = u; A.urlChanged.call(app, "http://page.example/"); }
		else { B.contactOpenClick.call(browser, {linkUrl: u}); }
		return {launched: launched.slice(), words: words.slice()};
	};
	wayChecks("enyo", go, (front) => {
		words.length = 0;
		const app = Object.create(A);
		app.$ = {printDialog: {isOpen: false}}; app._cardInFront = front;
		A.gotNotification.call(app, null, {category: "link-refused", text: "long"});
		return words.slice();
	});
})();

(function mochi() {
	const kinds = {}, words = [], bridge = [];
	let subscribed = null;
	const enyo = {kind: (d) => { kinds[d.name] = d; }, log() {}, json: {parse: JSON.parse, stringify: JSON.stringify},
		bind: (o, f) => (typeof f === "string" ? o[f].bind(o) : f.bind(o)),
		jihad: {toast: (k, w) => words.push(w), appId: () => "x", searchUrlFor: (t) => "https://s.example/?q=" + encodeURIComponent(t),
			lunaSubscribe: (u, p, cb) => { subscribed = cb; }}};
	function PalmServiceBridge() {}
	PalmServiceBridge.prototype.call = function(u, p) { bridge.push(JSON.parse(p).target); };
	const ctx = {enyo, console, setTimeout, clearTimeout, Date, JSON, PalmServiceBridge, document: {addEventListener() {}, activeElement: null}};
	ctx.window = ctx;
	vm.createContext(ctx);
	run(ctx, "app-mochi/source/JihadWebView.js");
	run(ctx, "app-mochi/source/JihadBrowser.js");
	const V = kinds.JihadWebView, K = kinds.JihadBrowser;
	const go = (way, u) => {
		bridge.length = 0; words.length = 0;
		const m = Object.create(K), view = Object.create(V);
		view.setUrl = () => { throw new Error("loaded"); };
		m.$ = {view, address: {v: "", getValue() { return this.v; }, setValue(x) { this.v = x; }, hasNode: () => false}};
		m.url = "http://page.example/"; m._committedUrl = m.url;
		m.updateLock = () => {}; m.rememberStartPageDoc = () => {};
		if (way === "daemon") { V.urlRedirected.call(view, u, ""); }
		else if (way === "bar") { K.openUrl.call(m, u); }
		else if (way === "launch") { m.url = u; K.urlChanged.call(m, "http://page.example/"); }
		else { K.holdContactOpen.call(m, {linkUrl: u}); }
		return {launched: bridge.slice(), words: words.slice()};
	};
	wayChecks("mochi", go, (front) => {
		words.length = 0;
		const m = Object.create(K);
		m.$ = {printDialog: {isOpen: () => false}}; m._cardInFront = front;
		K.subscribeNotifications.call(m);
		subscribed({category: "link-refused", text: "long"});
		return words.slice();
	});
})();

(function mojo() {
	const words = [], service = [];
	const Mojo = {Log: {error() {}, info() {}, warn() {}}, Event: {back: "b", command: "c", listen() {}, stopListening() {}, dragStart: "ds", flick: "fl"},
		Menu: {commandMenu: "cm"}, Widget: {}, Char: {enter: 13}};
	const ctx = {Mojo, JihadToast: {show: (k, w) => words.push(w)}, console, setTimeout, clearTimeout, Date, JSON, $L: (s) => s};
	ctx.window = ctx;
	vm.createContext(ctx);
	run(ctx, "app-mojo/app/models/jihad-url.js");
	run(ctx, "app-mojo/app/assistants/main-assistant.js");
	const P = vm.runInContext("MainAssistant.prototype", ctx);
	const go = (way, u) => {
		service.length = 0; words.length = 0;
		const s = Object.create(P);
		s.url = "http://page.example/"; s.addressModel = {value: ""}; s.ADDRESS_ID = "addr"; s.WEB_VIEW_ID = "web";
		s.controller = {get: () => ({mojo: {openURL: () => { throw new Error("loaded"); }, blur() {}}}), modelChanged() {},
			serviceRequest: (url, o) => service.push(o.parameters.target)};
		s.isStartPage = () => false; s.syncCommandMenu = () => {}; s.syncAppMenu = () => {}; s.hideError = () => {};
		if (way === "daemon") { P.handleUrlRedirect.call(s, {url: u}); }
		else if (way === "bar" || way === "launch") { P.openUrl.call(s, u); }   // the bar, a bookmark (a launch: setup, below)
		else { P.openHeldContact.call(s, {linkUrl: u}); }
		return {launched: service.slice(), words: words.slice()};
	};
	wayChecks("mojo", go, (front) => {
		words.length = 0;
		const s = Object.create(P);
		s.cardInFront = front;
		P.handleNotification.call(s, {category: "link-refused", text: "long"});
		return words.slice();
	});
})();

ok(said.length === 21 && !said.some(secret), "no word said holds an address or a body (" + said.length + " words)");

console.log(cases.length + " cases; " + passes + " passed, " + fails + " failed");
process.exit(fails ? 1 : 0);
