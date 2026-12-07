// web_compat_page_console_test.cjs: the page console of components/jihadWebCompat.js (T-721, jihad.compat.consoleHosts)
// checked on this PC: the scrub of a page's words (an address cut to its scheme and host, an escaped one too; a query
// and a run of a=b&c=d pairs; ip= values, IPv4 and IPv6 addresses, emails (also %40, %2540 and past ASCII) and phone-like
// digit runs; mailto:, tel:, sms:, data: and javascript: to their lengths), a script's source (scheme, host, the path's
// length, a .js file's name), the line bound (300 bytes with "compat: ", one line), the two budgets (50 console and 30
// media lines a 10 s, then a line each of how many were not written), which messages reach the log (a named host's page
// only; no style sheet warnings, no info), the console API's calls, the media watch (the element's error with the
// decoder's state, the MediaSource's states, a SourceBuffer's error, the page's throws; the wrappers' names, lengths
// and results as the originals'; nothing more once the pref is emptied), the probe on a named host with trace off
// (scrubbed), the media watch's failure leaving the shims installed, and nothing at all with the pref empty. The
// component runs in a vm with XPCOM stubbed (no Xrays here: what they keep from the page is the engine's); what the
// engine does is the finger scripts tools/device/finger/suite/youtube-live-diag.test and youtube-live-diag-plain.test.
//
//   node render/goanna/test/web_compat_page_console_test.cjs
//
// Exits 0 when every check passes.
"use strict";
const fs = require("fs");
const vm = require("vm");
const path = require("path");

const ROOT = path.join(__dirname, "../../..");
const SRC = fs.readFileSync(path.join(ROOT, "render/goanna/components/jihadWebCompat.js"), "utf8");
let fails = 0, passes = 0;
function ok(cond, msg) { if (cond) passes++; else { fails++; console.log("FAIL " + msg); } }

// ---- a stubbed XPCOM: prefs, the console service, the observer service, the window mediator, a hand-turned clock ----
function world(prefs) {
	const logged = [], timers = [];
	let now = 0;
	const ScriptError = function () {};
	Object.assign(ScriptError, {errorFlag: 0, warningFlag: 1, exceptionFlag: 2, strictFlag: 4, infoFlag: 8});
	const W = {
		logged, listeners: [], observers: {}, windows: {},
		clock: function (ms) {            // the clock moved on by MS: each timer due runs, in order
			const end = now + ms;
			for (;;) {
				timers.sort((a, b) => a.at - b.at);
				const t = timers[0];
				if (!t || t.at > end) break;
				timers.shift(); now = t.at; t.fn();
			}
			now = end;
		},
		scriptError: function (o) { const m = Object.create(ScriptError.prototype); return Object.assign(m, {flags: 0, category: "content javascript", sourceName: "", lineNumber: 0, columnNumber: 0, errorMessage: "", innerWindowID: 0}, o); },
		deliver: function (m) { for (const l of W.listeners) l.observe(m); },
		notify: function (subject, topic) { for (const o of W.observers[topic] || []) o.observe(subject, topic, null); }
	};
	const Services = {
		prefs: {
			getBoolPref: (n) => { if (typeof prefs[n] !== "boolean") throw new Error("no pref"); return prefs[n]; },
			getCharPref: (n) => { if (typeof prefs[n] !== "string") throw new Error("no pref"); return prefs[n]; },
			getIntPref: (n) => { if (typeof prefs[n] !== "number") throw new Error("no pref"); return prefs[n]; },
			addObserver: () => {}
		},
		console: {
			logStringMessage: (s) => logged.push(s),
			registerListener: (l) => W.listeners.push(l),
			unregisterListener: (l) => { W.listeners = W.listeners.filter((x) => x !== l); }
		},
		obs: {
			addObserver: (o, topic) => { (W.observers[topic] = W.observers[topic] || []).push(o); },
			removeObserver: (o, topic) => { W.observers[topic] = (W.observers[topic] || []).filter((x) => x !== o); }
		},
		wm: { getCurrentInnerWindowWithId: (id) => W.windows[id] || null },
		io: { newURI: () => ({}) }
	};
	const ctx = {
		Components: {
			classes: {"@mozilla.org/content/style-sheet-service;1": {getService: () => ({sheetRegistered: () => true, AGENT_SHEET: 0})}},
			interfaces: {nsIScriptError: ScriptError, nsIConsoleListener: {}, nsIObserver: {}, nsISupportsWeakReference: {}, nsIStyleSheetService: {}},
			utils: {
				import: () => {},
				waiveXrays: (o) => o,
				exportFunction: (fn) => fn,
				Sandbox: () => ({}),
				evalInSandbox: (src) => vm.runInNewContext(src),
				getWeakReference: (o) => ({get: () => o}),
				getClassName: (o) => { if (o === null || typeof o !== "object") throw new Error("NS_ERROR_INVALID_ARG"); return o.__class || "Object"; }
			},
			ID: (s) => s
		},
		XPCOMUtils: { generateQI: () => function () { return this; }, generateNSGetFactory: () => function () {} },
		Services,
		setTimeout: (fn, ms) => { timers.push({at: now + (ms || 0), fn}); return timers.length; },
		atob: (s) => Buffer.from(s, "base64").toString("binary"),
		console
	};
	vm.createContext(ctx);
	vm.runInContext(SRC + "\nthis.__t = {PageLog: PageLog, MEDIA_WATCH: MEDIA_WATCH, scrubText: scrubText, srcName: srcName, cutBytes: cutBytes, utf8Len: utf8Len, argText: argText};", ctx, {filename: "jihadWebCompat.js"});
	W.t = ctx.__t;
	W.make = () => new ctx.JihadWebCompat();
	W.page = function (id, host, scheme) {   // an inner window whose top document is on HOST
		W.windows[id] = {top: {document: {documentURIObject: {scheme: scheme || "https", asciiHost: host}}}};
	};
	W.lines = () => logged.filter((s) => s.indexOf("compat: page [") === 0 || s.indexOf("compat: page: ") === 0);
	return W;
}
function bytes(s) { return Buffer.byteLength(s, "utf8"); }
// event targets as the engine's, seen through chrome
function Target(props) { const l = {}; return Object.assign({addEventListener: (t, f) => { (l[t] = l[t] || []).push(f); }, fire: (t) => { for (const f of l[t] || []) f({type: t}); }}, props); }
function Ranges(a) { return {length: a.length, start: (i) => a[i][0], end: (i) => a[i][1]}; }
// a page's MediaSource and SourceBuffer, their methods as long as the engine's (appendBuffer(data) 1, addSourceBuffer(type)
// 1, endOfStream() 0) and refusing a receiver that is not theirs, as the bindings do
function pagePrototypes(list, sb) {
	function MSp() {} function SBp() {}
	MSp.prototype.addSourceBuffer = function addSourceBuffer(type) {
		if (!this || this.__class !== "MediaSource") throw new TypeError("'addSourceBuffer' called on an object that does not implement interface MediaSource.");
		if (/vp9/.test(String(type))) { const e = new Error("unsupported"); e.name = "NotSupportedError"; throw e; }
		const b = list.length ? Target({__class: "SourceBuffer", buffered: Ranges([])}) : sb;
		list[list.length] = b; list.length++; return b;
	};
	MSp.prototype.endOfStream = function endOfStream() {
		if (this === undefined || this === null) throw new TypeError("'endOfStream' called on an object that does not implement interface MediaSource.");
		this.readyState = "ended";
	};
	SBp.prototype.appendBuffer = function appendBuffer(data) { const e = new Error("The quota has been exceeded."); e.name = "QuotaExceededError"; throw e; };
	return {MediaSource: MSp, SourceBuffer: SBp};
}

// ================= the engine's JavaScript: no expression the engine's SpiderMonkey (ES2017) lacks =================
{
	const sec = SRC.slice(SRC.indexOf("// ── The page's console"), SRC.indexOf("function JihadWebCompat()"));
	ok(sec.length > 1000 && !/\(\?<[=!a-z]/i.test(sec) && !/\\p\{/.test(sec), "no lookbehind, named group or \\p{} in the page console's expressions");
	ok(!/[\u2028\u2029\u00a0\uffff]/.test(SRC), "no raw separator or special character in the component's source (escapes only)");
}

// ================= the scrub =================
{
	const t = world({}).t;
	const cases = [
		["Failed to load https://rr3---sn-p5q.googlevideo.com/videoplayback?expire=1&ip=203.0.113.9&id=x for the stream",
			"Failed to load https://rr3---sn-p5q.googlevideo.com/<42 bytes> for the stream"],
		["see http://user:secret@example.com/a/b", "see http://<11 bytes>@example.com/<3 bytes>"],
		["blob:https://m.youtube.com/0b6c6d2a-1c1e-4bb0-9b8a-6ab4b1f9e7e1", "blob:https://m.youtube.com/<36 bytes>"],
		["//cdn.example.net/x.js?v=3 failed", "//cdn.example.net/<8 bytes> failed"],
		["mailto:someone@example.com?subject=hi", "mailto:<30 bytes>"],
		["call tel:+15551234567 now", "call tel:<12 bytes> now"],
		["sms:+15551234567?body=hello", "sms:<23 bytes>"],
		["img data:image/png;base64,iVBORw0KGgo//8AAAA= bad", "img data:<36 bytes> bad"],
		["javascript:alert(1)", "javascript:<8 bytes>"],
		["GET /watch?v=rFZHOHl-L8A&t=5 503", "GET /watch?<17 bytes> 503"],
		["account a.person+tag@mail.example.org locked", "account <29 bytes> locked"],
		["file:///home/user/secret.txt", "file:///<20 bytes>"],
		// F2: what passed unchanged before
		["seg /videoplayback/ip/203.0.113.9/id/x", "seg /videoplayback/ip/<11 bytes>/id/x"],
		["params expire=1&ip=203.0.113.9 sent", "params <23 bytes> sent"],
		["json {\"u\":\"https:\\/\\/rr1.example.com\\/videoplayback?expire=1\\u0026ip=203.0.113.9\"}", "json {\"u\":\"https:\\/\\/rr1.example.com\\/<42 bytes>\"}"],
		["after \\?expire=1&ip=203.0.113.9 end", "after \\?<23 bytes> end"],
		["q expire=1\\u0026ip=203.0.113.9 end", "q <28 bytes> end"],
		["from alice%2540mail.com and bob%40mail.example.org", "from <18 bytes> and <22 bytes>"],
		["idn user@exämple.com and jörg@例え.jp", "idn <17 bytes> and <15 bytes>"],
		["v6 2001:db8::1 and [fe80::1%eth0] and ::ffff:192.0.2.1", "v6 <11 bytes> and [<12 bytes>] and <7 bytes><9 bytes>"],
		["host 192.168.1.5 answered", "host <11 bytes> answered"],
		["call +1 (555) 123-4567 or 555.123.4567 or 5551234567", "call <17 bytes> or <12 bytes> or <10 bytes>"],
		// what must stay: the engine's words, times, a C++ name, short numbers
		["TypeError: a is undefined", "TypeError: a is undefined"],
		["x ? a=1 : b // comment", "x ? a=1 : b // comment"],
		["https://m.youtube.com", "https://m.youtube.com"],
		["NS_ERROR_DOM_MEDIA_FATAL_ERR (0x806e0005) - mozilla::MediaFormatReader::Init()", "NS_ERROR_DOM_MEDIA_FATAL_ERR (0x806e0005) - mozilla::MediaFormatReader::Init()"],
		["at 12:34:56 frame 65536 of 120", "at 12:34:56 frame 65536 of 120"]
	];
	for (const [i, o] of cases) { const got = t.scrubText(i); ok(got === o, "scrub [" + i + "]\n  got  [" + got + "]\n  want [" + o + "]"); }
	// F1: a source is its scheme and host and its path's length; the last segment only when it is a .js file's name
	const src = [
		["https://m.youtube.com/s/player/abc/player_ias.vflset/en_US/base.js?v=1#x", "https://m.youtube.com/<36 bytes>/base.js"],
		["https://m.youtube.com/@alicesmith/videos", "https://m.youtube.com/<18 bytes>"],
		["https://m.youtube.com/watch?v=rFZHOHl-L8A", "https://m.youtube.com/<5 bytes>"],
		["https://u:p@h.example/a.js", "https://h.example/a.js"],
		["https://h.example/u/alice@mail.com.js", "https://h.example/<19 bytes>"],
		["https://h.example/p/5551234567.js", "https://h.example/<15 bytes>"],
		["https://203.0.113.9/x/app.js", "https://<11 bytes>/<1 bytes>/app.js"],
		["data:text/javascript,alert(1)", "data:<24 bytes>"],
		["https://h.example/a.js?q=1 line 2 > eval", "https://h.example/a.js"],
		["blob:https://m.youtube.com/0b6c6d2a-1c1e-4bb0-9b8a-6ab4b1f9e7e1", "blob:https://m.youtube.com/<36 bytes>"],
		["https://m.youtube.com/", "https://m.youtube.com/"],
		["jihad-web-compat-media.js", "jihad-web-compat-media.js"],
		["debugger eval code", "<18 bytes>"],
		["", ""]
	];
	for (const [i, o] of src) { const got = t.srcName(i); ok(got === o, "source [" + i + "] got [" + got + "] want [" + o + "]"); }
	const c = t.cutBytes("é".repeat(400), 292);
	ok(bytes(c) <= 292 && /\.\.\.$/.test(c), "a cut counts UTF-8 bytes and ends in ... (" + bytes(c) + " bytes)");
	ok(t.cutBytes("😀".repeat(100), 21) === "😀😀😀😀...", "a cut never splits a surrogate pair: " + t.cutBytes("😀".repeat(100), 21));
	ok(t.utf8Len("aé€😀\ud800") === 1 + 2 + 3 + 4 + 3, "UTF-8 lengths (a lone surrogate as U+FFFD)");
	ok(t.argText(null) === "null" && t.argText(3) === "3" && t.argText({name: "QuotaExceededError", message: "full"}) === "QuotaExceededError: full",
		"console arguments: null, a number, an error's name and message");
	ok(t.argText({a: 1}) === "[object Object]", "an object without a message is its class, never its contents");
	// F9: no waived read: an object whose message is no string is its class (a Proxy's traps are never asked)
	let trapped = 0;
	const prox = new Proxy({}, {get: (o, k) => (k === "message" ? 5 : undefined), getOwnPropertyDescriptor: () => { trapped++; return undefined; }, getPrototypeOf: () => { trapped++; return null; }});
	ok(t.argText(prox) === "[object Object]" && trapped === 0, "an object is never read past its message: no descriptor and no prototype asked (" + trapped + ")");
}

// ================= the bounds =================
{
	const W = world({"jihad.compat.consoleHosts": "m.youtube.com"});
	W.make();
	W.page(7, "m.youtube.com");
	W.clock(0);
	const long = "x ".repeat(400) + "https://evil.example/a?b=c\n[jihad-bs] load done https://fake";
	W.deliver(W.scriptError({errorMessage: long, flags: 2, innerWindowID: 7, sourceName: "https://m.youtube.com/a.js?k=1", lineNumber: 4, columnNumber: 9}));
	W.clock(0);
	let L = W.lines();
	ok(L.length === 1, "one exception, one line (" + L.length + ")");
	ok(L.every((s) => bytes(s) <= 300), "a line is at most 300 bytes with its compat: (" + L.map(bytes) + ")");
	ok(L.every((s) => !/[\n\r]/.test(s)), "a page's newline writes no line of its own");
	ok(L[0] && L[0].indexOf("compat: page [m.youtube.com] exception https://m.youtube.com/a.js:4:9 x x ") === 0, "the format: " + L[0]);
	W.deliver(W.scriptError({errorMessage: "a\nload done https://fake.example/p?q=1", innerWindowID: 7}));
	W.deliver(W.scriptError({errorMessage: "inline", innerWindowID: 7, sourceName: "https://m.youtube.com/@alicesmith/videos", lineNumber: 1, columnNumber: 2}));
	W.clock(0);
	L = W.lines();
	ok(L[1] === "compat: page [m.youtube.com] error - a load done https://fake.example/<5 bytes>", "newline and address: " + L[1]);
	ok(L[2] === "compat: page [m.youtube.com] error https://m.youtube.com/<18 bytes>:1:2 inline", "an inline script's source: " + L[2]);
	// the console budget: 60 more within the window -> 47 written (50 in all), then one line of the 13 not written
	for (let i = 0; i < 60; i++) W.deliver(W.scriptError({errorMessage: "e" + i, innerWindowID: 7}));
	W.clock(0);
	ok(W.lines().length === 50, "at most 50 console lines in 10 s (" + W.lines().length + ")");
	W.clock(10000);
	L = W.lines();
	ok(L.length === 51 && L[50] === "compat: page: 13 more console line(s) in the last 10 s not written (the bound: 50 a 10 s)", "the drop line: " + L[50]);
	W.deliver(W.scriptError({errorMessage: "after", innerWindowID: 7}));
	W.clock(0);
	ok(W.lines().length === 52 && /error - after$/.test(W.lines()[51]), "a new window writes again");
}

// ================= F3: the media lines' own budget =================
{
	const W = world({"jihad.compat.consoleHosts": "m.youtube.com"});
	const c = W.make();
	W.page(7, "m.youtube.com");
	for (let i = 0; i < 80; i++) W.deliver(W.scriptError({errorMessage: "burst " + i, innerWindowID: 7}));
	const winL = {}, win = {addEventListener: (t, f) => { (winL[t] = winL[t] || []).push(f); }};
	c._watchMedia(win, "m.youtube.com", {}, {});
	const video = Target({localName: "video", namespaceURI: "http://www.w3.org/1999/xhtml", readyState: 0, networkState: 3, currentTime: 0, currentSrc: "",
		error: {code: 4, message: "unsupported"}, mozDebugReaderData: Array.from({length: 40}, (x, i) => "line " + i).join("\n")});
	for (const f of winL.error) f({target: video});
	W.clock(0);
	const isMedia = (s) => /^compat: page \[[^\]]*\] media /.test(s);
	const media = W.lines().filter(isMedia);
	ok(W.lines().filter((s) => / error - burst/.test(s)).length === 50, "the console burst takes its own 50");
	ok(media.length === 17 && /<video> error 4 MEDIA_ERR_SRC_NOT_SUPPORTED/.test(media[0]) && /reader: line 15$/.test(media[16]),
		"the element's error and its 16 decoder lines are written through a console burst (" + media.length + ")");
	ok(media.every((s) => bytes(s) <= 300), "media lines are bounded too");
	for (let i = 0; i < 40; i++) for (const f of winL.error) f({target: video});
	W.clock(10000);
	ok(W.lines().filter(isMedia).length === 30, "at most 30 media lines in 10 s (" + W.lines().filter(isMedia).length + ")");
	ok(W.lines().some((s) => /^compat: page: \d+ more media line\(s\) in the last 10 s not written \(the bound: 30 a 10 s\)$/.test(s)) &&
		W.lines().some((s) => s === "compat: page: 30 more console line(s) in the last 10 s not written (the bound: 50 a 10 s)"), "a drop line for each budget");
}

// ================= which messages =================
{
	const W = world({"jihad.compat.consoleHosts": " M.YouTube.com , ,bad host"});
	W.make();
	W.page(1, "m.youtube.com"); W.page(2, "www.example.com"); W.page(3, "video.m.youtube.com"); W.page(4, "m.youtube.com", "about");
	W.deliver(W.scriptError({errorMessage: "named", innerWindowID: 1, flags: 1, category: "Media"}));
	W.deliver(W.scriptError({errorMessage: "other host", innerWindowID: 2}));
	W.deliver(W.scriptError({errorMessage: "subdomain", innerWindowID: 3}));
	W.deliver(W.scriptError({errorMessage: "not http", innerWindowID: 4}));
	W.deliver(W.scriptError({errorMessage: "no window", innerWindowID: 0}));
	W.deliver(W.scriptError({errorMessage: "gone window", innerWindowID: 99}));
	W.deliver(W.scriptError({errorMessage: "css", innerWindowID: 1, flags: 1, category: "CSS Parser"}));
	W.deliver(W.scriptError({errorMessage: "info", innerWindowID: 1, flags: 8}));
	W.deliver({message: "a plain message"});
	const ev = (level, args, inner) => ({wrappedJSObject: {level, arguments: args, innerID: inner, filename: "https://m.youtube.com/s/x.js?v=2", lineNumber: 3, columnNumber: 7}});
	W.notify(ev("error", ["player", {name: "NotAllowedError", message: "play() failed"}], 1), "console-api-log-event");
	W.notify(ev("warn", ["slow https://a.example/b?c=d"], 1), "console-api-log-event");
	W.notify(ev("log", ["chatter"], 1), "console-api-log-event");
	W.notify(ev("error", ["elsewhere"], 2), "console-api-log-event");
	W.notify(ev("error", ["chrome"], "jsm"), "console-api-log-event");
	W.clock(0);
	const L = W.lines();
	ok(L.length === 4, "four of the fourteen reach the log (" + L.length + ")\n  " + L.join("\n  "));
	ok(L[0] === "compat: page [m.youtube.com] warning (Media) - named", "an engine warning and its category: " + L[0]);
	ok(L[1] === "compat: page [video.m.youtube.com] error - subdomain", "a named host takes its subdomains: " + L[1]);
	ok(L[2] === "compat: page [m.youtube.com] console.error https://m.youtube.com/<1 bytes>/x.js:3:7 player NotAllowedError: play() failed", "console.error: " + L[2]);
	ok(L[3] === "compat: page [m.youtube.com] console.warn https://m.youtube.com/<1 bytes>/x.js:3:7 slow https://a.example/<5 bytes>", "console.warn: " + L[3]);
	W.clock(4000);
	ok(W.logged.some((s) => s === "compat: page console on for m.youtube.com (a line at most 300 bytes, at most 50 console and 30 media lines a 10 s, an address cut to its host)"),
		"the bridge says it is on, and for which hosts");
}

// ================= off by default, and off at run time =================
{
	const W = world({});
	const c = W.make();
	W.page(1, "m.youtube.com");
	W.deliver(W.scriptError({errorMessage: "x", innerWindowID: 1}));
	W.clock(5000);
	ok(W.listeners.length === 0 && !(W.observers["console-api-log-event"] || []).length, "no listener and no observer with the pref empty");
	ok(W.lines().length === 0 && !W.logged.some((s) => /page console/.test(s)), "nothing written with the pref empty");
	let watched = 0;
	c._watchMedia = () => { watched++; };
	c._enabled = false;
	c._onDocument({documentURIObject: {scheme: "https", asciiHost: "m.youtube.com"}, defaultView: {}});
	ok(watched === 0, "no media watch with the pref empty");
	// named, a page watched, then the pref emptied (F8): its listeners gone, and the media lines of the page already
	// loaded stop too (its MediaSource's events, the element's error, the page's wrappers)
	const prefs = {"jihad.compat.consoleHosts": "m.youtube.com"};
	const W2 = world(prefs), c2 = W2.make();
	const list = Target({length: 0}), sb = Target({__class: "SourceBuffer", buffered: Ranges([[0, 4]])}), ms = Target({__class: "MediaSource", readyState: "closed", duration: NaN, sourceBuffers: list});
	const page = pagePrototypes(list, sb);
	const winL = {}, win = {addEventListener: (t, f) => { (winL[t] = winL[t] || []).push(f); }};
	c2._watchMedia(win, "m.youtube.com", {}, page);
	const video = Target({localName: "video", namespaceURI: "http://www.w3.org/1999/xhtml", mozMediaSourceObject: ms, readyState: 0, networkState: 2, currentTime: 0, currentSrc: "", error: {code: 3, message: "x"}, mozDebugReaderData: ""});
	for (const f of winL.loadstart) f({target: video});
	W2.clock(0);
	const before = W2.lines().length;
	prefs["jihad.compat.consoleHosts"] = "";
	c2.observe(null, "nsPref:changed", "jihad.compat.consoleHosts");
	ok(W2.listeners.length === 0 && !(W2.observers["console-api-log-event"] || []).length && W2.logged.indexOf("compat: page console off") >= 0, "an emptied pref takes the listeners away");
	ms.readyState = "open"; ms.fire("sourceopen");
	page.MediaSource.prototype.addSourceBuffer.call(ms, "video/mp4");
	try { page.SourceBuffer.prototype.appendBuffer.call(sb, {byteLength: 1}); } catch (e) {}
	for (const f of winL.error) f({target: video});
	for (const f of winL.loadstart) f({target: video});
	W2.clock(0);
	ok(before === 1 && W2.lines().length === before, "no media line once the pref is emptied (" + before + " before, " + W2.lines().length + " after)");
}

// ================= the media watch =================
{
	const W = world({"jihad.compat.consoleHosts": "m.youtube.com"});
	const c = W.make();
	const list = Target({length: 0});
	const ms = Target({__class: "MediaSource", readyState: "closed", duration: NaN, sourceBuffers: list});
	const sb = Target({__class: "SourceBuffer", buffered: Ranges([[0, 30.04]])});
	const video = Target({localName: "video", namespaceURI: "http://www.w3.org/1999/xhtml", mozMediaSourceObject: ms, readyState: 1, networkState: 2, currentTime: 61.25,
		currentSrc: "blob:https://m.youtube.com/0b6c6d2a-1c1e-4bb0-9b8a-6ab4b1f9e7e1", error: null,
		mozDebugReaderData: "audio decoder: ffmpeg audio decoder\nvideo decoder: ffvpx video decoder\nhardware video decoding: disabled\nBuffered: ranges=[(0.000000, 30.040000)]\n"});
	const page = pagePrototypes(list, sb);
	const orig = {append: page.SourceBuffer.prototype.appendBuffer, add: page.MediaSource.prototype.addSourceBuffer, end: page.MediaSource.prototype.endOfStream};
	const winListeners = {};
	const win = {addEventListener: (t, f, capture) => { ok(capture === true, t + " is listened to in the capture phase"); (winListeners[t] = winListeners[t] || []).push(f); }};
	c._watchMedia(win, "m.youtube.com", {}, page);
	// F6: each wrapper as its original looks: its name and length, a method (no prototype, not a constructor)
	for (const [o, n] of [[page.SourceBuffer.prototype, "appendBuffer"], [page.MediaSource.prototype, "addSourceBuffer"], [page.MediaSource.prototype, "endOfStream"]]) {
		const fn = o[n], was = orig[{appendBuffer: "append", addSourceBuffer: "add", endOfStream: "end"}[n]];
		let constructs = true; try { new fn(); } catch (e) { constructs = !(e instanceof Error && /not a constructor/.test(e.message)); }
		ok(fn !== was && fn.name === was.name && fn.length === was.length && !Object.prototype.hasOwnProperty.call(fn, "prototype") && !constructs,
			n + ": name " + fn.name + ", length " + fn.length + " (the original's " + was.length + "), prototype " + Object.prototype.hasOwnProperty.call(fn, "prototype") + ", constructs " + constructs);
	}
	ok(page.MediaSource.prototype.endOfStream.length === 0, "endOfStream takes no declared parameter");
	for (const f of winListeners.loadstart) f({target: {localName: "img", namespaceURI: "http://www.w3.org/1999/xhtml"}});
	for (const f of winListeners.loadstart) f({target: video});
	ms.readyState = "open"; ms.fire("sourceopen");
	// the page adds a buffer through its (wrapped) prototype: it gets its own SourceBuffer back
	const made = page.MediaSource.prototype.addSourceBuffer.call(ms, 'video/mp4; codecs="avc1.4d401e"');
	ok(made === sb, "addSourceBuffer returns the page's own SourceBuffer");
	list.fire("addsourcebuffer");
	let threw = "";
	try { page.SourceBuffer.prototype.appendBuffer.call(made, {byteLength: 65536}); } catch (e) { threw = e.name; }
	try { page.MediaSource.prototype.addSourceBuffer.call(ms, "video/webm; codecs=vp9"); } catch (e) { threw += " " + e.name; }
	// F7: a type that is an object is never made a string (its toString is the page's)
	let toStrings = 0;
	const typeObj = {toString: () => { toStrings++; return "video/mp4"; }};
	const second = page.MediaSource.prototype.addSourceBuffer.call(ms, typeObj);
	ok(second !== sb && second === list[1], "a second addSourceBuffer returns the page's second SourceBuffer");
	page.MediaSource.prototype.endOfStream.call(ms, "decode");
	sb.fire("error");
	ms.fire("sourceended");
	video.error = {code: 3, message: "NS_ERROR_DOM_MEDIA_FATAL_ERR (0x806e0005) - failed at https://rr1.example/v?x=1"};
	for (const f of winListeners.error) f({target: video});
	for (const f of winListeners.error) f({target: {localName: "img", namespaceURI: "http://www.w3.org/1999/xhtml"}});
	W.clock(0);
	ok(toStrings === 1, "an object type's toString called once, by the original's own conversion, never by the watch (" + toStrings + ")");
	const L = W.lines().map((s) => s.replace("compat: page [m.youtube.com] media ", ""));
	const want = [
		"MediaSource 1 on a <video>: readyState closed",
		"MediaSource 1 sourceopen: readyState open, duration NaN, 0 SourceBuffer(s)",
		'MediaSource 1 SourceBuffer 0 made by addSourceBuffer(video/mp4; codecs="avc1.4d401e")',
		"MediaSource 1 SourceBuffer 0 appendBuffer threw QuotaExceededError: The quota has been exceeded. (65536 bytes; buffered 0.0-30.0)",
		"MediaSource 1 addSourceBuffer(video/webm; codecs=vp9) threw NotSupportedError: unsupported",
		"MediaSource 1 SourceBuffer 1 made by addSourceBuffer([object])",
		"MediaSource 1 endOfStream(decode) called: readyState now ended",
		"MediaSource 1 SourceBuffer 0 error: an append the engine could not use (buffered 0.0-30.0, readyState ended)",
		"MediaSource 1 sourceended: readyState ended, duration NaN, 2 SourceBuffer(s)",
		"<video> error 3 MEDIA_ERR_DECODE, readyState 1, networkState 2, at 61.3 s, MediaSource 1 ended | message NS_ERROR_DOM_MEDIA_FATAL_ERR (0x806e0005) - failed at https://rr1.example/<5 bytes> | src blob:https://m.youtube.com/<36 bytes>",
		"reader: audio decoder: ffmpeg audio decoder",
		"reader: video decoder: ffvpx video decoder",
		"reader: hardware video decoding: disabled",
		"reader: Buffered: ranges=[(0.000000, 30.040000)]"
	];
	ok(threw === "QuotaExceededError NotSupportedError", "the page's throws reach the page unchanged: " + threw);
	ok(L.length === want.length, "the media lines: " + L.length + " of " + want.length + "\n  " + L.join("\n  "));
	for (let i = 0; i < want.length; i++) ok(L[i] === want[i], "media line " + i + "\n  got  [" + L[i] + "]\n  want [" + want[i] + "]");
}

// ================= F7: the page sees what the original gives, whatever the watch does =================
{
	const W = world({});
	const list = Target({length: 0}), sb = Target({__class: "SourceBuffer", buffered: Ranges([])}), ms = Target({__class: "MediaSource", readyState: "open", sourceBuffers: list});
	const page = pagePrototypes(list, sb);
	const throwing = () => { throw new Error("Permission denied to pass object to exported function"); };
	vm.runInNewContext(W.t.MEDIA_WATCH)(page, throwing);
	let r = page.MediaSource.prototype.addSourceBuffer.call(ms, "video/mp4");
	ok(r === sb, "a throwing out(): addSourceBuffer still returns the page's SourceBuffer");
	let e1 = null; try { page.MediaSource.prototype.endOfStream.call(undefined); } catch (e) { e1 = e; }
	ok(e1 instanceof TypeError && /does not implement interface MediaSource/.test(e1.message), "endOfStream.call(undefined): the original's TypeError (" + (e1 && e1.message) + ")");
	let e2 = null; try { page.SourceBuffer.prototype.appendBuffer.call(sb, new ArrayBuffer(4)); } catch (e) { e2 = e; }
	ok(e2 && e2.name === "QuotaExceededError", "a throwing out(): appendBuffer's own error reaches the page (" + (e2 && e2.name) + ")");
	let e3 = null; try { page.MediaSource.prototype.addSourceBuffer.call(ms, "video/webm; codecs=vp9"); } catch (e) { e3 = e; }
	ok(e3 && e3.name === "NotSupportedError", "a throwing out(): addSourceBuffer's own error reaches the page");
	ok(page.MediaSource.prototype.endOfStream.call(ms) === undefined && ms.readyState === "ended", "endOfStream's result and effect as the original's");
}

// ================= F4/F5: the probe on a named host with trace off, scrubbed and bounded =================
{
	const prefs = {"jihad.compat.consoleHosts": "m.youtube.com", "jihad.compat.trace": false, "jihad.youtube.lite": false, "jihad.youtube.stopAutoplay": false};
	const W = world(prefs), c = W.make();
	const mk = (host) => { const w = {closed: false, addEventListener: () => {}, document: {documentURIObject: {scheme: "https", asciiHost: host}}}; w.top = w; return w; };
	const yt = mk("m.youtube.com"), other = mk("www.example.com");
	c._onDocument({documentURIObject: yt.document.documentURIObject, defaultView: yt});
	c._onDocument({documentURIObject: other.document.documentURIObject, defaultView: other});
	const probe = "'status=UNPLAYABLE | reason=Something went wrong | debug error=fmt.unplayable from 203.0.113.9 for alice@mail.com ' + 'x'.repeat(400)";
	prefs["jihad.compat.probe"] = Buffer.from(probe).toString("base64");
	c.observe(null, "nsPref:changed", "jihad.compat.probe");
	const P = W.logged.filter((s) => s.indexOf("compat: probe [") === 0);
	ok(P.length === 1 && P[0].indexOf("compat: probe [m.youtube.com] status=UNPLAYABLE | reason=Something went wrong | debug error=fmt.unplayable from <11 bytes> for <14 bytes> x") === 0,
		"trace off: the probe runs on the named host only, its answer scrubbed (" + P.length + "): " + P[0]);
	ok(P.every((s) => bytes(s) <= 300), "the named host's probe answer is at most 300 bytes");
	// F10: the media watch failing leaves the shims installed and says so
	const prefs2 = {"jihad.compat.consoleHosts": "m.youtube.com", "jihad.youtube.lite": false, "jihad.youtube.stopAutoplay": false};
	const W2 = world(prefs2), c2 = W2.make();
	const bad = mk("m.youtube.com");
	bad.addEventListener = () => { throw new Error("no listeners here"); };
	c2._onDocument({documentURIObject: bad.document.documentURIObject, defaultView: bad});
	ok(c2._documents === 1 && typeof bad.reportError === "function", "the shims were installed though the media watch failed");
	ok(W2.logged.some((s) => /^compat: page media watch failed on m\.youtube\.com: Error: no listeners here$/.test(s)) && !W2.logged.some((s) => /shims failed/.test(s)),
		"the media watch's failure is its own line, not the shims'");
}

console.log((fails ? "FAILED " + fails : "ok") + ": " + passes + " checks passed");
process.exit(fails ? 1 : 0);
