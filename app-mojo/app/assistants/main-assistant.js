// Copyright 2026 NotAlexNoyle.
// Licensed under the Apache License, Version 2.0; see ../../../LICENSE.
//
// Jihad Browser (Mojo) — main scene assistant. This is the browser.
//
// STRUCTURE (cavekit-mojo-ui.md R4): built from Mojo's own constructs — a scene
// assistant over the view template app/views/main/main-scene.html, the framework's
// WebView / TextField / ProgressBar / Button widgets, and Mojo.Menu.commandMenu for
// the always-visible navigation bar. The framework comes from the device
// (/usr/palm/frameworks/mojo); nothing is bundled.
//
// ENGINE ROUTING: Mojo.Widget.WebView renders the BrowserAdapter NPAPI <object>. Its
// plugin MIME is swapped to THIS variant's own application/x-jihad-browser-mojo by
// ../models/jihad-engine-override.js, so this card runs on the Jihad daemon
// (/tmp/yapserver.jihad-browser-mojo) and never on another variant's adapter or the
// stock one. See that file for why a framework override is needed.
//
// CONTRACT INVARIANT (cavekit-mojo-ui.md R3, cavekit-ipc-contract.md R1):
// callBrowserAdapter() below is the ONLY app-facing adapter surface, and the set of
// method-name literals routed through it is a strict SUBSET of the Enyo-1.0 app's
// set in ../../../app/source/Browser.js —
//     Mojo : {copy, cut, findInPage, goBack, goForward, insertStringAtCursor, pageFocused,
//             reloadPage, selectAll, selectPopupMenuItem, stopLoad}   (selectPopupMenuItem: the login offer's
//             answer, 2026-11-27, called by the Enyo app as well)
//     Enyo : those and more (dialogs, images, printing, privacy switches)
// — no additions, no renames. (copy, cut, selectAll and insertStringAtCursor arrived in both
// shells on 2026-10-05 with the long-press menu; all four were already adapter methods.) This variant uses no palm://com.palm.browserServer/*
// URI at all (the empty set is a subset of Enyo's {clearCache, clearCookies}).
// Since 2026-08-15 it does hold ONE subscription to its OWN per-variant service,
// palm://net.riverstonerelay.jihadBrowserMojo/notifications — see subscribeNotifications
// below. That is our service, not the stock daemon's, and it adds no adapter method and
// no YAP id, so neither frozen set above changes.
// Everything else the page needs — openURL, the connect handshake, viewport sizing,
// magnification, dialog responses — is the WebView widget's own internal traffic to
// the plugin, exactly as Enyo-1.0's BasicWebView keeps those calls out of the app's
// own call set.
function MainAssistant(params) {
	this.params = params || {};
	//* Last url the engine committed (msgLocationChanged / msgTitleAndUrlChanged).
	this.url = "";
	this.title = "";
	this.loading = false;
	this.canGoBack = false;
	this.canGoForward = false;
	//* The packaged start page; kept out of the address bar (as in both sibling
	//* variants, whose start page is likewise not a user-visible url).
	this.startUrl = "";
	//* Url of the load that last failed, so the error panel's retry can re-open it.
	this.failedUrl = "";
	//* Set when an adopted settings edit has not been drawn on the start page yet. The
	//* redraw is a NAVIGATION in this variant, so it has to be deferred — see
	//* adoptChromePrefs.
	this._chromePrefsStale = false;
}

//* Diagnostic, off by default — see setup(). Flip to true when changing the command row's
//* CSS; it prints one line with the row's and first button's geometry.
MainAssistant.prototype.LOG_COMMAND_ROW_GEOMETRY = false;

MainAssistant.prototype.WEB_VIEW_ID = "jihad-web";
MainAssistant.prototype.ADDRESS_ID = "jihad-address";
MainAssistant.prototype.PROGRESS_ID = "jihad-progress";
MainAssistant.prototype.RETRY_ID = "jihad-error-retry";
MainAssistant.prototype.SETTINGS_ID = "jihad-error-settings";   // T-600: the Wi-Fi settings button of the error panel

// Engine error codes worth naming, copied from the Enyo-1.0 shell's WebKitErrors
// table (../../../app/source/Browser.js). UI text only — no contract surface.
MainAssistant.prototype.ERRORS = {
	ERR_SYS_FILE_DOESNT_EXIST: 14,
	ERR_WK_FLOADER_CANCELLED: 1000,
	ERR_WK_NOINTERNET: 1005,
	ERR_CURL_FAILURE: 2000,
	ERR_CURL_COULDNT_RESOLVE_HOST: 2006,
	ERR_CURL_SSL_CACERT: 2060
};

// --- lifecycle --------------------------------------------------------------

MainAssistant.prototype.setup = function () {
	// Dev-loop boot marker: "@DEV@" is replaced with a per-push stamp by
	// build/webos-oe/push-card-js.sh; a stale WebAppMgr JS cache shows the old stamp.
	Mojo.Log.error("[JIHAD-BOOT] stamp=%s", "@DEV@");
	// A real page, shipped in the package, so the card opens on rendered content
	// instead of an empty surface. Mojo.appPath is the app's own file:/// root.
	this.startUrl = (window.Mojo && Mojo.appPath ? Mojo.appPath : "") + "start.html";

	this.setupWebView();
	this.setupChrome();
	// Mojo focuses a scene's first text field when the scene is shown: a card opened on a page (a
	// link from another app, a launch with a target) came up with the keyboard over it (device
	// 2026-10-12, howsmyssl.com). Opened on a page (or as one a page opened), nothing is focused;
	// on the start page the address still is.
	if (this.params && (this.params.url || this.params.pageIdentifier)) { this.controller.setInitialFocusedElement(null); }
	this.setupAppMenu();
	this.setupCommandMenu();
	this.bindHandlers();
	this.bindFindHandlers();
	this.listen();
	this.registerSystemHandoffs();   // mailto:, tel:, ... to their apps (the widget's reconnect event never comes at the first connect)
	this.subscribeNotifications();
	// After the scene renders and the menu widget exists.
	// Command-row geometry probe: OFF by default. It was a diagnostic for the row rendering
	// empty (the .palm-menu-fade block pushing statically-positioned items out of a clipped
	// box), that bug is fixed, and it logged at ERROR level on EVERY card launch. Kept because
	// the row's layout is overridden in CSS and has broken twice; turn it on with
	//     luna-send -n 1 -a com.palm.configurator palm://com.palm.systemmanager/... (or just
	// flip this flag) when touching stylesheets/jihad-browser.css.
	if (MainAssistant.prototype.LOG_COMMAND_ROW_GEOMETRY) {
		this.controller.window.setTimeout(this.logCommandRowGeometry.bind(this), 3000);
	}
	// No modelChanged() here: the widgets are instantiated when the scene renders,
	// after setup() returns, and they read these models then.
};

MainAssistant.prototype.setupWebView = function () {
	var attributes = {
		minFontSize: 2,
		// The shell does not interrogate every click; links navigate in place, and
		// the engine reports the committed url back through titleUrlChange/urlChange.
		interrogateClicks: false,
		showClickedLink: true
	};
	if (this.params.pageIdentifier) {
		// This scene is a page the ENGINE created (target=_blank / window.open); bind
		// to that page instead of opening a url of our own. The widget calls
		// setPageIdentifier for us once the adapter is initialised.
		attributes.pageIdentifier = this.params.pageIdentifier;
	} else if (JihadUrl.personalLink(this.params.url)) {
		// T-711 review F6: launched with a mailto:, tel: or sms: target (another app's link): its app opened by the
		// system's handoff, and the card shows its start page, never that address
		var launched = JihadUrl.personalLink(this.params.url);
		this.handleUrlRedirect({url: JihadUrl.cleanPersonalLink(launched, 8192) || launched});   // T-712: cleaned once, here
		attributes.url = this.startPageUrl();
	} else {
		attributes.url = JihadUrl.normalize(this.params.url) || this.startPageUrl();
	}
	this.controller.setupWidget(this.WEB_VIEW_ID, attributes);
};

MainAssistant.prototype.setupChrome = function () {
	this.addressModel = {value: "", disabled: false};
	this.controller.setupWidget(this.ADDRESS_ID, {
		hintText: $L("Enter URL or search terms"),
		multiline: false,
		requiresEnterKey: true,
		changeOnKeyPress: false,
		focusMode: Mojo.Widget.focusSelectMode,
		// A url is not prose: no auto-capitalisation, no smart-text replacement.
		autoReplace: false,
		textCase: Mojo.Widget.steModeLowerCase
	}, this.addressModel);

	this.progressModel = {value: 0};
	this.controller.setupWidget(this.PROGRESS_ID, {modelProperty: "value"}, this.progressModel);

	this.retryModel = {buttonLabel: $L("Try Again"), buttonClass: "affirmative", disabled: false};
	this.controller.setupWidget(this.RETRY_ID, {type: Mojo.Widget.defaultButton}, this.retryModel);
	this.settingsModel = {label: $L("Wi-Fi Settings"), disabled: false};
	this.controller.setupWidget(this.SETTINGS_ID, {type: Mojo.Widget.defaultButton}, this.settingsModel);
};

// App menu (swipe down from the app name): a single "Settings" entry that opens
// about:preferences through the ordinary openUrl path, matching Enyo's app-menu entry and
// Mochi's overflow-menu entry (cavekit-preferences-ui R4). Added 2026-08-15 when the product
// owner reversed the 2026-08-05 "no settings icon in mojo" direction. A TEXT app-menu item rather
// than a command-row icon: the command row is circular icons only and already crowded, and the
// app menu is exactly where Enyo puts Settings. No new adapter call — settingsUrl() carries the
// card's current home + shortcuts in the fragment so the page opens on this card's values.
MainAssistant.prototype.setupAppMenu = function () {
	this.appMenuModel = {
		visible: true,
		// The same app menu as the Enyo and Mochi shells (and Atlas's, minus what this
		// browser has not got): Find on Page, Reader View, Desktop Site, Settings, Print.
		// The two page entries are there on http(s) pages only (appMenuItems).
		items: this.appMenuItems()
	};
	var st = this.pageToolState();
	this._appMenuKey = st.reader + "/" + st.desktop;
	this.controller.setupWidget(Mojo.Menu.appMenu, { omitDefaultItems: true }, this.appMenuModel);
};

// --- Reader View and Desktop Site (T-642 / T-645; the Enyo shell's Browser.js parity) ---------
// Both are asked of the engine by opening an address — about:reader and about:desktopsite, see
// packaging/prefsui/content/jihadAboutReader.js and jihadSiteMode.js — so nothing is added to the
// adapter's call set.

//* The address an about:reader url shows as an article, or "" for any other url.
MainAssistant.prototype.readerOriginal = function (url) {
	var m = /^about:reader\?(?:[^#]*&)?url=([^&#]*)/i.exec(url || ""), u = "";
	try { u = m ? decodeURIComponent(m[1]) : ""; } catch (e) { u = ""; }
	return /^https?:\/\//i.test(u) ? u : "";
};

//* What the app menu offers for the committed page: reader is "enter" on an http(s) page,
//* "leave" in the reader, "" anywhere else; desktop is "on"/"off" on an http(s) page (this
//* card's state), "" anywhere else.
MainAssistant.prototype.pageToolState = function () {
	var url = this.url || "";
	var web = /^https?:\/\//i.test(url);
	return {
		reader: web ? "enter" : (this.readerOriginal(url) ? "leave" : ""),
		desktop: web ? (this.desktopSite ? "on" : "off") : ""
	};
};

//* The app menu's rows as they stand for the committed page, each page entry named for what a
//* tap does.
MainAssistant.prototype.appMenuItems = function () {
	var st = this.pageToolState();
	var items = [{ label: $L("Find on Page"), command: "jihad-find" }];
	if (st.reader) {
		items.push({ label: st.reader === "leave" ? $L("Leave Reader View") : $L("Reader View"), command: "jihad-reader" });
	}
	if (st.desktop) {
		items.push({ label: st.desktop === "on" ? $L("Leave Desktop Site") : $L("Desktop Site"), command: "jihad-desktop-site" });
	}
	items.push({ label: $L("Settings"), command: "jihad-settings" });
	items.push({ label: $L("Print"), command: "jihad-print" });
	return items;
};

//* Rebuild the app menu when what it offers has changed (syncChrome, on every commit).
MainAssistant.prototype.syncAppMenu = function () {
	if (!this.appMenuModel) { return; }
	var st = this.pageToolState(), key = st.reader + "/" + st.desktop;
	if (key === this._appMenuKey) { return; }
	this._appMenuKey = key;
	this.appMenuModel.items = this.appMenuItems();
	this.controller.modelChanged(this.appMenuModel);
};

//* Into the reader from an http(s) page; out of it to the page it shows. Out is a step Back
//* when that is where the page is (the reader was entered from it in this card), so the page
//* comes back as it was left; otherwise the page is opened.
MainAssistant.prototype.toggleReader = function () {
	var url = this.url || "", original = this.readerOriginal(url);
	if (original) {
		if (this._readerFrom === original && this.canGoBack) {
			this.callBrowserAdapter("goBack");
		} else {
			this.openUrl(original);
		}
	} else if (/^https?:\/\//i.test(url)) {
		this._readerFrom = url;
		this.openUrl("about:reader?url=" + encodeURIComponent(url));
	}
};

//* Desktop site for THIS card, on or off, and the page loaded again with it. The engine loads
//* the page itself under its own address: the about: address is never committed.
MainAssistant.prototype.toggleDesktopSite = function () {
	var url = this.url || "";
	if (!/^https?:\/\//i.test(url)) { return; }
	this.desktopSite = !this.desktopSite;
	this.openUrl("about:desktopsite?on=" + (this.desktopSite ? "1" : "0") + "&url=" + encodeURIComponent(url));
	this.syncAppMenu();
};

MainAssistant.prototype.setupCommandMenu = function () {
	// The always-visible bottom bar: back / forward / (stop | reload) / new card /
	// history / share. The empty items are Mojo's spacers, which centre the group.
	// Icons are all by class (cavekit-mojo-toolbar-icons.md): back, forward and new card the
	// framework's own; home, bookmark, share and find this package's (jihad-browser.css, the
	// framework's embossed grey on its 32x64 canvas), so the Persona's tint reaches all seven
	// alike (app/models/jihad-icon-tint.js).
	this.backItem = {icon: "back", command: "jihad-back", disabled: true};
	this.forwardItem = {icon: "forward", command: "jihad-forward", disabled: true};
	// Home: immediately right of forward, goes to the page JihadChromePrefs holds
	// (default https://lite.duckduckgo.com/lite/). Never disabled — unlike back/forward
	// it does not depend on page history.
	this.homeItem = {icon: "jihad-home", command: "jihad-home"};
	this.newCardItem = {icon: "new", command: "jihad-new-card"};
	// Share and Bookmarks open their submenus (setupSubmenus): Add Bookmark · Share Link · Add to
	// Launcher, and Bookmarks · History · Downloads — the upper-right menu of the other shells.
	this.libraryItem = {icon: "jihad-bookmark", submenu: "jihad-library-menu"};
	this.shareItem = {icon: "jihad-share", submenu: "jihad-share-menu"};
	// The row scrolls now (see the jihad-cmdmenu rules), so find lives here with the rest of
	// the controls rather than being tucked into the app menu for want of space. An icon, not
	// a label: a text item is the one thing in this row that cannot be a circle, and the row
	// reads as a set of round controls.
	this.findItem = {icon: "jihad-find", command: "jihad-find"};
	this.setupSubmenus();
	this.commandMenuModel = {visible: true, items: []};
	this.syncCommandMenu();
	// jihad-cmdmenu carries the horizontal-scroll rules in stylesheets/jihad-browser.css, so
	// the row can hold as many controls as the Enyo and Mochi shells rather than overflowing.
	this.controller.setupWidget(Mojo.Menu.commandMenu, {menuClass: "no-fade jihad-cmdmenu"},
		this.commandMenuModel);
	// Mojo.Menu.commandMenu is a key into the scene's widget setups, NOT an element
	// id — there is nothing to look up with controller.get() — so track readiness
	// here to know when modelChanged() has a widget to notify.
	this.commandMenuReady = true;

	// ── find-in-page ────────────────────────────────────────────────────────────────────────
	// Opened from the command row (see findItem above), which scrolls horizontally now.
	this.controller.setupWidget("jihad-find-input",
		// requiresEnterKey marks the field as taking Enter (x-mojo-consumes-enter): without it Mojo stops Enter's keydown
		// at the document and turns its keyup into a Tab (gesture.js), and the keyboard's Enter never reached the field
		// (find round 2026-11-19)
		{hintText: "Find in page", multiline: false, enterSubmits: true, requiresEnterKey: true,
		 textCase: Mojo.Widget.steModeLowerCase, autoReplace: false, changeOnKeyPress: true,
		 focusMode: Mojo.Widget.focusSelectMode},
		{});
	this.controller.setupWidget("jihad-find-prev", {type: Mojo.Widget.defaultButton}, {label: "Prev"});
	this.controller.setupWidget("jihad-find-next", {type: Mojo.Widget.defaultButton}, {label: "Next"});
	this.controller.setupWidget("jihad-find-done", {type: Mojo.Widget.defaultButton}, {label: "Done"});
	// T-684: the offer's three answers, Mojo's own buttons (Save the affirmative one)
	this.loginSaveModel = {label: $L("Save"), buttonClass: "affirmative"};
	this.controller.setupWidget("jihad-login-save", {type: Mojo.Widget.defaultButton}, this.loginSaveModel);
	this.controller.setupWidget("jihad-login-never", {type: Mojo.Widget.defaultButton}, {label: $L("Never for this site")});
	this.controller.setupWidget("jihad-login-later", {type: Mojo.Widget.defaultButton}, {label: $L("Not now")});
};

//* Find on page (cavekit-find-on-page.md, T-677). Show the find bar and put the cursor in it; the last word is offered
//* again, selected (the field's focusSelectMode), so typing replaces it.
MainAssistant.prototype.showFind = function () {
	var bar = this.controller.get("jihad-find");
	if (!bar) { return; }
	var wasShown = bar.style.display !== "none";
	bar.style.display = "";
	if (!wasShown) {
		this._findSent = "";
		this._findOut = 0;
		this.setFindResult(null);
		this.applyHeaderHeight();
		this.onPageScrolled(this._pageY);   // a strip slid away with the page comes back with the bar in it
	}
	var input = this.controller.get("jihad-find-input");
	if (input && input.mojo && input.mojo.focus) { input.mojo.focus(); }
};

MainAssistant.prototype.findShown = function () {
	var bar = this.controller.get("jihad-find");
	return !!(bar && bar.style.display !== "none");
};

//* Done: the bar goes, the keyboard with it, and the page's match is cleared (an empty word); the page stays where the
//* match put it.
MainAssistant.prototype.hideFind = function () {
	var bar = this.controller.get("jihad-find");
	if (!bar || bar.style.display === "none") { return; }
	var input = this.controller.get("jihad-find-input");
	if (input && input.mojo && input.mojo.blur) { input.mojo.blur(); }
	bar.style.display = "none";
	this.applyHeaderHeight();
	this.onPageScrolled(this._pageY);   // the strip follows the page again
	this._findSent = "";
	this._findOut = 0;
	this.callBrowserAdapter("findInPage", [""]);
};

MainAssistant.prototype.findValue = function () {
	var input = this.controller.get("jihad-find-input");
	return (input && input.mojo && input.mojo.getValue ? input.mojo.getValue() : "") || "";
};

//* A search: from the first letter, as the word is typed (the field's changeOnKeyPress). The same word again is
//* "next" to the engine's finder, which goes on from its match; backwards since T-674 (the adapter's findInPage takes
//* a direction, sent in the IPC's existing FindString field). The engine's answer is broadcast to every card, with no text
//* in it (Codex review 2026-11-19: the notification channel is a public bus): this card takes one while it is in front
//* with one of its searches out (handleFindResult). A clear (an empty word) has no answer.
MainAssistant.prototype.findAsk = function (text, backwards) {
	if (text) { this._findOut = (this._findOut || 0) + 1; }
	this.callBrowserAdapter("findInPage", backwards ? [text, true] : [text]);
};

MainAssistant.prototype.findTyped = function () {
	var text = this.findValue();
	if (text === this._findSent) { return; }   // a change on blur or Enter: the same word again would be "next"
	this._findSent = text;
	this._findDir = 1;
	this.setFindResult(null);
	this.findAsk(text, false);   // an empty word clears the page's match
};

//* A step; a word in the field not searched yet (the last one offered again, R5) is searched instead, once: a step on top
//* of it skipped its first match (Codex review 2026-11-19).
MainAssistant.prototype.findStep = function (backwards) {
	var v = this.findValue();
	if (!v || this._findOff) { return; }
	if (v !== this._findSent) { this.findTyped(); return; }
	this._findDir = backwards ? -1 : 1;
	this.findAsk(this._findSent, backwards);
};

//* Enter in the field is Next, on its keydown (the field takes Enter: requiresEnterKey in setup).
MainAssistant.prototype.findKeyDown = function (event) {
	if (event && event.keyCode === Mojo.Char.enter) {
		this.findStep(false);
	}
};

MainAssistant.prototype.handleFindResult = function (text) {
	if (!this._findOut || this.cardInFront === false || !this.findShown()) { return; }
	this._findOut--;   // the daemon answers in order: the last answer is the last search's
	var r = null;
	try { r = JSON.parse(text); } catch (e) { r = null; }
	if (r) { this.setFindResult(r); }
};

//* What the engine said of the last search: {index, total, more, wrapped}, or null while none is in.
MainAssistant.prototype.setFindResult = function (r) {
	var bar = this.controller.get("jihad-find"), count = this.controller.get("jihad-find-count");
	var none = false, label = "", note = "";
	if (r && this._findSent) {
		if (!r.total) {
			none = true;
			label = $L("No matches");
		} else {
			var of = r.total + (r.more ? "+" : "");
			label = r.index ? r.index + " " + $L("of") + " " + of : of + " " + $L("found");
			if (r.wrapped) { note = this._findDir < 0 ? $L("from the bottom") : $L("from the top"); }
		}
	}
	if (count) {
		count.textContent = label;
		if (note) {   // going round: a second line, inside the count's fixed width (the buttons never move)
			var n = this.controller.document.createElement("span");
			n.className = "jihad-find-note";
			n.textContent = note;
			count.appendChild(n);
		}
	}
	if (bar) {
		if (none) { bar.addClassName("jihad-find-none"); } else { bar.removeClassName("jihad-find-none"); }
	}
	// Prev and Next work from the first letter: only an empty field or a "No matches" turns them off, never a result not
	// in yet (a Mochi run lost one: Next stayed off and its tap did nothing, find round 2026-11-19)
	this._findOff = !(this._findSent || this.findValue()) || none;
	["jihad-find-prev", "jihad-find-next"].forEach(function (id) {
		var b = this.controller.get(id);
		if (b) { if (this._findOff) { b.addClassName("jihad-find-off"); } else { b.removeClassName("jihad-find-off"); } }
	}, this);
};

//* One-shot geometry probe for the command row, in the spirit of the Mochi address-bar fix:
//* a card-WebKit layout bug is invisible to inspection and obvious to arithmetic. If
//* scrollWidth exceeds clientWidth the row is genuinely overflowing AND scrollable, which is
//* the whole point of the jihad-cmdmenu rules; if the items were still absolutely positioned
//* they would overlap instead and scrollWidth would equal clientWidth.
//* One compact line about the command row, at ERROR level: Mojo.Log.warn is BELOW
//* this card's log threshold and never reaches /var/log/messages, which is why this
//* probe looked like it produced no output for weeks. Kept because the row's layout
//* is overridden in stylesheets/jihad-browser.css and has broken twice — once
//* running off the right edge, once clipped out of sight by the fade block.
MainAssistant.prototype.logCommandRowGeometry = function () {
	try {
		var row = document.querySelector(".palm-menu.command-menu.jihad-cmdmenu");
		if (!row) { Mojo.Log.error("[JIHAD-CMDGEOM] command row not in the document"); return; }
		var s = window.getComputedStyle ? window.getComputedStyle(row) : null;
		var r = row.getBoundingClientRect ? row.getBoundingClientRect() : null;
		var btns = row.querySelectorAll(".palm-menu-button");
		var b0 = btns.length && btns[0].getBoundingClientRect ? btns[0].getBoundingClientRect() : null;
		// A button top that is not the row top means the items have fallen out of the
		// row's box and overflow-y: hidden is clipping them (the 2026-08-05 bug).
		Mojo.Log.error("[JIHAD-CMDGEOM] buttons=" + btns.length +
			" row=" + (r ? Math.round(r.top) + "+" + Math.round(r.height) : "?") +
			" btn0=" + (b0 ? Math.round(b0.left) + "," + Math.round(b0.top) + " " +
				Math.round(b0.width) + "x" + Math.round(b0.height) : "?") +
			" client=" + row.clientWidth + " scroll=" + row.scrollWidth +
			" overflowX=" + (s && s.overflowX));
	} catch (e) { Mojo.Log.error("[JIHAD-CMDGEOM] " + e); }
};

MainAssistant.prototype.bindFindHandlers = function () {
	var prev = this.controller.get("jihad-find-prev");
	var next = this.controller.get("jihad-find-next");
	var done = this.controller.get("jihad-find-done");
	var input = this.controller.get("jihad-find-input");
	this.handleFindPrev = this.findStep.bind(this, true);
	this.handleFindNext = this.findStep.bind(this, false);
	this.handleFindDone = this.hideFind.bind(this);
	this.handleFindTyped = this.findTyped.bind(this);
	this.handleFindKeyDown = this.findKeyDown.bind(this);
	// Prev and Next keep the field's focus (Enyo's NoFocusButton): the keyboard stays up and the card keeps its size,
	// for a resize while the match scrolls put the page back where the card last had it (find round 2026-11-19)
	this.handleFindKeepFocus = function (e) { if (e && e.preventDefault) { e.preventDefault(); } };
	if (prev)  { prev.addEventListener(Mojo.Event.tap, this.handleFindPrev); prev.addEventListener("mousedown", this.handleFindKeepFocus, false); }
	if (next)  { next.addEventListener(Mojo.Event.tap, this.handleFindNext); next.addEventListener("mousedown", this.handleFindKeepFocus, false); }
	if (done)  { done.addEventListener(Mojo.Event.tap, this.handleFindDone); }
	// changeOnKeyPress: a propertyChange for every letter (and on blur and Enter, which findTyped drops)
	if (input) {
		input.addEventListener(Mojo.Event.propertyChange, this.handleFindTyped);
		input.addEventListener("keydown", this.handleFindKeyDown, true);
		// Enter's keyup goes no further than the widget: the field's own handler blurs on it (enterSubmits), and the keyboard
		// would go down at each Next; Enyo's and Mochi's fields keep it
		this.handleFindKeyUp = function (e) { if (e && e.keyCode === Mojo.Char.enter) { e.stopPropagation(); } };
		input.addEventListener("keyup", this.handleFindKeyUp, true);
	}
	// cavekit-find-on-page.md R1: Ctrl+F on a hardware keyboard while its keys come to the card (a card just opened: no
	// field has them, nor the page). Keys aimed at the page's plugin are the daemon's to judge: its keyDown sends
	// "find-open", or the page keeps the key. Ctrl's own keydown/keyup (17) is followed for its release (below).
	var self = this;
	this.handleCtrlF = function (e) {
		if (!e) { return; }
		if (e.keyCode === 17) {
			self._ctrlHeld = e.type === "keydown";
			// Mojo's stage reads key 17 as the phones' Sym key: its release over a focused field opens the accent picker
			// (controller_stage.js _keyHandler), and the find field had just taken the focus. That release goes no further.
			if (e.type === "keyup" && self._eatCtrlUp) { self._eatCtrlUp = false; e.stopPropagation(); e.preventDefault(); }
			return;
		}
		// ctrlKey, not a Ctrl seen going down: a release made in another card left that held (Codex review 2026-11-19)
		if (e.type === "keydown" && !e.ctrlKey) { self._ctrlHeld = false; }
		if (e.type !== "keydown" || !e.ctrlKey || e.altKey || e.metaKey) { return; }
		if (e.keyCode !== 70 && e.charCode !== 6) { return; }
		var t = e.target && e.target.tagName;
		if (t === "OBJECT" || t === "EMBED") { return; }
		e.preventDefault();
		self._eatCtrlUp = true;
		self.showFind();
	};
	this.controller.document.addEventListener("keydown", this.handleCtrlF, true);
	this.controller.document.addEventListener("keyup", this.handleCtrlF, true);
};

MainAssistant.prototype.bindHandlers = function () {
	this.handleLoadStarted = this.handleLoadStarted.bind(this);
	this.handleLoadProgress = this.handleLoadProgress.bind(this);
	this.handleLoadStopped = this.handleLoadStopped.bind(this);
	this.handleLoadFailed = this.handleLoadFailed.bind(this);
	this.handleTitleUrlChanged = this.handleTitleUrlChanged.bind(this);
	this.handleTitleChanged = this.handleTitleChanged.bind(this);
	this.handleUrlChanged = this.handleUrlChanged.bind(this);
	this.handleCreatePage = this.handleCreatePage.bind(this);
	this.handleMimeUnsupported = this.handleMimeUnsupported.bind(this);
	this.handleServerDisconnect = this.handleServerDisconnect.bind(this);
	this.handleServerConnect = this.handleServerConnect.bind(this);
	this.handleUrlRedirect = this.handleUrlRedirect.bind(this);
	this.handleAddressTap = this.handleAddressTap.bind(this);
	this.handleAddressDown = this.handleAddressDown.bind(this);
	this.handleAddressSubmit = this.handleAddressSubmit.bind(this);
	this.handleRetry = this.handleRetry.bind(this);
	this.handleReloadTap = this.handleReloadTap.bind(this);
	this.handleReloadDown = this.handleReloadDown.bind(this);
	this.handleReloadUp = this.handleReloadUp.bind(this);
	this.handleDownloadFinished = this.handleDownloadFinished.bind(this);
	this.handleMimeHandoff = this.handleMimeHandoff.bind(this);
};

//* WebView events are dispatched on the widget element (Mojo.Event.send(this.adapter,
//* ...) bubbles to it), so every listener attaches to the same node.
MainAssistant.prototype.webViewEvents = function () {
	return [
		[Mojo.Event.webViewLoadStarted, this.handleLoadStarted],
		[Mojo.Event.webViewLoadProgress, this.handleLoadProgress],
		[Mojo.Event.webViewLoadStopped, this.handleLoadStopped],
		[Mojo.Event.webViewDidFinishDocumentLoad, this.handleLoadStopped],
		[Mojo.Event.webViewLoadFailed, this.handleLoadFailed],
		[Mojo.Event.webViewSetMainDocumentError, this.handleLoadFailed],
		[Mojo.Event.webViewTitleUrlChanged, this.handleTitleUrlChanged],
		[Mojo.Event.webViewTitleChanged, this.handleTitleChanged],
		[Mojo.Event.webViewUrlChanged, this.handleUrlChanged],
		[Mojo.Event.webViewCreatePage, this.handleCreatePage],
		[Mojo.Event.webViewMimeNotSupported, this.handleMimeUnsupported],
		// A hand-off is a DOWNLOAD the engine has already started (it saves the file itself
		// and reports it through the download callbacks — see hookDownloads), not a page that
		// failed: it used to put up "This content type can't be displayed" over a transfer
		// that was in fact under way.
		[Mojo.Event.webViewMimeHandoff, this.handleMimeHandoff],
		[Mojo.Event.webViewDownloadFinished, this.handleDownloadFinished],
		[Mojo.Event.webViewServerDisconnect, this.handleServerDisconnect],
		[Mojo.Event.webViewServerConnect, this.handleServerConnect]
	].concat(Mojo.Event.webViewUrlRedirect ? [[Mojo.Event.webViewUrlRedirect, this.handleUrlRedirect]] : []);
};

MainAssistant.prototype.listen = function () {
	var view = this.controller.get(this.WEB_VIEW_ID);
	var events = this.webViewEvents();
	for (var i = 0; i < events.length; i++) {
		Mojo.Event.listen(view, events[i][0], events[i][1]);
	}
	// on the field's parent, in its capture: the TextField's own capture tap listener on the field itself was set up
	// first and focuses the field before a listener there runs (site-logins-page-blind, Mojo, 2026-11-29: the key's tap
	// still started an edit and the keyboard resized the page); the parent's capture runs before both
	this.addressHost = this.controller.get(this.ADDRESS_ID).parentNode;
	Mojo.Event.listen(this.addressHost, Mojo.Event.tap, this.handleAddressTap, true);
	this.addressHost.addEventListener("mousedown", this.handleAddressDown, true);
	// T-684: the offer's answers, and a finger put down on the page closes its sheet (the page takes the touch as well)
	this.loginSheetSave = this.answerLoginOffer.bind(this, 0);
	this.loginSheetNever = this.answerLoginOffer.bind(this, 1);
	this.loginSheetLater = this.answerLoginOffer.bind(this, 2);
	Mojo.Event.listen(this.controller.get("jihad-login-save"), Mojo.Event.tap, this.loginSheetSave);
	Mojo.Event.listen(this.controller.get("jihad-login-never"), Mojo.Event.tap, this.loginSheetNever);
	Mojo.Event.listen(this.controller.get("jihad-login-later"), Mojo.Event.tap, this.loginSheetLater);
	this.loginSheetPageDown = this.hideLoginSheet.bind(this);
	this.controller.get(this.WEB_VIEW_ID).addEventListener("mousedown", this.loginSheetPageDown, true);
	Mojo.Event.listen(this.controller.get(this.ADDRESS_ID), Mojo.Event.propertyChange,
		this.handleAddressSubmit);
	Mojo.Event.listen(this.controller.get(this.RETRY_ID), Mojo.Event.tap, this.handleRetry);
	this.handleErrorSettings = this.handleErrorSettings.bind(this);
	Mojo.Event.listen(this.controller.get(this.SETTINGS_ID), Mojo.Event.tap, this.handleErrorSettings);
	var rb = this.controller.get("jihad-reload");
	if (rb) {
		Mojo.Event.listen(rb, Mojo.Event.tap, this.handleReloadTap);
		rb.addEventListener("mousedown", this.handleReloadDown, false);
		rb.addEventListener("mouseup", this.handleReloadUp, false);
		rb.addEventListener("mouseout", this.handleReloadUp, false);
	}
	// T-580: the card's own turns in front (another app over it, the card view): the page frozen behind, thawed in front
	this.handleStageActivate = this.cardActivated.bind(this, true);
	this.handleStageDeactivate = this.cardActivated.bind(this, false);
	Mojo.Event.listen(this.controller.stageController.document, Mojo.Event.stageActivate, this.handleStageActivate);
	Mojo.Event.listen(this.controller.stageController.document, Mojo.Event.stageDeactivate, this.handleStageDeactivate);
};

//* T-580 (cavekit-flash.md R10): the adapter told whether the card is in front (its cardActivated): behind, the page is
//* frozen (no frames, its buffers given back, the Flash player's CPU boost with every card behind); in front, thawed.
MainAssistant.prototype.cardActivated = function (on) {
	var view = this.controller.get(this.WEB_VIEW_ID);
	var wa = view && view._mojoController && view._mojoController.assistant;
	if (wa && wa.adapter && wa.adapter.cardActivated) {
		try { wa.adapter.cardActivated(!!on); } catch (e) { Mojo.Log.error("[T-580] cardActivated: " + e); }
	}
};

//* `result` is what a scene we pushed handed back when it popped — the history
//* scene returns {url} for the entry the user tapped.
MainAssistant.prototype.activate = function (result) {
	this.cardInFront = true;
	this.urlKeyboard();
	this.openLoginSheetOnce();   // T-684: an offer told while the card was behind
	this.subscribeMediaKeys();
	this.setupScreenLock();
	if (this.mediaOn || this.videoOn) { this.setScreenHold(true); }
	if (this.videoOn) { this.lockPart("jihad-lock-button", true); }   // the lock dropped on the way out comes back with a video still playing
	this.adoptViewportModel();
	if (result && result.url) {
		this.openUrl(result.url);
	}
	this.hookDownloads();
	if (!this.checkedEngine) {
		this.checkedEngine = true;
		this.verifyEngineRouting();
	}
};

MainAssistant.prototype.deactivate = function () {
	this.cardInFront = false;
	this.hideLoginSheet();
	this.setScreenHold(false);
	this.dropScreenLock();
};

//* T-601: a Bluetooth headset's media keys (palm://com.palm.keys/media), relayed to the page's media through this
//* variant's daemon (mediaKey); pageFocused first so the daemon knows which card asks. Subscribed once.
MainAssistant.prototype.subscribeMediaKeys = function () {
	if (this.mediaKeysRequest) { return; }
	this.mediaKeysRequest = new Mojo.Service.Request("palm://com.palm.keys/media", {
		method: "status", parameters: {subscribe: true},
		onSuccess: this.gotMediaKey.bind(this),
		onFailure: function (r) { Mojo.Log.info("[T-601] media keys not available: %j", r); }
	});
};

MainAssistant.prototype.gotMediaKey = function (r) {
	if (!r || !r.key || (r.state && r.state !== "down")) { return; }
	this.callBrowserAdapter("pageFocused", [true]);
	this.controller.serviceRequest("palm://net.riverstonerelay.jihadBrowserMojo", {method: "mediaKey", parameters: {key: String(r.key)}});
	Mojo.Log.error("[T-601] media key %s", r.key);
};

MainAssistant.prototype.mediaPlaying = function (on) {
	Mojo.Log.error("[T-599] media-playing " + (on ? 1 : 0) + ", in front " + this.cardInFront);
	this.mediaOn = !!on;
	this.mediaStateChanged();
};

//* T-602: a video plays or stopped: the lock's button while one plays, gone 3 s after it stops.
MainAssistant.prototype.videoPlaying = function (on) {
	Mojo.Log.error("[T-602] video-playing " + (on ? 1 : 0) + ", in front " + this.cardInFront);
	this.videoOn = !!on;
	if (this.lockOffTimer) { clearTimeout(this.lockOffTimer); this.lockOffTimer = null; }
	if (on) { this.lockPart("jihad-lock-button", true); }
	else { this.lockOffTimer = setTimeout(function () { this.lockOffTimer = null; this.dropScreenLock(); }.bind(this), 3000); }
	this.mediaStateChanged();
};

//* The hold follows sound or a playing video, while the card is in front.
MainAssistant.prototype.mediaStateChanged = function () {
	var on = this.mediaOn || this.videoOn;
	if (this.mediaOffTimer) { clearTimeout(this.mediaOffTimer); this.mediaOffTimer = null; }
	if (on) {
		if (this.cardInFront !== false) { this.setScreenHold(true); }
	} else {
		this.mediaOffTimer = setTimeout(function () { this.mediaOffTimer = null; if (!this.mediaOn && !this.videoOn) { this.setScreenHold(false); } }.bind(this), 3000);
	}
};

//* T-695 (cavekit-youtube-acceleration.md R1, "plays full screen"): the page's full screen began or ended. The
//* notification goes to every card of this browser and names none: a "1" is taken by the card in front (the one the
//* finger was on), a "0" by any card whose page's full screen is on, so no card is left with its bars hidden.
MainAssistant.prototype.pageFullScreen = function (on) {
	var win = this.controller.window;
	var behind = this.cardInFront === false || !!(win && win.PalmSystem && win.PalmSystem.isActivated === false);
	if (on && behind) {
		if (!this.pageFs) { Mojo.Log.error("[T-695] page-fullscreen 1 not taken: the card is behind"); }
		return;
	}
	this.setPageFullScreen(on, on ? "the page entered it" : "the page left it");
};

//* The element fills the web view by itself (the node is the whole card below the status bar already: fitWebViewToScreen).
//* Here the floating top strip (the address bar, the find bar in it) and the command row leave: the strip by its display,
//* so the adapter's header goes to 0 with it (applyHeaderHeight), the row by the scene's setMenuVisible; and the scene asks
//* for full screen (enableFullScreenMode: the status bar hidden, this scene only). Out, all come back as they were: the row
//* only if it was showing, a full screen the scene already had left on. A load start and the daemon gone put it back too.
MainAssistant.prototype.setPageFullScreen = function (on, why) {
	on = !!on;
	if (on === !!this.pageFs) { return; }
	this.pageFs = on;
	var bar = this.controller.get("jihad-topbar");
	if (on) {
		this.pageFsMenuWas = this.commandMenuModel.visible !== false;
		this.pageFsSystemWas = !!this.fullScreenMode;
	}
	if (bar) { bar.style.display = on ? "none" : ""; }
	if (this.pageFsMenuWas) { this.controller.setMenuVisible(Mojo.Menu.commandMenu, !on); }
	if (!this.pageFsSystemWas) { this.setFullScreenMode(on); }
	// the node and the header for the new space now; the window's own resize (the status bar) runs _fitOnResize again
	this.fitWebViewToScreen();
	this.applyHeaderHeight();
	this.onPageScrolled(this._pageY);
	Mojo.Log.error("[T-695] page full screen " + (on ? "on" : "off") + " (" + why + "): bars " + (on ? "hidden" : "back") +
		", system full screen " + (this.fullScreenMode ? "on" : "off"));
};

//* The scene's full-screen mode (Mojo's per-scene switch), remembered so the page's full screen can put it back as it was.
MainAssistant.prototype.setFullScreenMode = function (on) {
	this.fullScreenMode = !!on;
	this.controller.enableFullScreenMode(this.fullScreenMode);
};

// --- T-602: the screen lock while a video plays (main-scene.html #jihad-lock-*), from the Atlas app's 0.9.6 ---
// The button at the top right of the page; locked, the shield over the page takes every tap, a tap shows "Screen
// locked", a tap on that asks "Unlock controls?", a second tap unlocks.
MainAssistant.prototype.lockPart = function (id, show) {
	var el = this.controller.get(id);
	if (el) { el.style.display = show ? "" : "none"; }
	return el;
};

MainAssistant.prototype.setupScreenLock = function () {
	if (this.lockSetUp) { return; }
	this.lockSetUp = true;
	var b = this.controller.get("jihad-lock-button"), sh = this.controller.get("jihad-lock-shield"), n = this.controller.get("jihad-lock-notice");
	this.lockButtonTap = this.lockButtonTap.bind(this);
	this.lockShieldTap = this.lockShieldTap.bind(this);
	this.lockNoticeTap = this.lockNoticeTap.bind(this);
	if (b) { Mojo.Event.listen(b, Mojo.Event.tap, this.lockButtonTap); }
	if (sh) { Mojo.Event.listen(sh, Mojo.Event.tap, this.lockShieldTap); }
	if (n) { Mojo.Event.listen(n, Mojo.Event.tap, this.lockNoticeTap); }
};

MainAssistant.prototype.dropScreenLock = function () {
	this.locked = false;
	this.lockPart("jihad-lock-shield", false); this.lockPart("jihad-lock-notice", false);
	var b = this.lockPart("jihad-lock-button", false);
	if (b) { b.removeClassName("jihad-lock-on"); }
};

MainAssistant.prototype.lockButtonTap = function (event) {
	if (event) { event.stop(); }
	if (this.locked) { this.lockShieldTap(); return; }
	this.locked = true;
	var b = this.controller.get("jihad-lock-button");
	if (b) { b.addClassName("jihad-lock-on"); }
	this.lockPart("jihad-lock-shield", true);
	this.showLockNotice($L("Screen locked"), "locked");
};

MainAssistant.prototype.lockShieldTap = function (event) {
	if (event && event.stop) { event.stop(); }
	if (this.locked && this.noticeStage !== "ask") { this.showLockNotice($L("Screen locked"), "locked"); }
};

MainAssistant.prototype.lockNoticeTap = function (event) {
	if (event && event.stop) { event.stop(); }
	if (this.noticeStage === "locked") {
		this.showLockNotice($L("Unlock controls? Tap again"), "ask");
	} else if (this.noticeStage === "ask") {
		this.locked = false;
		this.lockPart("jihad-lock-shield", false); this.lockPart("jihad-lock-notice", false);
		var b = this.controller.get("jihad-lock-button");
		if (b) { b.removeClassName("jihad-lock-on"); }
	}
};

MainAssistant.prototype.showLockNotice = function (text, stage) {
	this.noticeStage = stage;
	this.setText("jihad-lock-notice", text);
	this.lockPart("jihad-lock-notice", true);
	if (this.noticeTimer) { clearTimeout(this.noticeTimer); }
	this.noticeTimer = setTimeout(function () { this.noticeTimer = null; this.noticeStage = null; this.lockPart("jihad-lock-notice", false); }.bind(this), 3000);
};

MainAssistant.prototype.setScreenHold = function (hold) {
	hold = !!hold;
	if (this.screenHeld === hold) { return; }
	var sc = this.controller && this.controller.stageController;
	if (!sc || typeof sc.setWindowProperties !== "function") { Mojo.Log.error("[T-599] no stageController.setWindowProperties"); return; }
	this.screenHeld = hold;
	try { sc.setWindowProperties({blockScreenTimeout: hold}); } catch (e) { Mojo.Log.error("[T-599] setWindowProperties failed: " + e); }
	Mojo.Log.error("[T-599] screen hold " + (hold ? "on" : "off"));   // error: this app's lower levels do not reach the syslog
};

// --- the WebView as a screen-sized view (2026-10-07) ----------------------------------------
// Mojo.Widget.WebView was written for an adapter that is PAGE-sized: it sizes the plugin node
// to page x scale, pans by scrolling the scene, and pinches by resizing that node and scrolling
// the scene again. This browser's adapter is the Enyo one, which is VIEWPORT-sized and pans and
// zooms by itself (as it does in the Enyo and Mochi shells, where pinch is smooth and sharp).
// The two models met in every pinch: a grey card after pinching in and out, pages shrinking to
// a stripe (owner reports 2026-10-06/07). So this shell keeps the node the size of the visible
// area and hands every pinch step to the adapter, exactly as the other shells' views do:
//   _setDimensions   — whatever the widget asks (page size, a pinch step, a resize), the node
//                      stays the visible area, and the adapter fit-zooms the page into it;
//   pageDimensions / metaViewportSet — recorded, nothing resized (the adapter keeps the page's
//                      viewport limits itself);
//   gesture events   — the widget's own handlers are replaced by ones that pass start / change /
//                      end to the adapter in the node's own pixels, and keep a drag from
//                      scrolling the scene while two fingers are down.
// The node is the WebView's <object>; the widget instance is element._mojoController.assistant.
MainAssistant.prototype.adoptViewportModel = function () {
	var view = this.controller.get(this.WEB_VIEW_ID);
	var wa = view && view._mojoController && view._mojoController.assistant;
	if (!wa || wa._jihadViewport) {
		return;
	}
	wa._jihadViewport = true;
	var self = this, doc = this.controller.document;
	wa._setDimensions = function () { self.fitWebViewToScreen(); };
	wa.pageDimensions = function (width, height) {
		this.pageGotSize = width > 0 && height > 0;
		this.currPageWidth = width;
		this.currPageHeight = height;
		self.fitWebViewToScreen();
	};
	wa.metaViewportSet = function (initialScale, minimumScale, maximumScale, width, height, userScalable) {
		this.metaViewport = new Mojo.WebView.MetaViewport(initialScale, minimumScale, maximumScale,
			width, height, userScalable);
	};
	// T-525 (the emulated finger, 2026-10-24): before the adapter acts on a tap or a hold it asks its
	// eventListener — this widget assistant — `eventFired(event, info)` with the hit test; a true
	// answer claims the event. Mojo.Widget.WebView has no such method, so every hold fell through to
	// the engine's context event and a held link got the text commands only (Copy / Select All /
	// Reload / Find on Page). As the Mochi shell's JihadWebView.eventFired: a hold on a link or an
	// image is claimed and gets its own commands; a tap and any other hold fall through (claiming a
	// tap would stop every tap on the page).
	wa.eventFired = function (event, info) {
		if (!event || event.type !== "mousehold" || !info || info.isNull) {
			return false;
		}
		var link = info.isLink ? String(info.linkUrl || "") : "";
		var image = info.isImage ? String(info.imageUrl || "") : "";
		// T-710: an email or phone link's three fields of the daemon's (T-707: linkKind, linkCopy, linkCopyRefused) go on
		// with the hold by both ways, for that link's own menu (showHoldMenu)
		var kind = String(info.linkKind || ""), copy = String(info.linkCopy || ""), refused = String(info.linkCopyRefused || "");
		if (!link && !image) {
			// where the hold was, for a link or image whose page has the hold first (T-692: handlePageHold)
			// (its flags false and its addresses kept in the hit test's answer)
			self.passedHold = {at: Date.now(), x: Math.round(event.pageX || 0), y: Math.round(event.pageY || 0),
				linkUrl: String(info.linkUrl || ""), linkText: String(info.linkText || ""),
				imageUrl: String(info.imageUrl || ""), altText: String(info.altText || ""),
				linkKind: kind, linkCopy: copy, linkCopyRefused: refused};
			return false;
		}
		// the hold's point in the view's own pixels (the adapter's event: the document point times the zoom less the
		// scroll), which the adapter's image commands take (T-692)
		self.showHoldMenu({linkUrl: link, linkText: String(info.linkText || ""), imageUrl: image, altText: String(info.altText || ""),
			linkKind: kind, linkCopy: copy, linkCopyRefused: refused,
			x: Math.round(event.pageX || 0), y: Math.round(event.pageY || 0)});
		return true;
	};
	var at = function (event) {
		var node = wa.adapter, r = node.getBoundingClientRect();
		return {x: Math.round(event.centerX - r.left), y: Math.round(event.centerY - r.top)};
	};
	var start = function (event) {
		event.stop();
		if (!wa.pageGotSize) {
			return;
		}
		if (wa._removeElementHighlight) { wa._removeElementHighlight(); }
		wa.inPinchZoom = true;      // the widget's drag handler stops the scene scrolling on this
		wa.pageManipulated = true;
		var c = at(event);
		wa.adapter.gestureStart(c.x, c.y, event.scale, event.rotation || 0, c.x, c.y);
	};
	var change = function (event) {
		event.stop();
		if (!wa.inPinchZoom) {
			return;
		}
		var c = at(event);
		wa.adapter.gestureChange(c.x, c.y, event.scale, event.rotation || 0, c.x, c.y);
	};
	var end = function (event) {
		event.stop();
		if (!wa.inPinchZoom) {
			return;
		}
		wa.inPinchZoom = false;
		var c = at(event);
		wa.adapter.gestureEnd(c.x, c.y, event.scale, event.rotation || 0, c.x, c.y);
	};
	// Off with the widget's (it listens on the document from its _activate), on with ours — and
	// ours under the widget's own handler names, so its later _activate/_deactivate add and
	// remove these instead.
	Mojo.Event.stopListening(doc, "gesturestart", wa._gestureStartHandler, false);
	Mojo.Event.stopListening(doc, "gesturechange", wa._gestureChangeHandler, false);
	Mojo.Event.stopListening(doc, "gestureend", wa._gestureEndHandler, false);
	wa._gestureStartHandler = start;
	wa._gestureChangeHandler = change;
	wa._gestureEndHandler = end;
	Mojo.Event.listen(doc, "gesturestart", start, false);
	Mojo.Event.listen(doc, "gesturechange", change, false);
	Mojo.Event.listen(doc, "gestureend", end, false);
	// A drag on the page belongs to the adapter, which pans the page itself. Left to the scene
	// scroller, the drag is CLAIMED there and the finger's moves are cancelled before they reach
	// the plugin, so nothing pans (owner 2026-10-07: "scrolling does not work"). Stopping the
	// drag at the WebView keeps the scroller out of it.
	var dragStart = function (event) {
		event.stop();
	};
	Mojo.Event.stopListening(wa.controller.element, Mojo.Event.dragStart, wa._dragStartHandler, false);
	wa._dragStartHandler = dragStart;
	Mojo.Event.listen(wa.controller.element, Mojo.Event.dragStart, dragStart, false);
	// A flick is the adapter's too: its velocity goes to the kinetic scroller, whose coast the other
	// shells have (BasicWebView.flickHandler, Mochi's flickHandler). LunaSysMgr hands the card the
	// flick by window.Mojo.handleGesture while the finger's drag is still open, and the scroller takes
	// it only then: the framework's Mojo.Event.flick comes at the finger's lift, too late. So the call
	// is met here, and a flick that began on the web view goes on to the framework only as before. By
	// finger 2026-11-05: 600 px flicked moved 442 px and no further, the first flick on a page none.
	// One wrapper to a window, whatever scenes come and go in it: the widget of the moment is looked up.
	var w = wa.controller.window;
	if (w && w.Mojo && w.Mojo.handleGesture) {
		w._jihadFlickWidget = wa;
		if (!w._jihadFlickWrapped) {
			w._jihadFlickWrapped = true;
			var lastDown = null, before = w.Mojo.handleGesture;
			w.document.addEventListener("mousedown", function (e) { lastDown = e.target; }, true);
			w.Mojo.handleGesture = function (type, properties) {
				var cur = w._jihadFlickWidget;
				if (type === "flick" && properties && lastDown && cur && cur.adapter && cur.adapter.handleFlick &&
				    cur.controller.element.contains(lastDown) &&
				    typeof properties.xVel === "number" && typeof properties.yVel === "number") {
					cur.adapter.handleFlick(Math.round(properties.xVel), Math.round(properties.yVel));
				}
				return before.apply(this, arguments);
			};
		}
	}
	// The framework's own flick event stops at the WebView, as the drag does (the scene scroller
	// would claim it).
	var flick = function (event) {
		event.stop();
	};
	if (wa._flickHandler) {
		Mojo.Event.stopListening(wa.controller.element, Mojo.Event.flick, wa._flickHandler, false);
	}
	wa._flickHandler = flick;
	Mojo.Event.listen(wa.controller.element, Mojo.Event.flick, flick, false);
	// A tap is the adapter's too: it takes the finger's own tap (as in the Enyo and Mochi shells)
	// and the widget's single-tap handler sent a SECOND click for every one (two identical
	// clickAt per tap in the daemon log, 2026-10-08). That handler stands down. Its plain tap
	// handler stays: it clicks nothing, and it keeps the tap that linkClicked reports with
	// webViewLinkClicked (Codex review 2026-10-08). The double-tap stays too (it is what asks
	// the engine for the block to zoom to).
	Mojo.Event.stopListening(wa.adapter, "singletap", wa._singleTapHandler, false);
	wa._singleTapHandler = function () {};
	// The widget remembers each page's zoom at load start and puts it back at load stop. It
	// keeps that zoom in currScale, which nothing maintains under this model (it stays 1), so
	// a reload, Back/Forward or a revisit of any page whose fit is not 1 was forced to 1.0
	// behind the adapter's back - drawn upscaled, the right and bottom of the page out of
	// reach (inspector 2026-10-08, P1). The adapter keeps the page's zoom itself.
	wa._saveCurrentPagePosition = function () {};
	wa._restoreCurrentPagePosition = function () {};
	// The adapter reports every scroll of the page to the widget it calls back (scrolledTo with
	// the negated scroll); the top strip follows it.
	wa.scrolledTo = function (x, y) { self.onPageScrolled(-y); };
	this.fitWebViewToScreen();
	this.applyHeaderHeight();
	if (!this._fitOnResize) {
		this._fitOnResize = function () { self.fitWebViewToScreen(); self.applyHeaderHeight(); };
		this.controller.window.addEventListener("resize", this._fitOnResize, false);
	}
	Mojo.Log.error("[Jihad] WebView in the screen-sized model");
};

//* The adapter keeps a header strip as tall as the floating top strip above the page, so the
//* page starts below it and the strip can scroll away with it. Re-sent whenever the strip's
//* height changes (find bar, rotation); the error panel is pushed below the strip too.
MainAssistant.prototype.applyHeaderHeight = function () {
	var bar = this.controller.get("jihad-topbar"), view = this.controller.get(this.WEB_VIEW_ID);
	var wa = view && view._mojoController && view._mojoController.assistant;
	if (!bar || !wa || !wa.adapter) {
		return;
	}
	var h = bar.offsetHeight;
	var err = this.controller.get("jihad-error");
	if (err) { err.style.top = h + "px"; }
	if (h === this._headerHeight) {
		return;
	}
	try {
		wa.adapter.setHeaderHeight(h);
		this._headerHeight = h;
	} catch (e) {
		Mojo.Log.error("[Jihad] setHeaderHeight not ready: %s", e);
	}
};

//* The page's scroll (from the adapter, header included): the strip slides up with the first
//* `header` pixels of it and stays away below that; back at the top it is whole again.
MainAssistant.prototype.onPageScrolled = function (y) {
	var bar = this.controller.get("jihad-topbar");
	if (!bar) {
		return;
	}
	this._pageY = y || 0;
	var h = this._headerHeight || bar.offsetHeight, off = Math.max(0, Math.min(h, y || 0));
	// The find bar is in the strip: it stays while the bar shows, or a match scrolled to slid it away and the next
	// tap on Next fell on the page (find round 2026-11-19, cavekit-find-on-page.md R3). hideFind puts it back.
	if (this.findShown()) { off = 0; }
	if (off === this._topbarOff) {
		return;
	}
	this._topbarOff = off;
	bar.style.webkitTransform = off ? "translate3d(0,-" + off + "px,0)" : "";
};

//* The node is the whole card below the status bar: the top strip floats over its head and
//* the command row over its foot. The scene then has nothing to scroll, so a drag reaches the
//* adapter, which pans the page itself.
MainAssistant.prototype.fitWebViewToScreen = function () {
	var view = this.controller.get(this.WEB_VIEW_ID);
	var wa = view && view._mojoController && view._mojoController.assistant;
	var node = wa && wa.adapter, win = this.controller.window;
	if (!node) {
		return;
	}
	var top = Math.max(0, Math.round(node.getBoundingClientRect().top));
	var w = win.innerWidth, h = Math.max(100, win.innerHeight - top);
	if (node.style.width !== w + "px") { node.style.width = w + "px"; }
	if (node.style.height !== h + "px") { node.style.height = h + "px"; }
	if (wa.sceneScroller && wa.sceneScroller.scrollTo) {
		var p = wa.sceneScroller.getScrollPosition && wa.sceneScroller.getScrollPosition();
		if (p && (p.left || p.top)) { wa.sceneScroller.scrollTo(0, 0); }
	}
};

//* THE DAEMON'S NON-BLOCKING MESSAGE CHANNEL (cavekit-gre-widgets.md R5).
//*
//* One subscription to THIS VARIANT'S OWN Luna service, opened at setup() and left open for
//* the life of the scene; every informational line the daemon raises arrives on it and becomes
//* a transient toast (../models/jihad-toast.js). Statements — "Cookies cleared.", "<add-on>
//* installed." — used to have no route but msgDialog*, which stops the render daemon until
//* this card answers; a message with no possible answer must not be able to do that.
//*
//* controller.serviceRequest rather than a bare Mojo.Service.Request: the controller owns the
//* request's lifetime and cancels the subscription when the scene is popped, which is exactly
//* the lifetime this subscription wants.
//*
//* CONTRACT: this is the first palm:// URI this variant uses, and it is our own per-variant
//* service name — never com.palm.browserServer, which is the stock daemon we coexist with and
//* whose clearCookies would clear the wrong browser. No adapter method and no YAP id is added;
//* the frozen sets in cavekit-mojo-ui.md R3 and cavekit-ipc-contract.md R1 are untouched.
MainAssistant.prototype.subscribeNotifications = function () {
	JihadToast.attach(this.controller.window);
	// Off device (Mojo.Host.browser) there is no Luna bus; serviceRequest would fail
	// asynchronously and log noise on every desktop preview run.
	if (!window.PalmSystem) {
		return;
	}
	// The lightweight theme ("persona") in force, once at start; changes come on the
	// notification channel as category "theme".
	this.controller.serviceRequest("palm://net.riverstonerelay.jihadBrowserMojo", {
		method: "getTheme",
		parameters: {},
		onSuccess: function (r) { this.applyTheme(r && r.theme ? r.theme : null); }.bind(this),
		onFailure: function () {}
	});
	this.notificationRequest = this.controller.serviceRequest(
		"palm://net.riverstonerelay.jihadBrowserMojo", {
			method: "notifications",
			// subscribe goes in the request PARAMETERS — that is what travels to the daemon and
			// what makes Mojo hold the request open for repeated onSuccess calls. resubscribe
			// re-arms it if the daemon restarts, so a card does not go permanently deaf.
			parameters: {subscribe: true},
			resubscribe: true,
			onSuccess: this.handleNotification.bind(this),
			onFailure: function (response) {
				// Mojo.Log.error, not .warn: warn does not reach the device log in this
				// framework build, and a subscription that never opened is exactly the thing
				// somebody will be looking for when no toast ever appears.
				Mojo.Log.error("[Jihad] notifications subscription failed: %j", response);
			}
		});
};

//* Every reply on that subscription: the immediate {"returnValue":true,"subscribed":true}
//* handshake as well as each later push. Only a payload carrying `text` is a message — the
//* handshake is not one, and showing it would put an empty toast up at every card launch.
//* Paint the lightweight theme ("persona") on the toolbar, or take it off (null): the header
//* image anchored top right behind the bar, accentcolor where it does not reach, textcolor on
//* the text — as Firefox 52 / Pale Moon / Basilisk drew one. The image is the file the engine
//* persisted in the profile (inside this app's own directory, so the card may load it), or the
//* site's URL until then. Colours are kept to CSS colour syntax.
MainAssistant.prototype.applyTheme = function (theme) {
	var bar = this.controller.get("jihad-toolbar");
	if (!bar) {
		return;
	}
	this.theme = theme || null;
	if (!theme || typeof theme !== "object") {
		bar.style.background = ""; bar.style.color = "";
		this.themeCommandRow("", "");
		this.applyThemeColors(null);
		return;
	}
	var color = function (c) { return (typeof c === "string" && /^[#a-zA-Z0-9(),.%\s-]{1,40}$/.test(c)) ? c : ""; };
	var url = function (u) { return (typeof u === "string" && /^(https?:\/\/|file:\/\/\/)[^\s"'()]+$/.test(u)) ? u : ""; };
	var accent = color(theme.accentcolor), text = color(theme.textcolor);
	var bg = this.themeBackground(theme, url, color);
	bar.style.background = "";
	bar.style.backgroundColor = bg.color;
	bar.style.backgroundImage = bg.image;
	bar.style.backgroundPosition = bg.position;
	bar.style.backgroundRepeat = bg.repeat;
	bar.style.backgroundSize = bg.size;
	bar.style.color = text;
	// The command row is this shell's second bar (cavekit-persona-formats.md R3): the theme's toolbar
	// colour fills its circles when it names one, else the accent; its seven icons are tinted to the
	// theme's icon colour, else the toolbar text colour, else the text colour (cavekit-mojo-toolbar-icons.md R2).
	var cols = (theme.colors && typeof theme.colors === "object") ? theme.colors : {};
	this.themeCommandRow(color(cols.icons) || color(cols.toolbar_text) || text, color(cols.toolbar) || accent);
	this.applyThemeColors(theme);
};

//* A Persona's other colours (R3): the address field and this card's menus as one stylesheet (the
//* menus exist only while open, and the field swaps its inner node on focus, so rules reach them as
//* they appear), and the start page's two colours, which travel in its url like its shortcuts. No
//* colours: the sheet is emptied and every part looks as before. Only CSS colour syntax gets in.
MainAssistant.prototype.applyThemeColors = function (theme) {
	var c = (theme && theme.colors && typeof theme.colors === "object") ? theme.colors : {};
	var ok = function (v) { return (typeof v === "string" && /^[#a-zA-Z0-9(),.%\s-]{1,40}$/.test(v)) ? v : ""; };
	var css = [], rule = function (sel, decls) {
		var body = [], k;
		for (k in decls) {
			if (decls.hasOwnProperty(k) && decls[k]) { body.push(k + ": " + decls[k] + " !important"); }
		}
		if (body.length) { css.push(sel + " { " + body.join("; ") + "; }"); }
	};
	// background-color, not background: the padlock is the field's background-image.
	rule("#jihad-toolbar .jihad-address", {"background-color": ok(c.toolbar_field), "border-color": ok(c.toolbar_field_border)});
	rule("#jihad-toolbar .jihad-address input, #jihad-toolbar .jihad-address > div", {"color": ok(c.toolbar_field_text)});
	rule("#jihad-toolbar.focused .jihad-address", {"background-color": ok(c.toolbar_field_focus)});
	rule("#jihad-toolbar.focused .jihad-address input, #jihad-toolbar.focused .jihad-address > div", {"color": ok(c.toolbar_field_text_focus)});
	var popup = ok(c.popup), popupText = ok(c.popup_text), popupBorder = ok(c.popup_border);
	// Never a long press's menu (popupClass jihad-hold-menu: showHoldMenu, handlePageHold): Mojo's own look under any
	// Persona (cavekit-image-menu.md R1, cavekit-email-phone-links.md R1). The app menu and the share submenus keep these.
	var pc = ".palm-popup-container:not(.jihad-hold-menu)";
	if (popup || popupBorder) {
		rule(pc + " .palm-popup-wrapper", {"-webkit-border-image": "none", "background": popup,
			"border": popupBorder ? "1px solid " + popupBorder : "", "border-radius": "10px"});
	}
	rule(pc + " .title, " + pc + " .palm-row-wrapper, " + pc + " .label", {"color": popupText});
	rule(pc + " .palm-row", {"border-color": popupBorder});
	rule(pc + " .palm-row.selected, " + pc + " .palm-row:active", {"background": ok(c.popup_highlight), "color": ok(c.popup_highlight_text)});
	// The labels inside carry popup_text themselves, so the highlight's text colour is set on them
	// too: inheriting it from the row never reaches them (Codex 2026-10-12, round 17).
	rule(pc + " .palm-row.selected .palm-row-wrapper, " + pc + " .palm-row.selected .label, " +
		pc + " .palm-row:active .palm-row-wrapper, " + pc + " .palm-row:active .label", {"color": ok(c.popup_highlight_text)});
	var doc = this.controller.document, sheet = doc.getElementById("jihad-theme-colors");
	if (!sheet) {
		sheet = doc.createElement("style");
		sheet.id = "jihad-theme-colors";
		doc.getElementsByTagName("head")[0].appendChild(sheet);
	}
	sheet.textContent = css.join("\n");
	// The start page: re-open it now if it is showing, else when it next shows (as its shortcuts).
	var ntp = (ok(c.ntp_background) || ok(c.ntp_text)) ? JSON.stringify({bg: ok(c.ntp_background), text: ok(c.ntp_text)}) : "";
	if (ntp !== (this._ntpColors || "")) {
		this._ntpColors = ntp;
		if (this.url && this.isStartPage(this.url)) {
			this.openUrl(this.startPageUrl());
		} else {
			this._chromePrefsStale = true;
		}
	}
};

//* The bar's background for a Persona, as CSS longhands with one entry per picture, top first:
//* the header (a wallpaper-sized one fitted to the bar, as the Persona component marks it with
//* headerFit; one made for a toolbar at its own size, top right as Firefox anchors it, unless the
//* theme places it), then a layered theme's other pictures (cavekit-persona-formats.md R2), all
//* over the accent colour. Positions and tilings are Firefox's own words only.
MainAssistant.prototype.themeBackground = function (theme, url, color) {
	var POS = /^(left|center|right|top|bottom)( (left|center|right|top|bottom))?$/, REP = /^(no-repeat|repeat|repeat-x|repeat-y)$/;
	var img = [], pos = [], rep = [], size = [], i, u;
	var header = url(theme.headerURL), fit = !!header && theme.headerFit === "cover";
	var stretch = !!header && theme.headerFit === "stretch";   // a colour-only Persona's drawn picture
	if (header) {
		img.push("url(" + header + ")");
		pos.push(fit ? "center center" : (stretch ? "left top" : (POS.test(theme.headerPosition) ? theme.headerPosition : "right top")));
		rep.push(REP.test(theme.headerRepeat) ? theme.headerRepeat : "no-repeat");
		size.push(fit ? "cover" : (stretch ? "100% 100%" : "auto"));
	}
	var layers = (Object.prototype.toString.call(theme.layers) === "[object Array]") ? theme.layers.slice(0, 6) : [];   // parsed in another window: not this one's Array
	for (i = 0; i < layers.length; i++) {
		u = layers[i] && url(layers[i].url);
		if (!u) {
			continue;
		}
		img.push("url(" + u + ")");
		pos.push(POS.test(layers[i].position) ? layers[i].position : "right top");
		rep.push(REP.test(layers[i].repeat) ? layers[i].repeat : "no-repeat");
		size.push("auto");
	}
	return {color: color(theme.accentcolor), image: img.length ? img.join(", ") : "none",
		position: pos.join(", "), repeat: rep.join(", "), size: size.join(", ")};
};

//* Whether a CSS colour (a theme's textcolor, in any form the browser accepts) is dark: the
//* browser resolves it on a detached element. Unreadable → not dark.
MainAssistant.prototype.isDarkColor = function (c) {
	if (!c) {
		return false;
	}
	var doc = this.controller.document, d = doc.createElement("div"), m;
	d.style.color = c;
	doc.body.appendChild(d);
	m = /rgba?\((\d+),\s*(\d+),\s*(\d+)/.exec(this.controller.window.getComputedStyle(d, null).color || "");
	doc.body.removeChild(d);
	return !!m && (0.299 * m[1] + 0.587 * m[2] + 0.114 * m[3]) < 128;
};

//* The command row under a Persona: its circles take ACCENT, its seven icons TINT (the theme's
//* icon colour, else its toolbar text colour, else its text colour; "" for none). The icons are
//* the framework's back, forward and new card and this shell's home, bookmark, share and find, all
//* in the framework's embossed grey; a tint colours all seven as one set, their shading kept
//* (app/models/jihad-icon-tint.js, cavekit-mojo-toolbar-icons.md R2, R3), but only where the tint
//* stands out from the circle under it (ACCENT, else the framework's own dark circle): a dark text
//* colour with no accent leaves the bar grey, as the ink set's guard did (Codex r13). The light and
//* dark copy sets this chose between are retired.
//* The sprite position the framework slides for the pressed state is left alone. The framework
//* redraws the row when its model changes; the tint, like the circles, is stylesheet and survives it.
MainAssistant.prototype.themeCommandRow = function (tint, accent) {
	// All of it is STYLESHEET, keyed off classes on <body> plus one generated colour rule: the
	// menu widget rebuilds the row's buttons whenever its model changes (every load start and
	// stop), and theming set on the buttons themselves was wiped by each rebuild and put back a
	// tick later — the circles flashed at every load (owner 2026-10-07). Rules apply to the
	// rebuilt buttons as they appear. See "theme on the command row" in jihad-browser.css.
	// Without an accent colour the row keeps the framework's own dark circles. jihad-themed-ink
	// now darkens only the circles' inner ring, for a dark tint.
	var doc = this.controller.document, body = doc.body, ink = this.isDarkColor(tint);
	body.className = body.className.replace(/\s*jihad-themed(-ink)?/g, "") +
		(accent ? " jihad-themed" + (ink ? " jihad-themed-ink" : "") : "");
	JihadIconTint.apply(doc, this.controller.window, tint, accent);
	var css = doc.getElementById("jihad-theme-css");
	if (!css) {
		css = doc.createElement("style");
		css.id = "jihad-theme-css";
		doc.getElementsByTagName("head")[0].appendChild(css);
	}
	css.textContent = accent ? "body.jihad-themed .palm-menu.command-menu.jihad-cmdmenu .palm-menu-button { background-color: " + accent + "; }" : "";
};

MainAssistant.prototype.handleNotification = function (response) {
	if (!response || !response.text) {
		return;
	}
	// The settings page asking this card to clear the history list it keeps (this shell has
	// no bookmarks). The request and the sentence to show arrive together.
	// T-599: the page's media started or stopped: the stage's blockScreenTimeout held while it plays, released 3 s
	// after it stops (a seek or the next clip is not a stop) or when the card leaves the front.
	if (response.category === "media-playing") {
		this.mediaPlaying(response.text === "1");
		return;
	}
	// T-602: a <video> plays (with sound or without): the screen lock's button, and the hold too
	if (response.category === "video-playing") {
		this.videoPlaying(response.text === "1");
		return;
	}
	// T-695: the page's element went into HTML5 full screen ("1") or left it ("0"): the bars and the status bar
	if (response.category === "page-fullscreen") {
		this.pageFullScreen(response.text === "1");
		return;
	}
	// T-712: a page's mailto:, tel: or sms: address too long to hand to its app (the daemon opened nothing): said by the
	// card in front
	if (response.category === "link-refused") {
		if (this.cardInFront !== false) { JihadToast.show("info", $L("This link is too long to open."), true); }
		return;
	}
	// T-720: the test rig's hook (the daemon's inject channel, `cardhook handoff-refuse`, the only source of this category:
	// the engine drops it from its script route, so no page or add-on raises one). The card in front (not one behind, nor
	// one not yet activated) answers its next open of a mailto:, tel: or sms: address as the system answers a refusal
	// (handleUrlRedirect), once. Kept in memory only, off at every start
	if (response.category === "test-hook") {
		var win = this.controller.window;
		var behind = this.cardInFront === false || !!(win && win.PalmSystem && win.PalmSystem.isActivated === false);
		if (response.text === "handoff-refuse" && !behind) {
			this._refuseNextHandoff = true;
			// error, as the card's words are: Mojo's info lines do not reach the system log
			Mojo.Log.error("[test-hook] armed: the next email or phone handoff is refused");
		}
		return;
	}
	if (response.category === "chrome-clear-history") {
		JihadHistory.clear();
	}
	if (response.category === "chrome-clear-bookmarks") {
		JihadBookmarks.clear();
	}
	// What the daemon says about printing belongs to the Print scene while it is up; with it
	// closed a job still running reports by toast, and a printer list nobody is looking at is
	// dropped (it is JSON, not a sentence).
	if (String(response.category).indexOf("print-") === 0) {
		if (typeof PrintAssistant !== "undefined" && PrintAssistant.current) {
			PrintAssistant.current.notification(response.category, response.text);
			return;
		}
		if (response.category === "print-printers") {
			return;
		}
	}
	// The long-press menu's traffic with the engine: what is under the finger, and where the
	// copied text was put. Neither is a sentence to show.
	if (response.category === "theme") {
		var theme = null;
		try { theme = JSON.parse(response.text); } catch (e) { theme = null; }
		this.applyTheme(theme);
		return;
	}
	// cavekit-find-on-page.md: the count of a search, and Ctrl+F on a keyboard (to the card in front)
	if (response.category === "find-result") {
		this.handleFindResult(response.text);
		return;
	}
	if (response.category === "find-open") {
		// Ctrl is still held: its release must not open Mojo's accent picker on the find field (handleCtrlF)
		if (this.cardInFront !== false && !this.pageFs) { this._eatCtrlUp = !!this._ctrlHeld; this.showFind(); }   // not over a page in full screen: its bar is hidden there (T-695)
		return;
	}
	if (response.category === "page-hold") {
		this.handlePageHold(response.text);
		return;
	}
	if (response.category === "page-copied") {
		this.handlePageCopied(response.text);
		return;
	}
	// What the engine says about a copy or a cut is broadcast to every card; it is shown by
	// the one that asked.
	if (response.category === "page-copy-empty" && !this.takeCopyAsked()) {
		return;
	}
	if ((response.category === "page-cut" || response.category === "page-cut-refused") && !this.takeCutAsked()) {
		return;
	}
	JihadToast.show(response.category, response.text);
};

// --- the padlock ---------------------------------------------------------------------------
//* On a page that came over TLS the address field carries a padlock at its left edge (drawn
//* as the field's background: the field is a framework widget and redraws its own children).
MainAssistant.prototype.updateLock = function () {
	var field = this.controller.get(this.ADDRESS_ID);
	this.secure = !this.loadFailed && /^https:\/\//i.test(this.url || "");
	if (field) {
		if (this.secure) {
			field.addClassName("jihad-secure");
		} else {
			field.removeClassName("jihad-secure");
		}
	}
};

//* A tap on the padlock (the left 40 px of a field that shows one) says whose certificate the
//* page was served with, instead of starting an edit. Asked of this browser's own daemon,
//* which answers this variant's own card only; pageFocused first, because the question goes
//* over Luna and cannot say which card is asking.
//* The address field asks the system keyboard for its address layout (a "/" and ".com" on the first layer), as the Enyo
//* and Mochi address inputs do (inputType "url"): the TextField widget renders a plain text input, and the layout follows
//* the input's type. Without it a "/" was on the symbols layer only (site-logins-script-left2, Mojo, 2026-11-28: the
//* letters' layer put a space where the address layout has "/", and the address was searched for).
MainAssistant.prototype.urlKeyboard = function () {
	var field = this.controller.get(this.ADDRESS_ID), input = field && field.querySelector("input");
	if (input && input.type !== "url") {
		try { input.type = "url"; } catch (e) {}
	}
};

//* Which of the field's badges stands under a page x: "key", "lock" or "" (the text, or a target outside the field).
MainAssistant.prototype.addressBadgeAt = function (pageX, target) {
	var field = this.controller.get(this.ADDRESS_ID), x;
	if ((!this.secure && !this.loginOffer) || !field || pageX === undefined || (target && !field.contains(target))) {
		return "";
	}
	x = pageX - field.getBoundingClientRect().left;
	// T-684: the key stands after the padlock (40 px further) or alone at the left edge
	if (this.loginOffer && x >= (this.secure ? 40 : 0) && x <= (this.secure ? 72 : 40)) {
		return "key";
	}
	return this.secure && x <= 40 ? "lock" : "";
};

//* A finger put down on the key or the padlock does not start an edit: the field's own mousedown would focus it, the
//* keyboard come up and the page under it be resized (site-logins-page-blind, Mojo, 2026-11-28: the page saw two
//* resize events as the sheet opened and closed). The tap that follows still comes (only the default is prevented).
MainAssistant.prototype.handleAddressDown = function (event) {
	if (this.addressBadgeAt(event && event.pageX, event && event.target)) {
		event.preventDefault();
	}
};

MainAssistant.prototype.handleAddressTap = function (event) {
	var down = event && event.down, badge = this.addressBadgeAt(down && down.pageX, event && event.target);
	if (badge === "key") {
		event.stop();
		this.openLoginSheet();
		return;
	}
	if (badge !== "lock") {
		return;
	}
	event.stop();
	this.callBrowserAdapter("pageFocused", [true]);
	this.controller.serviceRequest("palm://net.riverstonerelay.jihadBrowserMojo", {
		method: "pageCertificate",
		parameters: {},
		onSuccess: this.showPageCertificate.bind(this),
		onFailure: this.showPageCertificate.bind(this)
	});
};

MainAssistant.prototype.showPageCertificate = function (r) {
	var lines = [], c = r && r.connection, bits = [];
	function party(label, p) {
		var out = [], keys = ["commonname", "organization", "unit"], i;
		if (!p) {
			return;
		}
		for (i = 0; i < keys.length; i++) {
			if (p[keys[i]]) {
				out.push(String(p[keys[i]]));
			}
		}
		if (out.length) {
			lines.push(label + ": " + out.join(", "));
		}
	}
	if (r && r.returnValue && r.secure) {
		party($L("Issued to"), r.subject);
		party($L("Issued by"), r.issuer);
		if (r.startdate) { lines.push($L("Valid from") + ": " + r.startdate); }
		if (r.expiredate) { lines.push($L("Valid until") + ": " + r.expiredate); }
		if (r.serialNumber) { lines.push($L("Serial number") + ": " + r.serialNumber); }
		if (r.sha256) { lines.push($L("SHA-256 fingerprint") + ": " + r.sha256); }
		if (c) {
			if (c.protocol) { bits.push(String(c.protocol)); }
			if (c.cipher) { bits.push(String(c.cipher)); }
			if (c.keyLength) { bits.push(c.keyLength + $L("-bit keys")); }
		}
		if (bits.length) { lines.push($L("Connection") + ": " + bits.join(", ")); }
		// Whether the certificate was believed, and whether the page counts as secure.
		if (r.overridden || r.untrusted || r.mismatch || r.badTime) {
			lines.push((r.mismatch ? $L("This certificate was issued for a different site.") :
				r.badTime ? $L("This certificate is not valid at this time.") :
				$L("This certificate could not be verified.")) + (r.overridden ? " " + $L("You chose to trust it.") : ""));
		}
		if (r.broken) { lines.push($L("This page is not fully secure: part of it, or the connection itself, is not protected.")); }
	}
	this.controller.showAlertDialog({
		title: $L("Certificate"),
		// The dialog takes text, not markup: the certificate's own strings are shown as they are.
		message: lines.length ? lines.join("\n") : $L("No certificate information is available for this page."),
		allowHTMLMessage: false,
		choices: [{label: $L("OK"), value: "ok"}],
		onChoose: function () {}
	});
};

// --- long-press menu -----------------------------------------------------------------------
//* A finger held on the page. Mojo.Widget.WebView claims no hold, so every one goes to the
//* engine, which gives the page its contextmenu event, selects the word under the finger (or
//* focuses the text field) and says what it found: {editable, selected}. The menu is what a
//* desktop browser offers on a right-click. Every card of this variant hears the report; only
//* the one the user is in acts on it.
MainAssistant.prototype.handlePageHold = function (text) {
	var sc = this.controller.stageController, s = null, items = [];
	var active = sc.isActiveAndHasScenes ? sc.isActiveAndHasScenes() : sc.active;
	if (!active) {
		return;
	}
	try { s = JSON.parse(text); } catch (e) { s = null; }
	s = s || {};
	// T-692: a link or image whose page listens for holds had its event first and left it alone: the hold menu the
	// card would have raised at once (cavekit-image-menu.md R1)
	// taken once, and only for four seconds after this card passed its hold on (as the other two shells: a notice
	// names no card)
	var ph = this.passedHold || {};
	this.passedHold = null;
	if (!ph.at || Date.now() - ph.at > 4000) { ph = {}; }
	if (s.hit && (ph.linkUrl || ph.imageUrl)) {
		this.showHoldMenu({linkUrl: ph.linkUrl || "", linkText: ph.linkText || "", imageUrl: ph.imageUrl || "", altText: ph.altText || "",
			linkKind: ph.linkKind || "", linkCopy: ph.linkCopy || "", linkCopyRefused: ph.linkCopyRefused || "",
			x: ph.x || 0, y: ph.y || 0});
		return;
	}
	if (s.editable) {
		// A field that takes no edits (read-only, disabled) is for copying only.
		if (!s.readOnly) {
			items.push({label: $L("Paste"), command: "page-paste"});
		}
		if (s.selected) {
			items.push({label: $L("Copy"), command: "page-copy"});
			if (!s.readOnly) {
				items.push({label: $L("Cut"), command: "page-cut"});
			}
		}
		items.push({label: $L("Select All"), command: "page-select-all"});
	} else {
		if (s.selected) {
			items.push({label: $L("Copy"), command: "page-copy"});
		}
		items.push({label: $L("Select All"), command: "page-select-all"});
		if (this.canGoBack) {
			items.push({label: $L("Back"), command: "page-back"});
		}
		if (this.canGoForward) {
			items.push({label: $L("Forward"), command: "page-forward"});
		}
		items.push({label: $L("Reload"), command: "page-reload"});
		items.push({label: $L("Find on Page"), command: "page-find"});
	}
	// a long press's menu: Mojo's own look under any Persona (popupClass, as showHoldMenu)
	this.controller.popupSubmenu({
		onChoose: this.handlePageMenuChoice.bind(this),
		popupClass: "jihad-hold-menu",
		items: items
	});
};

//* The commands for a held link or image (T-525): a new card, a share, the address copied.
MainAssistant.prototype.showHoldMenu = function (held) {
	var items = [];
	this.held = held;
	// T-710 (cavekit-email-phone-links.md R1): an email or phone link (the daemon's linkKind, T-707) has its own two
	// entries and none of the web link's
	if (held.linkUrl && held.linkKind === "email") {
		items.push({label: $L("Send Email"), command: "hold-contact-open"});
		items.push({label: $L("Copy Email Address"), command: "hold-contact-copy"});
	} else if (held.linkUrl && held.linkKind === "tel") {
		items.push({label: $L("Call"), command: "hold-contact-open"});
		items.push({label: $L("Copy Phone Number"), command: "hold-contact-copy"});
	} else if (held.linkUrl && held.linkKind === "sms") {
		items.push({label: $L("Send Message"), command: "hold-contact-open"});
		items.push({label: $L("Copy Phone Number"), command: "hold-contact-copy"});
	} else if (held.linkUrl) {
		items.push({label: $L("Open in New Card"), command: "hold-open"});
		items.push({label: $L("Share Link"), command: "hold-share"});
		items.push({label: $L("Copy URL"), command: "hold-copy"});
	}
	if (held.imageUrl) {
		// T-692 (cavekit-image-menu.md R1): the image's entries under the names the three interfaces share, on the
		// daemon's getImageInfoAtPoint and saveImageAtPoint (T-687)
		items.push({label: $L("Open Image in New Card"), command: "hold-open-image"});
		items.push({label: $L("Copy Image"), command: "hold-copy-picture"});
		items.push({label: $L("Copy Image Address"), command: "hold-copy-image"});
		items.push({label: $L("Copy To Photos"), command: "hold-save-image"});
		items.push({label: $L("Set Wallpaper"), command: "hold-wallpaper"});
	}
	// The hold this submenu was raised for, bound into its own choice: a late page-hold replay can raise a second
	// submenu over the first, and a pick in either acts on its own hold, never on the last one (T-710 review, F5).
	// popupClass: a long press's menu is Mojo's own look under any Persona (applyThemeColors passes it by).
	this.controller.popupSubmenu({
		onChoose: function (command) { this.held = held; this.handleHoldChoice(command); }.bind(this),
		popupClass: "jihad-hold-menu",
		items: items
	});
};

MainAssistant.prototype.handleHoldChoice = function (command) {
	var held = this.held || {}, url;
	if (command === "hold-open" || command === "hold-open-image") {
		// Web addresses only, as window.open is: a page's file: or data: link must not reach a new card.
		url = String((command === "hold-open" ? held.linkUrl : held.imageUrl) || "");
		// the hit test cuts an address at 4096 bytes: one of that length is not whole and is not opened
		if (url.length >= 4096) {
			JihadToast.show("info", $L("This address is too long to open in a new card."));
			return;
		}
		if (!/^(https?|ftp):/i.test(url)) {
			JihadToast.show("info", $L("Only web addresses open in a new card."));
			return;
		}
		this.openNewCard(url);
	} else if (command === "hold-copy") {
		try {
			this.controller.stageController.setClipboard(held.linkUrl, false);
			JihadToast.show("info", $L("Address copied."));
		} catch (e) {
			JihadToast.show("info", $L("The address could not be copied."));
		}
	} else if (command === "hold-contact-open") {
		this.openHeldContact(held);
	} else if (command === "hold-contact-copy") {
		this.copyHeldContact(held);
	} else if (command === "hold-copy-image") {
		this.copyImageAddress(held);
	} else if (command === "hold-copy-picture") {
		this.copyPicture(held);
	} else if (command === "hold-save-image") {
		this.saveHeldImage(held, "/media/internal", $L("The image could not be saved to Photos"), function () {
			// where it went, in the Photos app's own terms: the media index's album for the top of the media storage
			JihadToast.show("info", $L("Saved to Photos, in the album Miscellaneous"), true);
		});
	} else if (command === "hold-wallpaper") {
		this.saveHeldImage(held, "jihad:wallpaper", $L("The wallpaper could not be set"), this.setWallpaperFrom.bind(this));
	} else if (command === "hold-share") {
		this.controller.serviceRequest("palm://com.palm.applicationManager", {
			method: "launch",
			parameters: {
				id: "com.palm.app.email",
				params: {summary: held.linkText || $L("Check out this link..."), text: held.linkUrl}
			},
			onFailure: function (response) {
				Mojo.Log.warn("[Jihad] share failed: %j", response);
			}
		});
	}
};

//* T-710 (cavekit-email-phone-links.md R1): Send Email, Call or Send Message opens the link as a tap on it does, by the
//* system's handoff (handleUrlRedirect). An address the hit test cut (4096 bytes) is not the link and is not opened.
MainAssistant.prototype.openHeldContact = function (held) {
	var url = String((held && held.linkUrl) || "");
	// T-712: the hit test gives it as its app is handed it (under 4096 bytes); one it could not is the link as written,
	// refused here by the same rule (never opened raw)
	if (url.length >= 4096 || JihadUrl.cleanPersonalLink(url, 4095) === null) {
		JihadToast.show("info", $L("This link is too long to open from here; tap the link instead."), true);
		return;
	}
	this.handleUrlRedirect({url: url});
};

//* T-710 (R2, R3): Copy Email Address or Copy Phone Number puts the daemon's copy (T-707: the addresses or numbers alone,
//* joined by ", ") on the system clipboard; a refused copy (linkCopyRefused) leaves the clipboard as it was. Either is
//* said. The words name the action alone: never an address or a number (R7).
MainAssistant.prototype.copyHeldContact = function (held) {
	var t = held || {}, email = t.linkKind === "email", copy = String(t.linkCopy || ""), why = String(t.linkCopyRefused || ""), word;
	if (copy.length > 4096) {
		why = "long";
	}
	if (copy && !why) {
		try {
			this.controller.stageController.setClipboard(copy, false);
			word = email ? $L("Email address copied") : $L("Phone number copied");
		} catch (e) {
			word = email ? $L("The email address could not be copied.") : $L("The phone number could not be copied.");
		}
	} else if (why === "none") {
		word = email ? $L("This link has no email address to copy.") : $L("This link has no phone number to copy.");
	} else if (why === "unsafe") {
		word = email ? $L("This link's email address holds characters that cannot be copied.") : $L("This link's phone number holds characters that cannot be copied.");
	} else if (why === "long") {
		word = email ? $L("This link's email addresses cannot be copied: the link is too long.") : $L("This link's phone numbers cannot be copied: the link is too long.");
	} else {
		word = email ? $L("The email address could not be copied.") : $L("The phone number could not be copied.");
	}
	JihadToast.show("info", word, true);
};

//* T-692: the adapter's image commands through the widget's own adapter object (its plugin's methods by name), as the
//* Enyo app reaches them through viewCall: the variable-method path, the audited callBrowserAdapter set unchanged.
MainAssistant.prototype.adapterCall = function (method, args) {
	var view = this.controller.get(this.WEB_VIEW_ID);
	var wa = view && view._mojoController && view._mojoController.assistant;
	if (!wa || !wa.adapter || typeof wa.adapter[method] !== "function") { return false; }
	try { wa.adapter[method].apply(wa.adapter, args); return true; } catch (e) { Mojo.Log.error("[T-692] " + method + ": " + e); return false; }
};

//* The address of the source the page shows (srcset and <picture> chosen), the hold's own only when the daemon gives
//* none; a data: address over 4096 characters refused with a word (cavekit-image-menu.md R3).
MainAssistant.prototype.copyImageAddress = function (held) {
	var self = this, done = false;
	// the hold's own address only when whole: the hit test cuts one at 4096 bytes
	var whole = function (u) { u = String(u || ""); return u.length >= 4096 ? "" : u; };
	var copy = function (src) {
		if (done) { return; }
		done = true;
		src = String(src || "");
		if (!src) { JihadToast.show("info", $L("No image address was found there."), true); return; }
		if (src.length > 4096) { JihadToast.show("info", $L("This image's address is too long to copy; use Copy Image instead."), true); return; }
		try {
			self.controller.stageController.setClipboard(src, false);
			JihadToast.show("info", $L("Image address copied"), true);
		} catch (e) {
			JihadToast.show("info", $L("The image's address could not be copied."), true);
		}
	};
	if (!this.adapterCall("getImageInfoAtPoint", [held.x, held.y, function (info) { copy(info && info.success && info.src ? info.src : whole(held.imageUrl)); }])) {
		copy(whole(held.imageUrl));
		return;
	}
	setTimeout(function () { copy(whole(held.imageUrl)); }, 3000);
};

//* T-688: the picture onto the engine's clipboard, its address as the system's text (see the Enyo shell's copyImageClick).
MainAssistant.prototype.copyPicture = function (held) {
	var self = this, done = false;
	var ended = function (ok, src) {
		if (done) { return; }
		done = true;
		if (ok && src) {
			try { self.controller.stageController.setClipboard(String(src), false); JihadToast.show("info", $L("Image copied"), true); return; } catch (e) {}
		}
		JihadToast.show("info", $L("The image could not be copied") + (!ok && src ? ": " + src + "." : "."), true);
	};
	if (!this.adapterCall("saveImageAtPoint", [held.x, held.y, "jihad:clipboard", ended])) { ended(false, ""); return; }
	setTimeout(function () { ended(false, ""); }, 5000);
};

//* The image saved by the daemon from what the engine loaded into DIR, its path to `then`; a failure said.
MainAssistant.prototype.saveHeldImage = function (held, dir, failWord, then) {
	var done = false;
	// why, as the daemon tells it in the answer's path (the storage full or not there, the image gone): T-689
	var fail = function (why) { if (!done) { done = true; JihadToast.show("info", failWord + (why ? ": " + why + "." : "."), true); } };
	var self = this;
	if (!this.adapterCall("saveImageAtPoint", [held.x, held.y, dir, function (ok, path) {
		if (done) {
			// an answer after the deadline is not lost: a wallpaper's scratch file is ended, a saved file said
			if (ok && path) { if (dir === "jihad:wallpaper") { self.adapterCall("saveImageAtPoint", [0, 0, "jihad:done:" + path, function () {}]); } else { then(path); } }
			return;
		}
		if (!ok || !path) { fail(ok ? "" : path); return; }
		done = true;
		then(path);
	}])) { fail(""); return; }
	setTimeout(function () { fail(""); }, 60000);
};

//* The system's own wallpaper import, then its preference (as the Enyo and Mochi shells set it).
//* T-689: `path` is the daemon's scratch file ("jihad:wallpaper"); "jihad:done:" has the daemon remove it once the
//* system has its own copy or has refused it.
MainAssistant.prototype.setWallpaperFrom = function (path) {
	var c = this.controller, self = this, ended = false;
	var end = function (word) {
		if (ended) { return; }   // one word, one end: the system's answer or the half minute, whichever is first
		ended = true;
		self.adapterCall("saveImageAtPoint", [0, 0, "jihad:done:" + path, function () {}]);
		JihadToast.show("info", word, true);
	};
	var refused = $L("The wallpaper could not be set: the system could not use this image.");
	setTimeout(function () { end(refused); }, 30000);
	c.serviceRequest("palm://com.palm.systemservice", {
		method: "wallpaper/importWallpaper",
		parameters: {target: path},   // no scale: the whole picture fitted to the screen, as the system's own Photos app asks
		onSuccess: function (r) {
			if (!r || !r.wallpaper) { end(refused); return; }
			c.serviceRequest("palm://com.palm.systemservice", {
				method: "setPreferences",
				parameters: {wallpaper: r.wallpaper},
				onSuccess: function () { end($L("Wallpaper set")); },
				onFailure: function () { end(refused); }
			});
		},
		onFailure: function () { end(refused); }
	});
};

MainAssistant.prototype.handlePageMenuChoice = function (command) {
	switch (command) {
	case "page-select-all":
		this.callBrowserAdapter("selectAll");
		break;
	case "page-copy":
		// The text comes back by way of handlePageCopied. What the engine says about a copy
		// is broadcast to every card, so the card remembers that it asked.
		this.copyAsked = {at: Date.now(), cut: false};
		this.askCopy();
		break;
	case "page-cut":
		// A copy, and then — only once the text is on the clipboard — the adapter's cut,
		// which tells the engine to delete what it handed over (handlePageCopied).
		this.copyAsked = {at: Date.now(), cut: true};
		this.askCopy();
		break;
	case "page-paste":
		this.pasteIntoPage();
		break;
	case "page-back":
		this.callBrowserAdapter("goBack");
		break;
	case "page-forward":
		this.callBrowserAdapter("goForward");
		break;
	case "page-reload":
		this.hideError();
		this.callBrowserAdapter("reloadPage");
		break;
	case "page-find":
		this.showFind();
		break;
	}
};

//* Ask the engine to copy the selection. The WebView widget's copy(callback) hands its one
//* argument to the adapter as given, and the adapter takes one argument only when it is an
//* object: called with none, the widget passes `undefined`, the adapter answers "Bad
//* arguments" and nothing is copied (device 2026-10-06). So the call always carries a
//* function. The engine's yes/no arrives here; the text itself comes by handlePageCopied. A
//* no means nothing is coming: if the engine's own word on why ("Nothing is selected.", on the
//* notification channel, which may land before or after this) has not shown by then, the
//* card says so itself, so the user is not left waiting on a Copy that did nothing.
MainAssistant.prototype.askCopy = function () {
	var self = this, win = this.controller.window;
	this.callBrowserAdapter("copy", [function (ok) {
		if (ok) {
			return;
		}
		Mojo.Log.error("[Jihad] copy: the engine handed nothing over");
		win.setTimeout(function () {
			if (self.takeCopyAsked()) {
				JihadToast.show("info", $L("The text could not be copied."));
			}
		}, 1500);
	}]);
};

//* The copy this card asked for within the last five seconds, once.
MainAssistant.prototype.takeCopyAsked = function () {
	var a = this.copyAsked;
	this.copyAsked = null;
	return (a && Date.now() - a.at < 5000) ? a : null;
};

//* How a cut this card asked for ended ("Cut.", or why not): its to show, nobody else's.
MainAssistant.prototype.takeCutAsked = function () {
	var at = this.cutAsked;
	this.cutAsked = 0;
	return !!(at && Date.now() - at < 5000);
};

//* The engine has written the selected text where this card may load it: a one-call script in
//* the app's own clip/ directory (a card can load a local file from nowhere else, and the
//* clipboard is the card's to write). `name` is that file's name.
MainAssistant.prototype.handlePageCopied = function (name) {
	var win = this.controller.window, doc = this.controller.document, sc = this.controller.stageController;
	var script, asked = this.takeCopyAsked(), self = this, done = false;
	if (!asked || !/^copy-[0-9a-f-]+\.js$/.test(String(name))) {
		return;
	}
	function failed() {
		if (done) {
			return;
		}
		done = true;
		win.jihadClip = null;
		JihadToast.show("info", $L("The text could not be copied."));
	}
	script = doc.createElement("script");
	win.jihadClip = function (text) {
		if (done) {
			return;
		}
		done = true;
		win.jihadClip = null;
		try {
			sc.setClipboard(String(text), false);
		} catch (e) {
			JihadToast.show("info", $L("The text could not be copied."));
			return;
		}
		// True from this moment whatever the cut does; "Cut." replaces it if the engine
		// confirms the deletion (the "page-cut" notification).
		JihadToast.show("info", $L("Copied."));
		if (asked.cut) {
			self.cutAsked = Date.now();
			self.callBrowserAdapter("cut");
		}
	};
	script.onload = function () {
		if (script.parentNode) {
			script.parentNode.removeChild(script);
		}
		failed();                           // it loaded and never called: not a clip script
	};
	script.onerror = function () {
		if (script.parentNode) {
			script.parentNode.removeChild(script);
		}
		failed();
	};
	script.src = "clip/" + name;
	doc.body.appendChild(script);
};

//* `text` as the pieces a paste is sent in. One message to the engine holds 16 KB and a longer
//* string is dropped whole (the IPC's own limit), so each piece is at most 12000 bytes of
//* UTF-8, and no piece ends inside a surrogate pair.
MainAssistant.prototype.pasteChunks = function (inText) {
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

//* Paste: the clipboard is read here (only a card can) — the system's paste into a throwaway
//* textarea — and typed into the page's focused field. The paste is not synchronous and
//* takes anything from a few milliseconds to more than 60 (measured in the Mochi shell, same
//* platform call), so the textarea is watched for up to 600 ms before the clipboard is
//* called empty.
MainAssistant.prototype.pasteIntoPage = function () {
	var doc = this.controller.document, win = this.controller.window, self = this, tries = 0;
	var ta = doc.createElement("textarea"), parts, i;
	ta.style.position = "absolute";
	ta.style.left = "-2000px";
	ta.style.top = "0";
	ta.value = "";
	doc.body.appendChild(ta);
	try {
		ta.select();
		if (win.PalmSystem && win.PalmSystem.paste) {
			win.PalmSystem.paste();
		} else {
			doc.execCommand("paste");
		}
	} catch (e) {
		Mojo.Log.error("[Jihad] paste: %s", e);
	}
	// Another app decides what is on the clipboard, so its size is bounded here.
	function look() {
		var text = ta.value;
		if (!text && ++tries < 15) {
			win.setTimeout(look, 40);
			return;
		}
		try { ta.blur(); } catch (e) {}
		if (ta.parentNode) {
			ta.parentNode.removeChild(ta);
		}
		if (!text) {
			JihadToast.show("info", $L("The clipboard is empty."));
		} else if (text.length > 262144) {
			JihadToast.show("info", $L("The clipboard holds too much text to paste here."));
		} else {
			parts = self.pasteChunks(String(text));
			for (i = 0; i < parts.length; i++) {
				self.callBrowserAdapter("insertStringAtCursor", [parts[i]]);
			}
		}
	}
	win.setTimeout(look, 20);
};

//* This card must run on THIS variant's adapter and no other (cavekit-mojo-ui.md R3).
//* Mojo.Widget.WebView hard-codes the stock plugin MIME and ../models/
//* jihad-engine-override.js rewrites it before the plugin goes live; if that ever
//* stopped taking effect the card would silently render on the stock Mojo browser
//* engine instead, which looks like success. So check the live <object> once the
//* scene is up and surface it as an error rather than let it pass.
MainAssistant.prototype.verifyEngineRouting = function () {
	var view = this.controller.get(this.WEB_VIEW_ID);
	var plugin = (view && view.querySelector) ? view.querySelector("object") : null;
	if (!plugin) {
		// Off-device (Mojo.Host.browser) the widget substitutes an <img> placeholder.
		return;
	}
	if (!JihadEngine.isOurs(plugin)) {
		Mojo.Log.error("[Jihad] WebView is bound to '%s', not '%s'",
			plugin.getAttribute("type"), JihadEngine.MIME);
		this.showError(null, $L("The browser engine could not be started for this app."));
	}
};

MainAssistant.prototype.cleanup = function () {
	if (this.loginSheetSave) {   // T-684
		Mojo.Event.stopListening(this.controller.get("jihad-login-save"), Mojo.Event.tap, this.loginSheetSave);
		Mojo.Event.stopListening(this.controller.get("jihad-login-never"), Mojo.Event.tap, this.loginSheetNever);
		Mojo.Event.stopListening(this.controller.get("jihad-login-later"), Mojo.Event.tap, this.loginSheetLater);
		this.controller.get(this.WEB_VIEW_ID).removeEventListener("mousedown", this.loginSheetPageDown, true);
	}
	if (this.handleStageActivate) {
		Mojo.Event.stopListening(this.controller.stageController.document, Mojo.Event.stageActivate, this.handleStageActivate);
		Mojo.Event.stopListening(this.controller.stageController.document, Mojo.Event.stageDeactivate, this.handleStageDeactivate);
	}
	if (this._fitOnResize) {
		this.controller.window.removeEventListener("resize", this._fitOnResize, false);
		this._fitOnResize = null;
	}
	if (this.handleCtrlF) {
		this.controller.document.removeEventListener("keydown", this.handleCtrlF, true);
		this.controller.document.removeEventListener("keyup", this.handleCtrlF, true);
	}
	var view = this.controller.get(this.WEB_VIEW_ID);
	var events = this.webViewEvents();
	for (var i = 0; i < events.length; i++) {
		Mojo.Event.stopListening(view, events[i][0], events[i][1]);
	}
	if (this.addressHost) {
		Mojo.Event.stopListening(this.addressHost, Mojo.Event.tap, this.handleAddressTap, true);
		this.addressHost.removeEventListener("mousedown", this.handleAddressDown, true);
	}
	Mojo.Event.stopListening(this.controller.get(this.ADDRESS_ID), Mojo.Event.propertyChange,
		this.handleAddressSubmit);
	Mojo.Event.stopListening(this.controller.get(this.RETRY_ID), Mojo.Event.tap, this.handleRetry);
	Mojo.Event.stopListening(this.controller.get(this.SETTINGS_ID), Mojo.Event.tap, this.handleErrorSettings);
	var rbc = this.controller.get("jihad-reload");
	if (rbc) {
		Mojo.Event.stopListening(rbc, Mojo.Event.tap, this.handleReloadTap);
		rbc.removeEventListener("mousedown", this.handleReloadDown, false);
		rbc.removeEventListener("mouseup", this.handleReloadUp, false);
		rbc.removeEventListener("mouseout", this.handleReloadUp, false);
	}
	// The toast holds a node in this scene's document and a pending timer in its window; both
	// have to go with the scene or the timer fires against a torn-down document.
	JihadToast.detach();
};

// --- the single app-facing adapter surface (FROZEN SET) ---------------------

//* Proxy a BrowserAdapter method call to the plugin through the WebView widget's own
//* exposed method of the same name (widget.goBack() -> adapter.goBack(), and so on).
//* The set of method-name LITERALS passed here is grep-audited against the Enyo-1.0
//* app and must stay a subset of it — see the file header.
//*
//* The widget wraps the adapter methods of its day and no others: it has no cut and no
//* pageFocused (both existed in the stock adapter; the widget simply never exposed them),
//* so those two calls went to the warning below and nothing happened — Cut copied and
//* deleted nothing, and the padlock's question was asked without saying whose card it was
//* (device 2026-10-06). A method the widget does not wrap is called on the plugin element
//* the widget made — the one <object> inside the widget's element, carrying this variant's
//* MIME type — which is what every wrapper does inside (`element.mojo` is the widget's
//* exposed face, not the widget, and does not carry its `adapter`). The literal set above is
//* unchanged by this. On the device's framework build the widget wraps copy, selectAll,
//* insertStringAtCursor, goBack, goForward, reloadPage and stopLoad of this set; cut,
//* pageFocused AND findInPage take the plugin road — so Find on Page, too, had never reached
//* the engine from this shell. A plugin method answers a failure by throwing its message
//* (the widget's wrappers catch theirs); caught here and logged, the same as a missing one.
MainAssistant.prototype.callBrowserAdapter = function (method, args) {
	var view = this.controller.get(this.WEB_VIEW_ID);
	var widget = view && view.mojo, plugin = view && view.querySelector("object");
	if (widget && typeof widget[method] === "function") {
		return widget[method].apply(widget, args || []);
	}
	if (plugin && typeof plugin[method] === "function") {
		try {
			return plugin[method].apply(plugin, args || []);
		} catch (e) {
			Mojo.Log.error("[Jihad] BrowserAdapter %s: %s", method, e);
			return undefined;
		}
	}
	// Error level: warn is below the device log's threshold, and this line silent is how
	// a Cut that did nothing passed for a day.
	Mojo.Log.error("[Jihad] BrowserAdapter method unavailable: %s", method);
};

// --- navigation -------------------------------------------------------------

//* Jihad's own pages open with the keyboard away, so the whole page shows (the owner,
//* 2026-10-12): the address field gives up the focus when one is opened.
MainAssistant.prototype.isJihadPage = function (url) {
	return /^about:(settings|preferences|personas|addons)(?:[#?]|$)/.test(url || "");
};
MainAssistant.prototype.keyboardAwayFor = function (url) {
	if (this.isJihadPage(url)) {
		var address = this.controller.get(this.ADDRESS_ID);
		if (address && address.mojo && address.mojo.blur) { address.mojo.blur(); }
	}
};

//* Open what the user typed. JihadUrl decides url-vs-search exactly as the Enyo and
//* Mochi shells do. Routed through the widget's own openURL — the WebView-internal
//* plugin path — NOT through callBrowserAdapter, mirroring Enyo-1.0's BasicWebView
//* (urlChanged -> openURL), so it does not widen the audited app-facing set.
MainAssistant.prototype.openUrl = function (text) {
	// T-711, T-713 (cavekit-email-phone-links.md R4, R6; review F6): a typed or pasted mailto:, tel: or sms: address, a
	// bookmark's or a history entry's, opens its app by the system's handoff, as a tap on such a link does
	// (handleUrlRedirect, which says when no app opens it): never a search, never a page load, never the card's
	// address. The field goes back to the page's address (syncChrome).
	var personal = JihadUrl.personalLink(text);
	if (personal) {
		this.handleUrlRedirect({url: JihadUrl.cleanPersonalLink(personal, 8192) || personal});   // T-712: cleaned once, here
		this.syncChrome();
		return;
	}
	var url = JihadUrl.normalize(text);
	if (!url) {
		return;
	}
	this.keyboardAwayFor(url);
	this._keyboardAwayUrl = this.isJihadPage(url) ? url : null;
	var view = this.controller.get(this.WEB_VIEW_ID);
	this.hideError();
	if (view && view.mojo && view.mojo.openURL) {
		view.mojo.openURL(url);
	}
};

MainAssistant.prototype.handleAddressSubmit = function (event) {
	// requiresEnterKey is set, so this fires only when the user commits the field.
	var value = (event && event.value !== undefined) ? event.value : this.addressModel.value;
	var address = this.controller.get(this.ADDRESS_ID);
	if (address && address.mojo && address.mojo.blur) {
		address.mojo.blur();
	}
	this.openUrl(value);
};

MainAssistant.prototype.handleRetry = function () {
	this.hideError();
	// Fall back to the start page so the button is never a dead end, even when the
	// failure arrived before any url was committed.
	// startPageUrl(), not the bare startUrl: the start page is a DOCUMENT rendered by the
	// engine and gets its shortcut list from the url fragment, so retrying with the bare url
	// would silently drop the user's links back to the built-in defaults.
	this.openUrl(this.failedUrl || this.url || this.startPageUrl());
};

//* Menu commands and the back gesture (Mojo's chain of command).
MainAssistant.prototype.handleCommand = function (event) {
	if (event.type === Mojo.Event.back && this.pageFs) {
		// T-695: first, the page's full screen: the gesture is the adapter's goBack, which the daemon takes for "leave the
		// page's full screen" then and does not navigate. Sent even with no history behind the page (where Mojo would pop
		// the scene or minimise the card), and stopped, so nothing else happens. The bars come back with the daemon's "0".
		this.callBrowserAdapter("goBack");
		this.stopEvent(event);
		Mojo.Log.error("[T-695] back gesture in the page's full screen: goBack sent to leave it, the card stays");
		return;
	}
	if (event.type === Mojo.Event.command) {
		switch (event.command) {
		case "jihad-back":
			this.callBrowserAdapter("goBack");
			break;
		case "jihad-home":
			this.openUrl(JihadChromePrefs.loadHome());
			break;
		case "jihad-forward":
			this.callBrowserAdapter("goForward");
			break;
		case "jihad-reload":
			this.hideError();
			this.callBrowserAdapter("reloadPage");
			break;
		case "jihad-stop":
			this.callBrowserAdapter("stopLoad");
			this.setLoading(false);
			break;
		case "jihad-new-card":
			this.openNewCard();
			break;
		case "share-bookmark":
		case "share-link":
		case "share-launcher":
			this.handleShareChoice(event.command);
			break;
		case "lib-bookmarks":
		case "lib-history":
		case "lib-downloads":
			this.openLibrary(event.command);
			break;
		case "jihad-find":
			this.showFind();
			break;
		case "jihad-reader":
			this.toggleReader();
			break;
		case "jihad-desktop-site":
			this.toggleDesktopSite();
			break;
		case "jihad-settings":
			this.openUrl(JihadChromePrefs.settingsUrl());
			break;
		case "jihad-print":
			this.openPrint();
			break;
		}
		// The command event is deliberately NOT stopped: nothing further up the chain
		// claims these commands, and the menu widget still wants to see it (this is
		// what the framework's own WebView sample does).
		return;
	}
	if (event.type === Mojo.Event.back && this.canGoBack) {
		// The back gesture walks page history first; only when there is none does
		// Mojo get the event and pop this scene (or minimise the card, for the first
		// one on the stack).
		this.callBrowserAdapter("goBack");
		this.stopEvent(event);
	}
};

//* Chain-of-command events are DOM events, but guard anyway: an event object without
//* Prototype's stop() must not take the whole handler down with a TypeError.
MainAssistant.prototype.stopEvent = function (event) {
	if (event && event.stop) {
		event.stop();
	}
};

//* The engine created a page for a link with a target / window.open. Push another
//* browser scene bound to that page identifier, so the link is not dropped and the
//* back gesture returns to the opener.
//* New card: a second STAGE of this same app (the Enyo shell's
//* enyo.windows.openWindow equivalent), so the user gets a real second browser card
//* in the card stack rather than another scene on this one's stack.
MainAssistant.prototype.openNewCard = function (url) {
	var name = "jihad-card-" + (new Date()).getTime();
	var params = url ? {url: url} : {};
	try {
		Mojo.Controller.getAppController().createStageWithCallback(
			{name: name, lightweight: false},
			function (stageController) {
				stageController.pushScene("main", params);
			});
	} catch (e) {
		Mojo.Log.logException(e, "MainAssistant#openNewCard");
	}
};

//* Share the current page by handing it to the mail app, exactly as the Enyo
//* shell's ShareLinkDialog does (same launch id and params) — no new adapter or
//* service surface of our own.
MainAssistant.prototype.shareCurrentPage = function () {
	if (this.isStartPage(this.url)) {
		return;
	}
	var body = $L("Here's a website I think you'll like: ") + this.url;
	this.controller.serviceRequest("palm://com.palm.applicationManager", {
		method: "launch",
		parameters: {
			id: "com.palm.app.email",
			params: {summary: $L("Check out this web page..."), text: body}
		},
		onFailure: function (response) {
			Mojo.Log.warn("[Jihad] share failed: %j", response);
		}
	});
};

// --- Reload / Stop, in the address field ------------------------------------------
// The same command the row's circle used to send; the glyph says which (syncCommandMenu).

MainAssistant.prototype.handleReloadTap = function () {
	this.handleCommand({type: Mojo.Event.command, command: this.loading ? "jihad-stop" : "jihad-reload"});
};

MainAssistant.prototype.handleReloadDown = function (event) {
	var el = event && event.currentTarget;
	if (el && el.className.indexOf("jihad-urlbar-pressed") < 0) { el.className += " jihad-urlbar-pressed"; }
};

MainAssistant.prototype.handleReloadUp = function (event) {
	var el = event && event.currentTarget;
	if (el) { el.className = el.className.replace(/\s*jihad-urlbar-pressed/g, ""); }
};

// --- Share ▾ and Bookmarks ▾ on the command row ------------------------------------
// The same options as the Enyo shell's and Atlas's upper-right menu (and the Mochi shell's),
// the owner's request: "the upper right menu has the same options on all 3 variants". In this
// shell they live on the bottom row's circles — "mojo should have no top toolbar icons next to
// url. bottom circular buttons only" (owner, 2026-10-06): the Share circle and the Bookmarks
// circle are the framework's own SUBMENU items (setupSubmenus), which pop their menu at the
// tapped circle and send the choice back here as a command (handleCommand).

MainAssistant.prototype.setupSubmenus = function () {
	this.controller.setupWidget("jihad-share-menu", undefined, {items: [
		{label: $L("Add Bookmark"), command: "share-bookmark"},
		{label: $L("Share Link"), command: "share-link"},
		{label: $L("Add to Launcher"), command: "share-launcher"}
	]});
	this.controller.setupWidget("jihad-library-menu", undefined, {items: [
		{label: $L("Bookmarks"), command: "lib-bookmarks"},
		{label: $L("History"), command: "lib-history"},
		{label: $L("Downloads"), command: "lib-downloads"}
	]});
};

MainAssistant.prototype.handleShareChoice = function (command) {
	var title = this.title || this.url;
	if (command === "share-bookmark") {
		JihadToast.show("info", JihadBookmarks.add(this.url, title) ? $L("Bookmark added.") : $L("The bookmark could not be saved."));
	} else if (command === "share-link") {
		this.controller.popupSubmenu({
			onChoose: this.handleShareLinkChoice.bind(this),
			items: [
				{label: $L("Email"), command: "link-email"},
				{label: $L("Text Message"), command: "link-message"},
				{label: $L("Copy Address"), command: "link-copy"}
			]
		});
	} else if (command === "share-launcher") {
		this.addToLauncher(this.url, title);
	}
};

MainAssistant.prototype.handleShareLinkChoice = function (command) {
	if (command === "link-email") {
		this.shareCurrentPage();
	} else if (command === "link-message") {
		this.controller.serviceRequest("palm://com.palm.applicationManager", {
			method: "launch",
			parameters: {id: "com.palm.app.messaging", params: {compose: {messageText: $L("Check out this web page: ") + this.url}}},
			onFailure: function () { JihadToast.show("info", $L("Messaging could not be opened.")); }
		});
	} else if (command === "link-copy") {
		try {
			this.controller.stageController.setClipboard(this.url, false);
			JihadToast.show("info", $L("Address copied."));
		} catch (e) {
			JihadToast.show("info", $L("The address could not be copied."));
		}
	}
};

//* A launcher entry that opens `url` in THIS variant (the Enyo shell's addToLauncher): the
//* launch point carries {url}, which the stage reads like any other launch.
MainAssistant.prototype.addToLauncher = function (url, title) {
	var base = String(Mojo.appPath || "").replace(/^file:\/\//, "");
	this.controller.serviceRequest("palm://com.palm.applicationManager", {
		method: "addLaunchPoint",
		parameters: {id: Mojo.appInfo.id, title: String(title || url), icon: base + "icon.png", params: {url: url}},
		onSuccess: function () { JihadToast.show("info", $L("Added to Launcher.")); },
		onFailure: function () { JihadToast.show("info", $L("The page could not be added to the Launcher.")); }
	});
};

MainAssistant.prototype.openLibrary = function (command) {
	if (command === "lib-bookmarks") {
		this.controller.stageController.pushScene("bookmarks");
	} else if (command === "lib-history") {
		this.controller.stageController.pushScene("history", {history: JihadHistory.all()});
	} else if (command === "lib-downloads") {
		this.controller.stageController.pushScene("downloads");
	}
};

// --- Print (the app menu) --------------------------------------------------------

MainAssistant.prototype.openPrint = function () {
	if (this.isStartPage(this.url)) {
		JihadToast.show("info", $L("Open a page first: there is nothing to print on the start page."));
		return;
	}
	this.controller.stageController.pushScene("print", {main: this});
};

//* The daemon looks for printers (mDNS, or `address`); the result comes back on the
//* notification channel as "print-printers".
MainAssistant.prototype.findPrinters = function (address) {
	this.controller.serviceRequest("palm://net.riverstonerelay.jihadBrowserMojo", {
		method: "findPrinters",
		parameters: address ? {address: address} : {},
		onFailure: function () {
			if (PrintAssistant.current) { PrintAssistant.current.notification("print-error", $L("Printing is not available in this build.")); }
		}
	});
};

//* Print this card's page on `printer`. The request goes over Luna, which cannot say which
//* card is asking: pageFocused first, as for the padlock.
MainAssistant.prototype.printPage = function (printer) {
	this.callBrowserAdapter("pageFocused", [true]);
	this.controller.serviceRequest("palm://net.riverstonerelay.jihadBrowserMojo", {
		method: "printPage",
		parameters: {printer: printer},
		onFailure: function () {
			if (PrintAssistant.current) { PrintAssistant.current.notification("print-error", $L("The page could not be sent to the printer.")); }
		}
	});
};

// --- downloads the page started ------------------------------------------------
// The engine saves the file and reports it through the adapter's download callbacks on the
// plugin's event listener — the WebView widget (the <object>'s `eventListener`). The widget
// implements downloadFinished (it fires webViewDownloadFinished) and none of the other three,
// so they are added to it here, once, calling into this scene.

MainAssistant.prototype.hookDownloads = function () {
	var view = this.controller.get(this.WEB_VIEW_ID), obj = view && view.querySelector("object");
	var widget = obj && obj.eventListener, self = this;
	if (!widget || widget.__jihadDownloads) {
		return;
	}
	widget.__jihadDownloads = true;
	if (typeof widget.downloadStart !== "function") {
		widget.downloadStart = function (url) { self.handleDownloadStart(url); };
	}
	if (typeof widget.downloadProgress !== "function") {
		widget.downloadProgress = function (url, soFar, total) { self.handleDownloadProgress(url, soFar, total); };
	}
	if (typeof widget.downloadError !== "function") {
		widget.downloadError = function (url, message) { self.handleDownloadError(url, message); };
	}
	// T-684: the adapter's actionData(dataType, data) (YAP msgActionData): the daemon's word on this card's offer to save
	// a login (components/jihadLogins.js, LoginOffer: the wire)
	if (typeof widget.actionData !== "function") {
		widget.actionData = function (type, data) {
			if (type === "jihad-login-offer" && (data === "save" || data === "update" || data === "none")) { self.loginOfferWord(data); }
		};
	}
};

// --- the offer to save a login (T-684, cavekit-login-autofill.md R1) -----------------------------------------------
//* "save" or "update": an offer stands: the key shows beside the padlock (the field's background, as the padlock) and
//* the sheet opens by itself once, with the card in front (else when it comes there); the same word again (said again
//* at pageFocused) is the same offer. "none": the key and the sheet go.
MainAssistant.prototype.loginOfferWord = function (word) {
	var field = this.controller.get(this.ADDRESS_ID);
	if (word === "none") {
		this.loginOffer = ""; this.loginSheetShown = false;
		if (field) { field.removeClassName("jihad-keyed"); }
		this.hideLoginSheet();
		return;
	}
	if (word === this.loginOffer) { return; }
	this.loginOffer = word; this.loginSheetShown = false;
	if (field) { field.addClassName("jihad-keyed"); }
	this.openLoginSheetOnce();
};

MainAssistant.prototype.openLoginSheetOnce = function () {
	if (!this.loginOffer || this.loginSheetShown || this.cardInFront === false) { return; }
	this.loginSheetShown = true;
	this.openLoginSheet();
};

MainAssistant.prototype.openLoginSheet = function () {
	var update = this.loginOffer === "update", sheet = this.controller.get("jihad-login-sheet");
	// the site the sheet names is the card's own address (the daemon holds an offer only while the card is on its site)
	var m = /^[a-z][a-z0-9+.-]*:\/\/([^\/?#:]+)/i.exec(this.url || "");
	this.controller.get("jihad-login-sheet-title").update(update ? $L("Update the saved password?") : $L("Save this login?"));
	this.controller.get("jihad-login-sheet-site").update(m ? m[1].escapeHTML() : "");
	this.loginSaveModel.label = update ? $L("Update") : $L("Save");
	this.controller.modelChanged(this.loginSaveModel);
	if (sheet) { sheet.style.display = "block"; }
};

MainAssistant.prototype.hideLoginSheet = function () {
	var sheet = this.controller.get("jihad-login-sheet");
	if (sheet && sheet.style.display !== "none") { sheet.style.display = "none"; }
};

//* 0 Save, 1 Never for this site, 2 Not now (the daemon's popupMenuSelect routing). Save and Never are answered by the
//* daemon's "none": the key goes then, not before, so a save that fails keeps it.
MainAssistant.prototype.answerLoginOffer = function (index) {
	this.hideLoginSheet();
	if (this.loginOffer) { this.callBrowserAdapter("selectPopupMenuItem", ["jihad-login-offer", index]); }
};

MainAssistant.prototype.refreshDownloads = function () {
	if (typeof DownloadsAssistant !== "undefined" && DownloadsAssistant.current) {
		DownloadsAssistant.current.refresh();
	}
};

MainAssistant.prototype.handleDownloadStart = function (url) {
	Mojo.Log.error("[Jihad] download start %s", String(url || "").split(/[?#]/)[0].substring(0, 80));   // T-596: when each event arrives
	JihadDownloads.start(url);
	JihadToast.show("info", $L("Downloading ") + JihadDownloads.nameOf(url) + "…");
	this.refreshDownloads();
};

MainAssistant.prototype.handleDownloadProgress = function (url, soFar, total) {
	// Only the numbers; storing on every chunk would write localStorage hundreds of times
	// for a large file, so it is written at most every 5% — per transfer: two downloads at
	// once must not throttle each other.
	var pct = total > 0 ? Math.floor(100 * soFar / total) : 0, key = String(url || "");
	this._dlPct = this._dlPct || {};
	if (pct - (this._dlPct[key] || 0) < 5 && pct < 100) {
		return;
	}
	this._dlPct[key] = pct;
	JihadDownloads.update(url, {received: soFar, total: total});
	this.refreshDownloads();
};

MainAssistant.prototype.handleDownloadFinished = function (event) {
	Mojo.Log.error("[Jihad] download finished %s -> %s", String((event && event.url) || "").split(/[?#]/)[0].substring(0, 80), event && event.tmpFilePath);   // T-596
	var rec = JihadDownloads.update(event && event.url, {state: "done", path: event && event.tmpFilePath, mimeType: event && event.mimeType});
	if (this._dlPct) { delete this._dlPct[String((event && event.url) || "")]; }
	JihadToast.show("info", $L("Downloaded ") + (rec ? rec.name : "") + ".");
	this.refreshDownloads();
};

MainAssistant.prototype.handleDownloadError = function (url, message) {
	JihadDownloads.update(url, {state: "failed", message: String(message || "")});
	if (this._dlPct) { delete this._dlPct[String(url || "")]; }
	JihadToast.show("info", $L("The download failed: ") + JihadDownloads.nameOf(url));
	this.refreshDownloads();
};

//* webViewMimeHandoff: the engine is downloading what it cannot show (see webViewEvents).
MainAssistant.prototype.handleMimeHandoff = function (event) {
	this.setLoading(false);
};

MainAssistant.prototype.handleCreatePage = function (event) {
	var identifier = event && event.pageIdentifier;
	if (!identifier) {
		return;
	}
	this.controller.stageController.pushScene("main", {pageIdentifier: identifier});
};

// --- load state -------------------------------------------------------------

MainAssistant.prototype.handleLoadStarted = function () {
	// T-695: a load (a new page, or this one again) while the page's full screen was on: the bars come back, so they can
	// never stay hidden over a page that is not in full screen
	this.setPageFullScreen(false, "a page load started");
	this.hideFind();   // R5: a new page is not searched with the old word
	this._serverSeen = true;   // a load event comes from a daemon: an engine is up (handleServerDisconnect's wording)
	this.loadFailed = false;
	this.updateLock();
	this.hideError();
	this.setLoading(true);
	this.setProgress(0);
};

MainAssistant.prototype.handleLoadProgress = function (event) {
	var percent = (event && typeof event.progress === "number") ? event.progress : 0;
	if (percent < 0) {
		percent = 0;
	}
	if (percent > 100) {
		percent = 100;
	}
	this.setProgress(percent);
};

MainAssistant.prototype.handleLoadStopped = function () {
	this.setProgress(100);
	this.setLoading(false);
};

MainAssistant.prototype.handleLoadFailed = function (event) {
	var code = event && event.errorCode;
	this.setLoading(false);
	if (code === this.ERRORS.ERR_WK_FLOADER_CANCELLED) {
		// The user (or a redirect) cancelled this load; not an error to report.
		return;
	}
	this.failedUrl = (event && event.failingURL) || this.url;
	// What is on screen is an error now, not the site in the address field: no padlock.
	this.loadFailed = true;
	this.updateLock();
	this.showError(code, event && event.message);
};

MainAssistant.prototype.handleServerDisconnect = function () {
	// The daemon went away (restart or crash), or (T-613) it is not up yet: the first launch starts its job, and the
	// widget's first connect fails while the engine comes up (about 10 s on the TouchPad). Say which instead of
	// leaving a card that silently stops responding; the widget reconnects on its own 3 s timer.
	this.setLoading(false);
	this._serverLost = true;
	// the offer to save a login went with the daemon (cavekit-login-autofill.md R1): the key and the sheet go now; a new
	// daemon holds no offer and would never say "none" for one it never had
	this.loginOfferWord("none");
	// T-695: a daemon gone cannot say "0" for the page's full screen it had: the bars come back now
	this.setPageFullScreen(false, "the daemon went away");
	if (!this._serverSeen) {
		this.showError(null, $L("Starting the browser engine..."));
		this.setText("jihad-error-title", $L("One moment"));
	} else {
		this.showError(null, $L("Lost the connection to the browser engine. Reconnecting..."));
	}
};

//* The widget reconnected (Mojo.Event.webViewServerConnect, after its own retry timer). The widget opened the
//* scene's url once, when the adapter came up, and that load went nowhere while no daemon answered (found on the
//* device 2026-11-11, T-613: the panel stayed up and the launch target was lost), so the panel goes and the page
//* the card should show is opened again: the last failed or committed url, else the launch target or the start
//* page. A page the engine created (pageIdentifier) died with the old daemon: nothing to reopen.
//* The system's URL handoffs (2026-11-28; cavekit-navigation-events.md R6): mailto: to Email, tel: to the Phone and the
//* rest, from /usr/palm/command-resource-handlers.json, which an app under /media/cryptofs may not read (Enyo 1's own
//* read is refused). The widget has addSystemRedirects, which reads that file itself, and this app never called it:
//* no handoff was registered. The daemon's service answers with the file (systemRedirects); each rule goes to the
//* widget's addUrlRedirect as the widget's own addSystemRedirects sends it (this app and com.palm.app.browser left out
//* of the commands). Once per card: the adapter keeps the rules and sends them again when it reconnects.
//* Asked from setup (2026-11-28, handoff3.sh: "none of the card's 0 rules" in Mojo, Enyo and Mochi handing off): the
//* widget sends webViewServerConnect only from its reconnect timer, never at the first connection, so a card that
//* never lost its daemon never registered a rule. The daemon's service may not answer yet at setup, and the widget's
//* adapter (the plugin element) may not take a call yet: either is asked again 2 s later, ten times at most. Rules
//* added before the adapter reaches the daemon are not lost: it keeps them and sends them at every connect.
MainAssistant.prototype.registerSystemHandoffs = function (inTry) {
	if (this._handoffsAsked || (this._handoffsPending && !inTry)) { return; }
	this._handoffsPending = true;
	var self = this, n0 = inTry || 0;
	var again = function (why) {
		if (n0 < 10) { setTimeout(function () { self.registerSystemHandoffs(n0 + 1); }, 2000); }
		else { self._handoffsPending = false; Mojo.Log.error("[Jihad] the system's handoffs were not registered: " + why); }
	};
	this.controller.serviceRequest("palm://net.riverstonerelay.jihadBrowserMojo", {
		method: "systemRedirects",
		parameters: {},
		onSuccess: function (r) {
			var h = r && r.handlers, view = self.controller.get(self.WEB_VIEW_ID), me = Mojo.appInfo && Mojo.appInfo.id, i, f, n = 0;
			if (!h) { again("no list"); return; }
			if (!view || !view.mojo || !view.mojo.addUrlRedirect) { again("no widget"); return; }
			try {
				for (i = 0; h.redirects && (f = h.redirects[i]); i++) {
					if (f.url && f.appId && f.appId !== me) { view.mojo.addUrlRedirect(f.url, true, f.appId, 0); n++; }
				}
				for (i = 0; h.commands && (f = h.commands[i]); i++) {
					if (f.url && f.appId && f.appId !== me && f.appId !== "com.palm.app.browser") { view.mojo.addUrlRedirect(f.url, true, f.appId, 1); n++; }
				}
			} catch (e) {
				// the adapter not up yet: the rules it took are kept by it, and the next try adds them again once (a
				// rule the daemon has twice matches the same; the card is told once)
				again("the adapter: " + e); return;
			}
			self._handoffsAsked = true; self._handoffsPending = false;
			Mojo.Log.info("[Jihad] the system's handoffs registered: " + n);
		},
		onFailure: function (e) { again("the service: " + (e && e.errorText)); }
	});
};

//* A handoff rule matched (the widget's webViewUrlRedirect): the link opened by the application manager, as Enyo 1's
//* BrowserApp.openResource does; the engine has not loaded it.
MainAssistant.prototype.handleUrlRedirect = function (event) {
	var url = event && event.url;
	if (!url) { return; }
	// T-712 (cavekit-email-phone-links.md R5): every way to a mailto:, tel: or sms: address comes here, already as its app
	// is handed it (JihadUrl.cleanPersonalLink: by the daemon for a tap, a script, a redirect and the hold menu; by the card
	// for the bar, a bookmark, a launch). Not cleaned again: the body's markup would be escaped twice. One too long even
	// without its body (the card's own, passed on as written) opens nothing and is said.
	if (JihadUrl.cleanPersonalLink(url, 8192) === null) {
		JihadToast.show("info", $L("This link is too long to open."), true);
		return;
	}
	// T-710 (cavekit-email-phone-links.md R1, R7): a link no app opened (a tap or the hold menu's Send Email, Call, Send
	// Message) is said, never silence; the word holds no link
	var open = {method: "open", parameters: {target: String(url)},
		onFailure: function () { JihadToast.show("info", $L("No app on this device opens this link."), true); }};
	if (this._refuseNextHandoff && /^(mailto|tel|sms):/i.test(String(url))) {
		// T-720: the test hook armed (handleNotification). The system's refusal, as the application manager replies when
		// no app opens an address, handed to this request's own onFailure a moment later in place of the call: the same
		// path runs and no app is asked
		this._refuseNextHandoff = false;
		var refusal = {returnValue: false, errorText: "No handler for " + String(url)};
		setTimeout(function () { open.onFailure(refusal); }, 0);
		return;
	}
	this.controller.serviceRequest("palm://com.palm.applicationManager", open);
};

MainAssistant.prototype.handleServerConnect = function () {
	this._serverSeen = true;
	this.registerSystemHandoffs();
	if (!this._serverLost) {
		return;
	}
	this._serverLost = false;
	this.hideError();
	var url = this.failedUrl || this.url ||
		(this.params.pageIdentifier ? "" :
			((!JihadUrl.personalLink(this.params.url) && JihadUrl.normalize(this.params.url)) || this.startPageUrl()));   // a launch's handoff is not made again
	if (url) {
		this.openUrl(url);
	}
};

MainAssistant.prototype.handleMimeUnsupported = function (event) {
	this.setLoading(false);
	this.showError(null, $L("This content type can't be displayed: ") +
		((event && event.mimeType) || $L("unknown")));
};

MainAssistant.prototype.setLoading = function (loading) {
	if (loading && !this.loading) {
		this.applyHeaderHeight();   // the adapter may have come up since; a new page starts at the top
		this.onPageScrolled(0);
	}
	this.loading = !!loading;
	var progress = this.controller.get(this.PROGRESS_ID);
	if (progress) {
		if (this.loading) {
			progress.show();
		} else {
			progress.hide();
		}
	}
	this.syncCommandMenu();
};

MainAssistant.prototype.setProgress = function (percent) {
	// The ProgressBar model runs 0..1; the engine reports 0..100.
	this.progressModel.value = percent / 100;
	this.controller.modelChanged(this.progressModel);
};

// --- title / url ------------------------------------------------------------

MainAssistant.prototype.handleTitleUrlChanged = function (event) {
	if (!event) {
		return;
	}
	this.url = event.url || this.url;
	this.updateLock();
	this.title = event.title || this.title;
	this.canGoBack = !!event.canGoBack;
	this.canGoForward = !!event.canGoForward;
	this.recordHistory();
	this.syncChrome();
	// After this.url and the chrome are up to date — adoptChromePrefs reads this.url as the
	// COMMITTED url and may navigate.
	this.adoptChromePrefs();
};

//* Record the committed page in this variant's own history store. Never the
//* app-shipped start page (it is chrome, not a visited site), and never an
//* unchanged url twice in a row.
MainAssistant.prototype.recordHistory = function () {
	if (!this.url || this.isStartPage(this.url) || this.url === this._historyUrl) {
		return;
	}
	this._historyUrl = this.url;
	JihadHistory.add(this.url, this.title);
};

MainAssistant.prototype.handleTitleChanged = function (event) {
	this.title = (event && event.title) || this.title;
	this.syncChrome();
};

MainAssistant.prototype.handleUrlChanged = function (event) {
	if (!event) {
		return;
	}
	// Arriving on one of Jihad's own pages by a link puts the keyboard away too (not a change
	// within one, such as the settings page rewriting its fragment while the user types, nor the
	// commit of one openUrl already put it away for: the user may have tapped the field since).
	// Only an arrival on a Jihad page uses openUrl's mark up, and only its own page (fragment aside):
	// a pushState on the page being left must not (inspector, round 22).
	var page = function (u) { return String(u || "").replace(/#.*$/, ""); };
	var arriving = this.isJihadPage(event.url);
	var awayDone = arriving && !!this._keyboardAwayUrl && page(event.url) === page(this._keyboardAwayUrl);
	if (!this.isJihadPage(this.url) && !awayDone) { this.keyboardAwayFor(event.url); }
	if (arriving) { this._keyboardAwayUrl = null; }
	this.url = event.url || this.url;
	this.updateLock();
	this.canGoBack = !!event.canGoBack;
	this.canGoForward = !!event.canGoForward;
	this.syncChrome();
	// BOTH committed-url events, not just titleUrlChange. The Enyo and Mochi shells hook only
	// their title+url event, because that is the one a same-document fragment rewrite was
	// device-observed to produce (app/source/ChromePrefs.js header, 2026-08-06). This widget
	// dispatches webViewUrlChanged separately and WHICH of the two carries a fragment-only
	// change here is not verified — no device. adoptFromUrl is idempotent (a second call sees
	// no change and returns false), so hooking both costs one comparison and removes the guess.
	this.adoptChromePrefs();
};

//* Reflect the committed url + reported title, and the history state, in the UI.
MainAssistant.prototype.syncChrome = function () {
	var isStart = this.isStartPage(this.url);
	// No title row: the card's own title bar and the address field already say what
	// this is, and a third line of the same text just ate vertical space.
	// The start page is app-shipped chrome, so its file:/// path is not shown; the
	// address bar falls back to its hint, as in both sibling variants.
	this.addressModel.value = isStart ? "" : (this.url || "");
	this.controller.modelChanged(this.addressModel);
	this.syncCommandMenu();
	this.syncAppMenu();
};

//* Every committed url passes here (cavekit-mojo-ui.md R7, cavekit-preferences-ui.md R5).
//* When it is the settings page carrying an edited payload, adopt it: the page publishes an
//* edit by rewriting its own fragment, and the url the card already receives is the only
//* channel between the two. The GATE and the url allowlist are JihadChromePrefs' — path-only,
//* never scheme-only — and are deliberately not second-guessed here; see adoptFromUrl for the
//* about:blank attack the path test is there to stop.
//*
//* RE-RENDERING IS NOT THE JOB IT IS IN THE OTHER TWO SHELLS, and the obvious port of it is
//* DEAD CODE. Enyo and Mochi rebuild the start page IN PLACE (BrowserApp.noteUrlForChromePrefs
//* -> startPage.buildLinks; JihadBrowser.pageInfoChanged -> buildStartLinks) because their
//* start page is card CHROME. Ours is a DOCUMENT whose shortcut list travels in the url
//* fragment, so the only way to redraw it is to re-open startPageUrl() — a NAVIGATION. And
//* "re-open it if it is showing" can never fire: the url that just passed the adopt gate IS
//* about:preferences, so the start page is by construction not what is showing.
//* The redraw is therefore DEFERRED and spent the next time the start page commits. That is
//* also the case that actually breaks without it: a Back gesture lands on the start page's own
//* history entry, which still carries the STALE `#links=` fragment it was opened with, so the
//* user sees the edit they just made silently missing.
//*
//* The flag is cleared BEFORE the re-open, so this cannot loop even if the engine hands the
//* fragment back re-encoded and the fresh url never compares equal to the committed one. That
//* is why the condition is a one-shot flag and not a fragment comparison.
//*
//* Called AFTER this.url is updated, deliberately: the test below reads this.url as the
//* COMMITTED url. Called before it — which is where both sibling shells call theirs, because
//* neither has anything to navigate — this.url would still be the PREVIOUS page, and a card
//* that reached the settings page from the start page would immediately navigate itself back
//* off the settings page.
//*
//* NOT DEVICE-VERIFIED: no device was available for this port. What IS verified is the code
//* path, the gate's premise (jihadAboutPreferences.js getURIFlags withholds
//* URI_SAFE_FOR_UNTRUSTED_CONTENT, so content cannot navigate into about:preferences) and
//* parity of the gate + allowlist with the Enyo shell.
MainAssistant.prototype.adoptChromePrefs = function () {
	if (JihadChromePrefs.adoptFromUrl(this.url)) {
		this._chromePrefsStale = true;
	}
	if (this._chromePrefsStale && this.isStartPage(this.url)) {
		this._chromePrefsStale = false;
		this.openUrl(this.startPageUrl());
	}
};

//* The start page is a DOCUMENT rendered by the engine, so it cannot read the
//* card's localStorage the way the Enyo and Mochi start pages (which are app
//* chrome) read theirs. The shortcut list therefore travels in the url fragment,
//* which start.html parses. A fragment costs no extra request and keeps the page
//* a plain packaged file that talks to nothing.
MainAssistant.prototype.startPageUrl = function () {
	var links = JihadChromePrefs.loadLinks();
	// A Persona's start-page colours ride along (applyThemeColors), checked again by start.html.
	return this.startUrl + "#links=" + encodeURIComponent(JSON.stringify(links)) +
		(this._ntpColors ? "&ntp=" + encodeURIComponent(this._ntpColors) : "");
};

//* Compare without the fragment: startPageUrl() appends one, and the engine reports
//* the committed url back with it, so a bare === would stop recognising our own
//* start page (which is what keeps it out of the address bar).
MainAssistant.prototype.isStartPage = function (url) {
	if (!url) { return true; }
	return String(url).split("#")[0] === this.startUrl;
};

//* Put plain text into an element. Titles and engine error strings originate with
//* the loaded page, so they are set as TEXT — never as markup, and never through a
//* Prototype String extension that would have to escape them correctly.
MainAssistant.prototype.setText = function (elementId, text) {
	var element = this.controller.get(elementId);
	if (element) {
		element.textContent = (text === undefined || text === null) ? "" : String(text);
	}
};

MainAssistant.prototype.syncCommandMenu = function () {
	this.backItem.disabled = !this.canGoBack;
	this.forwardItem.disabled = !this.canGoForward;
	this.shareItem.disabled = this.isStartPage(this.url);   // nothing to share yet
	this.commandMenuModel.items = [
		{},
		this.backItem,
		this.forwardItem,
		this.homeItem,
		this.newCardItem,
		this.libraryItem,
		this.shareItem,
		this.findItem,
		{}
	];
	// Reload/Stop is in the address field, not this row: its glyph follows the load the same way.
	var rb = this.controller.get("jihad-reload");
	if (rb) {
		rb.className = rb.className.replace(/\s*jihad-urlbar-(refresh|stop)/g, "") +
			(this.loading ? " jihad-urlbar-stop" : " jihad-urlbar-refresh");
	}
	if (this.commandMenuReady) {
		this.controller.modelChanged(this.commandMenuModel);   // the theme is stylesheet: survives the redraw
	}
};

// --- error panel ------------------------------------------------------------

//* A failed load must not leave a blank card (cavekit-mojo-ui.md R2), so the scene
//* shows an error panel with the reason and a retry button instead.
MainAssistant.prototype.showError = function (code, message) {
	var text = this.errorText(code, message);
	this.setText("jihad-error-title", $L("Can't load this page"));
	var panel = this.controller.get("jihad-error");
	this.setText("jihad-error-message", text);
	this.lastErrorCode = code;
	// T-600: the failed address under the words, and the Wi-Fi settings where the network is the cause
	this.setText("jihad-error-address", this.failedUrl || this.url || "");
	var sb = this.controller.get(this.SETTINGS_ID);
	if (sb) { sb.style.display = this.errorSettingsApp(code) ? "" : "none"; }
	if (panel) {
		panel.show();
	}
	Mojo.Log.warn("[Jihad] load failed (%s): %s", code, text);
};

MainAssistant.prototype.hideError = function () {
	var panel = this.controller.get("jihad-error");
	if (panel) {
		panel.hide();
	}
};

//* Same code-to-message mapping the Enyo-1.0 shell uses (Browser.browserError).
MainAssistant.prototype.errorText = function (code, message) {
	switch (code) {
	case this.ERRORS.ERR_SYS_FILE_DOESNT_EXIST:
		return $L("File does not exist.");
	case this.ERRORS.ERR_CURL_COULDNT_RESOLVE_HOST:
		return $L("Unable to resolve host.");
	case this.ERRORS.ERR_WK_NOINTERNET:
		return $L("No Internet connection.");
	case this.ERRORS.ERR_CURL_SSL_CACERT:
		return $L("The site's security certificate could not be verified.");
	}
	// T-600 (2026-11-09): the daemon reports the engine's own status (an NS_ERROR_* code, negative as the adapter
	// hands it over) — the network failures in plain words, with what to do; the Wi-Fi settings button shows for
	// the ones the network explains (errorSettingsApp).
	switch (code >>> 0) {
	case 0x804B001E: return $L("The server's name could not be found. Check the address, or the network connection.");
	case 0x804B000D: return $L("The server refused the connection. The site may be down, or a port in the address is wrong.");
	case 0x804B000E: return $L("The server took too long to answer. Try again in a moment, or check the network connection.");
	case 0x804B0014: case 0x804B0047: return $L("The connection was interrupted. Try again; if it keeps happening, check the network connection.");
	case 0x804B0010: return $L("This device is offline. Turn Wi-Fi on, then try again.");
	case 0x804B0048: return $L("The proxy refused the connection. Check the proxy in the network settings.");
	case 0x804B0012: return $L("This kind of address is not understood. Only web addresses (http, https) open here.");
	case 0x80520012: return $L("The file does not exist.");
	case 0x804B0013: return $L("The address is not valid. Check it for a typing mistake.");
	}
	return message || $L("Unable to load page. Try again; if it keeps happening, check the network connection.");
};

//* T-600: the system app that fixes a failure's cause, or null — the Wi-Fi app for the network's.
MainAssistant.prototype.errorSettingsApp = function (code) {
	switch (code >>> 0) {
	case 0x804B001E: case 0x804B000D: case 0x804B000E: case 0x804B0014: case 0x804B0047: case 0x804B0010: case 0x804B0048:
		return "com.palm.app.wifi";
	}
	if (code === this.ERRORS.ERR_WK_NOINTERNET || code === this.ERRORS.ERR_CURL_COULDNT_RESOLVE_HOST) { return "com.palm.app.wifi"; }
	return null;
};

MainAssistant.prototype.handleErrorSettings = function () {
	var app = this.errorSettingsApp(this.lastErrorCode);
	if (!app) { return; }
	new Mojo.Service.Request("palm://com.palm.applicationManager", {method: "launch", parameters: {id: app}});
};
