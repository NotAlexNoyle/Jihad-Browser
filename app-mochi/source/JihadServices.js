// Copyright 2026 NotAlexNoyle.
// Licensed under the Apache License, Version 2.0; see ../../LICENSE.
//
// JihadServices — the Enyo 2 equivalent of the Enyo 1.0 app's DbService /
// enyo.PalmService kinds, which the Mochi framework stack does NOT bundle. It is
// a thin wrapper over the platform's raw PalmServiceBridge (the same low-level
// Luna transport the shell already uses for clearCookies/clearCache in
// JihadBrowser.js), exposing helpers for the two Luna surfaces the parity views
// need:
//
//   * db8 (palm://com.palm.db/*) against THIS PACKAGE'S OWN kinds,
//     net.riverstonerelay.jihad-browser-mochi.{history,bookmarks,preferences}:1
//     — declared in ../db/kinds/, owned by this app id, and shipped inside this
//     .ipk. NOT the stock com.palm.* kinds, and (since review F-1) NOT the Enyo
//     variant's kinds either: see the ownership note above scope.kinds below.
//   * the download manager (palm://com.palm.downloadmanager/*) and the app
//     launcher (palm://com.palm.applicationManager/*), matching
//     BrowserApp.js downloadService / launchApplicationService.
//
// This adds NO engine (BrowserAdapter) methods — it only touches Luna services,
// exactly the set the Enyo 1.0 app touches. Off-device (no PalmServiceBridge) the
// calls are inert and report {returnValue:false, offline:true} so callers never
// hang; live behaviour is DEVICE-GATED.

enyo.jihad = enyo.jihad || {};

(function(scope) {
	var DB_URI = "palm://com.palm.db/";
	var DL_URI = "palm://com.palm.downloadmanager/";
	var APP_URI = "palm://com.palm.applicationManager/";

	// db8 kinds — THIS PACKAGE'S OWN, namespaced under its own app id.
	//
	// Review F-1 (cavekit-device-build.md R7): these used to be the Enyo variant's
	// kinds — `owner: net.riverstonerelay.jihad-browser`, declared in ../../app/db/
	// and shipped ONLY inside the Enyo .ipk — with app/db/permissions/* extended to
	// grant this app id CRUD. That made the three variants co-own their data layer,
	// which R7 forbids and which broke both ways: install Mochi ALONE and the kinds
	// were never registered, so every db8 call failed; remove the Enyo package and
	// Mochi's data layer went with a package it does not own.
	//
	// A db8 kind's `owner` MUST equal the app id that registers it, so the fix is
	// not a permission grant (that is the co-ownership, not a cure) but a separate
	// namespace: each variant declares, ships, owns and — on uninstall — takes with
	// it exactly its own kinds. Nothing is shared, so nothing can be broken by a
	// sibling's install or removal. Do not swap these back to the Enyo ids, and do
	// not add a cross-variant caller grant to make them "shareable".
	//
	// Consequence, by design: history/bookmarks/preferences are PER VARIANT. The
	// Mochi browser does not see the Enyo browser's history. Three independent
	// browsers have three independent profiles — the same way each has its own
	// engine profile under /var/palm/jihad/<variant>/ (R8).
	//
	// The namespace is HYPHENATED (`…jihad-browser-mochi.*`) because the app id is,
	// and a kind's `owner` must equal the registering app id. The app id lost its
	// dot on 2026-08-01 for a packaging reason, not a db8 one: ipkg removes a
	// package by globbing its metadata as `<pkgid>.*`, which also matched
	// `<pkgid>.mochi.control`, so removing the Enyo package destroyed this
	// package's control scripts (context/impl/impl-ipkg-prefix-collision.md).
	scope.kinds = {
		history:     "net.riverstonerelay.jihad-browser-mochi.history:1",
		bookmarks:   "net.riverstonerelay.jihad-browser-mochi.bookmarks:1",
		preferences: "net.riverstonerelay.jihad-browser-mochi.preferences:1"
	};

	// Keep in-flight bridges referenced so the native side isn't GC'd mid-call.
	var pending = [];
	// ... and each bridge's callback with it (T-691, 2026-11-30: Mochi's card stopped hearing its daemon's notices
	// now and then, the daemon's log saying "pushed" and the card's nothing, no failed reply: once in three starts).
	var callbacks = [];
	function keepCallback(bridge, fn) {
		bridge.onservicecallback = fn;
		bridge.jihadCallback = fn;
		callbacks.push(fn);
		if (callbacks.length > 64) { callbacks.shift(); }   // one-shot calls: the last 64 are in flight at most
		return fn;
	}
	scope.keepCallback = keepCallback;

	//* Low-level Luna call. `uri` is a full palm://service/method URI; `params`
	//* is a plain object (JSON-encoded here); `onResult(response)` receives the
	//* parsed reply object. Returns the bridge (or null off-device).
	function lunaCall(uri, params, onResult) {
		if (typeof PalmServiceBridge === "undefined") {
			if (onResult) { onResult({returnValue: false, offline: true}); }
			return null;
		}
		var bridge = new PalmServiceBridge();
		pending.push(bridge);
		// The function is kept on the bridge's own JS object too (keepCallback): the native bridge does not hold
		// its callback for the collector (Enyo 1 says so of its own: "bridge does not properly reference the bound
		// method, so we store a local reference to prevent GC", PalmService.js), and a function nothing else names
		// is collected: the answer, or every later notice of a subscription, then goes nowhere, with no error.
		keepCallback(bridge, function(payload) {
			var resp;
			try {
				resp = enyo.json.parse(payload);
			} catch (e) {
				resp = {returnValue: false, parseError: true};
			}
			var i = enyo.indexOf(bridge, pending);
			if (i >= 0) { pending.splice(i, 1); }
			if (onResult) { onResult(resp); }
		});
		bridge.call(uri, enyo.json.stringify(params || {}));
		return bridge;
	}
	scope.luna = lunaCall;

	// Kept forever on purpose — a subscription bridge that is collected stops delivering.
	var subscriptions = [];
	var subscriptionCallbacks = [];

	//* Low-level Luna SUBSCRIPTION. Same shape as lunaCall, with the two differences that make
	//* a subscription work at all: `subscribe:true` goes on the request, and the bridge is
	//* NEVER spliced out of the keep-alive list — lunaCall removes it on the first reply,
	//* which for a subscription is the handshake, after which the native side would be
	//* collected and every later push dropped. `onResult` therefore fires MANY times: once for
	//* {"returnValue":true,"subscribed":true} and again for each pushed payload.
	//*
	//* There is no unsubscribe: the only subscriber in this shell lives for the life of the
	//* card, and the hub drops the subscription when the card goes away.
	//* `again` (T-691): a refused or failed subscription is asked for again, as Enyo 1's `resubscribe` and Mojo's do
	//* (PalmService.Request.failure: any reply with an errorCode or returnValue false). Without it this card heard
	//* nothing more from its daemon once the daemon had been started again, or when the card asked before the
	//* daemon's service was up: no hold menu on a page's field, no word after a copy (image-menu-page-hold and
	//* mochi-paste, 2026-11-30: "notify: page-hold ... (pushed)" and no sheet). After 2 s the first fifteen times,
	//* then every 10 s (Enyo 1's delay). The reply that fails is passed on too.
	function lunaSubscribe(uri, params, onResult, again) {
		if (typeof PalmServiceBridge === "undefined") {
			if (onResult) { onResult({returnValue: false, offline: true}); }
			return null;
		}
		var tries = 0, timer = null;
		var open = function() {
			var bridge = new PalmServiceBridge();
			timer = null;
			subscriptions.push(bridge);
			var cb = function(payload) {
				var resp, at, wait;
				try {
					resp = enyo.json.parse(payload);
				} catch (e) {
					resp = {returnValue: false, parseError: true};
				}
				if (again && resp && !resp.parseError && (resp.errorCode || resp.returnValue === false) && !timer) {
					at = subscriptions.indexOf(bridge);
					if (at >= 0) { subscriptions.splice(at, 1); }
					try { bridge.cancel(); } catch (e2) {}
					tries++;
					// 2 s the first fifteen times, 10 s the next thirty (five minutes), then once a minute; said the
					// first three times and every thirtieth after (a daemon gone for a day is not a line every 10 s)
					wait = tries <= 15 ? 2 : (tries <= 45 ? 10 : 60);
					if (tries <= 3 || tries % 30 === 0) { enyo.log("[subscribe] a subscription failed, asked again in " + wait + " s (try " + tries + ")"); }
					timer = setTimeout(open, wait * 1000);
				} else if (!again && resp && !resp.parseError && (resp.completed === true || resp.aborted === true || resp.errorCode || resp.returnValue === false)) {
					// a subscription with an end (a download's): at its last reply the bridge and its callback go
					at = subscriptions.indexOf(bridge);
					if (at >= 0) { subscriptions.splice(at, 1); }
					at = subscriptionCallbacks.indexOf(cb);
					if (at >= 0) { subscriptionCallbacks.splice(at, 1); }
					try { bridge.cancel(); } catch (e3) {}
					try { bridge.jihadCallback = null; } catch (e4) {}
				} else if (resp && resp.subscribed) {
					if (tries) { enyo.log("[subscribe] subscribed again after " + tries + " tries"); }
					tries = 0;
				}
				if (onResult) { onResult(resp); }
			};
			bridge.onservicecallback = cb;
			bridge.jihadCallback = cb;
			subscriptionCallbacks.push(cb);   // for the life of the card, as the bridge is
			if (subscriptionCallbacks.length > 32) { subscriptionCallbacks.shift(); }   // a subscription asked for again and again
			var p = params || {};
			p.subscribe = true;
			bridge.call(uri, enyo.json.stringify(p));
			return bridge;
		};
		return open();
	}
	scope.lunaSubscribe = lunaSubscribe;

	// --- db8 -----------------------------------------------------------------
	scope.db = function(method, params, onResult) {
		return lunaCall(DB_URI + method, params, onResult);
	};
	//* find: onResult receives the results array (or [] on failure), matching how
	//* the Enyo 1.0 lists consume queryResponse.
	scope.dbFind = function(kind, where, orderBy, desc, onResult) {
		var q = {from: kind};
		if (where)   { q.where = where; }
		if (orderBy) { q.orderBy = orderBy; }
		if (desc)    { q.desc = true; }
		return scope.db("find", {query: q}, function(resp) {
			if (onResult) { onResult((resp && resp.results) || [], resp); }
		});
	};
	scope.dbPut = function(objects, onResult) {
		return scope.db("put", {objects: objects}, onResult);
	};
	scope.dbMerge = function(objects, onResult) {
		return scope.db("merge", {objects: objects}, onResult);
	};
	//* merge-by-query: set `props` on every object matching `where` in `kind`
	//* (BrowserApp.js preferenceChanged uses this for toggles).
	scope.dbMergeQuery = function(kind, where, props, onResult) {
		return scope.db("merge", {query: {from: kind, where: where}, props: props}, onResult);
	};
	scope.dbDel = function(ids, onResult) {
		return scope.db("del", {ids: ids}, onResult);
	};
	scope.dbDelByQuery = function(kind, where, onResult) {
		var q = {from: kind};
		if (where) { q.where = where; }
		return scope.db("del", {query: q}, onResult);
	};

	// --- download manager ----------------------------------------------------
	scope.download        = function(params, onResult) { return lunaCall(DL_URI + "download", params, onResult); };
	scope.cancelDownload  = function(ticket, onResult) { return lunaCall(DL_URI + "cancelDownload", {ticket: ticket}, onResult); };
	scope.downloadHistory = function(owner, onResult)  { return lunaCall(DL_URI + "getAllHistory", {owner: owner}, onResult); };
	scope.clearDownloads  = function(owner, onResult)  { return lunaCall(DL_URI + "clearHistory", {owner: owner}, onResult); };

	// --- app launcher (open a downloaded file / resource) --------------------
	scope.launch = function(params, onResult) { return lunaCall(APP_URI + "open", params, onResult); };

	// --- this variant's own daemon service ------------------------------------
	//* The daemon's Luna service for THIS variant (never com.palm.browserServer — that is the
	//* stock browser's). `method` is one of its method names; replies are parsed objects.
	var OWN_URI = "palm://net.riverstonerelay.jihadBrowserMochi/";
	scope.own = function(method, params, onResult) { return lunaCall(OWN_URI + method, params, onResult); };

	// --- launcher / certificate manager / system services ---------------------
	scope.addLaunchPoint = function(params, onResult) { return lunaCall(APP_URI + "addLaunchPoint", params, onResult); };
	//* The details of the certificate an SSL warning is about. For as long as the warning is
	//* open the daemon keeps them in THIS app's own directory, as certinfo/<name of the
	//* certificate file>.js — one call to window.jihadCertInfo carrying one object. (The Enyo
	//* shell asks com.palm.certificatemanager; on webOS CE that service does not exist for a
	//* card, and while the warning is up the daemon answers nothing over Luna. LunaSysMgr
	//* lets a card load local files only from its own directory, and its WebKit refuses a
	//* local file over XMLHttpRequest — hence a script, here.) onResult gets the object, or
	//* {returnValue:false} if nothing arrived in three seconds.
	scope.certDetails = function(file, onResult) {
		var done = false, tag = null, timer = null;
		function finish(o) {
			if (done) { return; }
			done = true;
			if (timer) { window.clearTimeout(timer); }
			window.jihadCertInfo = null;
			if (tag && tag.parentNode) { tag.parentNode.removeChild(tag); }
			if (onResult) { onResult(o || {returnValue: false}); }
		}
		try {
			window.jihadCertInfo = function(o) { finish(o); };
			tag = document.createElement("script");
			tag.onerror = function() { finish(null); };
			tag.src = "certinfo/" + String(file).replace(/^.*\//, "") + ".js";
			document.getElementsByTagName("head")[0].appendChild(tag);
			timer = window.setTimeout(function() { finish(null); }, 3000);
		} catch (e) { finish(null); }
	};
	scope.importWallpaper = function(path, onResult) {
		return lunaCall("palm://com.palm.systemservice/wallpaper/importWallpaper", {target: path}, onResult);
	};
	scope.setSystemPreferences = function(prefs, onResult) {
		return lunaCall("palm://com.palm.systemservice/setPreferences", prefs, onResult);
	};
	//* Fetch `url` into the user's downloads folder with the SYSTEM download manager and report
	//* progress to onStatus (many calls; the last carries `completed`). Used for images picked
	//* from a page: the download manager does the writing, into the one place on the user
	//* volume this browser is allowed to add files (cavekit-device-build.md R8).
	scope.DOWNLOAD_DIR = "/media/internal/downloads";
	scope.fetchToDownloads = function(url, onStatus) {
		return lunaSubscribe(DL_URI + "download",
			{target: url, targetDir: scope.DOWNLOAD_DIR, keepFilenameOnRedirect: true}, onStatus);
	};

	// --- small platform helpers the Enyo 1 framework used to supply -----------
	//* A system banner (enyo.windows.addBannerMessage in Enyo 1 wraps this same call).
	scope.banner = function(text) {
		try {
			if (window.PalmSystem && window.PalmSystem.addBannerMessage) {
				window.PalmSystem.addBannerMessage(String(text), "{}", "");
				return true;
			}
		} catch (e) {}
		return false;
	};
	//* Put `text` on the clipboard: a throwaway textarea and the cut command, which is what
	//* enyo.dom.setClipboard does in Enyo 1. Returns false where the command is unavailable.
	scope.setClipboard = function(text) {
		var ok = false, ta = null, manual = false;
		try {
			ta = document.createElement("textarea");
			ta.style.position = "absolute"; ta.style.left = "-2000px"; ta.style.top = "0";
			ta.value = String(text);
			document.body.appendChild(ta);
			// the selection is a focused field to the system, which raised the keyboard for it and left it up
			// (kept frames, 2026-11-30): held away for the moment of the cut
			try { window.PalmSystem.setManualKeyboardEnabled(true); manual = true; } catch (e1) {}
			ta.select();
			ok = document.execCommand("cut");
		} catch (e) { ok = false; }
		try { if (ta) { ta.blur(); } } catch (e2) {}
		if (ta && ta.parentNode) { ta.parentNode.removeChild(ta); }
		if (manual) { try { window.PalmSystem.setManualKeyboardEnabled(false); } catch (e3) {} }
		return ok;
	};

	//* Read the clipboard and hand its text to `callback`: a throwaway textarea and the
	//* system's paste into it, which is what enyo.dom.getClipboard does in Enyo 1. The paste
	//* is NOT synchronous and takes anything from a few milliseconds to more than 60
	//* (measured: the first read after the keyboard came up was still empty at 60 ms), so
	//* the textarea is watched for up to 600 ms; only then is the clipboard called empty.
	scope.getClipboard = function(callback) {
		var ta = null, tries = 0;
		try {
			ta = document.createElement("textarea");
			ta.style.position = "absolute"; ta.style.left = "-2000px"; ta.style.top = "0";
			ta.value = "";
			document.body.appendChild(ta);
			ta.select();
			if (window.PalmSystem && window.PalmSystem.paste) { window.PalmSystem.paste(); }
			else { document.execCommand("paste"); }
		} catch (e) {}
		// Whatever happened above, the textarea goes and the callback is called exactly once.
		function look() {
			var text = ta ? ta.value : "";
			if (!text && ta && ++tries < 15) { setTimeout(look, 40); return; }
			try { if (ta) { ta.blur(); } } catch (e) {}
			if (ta && ta.parentNode) { ta.parentNode.removeChild(ta); }
			callback(text);
		}
		setTimeout(look, 20);
	};

	//* `inText` as the pieces a paste is sent in. One message to the engine holds 16 KB and a
	//* longer string is dropped whole (the IPC's own limit), so each piece is at most 12000
	//* bytes of UTF-8, and no piece ends inside a surrogate pair.
	scope.pasteChunks = function(inText) {
		var out = [], start = 0, bytes = 0, i, c, n;
		for (i = 0; i < inText.length; i++) {
			c = inText.charCodeAt(i);
			n = c < 0x80 ? 1 : (c < 0x800 ? 2 : 3);
			// A low surrogate stays with the high one before it.
			if (bytes + n > 12000 && !(c >= 0xDC00 && c <= 0xDFFF)) {
				out.push(inText.substring(start, i));
				start = i;
				bytes = 0;
			}
			bytes += n;
		}
		if (start < inText.length) {
			out.push(inText.substring(start));
		}
		return out;
	};

	// --- default search engine -------------------------------------------------
	// These three, by id. WHICH one is chosen on the settings page (about:preferences, Browser
	// pane) and cached by JihadChromePrefs; this is only the map from id to search url. The
	// ids must match the page's SEARCH_ENGINES. Not the system's "Just Type" list: a browser
	// changing the search engine every app on the device uses is not something to do quietly.
//* Whether a CSS colour (a lightweight theme's textcolor: "#000", "#00ccff", "rgb(...)", a name)
	//* is dark: Firefox 52 / Pale Moon / Basilisk pick the ink icon set when it is. The browser
	//* resolves the colour (any form it accepts) on a detached element; unreadable → not dark.
	scope.isDarkColor = function(c) {
		if (!c) { return false; }
		var d = document.createElement("div"), m;
		d.style.color = c;
		document.body.appendChild(d);
		m = /rgba?\((\d+),\s*(\d+),\s*(\d+)/.exec(window.getComputedStyle(d, null).color || "");
		document.body.removeChild(d);
		return !!m && (0.299 * m[1] + 0.587 * m[2] + 0.114 * m[3]) < 128;
	};

	scope.searchEngines = [
		{id: "duckduckgo-lite", name: "DuckDuckGo Lite", url: "https://lite.duckduckgo.com/lite/?q={q}"},
		{id: "duckduckgo-html", name: "DuckDuckGo HTML", url: "https://html.duckduckgo.com/html/?q={q}"},
		{id: "duckduckgo", name: "DuckDuckGo", url: "https://duckduckgo.com/?q={q}"},
		{id: "google",     name: "Google",     url: "https://www.google.com/search?q={q}"},
		{id: "wikipedia",  name: "Wikipedia",  url: "https://en.m.wikipedia.org/wiki/Special:Search?search={q}"}
	];
	scope.loadSearchEngine = function() {
		var id = enyo.jihadChrome ? enyo.jihadChrome.loadSearchEngine() : null;
		for (var i = 0; i < scope.searchEngines.length; i++) {
			if (scope.searchEngines[i].id === id) { return scope.searchEngines[i]; }
		}
		return scope.searchEngines[0];
	};
	scope.searchUrlFor = function(text) {
		return scope.loadSearchEngine().url.replace("{q}", encodeURIComponent(text));
	};

	//* App id for download ownership (BrowserApp.js enyo.fetchAppId()). Enyo 2
	//* has no fetchAppId(); read PalmSystem.identifier ("<appid> <processid>").
	scope.appId = function() {
		if (window.PalmSystem && window.PalmSystem.identifier) {
			return String(window.PalmSystem.identifier).split(" ")[0];
		}
		return "net.riverstonerelay.jihad-browser-mochi";
	};
})(enyo.jihad);
