// Copyright 2026 NotAlexNoyle.
// Licensed under the Apache License, Version 2.0; see ../../LICENSE.
//
// JihadWebView — the Enyo 2 equivalent of the Enyo 1.0 BasicWebView, bound to
// the UNCHANGED BrowserAdapter NPAPI plugin. Enyo 2 ships no BasicWebView, so
// this kind renders the plugin <object> itself and mirrors BasicWebView's
// lifecycle (SDK: enyo/1.0/framework/source/palm/controls/BasicWebView.js):
// call queue, connect handshake, touch registration, VKB/editor focus.
//
// SELF-CONTAINED ENGINE ROUTING: the plugin MIME is
// application/x-jihad-browser-mochi — THIS VARIANT'S OWN MIME, not the Enyo
// variant's and not the stock application/x-palm-browser. LunaSysMgr therefore
// loads the Mochi variant's own adapter shim (BrowserAdapterJihadMochi.so ->
// BrowserServer at /tmp/yapserver.jihad-browser-mochi); the Enyo variant
// (application/x-jihad-browser -> /tmp/yapserver.jihad-browser) and the stock
// browser (application/x-palm-browser -> /tmp/yapserver.browser) are untouched,
// so all three coexist. Per cavekit-device-build.md R7 / plan-variant-identity.md
// every variant owns a complete, independent stack — sharing one MIME/adapter
// with the Enyo variant is exactly the co-ownership R7 removes. The Enyo-1.0
// sibling does the equivalent swap in ../../app/source/JihadEngineOverride.js
// with ITS own MIME.
//
// CONTRACT INVARIANT (cavekit-ipc-contract R1, cavekit-mochi-ui R3): the public
// callBrowserAdapter(method, args) proxy is the ONLY app-facing adapter surface,
// and the set of method names the app routes through it is identical to the Enyo
// 1.0 app (Browser.js) — no additions, no renames. WebView-internal plugin calls
// (openURL, setPageIdentifier, connectBrowserServer, the initView setup, viewport
// sizing) go through the private _call()/_invoke() path straight to the node —
// exactly as the Enyo 1.0 BasicWebView keeps those out of the app's own call set.

enyo.kind({
	name: "JihadWebView",
	kind: "enyo.Control",
	// The NPAPI plugin element. `type` selects THIS VARIANT'S adapter (its own
	// self-contained MIME, declared here and nowhere else — the three variants are
	// independent packages and none imports another's constants); tabIndex makes
	// the <object> focusable so webOS WebKit routes key/VKB input into it
	// (BasicWebView.domAttributes).
	tag: "object",
	attributes: {
		type: "application/x-jihad-browser-mochi",
		tabindex: 0
	},
	// -webkit-transform:translate3d promotes the plugin to its own layer, as
	// BasicWebView does; display:block so it fills the fittable row.
	style: "display: block; -webkit-transform: translate3d(0,0,0);",
	published: {
		//* Current page URL. Setting it navigates (queued until the adapter is
		//* connected, then flushed).
		url: "",
		//* Page identifier assigned by the window manager; consumed at connect
		//* time (BasicWebView _connect -> node.setPageIdentifier).
		identifier: ""
	},
	events: {
		onLoadStarted: "",
		onLoadProgress: "",
		onLoadStopped: "",
		//* {title, url, canGoBack, canGoForward} — any field may be absent.
		onPageInfoChanged: "",
		onServerConnected: "",
		//* BrowserServer went away (daemon restart/crash).
		onServerDisconnected: "",
		//* {identifier} — the engine created a page for a link with a target /
		//* window.open; the shell binds it to a new card.
		onNewPage: "",
		//* {focused, fieldType, fieldActions}
		onEditorFocusChanged: "",
		//* Engine `<select>` popup (adapter msgPopupMenuShow -> "showPopupMenu").
		//* {id, items: [{text, isEnabled, ...}], selectedIdx, rect?} — items is the
		//* daemon's isis-shape list; rect (card px, Jihad-additive) anchors the list
		//* under the tapped box. The shell presents and replies via
		//* callBrowserAdapter("selectPopupMenuItem", [id, idx]) (idx -1 = dismissed).
		onOpenSelect: "",
		//* Engine-driven JS dialogs (adapter callbacks). The shell presents them
		//* and answers via sendDialogResponse below. {message} / {message,
		//* defaultValue} / {host, code, certFile}.
		onDialogAlert: "",
		onDialogConfirm: "",
		onDialogPrompt: "",
		onDialogSSLConfirm: "",
		onDialogUserPassword: "",
		//* A download the PAGE started (the engine saves the file itself and reports it):
		//* {url} / {url, received, total} / {url, mimeType, path} / {url, message}.
		onDownloadStart: "",
		onDownloadProgress: "",
		onDownloadFinished: "",
		onDownloadError: "",
		//* The user held a finger on a link or an image:
		//* {linkUrl, linkText, imageUrl, altText, pageX, pageY}. Fired only for those two;
		//* any other hold is left to the engine.
		onHold: "",
		//* The user held on anything else. The hold is left to the engine, which answers
		//* with a "page-hold" notification saying what it found; the shell opens the page
		//* menu on that. This event only tells the shell an answer is on its way.
		onPageHold: "",
		onPageTap: "",
		//* T-683 (cavekit-login-autofill.md R1): the daemon's word on this card's offer to save a login, {word}:
		//* "save", "update" or "none" (the adapter's actionData; components/jihadLogins.js, LoginOffer: the wire)
		onLoginOffer: "",
		//* A load failed: {code, url, message}. What the view shows now is the engine's
		//* error page under the address that failed.
		onLoadFailed: ""
	},

	// --- lifecycle ----------------------------------------------------------
	create: function() {
		this.inherited(arguments);
		this._callQueue = [];
		this._serverConnected = false;
	},
	rendered: function() {
		this.inherited(arguments);
		var node = this.hasNode();
		if (node) {
			// The adapter dispatches page callbacks by invoking methods by name
			// on the plugin node's `eventListener` property; point it at this
			// control (BasicWebView.rendered).
			node.eventListener = this;
			// webOS WebKit only forwards touch to the NPAPI adapter if the DOM
			// touch events are registered on the plugin node (BasicWebView).
			this._touchBind = this._touchBind || enyo.bind(this, "touchHandler");
			node.addEventListener("touchstart", this._touchBind);
			node.addEventListener("touchmove", this._touchBind);
			node.addEventListener("touchend", this._touchBind);
			// Lower the VKB when the plugin loses focus (BasicWebView blur).
			this._blurBind = this._blurBind || enyo.bind(this, "blurHandler");
			node.addEventListener("blur", this._blurBind);
			// The flicks that begin on this view go to the adapter's kinetic scroller (below).
			enyo.jihadFlickView = this;
			if (this.adapterReady()) {
				this.connect();
			}
		}
	},
	destroy: function() {
		this._callQueue = null;
		var node = this.hasNode();
		if (node) {
			node.eventListener = null;
		}
		this.inherited(arguments);
	},
	touchHandler: function() {
		// nop — registration alone is what routes touch into the adapter.
	},
	blurHandler: function() {
		if (window.PalmSystem) {
			window.PalmSystem.editorFocused(false, 0, 0);
		}
	},
	//* BasicWebView.flickHandler: the flick's velocity to the adapter's kinetic scroller.
	flickHandler: function(inEvent) {
		// Whole numbers, as LunaSysMgr's own flicks are (the scroller works in pixels).
		if (inEvent && typeof inEvent.xVel === "number" && typeof inEvent.yVel === "number") {
			this._call("handleFlick", [Math.round(inEvent.xVel), Math.round(inEvent.yVel)]);
		}
	},

	// --- connect handshake (mirrors BasicWebView) ---------------------------
	//* The plugin is usable once its scriptable openURL method exists; hidden
	//* views expose no methods until adapterInitialized fires.
	adapterReady: function() {
		var node = this.hasNode();
		return !!(node && node.openURL);
	},
	// (adapter callback) fired when a view that started hidden becomes ready.
	adapterInitialized: function() {
		this._serverConnected = false;
		this.connect();
	},
	connect: function() {
		if (this.adapterReady() && !this._serverConnected) {
			try {
				this.node.setPageIdentifier(this.identifier || this.id);
				this.node.connectBrowserServer();
			} catch (e) {
				// Expected while BrowserServer is still starting up; a later
				// call or adapterInitialized retries.
			}
		}
	},
	// (adapter callback) BrowserServer connected: run first-view setup, flush
	// everything queued before we were ready, then notify the shell.
	serverConnected: function() {
		this._serverConnected = true;
		this.initView();
		this._flushQueue();
		this.doServerConnected();
	},
	// (adapter callback) BrowserServer went away — the daemon exited or crashed
	// (BrowserAdapter notifies once per disconnect). BasicWebView.
	// browserServerDisconnected does the same: drop the connected flag so later
	// calls QUEUE and connect() is retried, instead of being fired at a dead
	// socket and silently lost until the card is relaunched.
	browserServerDisconnected: function() {
		this._serverConnected = false;
		this.doServerDisconnected();
		this.connect();
	},
	//* First-view setup, matching BasicWebView.initView (the pieces the shell
	//* needs). These are frozen-contract adapter methods, invoked node-directly
	//* via _call so they never enter the app-facing callBrowserAdapter set.
	initView: function() {
		if (!this.adapterReady() || !this._serverConnected) {
			return;
		}
		this._call("interrogateClicks", [false]);
		this._call("setShowClickedLink", [true]);
		this._call("pageFocused", [true]);
		this.updateViewportSize();
		this.urlChanged();
		this.registerSystemHandoffs();
	},
	// --- the system's URL handoffs (2026-11-28; cavekit-navigation-events.md R6) --------------------
	//* mailto: to Email, tel: to the Phone and the rest, from /usr/palm/command-resource-handlers.json, which an app
	//* under /media/cryptofs may not read (Enyo 1's own read is refused: "Unexpected end of input" at every Enyo launch).
	//* This shell registered none. The daemon's service answers with the file (systemRedirects); each rule goes to the
	//* engine as Enyo 1's gotSystemRedirects sends it (the browser's own app and com.palm.app.browser left out of the
	//* commands), by the variable-method path, so the audited callBrowserAdapter set is not widened. Once per card:
	//* the adapter keeps the rules and sends them again when it reconnects. Asked again five times 2 s apart while the
	//* daemon has not registered its service yet.
	registerSystemHandoffs: function(inTry) {
		if (this._handoffsSent || !window.PalmServiceBridge) { return; }
		var self = this, n = inTry || 0, req = new PalmServiceBridge();
		this._handoffsReq = req;   // kept: a bridge collected before its answer never answers
		this._handoffsCallback = req.onservicecallback = function(inText) {   // the function kept too: JihadServices.js, keepCallback
			self._handoffsReq = null;
			var r = null, h, i, f, me = enyo.jihad.appId(), count = 0;
			try { r = JSON.parse(inText); } catch (e) {}
			h = r && r.returnValue && r.handlers;
			if (!h) {
				if (n < 5) { setTimeout(function() { self.registerSystemHandoffs(n + 1); }, 2000); }
				return;
			}
			if (self._handoffsSent) { return; }
			self._handoffsSent = true;
			for (i = 0; h.redirects && (f = h.redirects[i]); i++) {
				if (f.url && f.appId && f.appId !== me) { self._call("addUrlRedirect", [f.url, true, f.appId, 0]); count++; }
			}
			for (i = 0; h.commands && (f = h.commands[i]); i++) {
				if (f.url && f.appId && f.appId !== me && f.appId !== "com.palm.app.browser") { self._call("addUrlRedirect", [f.url, true, f.appId, 1]); count++; }
			}
			enyo.log("[Jihad] the system's handoffs registered: " + count);
		};
		req.call("palm://net.riverstonerelay.jihadBrowserMochi/systemRedirects", "{}");
	},
	//* T-712 (cavekit-email-phone-links.md R5): the address a mailto:, sms: or tel: link's app is handed, within inBound
	//* bytes of UTF-8; "" for any other address, null when it cannot fit without its body (refused: say so, open
	//* nothing). The daemon's rule (render/goanna/JihadLinkParts.h CleanPersonalLink and the reading of ReadLinkParts it
	//* rests on), the same output for the same input: render/goanna/test/personal-link-clean.json holds the cases both
	//* pass. A mailto: is rebuilt from what the hold menu reads: the to addresses alone (one holding ',' or ';' left out:
	//* the Email app would divide it), cc, bcc, the first subject (a run of control characters one space) and the first
	//* body, escaped as encodeURIComponent does ('@' kept in an address); the body as text in com.palm.app.email's markup
	//* (& < > " ' as entities, each line break <br>, a tab and a space after a space or at a line's start &nbsp;:
	//* Compose.js puts it into a RichText as HTML, where a page's <img onerror> would run). Read only as far as the
	//* bound: recipients past it, or a list longer than four times it, refuse the address. An sms: keeps its numbers and first body as
	//* written, a '%' without two hex digits %25 and escapes that are not UTF-8 %EF%BF%BD; a tel: all of it; a '#' ends a
	//* mailto: or sms:. The body, last, is cut to fit at a whole character.
	cleanPersonalLink: function(inUrl, inBound) {
		var s = String(inUrl || ""), m = /^(mailto|tel|sms):/i.exec(s);
		if (!m) {
			return "";
		}
		var utf8 = function(t) {   // t's bytes in UTF-8
			var n = 0, i, c;
			for (i = 0; i < t.length; i++) {
				c = t.charCodeAt(i);
				if (c < 0x80) { n += 1; }
				else if (c < 0x800) { n += 2; }
				else if (c >= 0xD800 && c <= 0xDBFF && (t.charCodeAt(i + 1) & 0xFC00) === 0xDC00) { n += 4; i++; }
				else { n += 3; }
			}
			return n;
		};
		var scheme = m[1].toLowerCase(), rest = s.slice(m[0].length);
		if (scheme === "tel") {   // as written
			return utf8("tel:" + rest) <= inBound ? "tel:" + rest : null;
		}
		var escAt = function(t, k) {   // the byte of an escape at t[k], or -1
			var h = t.substr(k + 1, 2);
			return t.charAt(k) === "%" && k + 2 < t.length && /^[0-9A-Fa-f]{2}$/.test(h) ? parseInt(h, 16) : -1;
		};
		var lead = function(b) {   // the bytes that follow a first byte and the next one's range (the daemon's Decode)
			if (b >= 0xC2 && b <= 0xDF) { return [1, 0x80, 0xBF]; }
			if (b === 0xE0) { return [2, 0xA0, 0xBF]; }
			if ((b >= 0xE1 && b <= 0xEC) || b === 0xEE || b === 0xEF) { return [2, 0x80, 0xBF]; }
			if (b === 0xED) { return [2, 0x80, 0x9F]; }
			if (b === 0xF0) { return [3, 0x90, 0xBF]; }
			if (b >= 0xF1 && b <= 0xF3) { return [3, 0x80, 0xBF]; }
			if (b === 0xF4) { return [3, 0x80, 0x8F]; }
			return null;
		};
		var fields = function(t, f) {   // each name=value of a query, the name's escapes undone and in small letters
			var a2 = 0, z, p, eq, name, i, b, x;
			for (; a2 <= t.length; a2 = z + 1) {
				z = t.indexOf("&", a2);
				if (z < 0) { z = t.length; }
				p = t.slice(a2, z); eq = p.indexOf("=");
				if (!p || eq === 0) { continue; }
				name = eq < 0 ? p : p.slice(0, eq);
				// a name with an escape past ASCII, or longer than any of the five can be written (21), is none of them
				for (i = 0, b = ""; i < name.length && name.length <= 21; i++) {
					x = escAt(name, i);
					if (x >= 0x80) { b = ""; break; }
					if (x >= 0) { b += String.fromCharCode(x); i += 2; } else { b += name.charAt(i); }
				}
				f(b.replace(/[A-Z]/g, function(c) { return c.toLowerCase(); }), eq < 0 ? "" : p.slice(eq + 1));
			}
		};
		var hash = rest.indexOf("#"), q, head, body = "", any = false, i;
		if (hash >= 0) { rest = rest.slice(0, hash); }
		var field = function(inName) { head += (any ? "&" : "?") + inName + "="; any = true; };
		if (scheme === "sms") {
			// as written, a '%' without two hex digits %25 and escapes that are not UTF-8 %EF%BF%BD: [the text, its bytes]
			var clean = function(t, max) {
				var out = "", used = 0, k = 0, n = t.length, c, b, j, r, L, lo, hi, tok, size;
				while (k < n) {
					c = t.charCodeAt(k);
					if (c === 0x25) {
						b = escAt(t, k);
						if (b < 0) { tok = "%25"; j = k + 1; }
						else if (b < 0x80) { tok = t.substr(k, 3); j = k + 3; }
						else {
							L = lead(b); j = k + 3; r = 0;
							for (lo = L ? L[1] : 0, hi = L ? L[2] : 0; L && r < L[0]; r++, j += 3) {
								b = escAt(t, j);
								if (b < lo || b > hi) { break; }
								lo = 0x80; hi = 0xBF;
							}
							tok = L && r === L[0] ? t.slice(k, j) : "%EF%BF%BD";
						}
						size = tok.length;
					} else if (c >= 0xD800 && c <= 0xDBFF && (t.charCodeAt(k + 1) & 0xFC00) === 0xDC00) {
						tok = t.substr(k, 2); j = k + 2; size = 4;
					} else {
						tok = t.charAt(k); j = k + 1; size = c < 0x80 ? 1 : c < 0x800 ? 2 : 3;
					}
					if (used + size > max) { break; }
					out += tok; used += size; k = j;
				}
				return [out, used];
			};
			if (rest.slice(0, 2) === "//") { rest = rest.slice(2); }   // sms://
			var bv = null, a;
			q = rest.indexOf("?");
			if (q < 0) { q = rest.length; }
			if (q < rest.length) { fields(rest.slice(q + 1), function(n, v) { if (n === "body" && bv === null) { bv = v; } }); }
			a = clean(rest.slice(0, q), Infinity);
			head = "sms:" + a[0];
			if (4 + a[1] > inBound) { return null; }
			if (bv && 4 + a[1] + 6 < inBound) { body = clean(bv, inBound - 4 - a[1] - 6)[0]; }
		} else {
			var decode = function(t) {   // escapes undone, read as UTF-8 as the daemon's Decode: [the text, whether any was not UTF-8]
				var b = [], k, c, x, n, j, r, cp, lo, hi, out = "", bad = false;
				for (k = 0; k < t.length; k++) {
					x = escAt(t, k);
					if (x >= 0) { b.push(x); k += 2; continue; }
					c = t.charCodeAt(k);
					if (c >= 0xD800 && c <= 0xDBFF && (t.charCodeAt(k + 1) & 0xFC00) === 0xDC00) { c = 0x10000 + ((c - 0xD800) << 10) + (t.charCodeAt(k + 1) - 0xDC00); k++; }
					else if (c >= 0xD800 && c <= 0xDFFF) { c = 0xFFFD; }
					if (c < 0x80) { b.push(c); }
					else if (c < 0x800) { b.push(0xC0 | c >> 6, 0x80 | c & 63); }
					else if (c < 0x10000) { b.push(0xE0 | c >> 12, 0x80 | c >> 6 & 63, 0x80 | c & 63); }
					else { b.push(0xF0 | c >> 18, 0x80 | c >> 12 & 63, 0x80 | c >> 6 & 63, 0x80 | c & 63); }
				}
				for (k = 0, n = b.length; k < n;) {
					c = b[k];
					if (c < 0x80) { out += String.fromCharCode(c); k++; continue; }
					x = lead(c);
					if (!x) { out += "�"; bad = true; k++; continue; }
					cp = c & (x[0] === 1 ? 0x1F : x[0] === 2 ? 0x0F : 0x07); lo = x[1]; hi = x[2];
					for (r = 0, j = k + 1; r < x[0] && j < n; r++, j++) {
						if (b[j] < lo || b[j] > hi) { break; }
						cp = cp << 6 | b[j] & 63; lo = 0x80; hi = 0xBF;
					}
					if (r === x[0]) { out += cp < 0x10000 ? String.fromCharCode(cp) : String.fromCharCode(0xD800 + (cp - 0x10000 >> 10), 0xDC00 + (cp - 0x10000 & 1023)); }
					else { out += "�"; bad = true; }
					k = j;
				}
				return [out, bad];
			};
			var ctl = function(c) { return c < 0x20 || c === 0x7F || (c >= 0x80 && c <= 0x9F) || c === 0x2028 || c === 0x2029; };
			var blank = function(c) { return c === 0x20 || c === 9 || c === 0xA0 || (c >= 0x2000 && c <= 0x200A) || c === 0x3000; };
			var unsafe = function(t) {   // a line break, a control, or a bidi or invisible format character
				for (var k = 0, c; k < t.length; k++) {
					c = t.charCodeAt(k);
					if (ctl(c) || (c >= 0x200B && c <= 0x200F) || (c >= 0x202A && c <= 0x202E) || (c >= 0x2060 && c <= 0x2064) ||
							(c >= 0x2066 && c <= 0x2069) || c === 0xFEFF) { return true; }
				}
				return false;
			};
			var trim = function(t) {
				var a2 = 0, z = t.length;
				while (a2 < z && blank(t.charCodeAt(a2))) { a2++; }
				while (z > a2 && blank(t.charCodeAt(z - 1))) { z--; }
				return t.slice(a2, z);
			};
			var angle = function(t) {   // the last <address> outside quotes and comments: [start, end], or null
				var open = -1, found = null, inQuote = false, depth = 0, k, c, gt, lt;
				for (k = 0; k < t.length; k++) {
					c = t.charAt(k);
					if (inQuote || depth) {
						if (c === "\\") { k++; continue; }
						if (inQuote && c === "\"") { inQuote = false; }
						else if (depth && c === "(") { depth++; }
						else if (depth && c === ")") { depth--; }
						continue;
					}
					if (c === "\"") { inQuote = true; }
					else if (c === "(") { depth = 1; }
					else if (c === "<") { open = k; }
					else if (c === ">" && open >= 0) { found = [open + 1, k]; open = -1; }
				}
				if (!inQuote && !depth) { return found; }
				gt = t.lastIndexOf(">");
				if (gt <= 0) { return null; }
				lt = t.lastIndexOf("<", gt - 1);
				return lt < 0 ? null : [lt + 1, gt];
			};
			var eachChar = function(t, f) {   // t one character at a time as decode reads it, to f(code point) until f returns false
				var k = 0, n = t.length, q = [], b, L, cp, r, lo, hi, nb;
				var next = function(peek) {   // the next byte (an escape's or a raw character's), or -1; peek: left in place
					var x, c;
					if (!q.length) {
						if (k >= n) { return -1; }
						x = escAt(t, k);
						if (x >= 0) { q.push(x); k += 3; }
						else {
							c = t.charCodeAt(k);
							if (c >= 0xD800 && c <= 0xDBFF && (t.charCodeAt(k + 1) & 0xFC00) === 0xDC00) { c = 0x10000 + ((c - 0xD800) << 10) + (t.charCodeAt(k + 1) - 0xDC00); k += 2; }
							else { if (c >= 0xD800 && c <= 0xDFFF) { c = 0xFFFD; } k += 1; }
							if (c < 0x80) { q.push(c); }
							else if (c < 0x800) { q.push(0xC0 | c >> 6, 0x80 | c & 63); }
							else if (c < 0x10000) { q.push(0xE0 | c >> 12, 0x80 | c >> 6 & 63, 0x80 | c & 63); }
							else { q.push(0xF0 | c >> 18, 0x80 | c >> 12 & 63, 0x80 | c >> 6 & 63, 0x80 | c & 63); }
						}
					}
					return peek ? q[0] : q.shift();
				};
				while ((b = next(false)) >= 0) {
					if (b < 0x80) { if (!f(b)) { return; } continue; }
					L = lead(b);
					if (!L) { if (!f(0xFFFD)) { return; } continue; }
					cp = b & (L[0] === 1 ? 0x1F : L[0] === 2 ? 0x0F : 0x07); lo = L[1]; hi = L[2];
					for (r = 0; r < L[0]; r++) {
						nb = next(true);
						if (nb < lo || nb > hi) { break; }   // read again as a lead (-1: the end)
						next(false); cp = cp << 6 | nb & 63; lo = 0x80; hi = 0xBF;
					}
					if (!f(r === L[0] ? cp : 0xFFFD)) { return; }
				}
			};
			var encChar = function(c) {
				return encodeURIComponent(c < 0x10000 ? String.fromCharCode(c) : String.fromCharCode(0xD800 + (c - 0x10000 >> 10), 0xDC00 + (c - 0x10000 & 1023)));
			};
			var enc = function(v) { return encodeURIComponent(v).replace(/%40/g, "@"); };
			var html = function(t, max) {   // the first body as text in markup, escaped, whole characters while within max bytes
				var out = "", afterCR = false, lineStart = true, afterSpace = false;
				eachChar(t, function(c) {
					var tok;
					if (afterCR) { afterCR = false; if (c === 10) { return true; } }   // CR LF: one line break
					if (c === 13) { afterCR = true; c = 10; }
					if (c === 10 || c === 0x2028 || c === 0x2029) { tok = "%3Cbr%3E"; }
					else if (c === 9 || (c === 32 && (lineStart || afterSpace))) { tok = "%26nbsp%3B"; }
					else if (ctl(c)) { return true; }   // dropped
					else if (c === 38) { tok = "%26amp%3B"; }
					else if (c === 60) { tok = "%26lt%3B"; }
					else if (c === 62) { tok = "%26gt%3B"; }
					else if (c === 34) { tok = "%26quot%3B"; }
					else if (c === 39) { tok = "%26%2339%3B"; }
					else { tok = encChar(c); }
					if (out.length + tok.length > max) { return false; }
					out += tok; lineStart = tok === "%3Cbr%3E"; afterSpace = c === 32;
					return true;
				});
				return out;
			};
			var to = [], cc = [], bcc = [], subject = null, text = null, units = 0, past = false;
			var addresses = function(t, into) {   // under the bound (review F1), a recipient holding ',' or ';' left out (F3)
				var cuts = [], inQuote = false, depth = 0, k, c, len = 1, l1, x, a2 = 0, d, v, r, add;
				if (past) { return; }
				if (utf8(t) > 4 * inBound) { past = true; return; }   // a list longer than four times the bound: not divided
				var tokenAt = function(p) { x = escAt(t, p); if (x >= 0) { len = 3; return x; } len = 1; return t.charCodeAt(p); };
				for (k = 0; k < t.length; k += len) {
					c = tokenAt(k);
					if (inQuote || depth) {
						if (c === 92) { if (k + len < t.length) { l1 = len; tokenAt(k + l1); len += l1; } continue; }
						if (inQuote && c === 34) { inQuote = false; }
						else if (depth && c === 40) { depth++; }
						else if (depth && c === 41) { depth--; }
						continue;
					}
					if (c === 34) { inQuote = true; }
					else if (c === 40) { depth = 1; }
					else if (len === 1 && c === 44) { cuts.push(k); }
				}
				if (inQuote || depth) { cuts = []; for (k = 0; k < t.length; k++) { if (t.charAt(k) === ",") { cuts.push(k); } } }
				cuts.push(t.length);
				for (k = 0; k < cuts.length && !past; k++) {
					d = decode(t.slice(a2, cuts[k])); a2 = cuts[k] + 1;
					v = trim(d[0]);
					if (!v || d[1] || unsafe(v)) { continue; }
					r = angle(v);
					if (r) { v = trim(v.slice(r[0], r[1])); if (!v) { continue; } }
					if (/[,;]/.test(v)) { continue; }   // the Email app would divide it in two
					add = (into.length ? 1 : 0) + v.length;
					if (units + add > inBound) { past = true; return; }
					units += add; into.push(v);
				}
			};
			q = rest.indexOf("?");
			if (q < 0) { q = rest.length; }
			addresses(rest.slice(0, q), to);
			if (q < rest.length) {
				fields(rest.slice(q + 1), function(n, v) {
					if (n === "to") { addresses(v, to); }
					else if (n === "cc") { addresses(v, cc); }
					else if (n === "bcc") { addresses(v, bcc); }
					else if (n === "subject" && subject === null) { subject = v; }
					else if (n === "body" && text === null) { text = v; }
				});
			}
			if (past) { return null; }
			head = "mailto:";
			for (i = 0; i < to.length; i++) { head += (i ? "," : "") + enc(to[i]); }
			if (cc.length) { field("cc"); for (i = 0; i < cc.length; i++) { head += (i ? "," : "") + enc(cc[i]); } }
			if (bcc.length) { field("bcc"); for (i = 0; i < bcc.length; i++) { head += (i ? "," : "") + enc(bcc[i]); } }
			if (subject) {   // a run of control characters one space, read only while within the bound
				field("subject");
				var run = false;
				eachChar(subject, function(c) {
					if (!ctl(c)) { head += encChar(c); run = false; } else if (!run) { head += "%20"; run = true; }
					return head.length <= inBound;
				});
			}
			if (head.length > inBound) { return null; }
			if (text && head.length + 6 < inBound) { body = html(text, inBound - head.length - 6); }
		}
		if (body) { field("body"); head += body; }
		return head;
	},
	//* A handoff rule matched (the adapter's urlRedirected, inbound): the link opened by the application manager, as
	//* Enyo 1's BrowserApp.openResource does; the engine has not loaded it.
	urlRedirected: function(inUrl, inAppId) {
		if (!window.PalmServiceBridge || !inUrl) { return; }
		// T-712 (cavekit-email-phone-links.md R5): every way to a mailto:, tel: or sms: address comes here, already as its
		// app is handed it (cleanPersonalLink: by the daemon for a tap, a script, a redirect and the hold menu; by the card
		// for the bar, a bookmark, a launch). Not cleaned again: the body's markup would be escaped twice. One too long
		// even without its body (the card's own, passed on as written) opens nothing and is said.
		if (this.cleanPersonalLink(inUrl, 8192) === null) { enyo.jihad.toast("info", "This link is too long to open.", true); return; }
		var req = new PalmServiceBridge();
		this._openReq = req;
		// T-709 (cavekit-email-phone-links.md R1, R7): a link no app opened (a tap or the hold menu's Send Email, Call,
		// Send Message) is said, never silence; the word holds no link
		this._openCallback = req.onservicecallback = enyo.bind(this, function(inText) {
			this._openReq = null;
			var r = null;
			try { r = JSON.parse(inText); } catch (e) {}
			if (!r || r.returnValue === false) { enyo.jihad.toast("info", "No app on this device opens this link.", true); }
		});
		if (this._refuseNextHandoff && /^(mailto|tel|sms):/i.test(String(inUrl))) {
			// T-720: the test hook armed (refuseNextHandoff). The system's refusal, as the application manager replies when
			// no app opens an address, handed to this request's own callback a moment later in place of the call: the
			// same path runs and no app is asked
			this._refuseNextHandoff = false;
			var answer = JSON.stringify({returnValue: false, errorText: "No handler for " + String(inUrl)}), cb = this._openCallback;
			window.setTimeout(function() { cb(answer); }, 0);
			return;
		}
		req.call("palm://com.palm.applicationManager/open", JSON.stringify({target: String(inUrl)}));
	},
	//* T-720: the test rig's hook, armed by the card's notification channel (JihadBrowser): the next open of a mailto:,
	//* tel: or sms: address answered as the system answers a refusal, once. Kept in memory only, off at every start.
	refuseNextHandoff: function() {
		this._refuseNextHandoff = true;
		enyo.log("[test-hook] armed: the next email or phone handoff is refused");
	},

	// --- viewport sizing (mirrors BasicWebView.updateViewportSize) ----------
	resizeHandler: function() {
		this.inherited(arguments);
		this.updateViewportSize();
	},
	updateViewportSize: function() {
		var b = this.getBounds();
		if (b && b.width && b.height) {
			this._call("setVisibleSize", [b.width, b.height]);
		}
	},

	// --- public adapter surface (FROZEN: identical set to the Enyo 1.0 app) --
	//* Proxy a scriptable BrowserAdapter method call to the plugin node. This is
	//* the single app-facing choke point; the set of method-name literals passed
	//* here stays identical to ../../app/source/Browser.js (ipc-contract R1). It
	//* is queue-aware: calls made before the adapter connects are replayed on
	//* serverConnected (fixes launch-time drops).
	callBrowserAdapter: function(method, args) {
		return this._call(method, args);
	},
	//* Answer an engine-driven dialog. Routed through the variable-method _call
	//* path (NOT a callBrowserAdapter literal), exactly as the Enyo 1.0 app's
	//* viewCall("sendDialogResponse", ...) fallback does — so this existing YAP
	//* response method does NOT widen the grep-audited callBrowserAdapter set.
	//* `args` is an all-string array: ["1"|"0"|"2", (promptText|user)?, (pass)?].
	sendDialogResponse: function(args) {
		return this._call("sendDialogResponse", args);
	},

	//* T-691: the image under a point saved by the daemon, and what it is (the adapter's saveImageAtPoint and
	//* getImageInfoAtPoint, which the Enyo app reaches through viewCall): the variable-method path, as above, so the
	//* audited callBrowserAdapter set is not widened.
	saveImageAtPoint: function(x, y, dir, cb) {
		return this._call("saveImageAtPoint", [x, y, dir, cb]);
	},
	getImageInfoAtPoint: function(x, y, cb) {
		return this._call("getImageInfoAtPoint", [x, y, cb]);
	},

	//* Empty the ENGINE's back/forward history for this card (the adapter's clearHistory,
	//* the method the Enyo shell reaches through Browser.clearHistory). Variable-method
	//* path, like sendDialogResponse above.
	clearEngineHistory: function() {
		return this._call("clearHistory", []);
	},
	//* Tell the daemon this card's page is the one the user is in (the adapter's pageFocused).
	//* Sent just before a request that goes over Luna and so cannot say which page it means.
	markActive: function() {
		return this._call("pageFocused", [true]);
	},
	//* T-580 (cavekit-flash.md R10): the card in front or not (the adapter's cardActivated): behind, the page is frozen
	//* (no frames, its buffers given back, the Flash player's CPU boost with every card behind); in front, thawed.
	cardActivated: function(on) {
		return this._call("cardActivated", [!!on]);
	},
	//* Load `url` even if it is what the `url` property already holds — a published setter
	//* does nothing for an unchanged value, and "fetch this again" is exactly that case.
	load: function(url) {
		if (!url) { return; }
		this.url = url;
		return this._call("openURL", [url]);
	},

	// --- WebView-internal plugin path (kept OUT of the app call set) --------
	// Queue-aware node invoker, mirroring BasicWebView.callBrowserAdapter. Used
	// by both the public proxy above and the internal handshake/setup. Because
	// the method name is a variable here (never a "literal"), these internal
	// engine calls do not widen the app's grep-audited callBrowserAdapter set.
	_call: function(method, args) {
		if (this.adapterReady() && this._serverConnected) {
			this._flushQueue();
			this._invoke(method, args);
		} else if (method !== "disconnectBrowserServer" && this._callQueue) {
			// (`_callQueue` is null after destroy — a late adapter callback that
			// tries to queue must not throw on the torn-down view.)
			this._callQueue.push({name: method, args: args});
			if (this.adapterReady() && !this._serverConnected) {
				this.connect();
			}
		}
	},
	_flushQueue: function() {
		if (!this._callQueue || !this._callQueue.length) {
			return;
		}
		var q = this._callQueue;
		this._callQueue = [];
		for (var i = 0, c; (c = q[i]); i++) {
			this._invoke(c.name, c.args);
		}
	},
	_invoke: function(method, args) {
		var node = this.hasNode();
		if (node && typeof node[method] === "function") {
			return node[method].apply(node, args || []);
		}
	},

	// --- published-property change handlers ---------------------------------
	urlChanged: function() {
		if (this.url) {
			// openURL is a frozen-contract adapter method; routed node-directly
			// (queued until connected), NOT via the app-facing proxy.
			this._call("openURL", [this.url]);
		}
	},
	identifierChanged: function() {
		// Consumed by connect() (BasicWebView _connect); nothing to send now.
	},

	// --- adapter -> app callbacks (invoked by name on node.eventListener) ----
	// Only the shell-relevant subset is handled; the full page/dialog/download
	// callback surface is the navigation-events parity port (T-053). Unhandled
	// adapter callbacks resolve to no JS method and are dropped by the NPAPI
	// bridge without error.
	loadStarted: function() {
		this.doLoadStarted();
	},
	loadProgress: function(progress) {
		this.doLoadProgress({progress: progress});
	},
	loadStopped: function() {
		this.doLoadStopped();
	},
	// Canonical page-info callback (BasicWebView.titleURLChange). Arg order is
	// (title, url, canGoBack, canGoForward) — verified against
	// render/adapter/BrowserAdapter.cpp (args[0]=title .. args[3]=canGoForward).
	titleURLChange: function(title, url, canGoBack, canGoForward) {
		if (url) { this.url = url; }
		this.doPageInfoChanged({
			title: title,
			url: url || this.url,
			canGoBack: canGoBack,
			canGoForward: canGoForward
		});
	},
	titleChange: function(title) {
		this.doPageInfoChanged({title: title, url: this.url});
	},
	// Location-only callback (adapter msgLocationChanged): (uri, canGoBack,
	// canGoForward). Propagate history state so the shell can toggle back/forward.
	urlChange: function(uri, canGoBack, canGoForward) {
		if (uri) { this.url = uri; }
		this.doPageInfoChanged({
			url: uri || this.url,
			canGoBack: canGoBack,
			canGoForward: canGoForward
		});
	},
	// (adapter callback) a load failed (adapter msgFailedLoad -> "failedLoad": domain, code,
	// failing url, description). 1000 is a cancelled load, which is not a failure.
	failedLoad: function(domain, code, url, message) {
		if (code !== 1000) {
			this.doLoadFailed({code: code, url: url, message: message});
		}
	},
	// (adapter callback) the engine created a page for a link with a target /
	// window.open (adapter msgCreatePage -> "createPage", one string arg: the new
	// page identifier). BasicWebView.createPage -> doNewPage; the shell opens a
	// card bound to that identifier, so target=_blank links are not dropped.
	createPage: function(identifier) {
		this.doNewPage({identifier: identifier});
	},
	// (adapter callback) input field focused/blurred: focus the plugin node and
	// raise/lower the VKB via PalmSystem, then notify the shell (BasicWebView).
	editorFocused: function(focused, fieldType, fieldActions) {
		if (window.PalmSystem) {
			if (focused && this.hasNode()) {
				this.node.focus();
			}
			window.PalmSystem.editorFocused(focused, fieldType, fieldActions);
		}
		this.doEditorFocusChanged({
			focused: focused,
			fieldType: fieldType,
			fieldActions: fieldActions
		});
	},

	// (adapter callback) the engine intercepted a tap on a dropdown <select>
	// (msgPopupMenuShow): inJson is the daemon's isis-shape JSON (items[].text/
	// isEnabled + selectedIdx + the Jihad-additive rect). Surface it; a payload
	// that cannot present must still RELEASE the daemon's held element (idx -1),
	// or the <select> stays held until navigation.
	showPopupMenu: function(inId, inJson) {
		var menu = null;
		try { menu = enyo.json.parse(inJson); } catch (e) {}
		if (!menu || !menu.items || !menu.items.length) {
			this.callBrowserAdapter("selectPopupMenuItem", [inId, -1]);
			return;
		}
		this.doOpenSelect({id: inId, items: menu.items,
			selectedIdx: menu.selectedIdx, rect: menu.rect});
	},

	// --- downloads the page started (adapter -> app) ------------------------
	// The engine saves a file it cannot show into the downloads folder and reports the
	// transfer here (render/goanna/DownloadService.cpp -> the adapter's msgDownload*).
	// Arg orders verified against render/adapter/BrowserAdapter.cpp.
	downloadStart: function(url) {
		this.doDownloadStart({url: url});
	},
	// the adapter's actionData(dataType, data) (YAP msgActionData): the daemon's word on the card's offer to save a login
	actionData: function(type, data) {
		if (type === "jihad-login-offer" && (data === "save" || data === "update" || data === "none")) {
			this.doLoginOffer({word: data});
		}
	},
	downloadProgress: function(url, soFar, total) {
		this.doDownloadProgress({url: url, received: soFar, total: total});
	},
	downloadFinished: function(url, mimeType, path) {
		this.doDownloadFinished({url: url, mimeType: mimeType, path: path});
	},
	downloadError: function(url, message) {
		this.doDownloadError({url: url, message: message});
	},
	// (adapter callback) the engine is handing a resource off. The Enyo 1 framework answers
	// this by asking the system download manager to fetch the URL — but this engine has
	// ALREADY started saving the file itself (the download* callbacks above), so answering
	// would fetch every file twice. Deliberately nothing.
	mimeHandoffUrl: function(mimeType, url) {
	},

	// --- taps and holds the adapter asks about (adapter -> app) -------------
	// The adapter calls this with the hit-test result before it acts on a tap or a hold;
	// a true return means "the card dealt with it", anything else lets the adapter carry
	// on (click the page / raise the engine's own context event). ONLY a hold on a link or
	// an image is claimed. A tap must always fall through: claiming it would stop every tap
	// on the page from working.
	eventFired: function(inEvent, inInfo) {
		if (!inEvent || inEvent.type !== "mousehold" || !inInfo || inInfo.isNull) {
			return false;
		}
		var link = inInfo.isLink ? (inInfo.linkUrl || "") : "";
		var image = inInfo.isImage ? (inInfo.imageUrl || "") : "";
		// T-709: an email or phone link's three fields of the daemon's (T-707: linkKind, linkCopy, linkCopyRefused) go on
		// with the hold by both ways, for that link's own menu (JihadBrowser.showHoldMenu)
		var kind = String(inInfo.linkKind || ""), copy = String(inInfo.linkCopy || ""), refused = String(inInfo.linkCopyRefused || "");
		if (!link && !image) {
			// (a link or image whose page listens for holds comes here too, its flags false and its addresses kept: T-691)
			this.doPageHold({pageX: inEvent.pageX, pageY: inEvent.pageY,
				linkUrl: String(inInfo.linkUrl || ""), linkText: String(inInfo.linkText || ""),
				imageUrl: String(inInfo.imageUrl || ""), altText: String(inInfo.altText || ""),
				linkKind: kind, linkCopy: copy, linkCopyRefused: refused});
			return false;
		}
		this.doHold({
			linkUrl: link, linkText: inInfo.linkText || "",
			imageUrl: image, altText: inInfo.altText || "",
			linkKind: kind, linkCopy: copy, linkCopyRefused: refused,
			pageX: inEvent.pageX, pageY: inEvent.pageY
		});
		return true;
	},

	// --- engine-driven dialog callbacks (adapter -> app) --------------------
	// Names + arg orders verified against render/adapter/BrowserAdapter.cpp: the
	// adapter InvokeEventListener()s these on node.eventListener. Each surfaces a
	// shell event; the shell presents the dialog and answers via
	// sendDialogResponse (above). These are inbound engine callbacks, not
	// callBrowserAdapter methods — they do not touch the frozen app->engine set.
	dialogAlert: function(msg) {
		this.doDialogAlert({message: msg});
	},
	dialogConfirm: function(msg) {
		this.doDialogConfirm({message: msg});
	},
	dialogPrompt: function(msg, defaultValue) {
		this.doDialogPrompt({message: msg, defaultValue: defaultValue});
	},
	dialogSSLConfirm: function(host, code, certFile) {
		this.doDialogSSLConfirm({host: host, code: code, certFile: certFile});
	},
	dialogUserPassword: function(msg) {
		this.doDialogUserPassword({message: msg});
	}
});

// LunaSysMgr hands a card its gestures — the flick among them, with xVel and yVel — by calling
// window.Mojo.handleGesture(type, properties). Enyo 1 defines it (compatibility/webosGesture.js:
// the gesture goes to the element the finger last went down on, and BasicWebView.flickHandler
// passes a flick to the adapter, whose kinetic scroller makes the coast). Enyo 2 defines nothing,
// so in this card every flick was dropped and no page ever coasted (cavekit-chrome-look.md R3).
// The same here: a flick that began on the web view is the web view's.
if (window.PalmSystem) {
	(function() {
		var lastDown = null, downX = 0, downY = 0;
		document.addEventListener("mousedown", function(e) { lastDown = e.target; downX = e.pageX; downY = e.pageY; }, true);
		// A tap on the page, at the finger's lift: the card's own field gives up the focus. Here and not
		// on the adapter's click, which comes 400 ms later and not at all on a page that takes its input
		// raw (review 2026-11-06: by then the user may have focused another field).
		document.addEventListener("mouseup", function(e) {
			var view = enyo.jihadFlickView, node = view && view.hasNode && view.hasNode();
			if (node && lastDown && (lastDown === node || node.contains(lastDown)) &&
			    Math.abs(e.pageX - downX) < 16 && Math.abs(e.pageY - downY) < 16) {
				view.doPageTap();
			}
		}, true);
		window.Mojo = window.Mojo || {};
		var before = window.Mojo.handleGesture;
		window.Mojo.handleGesture = function(type, properties) {
			var view = enyo.jihadFlickView, node = view && view.hasNode && view.hasNode();
			if (type === "flick" && node && lastDown && (lastDown === node || node.contains(lastDown))) {
				view.flickHandler(properties || {});
			}
			if (before) { before.apply(this, arguments); }
		};
		// LunaSysMgr calls this too, and logs an error when it is missing (as Enyo 1 notes).
		window.Mojo.screenOrientationChanged = window.Mojo.screenOrientationChanged || function() {};
	})();
}
