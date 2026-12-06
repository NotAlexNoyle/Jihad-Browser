//   Copyright 2012 Hewlett-Packard Development Company, L.P.
//
//   Licensed under the Apache License, Version 2.0 (the "License");
//   you may not use this file except in compliance with the License.
//   You may obtain a copy of the License at
//
//       http://www.apache.org/licenses/LICENSE-2.0
//
//   Unless required by applicable law or agreed to in writing, software
//   distributed under the License is distributed on an "AS IS" BASIS,
//   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
//   See the License for the specific language governing permissions and
//   limitations under the License.
// Modified by the Jihad Browser project (2026), per Apache-2.0 section 4(b): this file differs from
// HP's isis-browser original. The changes are this repository's git history for this file.

enyo.kind({
	name: "Browser",
	kind: enyo.VFlexBox,
	className: "basic-back",
	published: {
		url: "",
		searchPreferences: {},
		defaultSearch: ""
	},
	events: {
		onPageTitleChanged: "",
		onPageLoadStopped: "",
		onFileLoad: "",
		onAddBookmark: "",
		onAddToLauncher: "",
		onShareLink: "",
		onOpenBookmarks: "",
		onPrint: "",
		onUrlRedirected: "",
		//* The engine's own downloads (JihadWebView.js): (inUrl), (inUrl, inReceived, inTotal),
		//* (inUrl, inMimeType, inPath), (inUrl, inMessage)
		onEngineDownloadStart: "",
		onEngineDownloadProgress: "",
		onEngineDownloadFinished: "",
		onEngineDownloadError: "",
		// called when user wants to leave the browser
		onClose: ""
	},
	components: [
		{name: "launchApplicationService", kind: enyo.PalmService, service: enyo.palmServices.application, method: "open"},
		{name: "importWallpaperService", kind: enyo.PalmService, service: enyo.palmServices.system, method: "wallpaper/importWallpaper", onSuccess: "importedWallpaper", onFailure: "wallpaperError"},
		{name: "setWallpaperService", kind: enyo.PalmService, service: enyo.palmServices.system, method: "setPreferences", onSuccess: "wallpaperSet", onFailure: "wallpaperError"},
		{name: "actionbar", kind: "ActionBar",
			onBack: "goBack",
			onForward: "goForward",
			onHome: "goHome",
			onLoad: "goClick",
			onStopLoad: "stopClick",
			onRefresh: "reloadClick",
			onAddBookmark: "doAddBookmark",
			onAddToLauncher: "doAddToLauncher",
			onShareLink: "doShareLink",
			onOpenBookmarks: "doOpenBookmarks",
			onNewCard: "openNewCard",
			onSecureInfo: "showPageCertificate",
			onLoginKey: "loginKeyClick"
		},
		// The padlock: this browser's own daemon says whose certificate the page was served
		// with (its pageCertificate method answers this variant's own card only).
		{name: "certService", kind: enyo.PalmService, service: "palm://net.riverstonerelay.jihadBrowser/",
			method: "pageCertificate", onSuccess: "gotPageCertificate", onFailure: "gotPageCertificate"},
		// T-600: the card's own page for a failed load, over the view (LoadErrorView.js)
		{name: "loadError", kind: "LoadErrorView", onRetry: "loadErrorRetry", onOpenSettings: "loadErrorSettings"},
		// T-602 (from the Atlas app's 0.9.6 `6aa556d`): the screen lock while a video plays — a button at the view's top
		// right; locked, a shield over the view takes every tap, a tap shows "Screen locked", a tap on that asks
		// "Unlock controls?", a second tap unlocks. Gone 3 s after the video stops or when the card leaves the front.
		{name: "lockShield", className: "jihad-lock-shield", showing: false, onclick: "lockShieldClick", components: [
			{name: "lockNotice", className: "jihad-lock-notice", showing: false, onclick: "lockNoticeClick"}
		]},
		{name: "lockButton", className: "jihad-lock-button", showing: false, onclick: "lockButtonClick", components: [
			{className: "jihad-lock-shackle"}, {className: "jihad-lock-body"}
		]},
		{name: "view", kind: "JihadWebView", flex: 1, height: "100%",
			onDownloadStart: "engineDownloadStart",
			onDownloadProgress: "engineDownloadProgress",
			onDownloadFinished: "engineDownloadFinished",
			onDownloadError: "engineDownloadError",
			onLoginOffer: "loginOfferWord",
			onDisconnected: "viewServerGone",
			onMousehold: "openContextMenu",
			onPageTitleChanged: "pageTitleChanged",
			onUrlRedirected: "doUrlRedirected",
			onLoadStarted: "loadStarted",
			onLoadProgress: "loadProgress",
			onLoadStopped: "loadStopped",
			onLoadComplete: "loadCompleted",
			onFileLoad: "doFileLoad",
			onError: "browserError",
			onSingleTap: "browserTap",
			onAlertDialog: "showAlertDialog",
			onConfirmDialog: "showConfirmDialog",
			onPromptDialog: "showPromptDialog",
			onSSLConfirmDialog: "showSSLConfirmDialog",
			onUserPasswordDialog: "showUserPasswordDialog",
			onNewPage: "openNewCardWithIdentifier",
			onPrint: "doPrint",
			// <select> dropdowns need NO app handler: enyo.WebView consumes the inner
			// BasicWebView's onOpenSelect itself (showSelect -> createSelectPopup ->
			// PopupList) and replies via selectPopupMenuItem. It never re-publishes the
			// event, so an onOpenSelect mapping here is dead code — the daemon just has
			// to emit the isis JSON shape (items[].text/isEnabled + selectedIdx).
			minFontSize: 2,
		},
		{kind: "FindBar", showing: false, onFind: "find", onGoToPrevious: "goToPrevious", onGoToNext: "goToNext", onClose: "findClosed"},
		{name: "context", kind: "BrowserContextMenu", onItemClick: "contextItemClick"},
		{name: "dialog", kind: "VerticalAcceptCancelPopup", cancelCaption: "", components: [
			{name: "dialogTitle", className: "enyo-dialog-prompt-title"},
			{name: "dialogMessage", className: "browser-dialog-body enyo-text-body "}
		]},
		{name: "alertDialog", kind: "AcceptCancelPopup", cancelCaption: "", onResponse: "sendDialogResponse", components: [
			{name: "alertMessage", className: "browser-dialog-body enyo-text-body "}
		]},
		{name: "confirmDialog", kind: "VerticalAcceptCancelPopup", onResponse: "sendDialogResponse", components: [
			{name: "confirmMessage", className: "browser-dialog-body enyo-text-body "}
		]},
		{name: "promptDialog", kind: "AcceptCancelPopup", cancelCaption: "", onResponse: "promptResponse", onClose: "closePrompt", components: [
			{name: "promptMessage", className: "browser-dialog-body enyo-text-body "},
			{name: "promptInput", kind: "Input", spellcheck: false, autocorrect: false, autoCapitalize: "lowercase"}
		]},
		{name: "shareLinkDialog", kind: "ShareLinkDialog"},
		{name: "loginDialog", kind: "AcceptCancelPopup", onResponse: "loginResponse", onClose: "closeLogin", components: [
			{name: "loginMessage", className: "browser-dialog-body enyo-text-body "},
			{name: "userInput", kind: "Input", spellcheck: false, autocorrect: false, autoCapitalize: "lowercase", hint: $L("Username...")},
			{name: "passwordInput", kind: "PasswordInput", hint: $L("Password...")}
		]},
		{name: "sslDialog", kind: "Popup", onClose: "sslConfirmResponse", components: [
			{name: "sslConfirmMessage", className: "browser-dialog-body enyo-text-body "},
			{kind: enyo.HFlexBox, components: [
				{kind: "Button", name: "viewCertButton", flex: 1, caption: $L("View Certificate"), className: "enyo-button-dark", onclick: "viewSSLCertificate"},
				{kind: "Button", flex: 1, caption: $L("Trust Always"), response: "1", className: "enyo-button-dark", onclick: "closeSSLConfirmBox"},
				{kind: "Button", flex: 1, caption: $L("Trust Once"), response: "2", className: "enyo-button-dark", onclick: "closeSSLConfirmBox"},
				{kind: "Button", flex: 1, caption: $L("Don't Trust"), response: "0", className: "enyo-button-dark", onclick: "closeSSLConfirmBox"}
			]}
		]},
        {name: "sslCertDialog", kind: "CertificateDialog", onCertLoad: "enableViewSSLCertificate", onClose: "closeSSLCertificate"},
		// T-682 (cavekit-login-autofill.md R1): the offer to save a login, under the key beside the padlock. Not modal and
		// with no scrim: the page under it scrolls and takes its links, and a tap on the page closes it with the key left
		// standing (Not now without a word to the daemon).
		{name: "loginSheet", kind: "Popup", modal: false, scrim: false, dismissWithClick: true, lazy: false, className: "jihad-login-sheet", components: [
			{name: "loginSheetTitle", className: "enyo-dialog-prompt-title"},
			{name: "loginSheetSite", className: "browser-dialog-body enyo-text-body jihad-login-sheet-site"},
			{name: "loginSave", kind: "Button", className: "enyo-button-affirmative", onclick: "loginSheetSave"},
			{kind: "Button", caption: $L("Never for this site"), onclick: "loginSheetNever"},
			{kind: "Button", caption: $L("Not now"), onclick: "loginSheetLater"}
		]}
    ],
	WebKitErrors: {
		ERR_SYS_FILE_DOESNT_EXIST: 14,
		ERR_WK_FLOADER_CANCELLED: 1000,
		ERR_WK_NOINTERNET:1005,
		ERR_CURL_FAILURE: 2000,
		ERR_CURL_COULDNT_RESOLVE_HOST: 2006,
		ERR_CURL_SSL_CACERT: 2060
	},
	// Dev-loop boot marker: "@DEV@" is replaced with a per-push stamp by
	// build/webos-oe/push-card-js.sh; a stale WebAppMgr JS cache shows the old stamp.
	jihadBuildStamp: "@DEV@",
	create: function() {
		this.inherited(arguments);
		enyo.log("[JIHAD-BOOT] stamp=" + this.jihadBuildStamp);
		try { window.console.error("[JIHAD-BOOT-ERR] stamp=" + this.jihadBuildStamp); } catch (e) {}
		this.$.context.setView(this.$.view);
		this.urlChanged();
		this.searchPreferencesChanged();
		this.defaultSearchChanged();
		if (window.PalmSystem) {
			this.$.view.setIdentifier(enyo.windowParams.webviewId);
		}
	},
	resize: function() {
		this.$.actionbar.resize();
		this.$.view.resize();
		if (this.$.lockButton.showing) { this.placeLockParts(); }   // a rotation during a film moves the lock with the view
	},
	showingChanged: function() {
		this.inherited(arguments);
		if (!this.showing) {
			this.$.actionbar.forceBlur();
		}
	},
	//* @public
	printFrame: function(inJobID, inPrintParams) {
		this.viewCall("printFrame", ["", inJobID, inPrintParams.width, inPrintParams.height, inPrintParams.pixelUnits, false, inPrintParams.renderInReverseOrder]);
	},
	showFind: function() {
		// The find bar stands at the card's foot, where the keyboard comes: while it shows, the keyboard resizes the
		// window, so the bar stands on it (the page view keeps the window's size otherwise: BrowserApp.browserShown).
		// Seen 2026-11-19: with the keyboard up the bar, its field and its count were under it.
		enyo.keyboard.setResizesWindow(true);
		// again while it shows (Ctrl+F, the menu): its word selected and the field focused
		if (this.$.findBar.showing) { this.$.findBar.refocus(); } else { this._findOut = 0; this.$.findBar.show(); this.refitView(); }
	},
	//* The page view's height follows the find bar. The engine's view keeps the px size it measured when it started
	//* (BasicWebView.cacheBoxSize) and tells the adapter a smaller one only when the window shrinks, for the system
	//* keyboard: with a hardware keyboard nothing shrank, and the page was drawn over the bar (find round 2026-11-19).
	refitView: function() {
		enyo.asyncMethod(this, function() {
			var outer = this.$.view, inner = outer && outer.$ && outer.$.view;
			var n = outer && outer.hasNode();
			if (!inner || !n || !inner.hasNode()) { return; }
			var h = n.offsetHeight;   // the flex box's share: the bar's row taken off, or given back
			if (h > 0) {
				inner.applyStyle("height", h + "px");
				if (inner._boxSize) { inner._boxSize = enyo.fetchControlSize(inner); }
				if (inner.updateViewportSize) { inner.updateViewportSize(); } else if (inner.resize) { inner.resize(); }
			}
			// T-695: the view's top and height moved (the bars of the page's full screen gone or back, the find bar): the
			// lock over a playing video goes where the view now is
			if (this.$.lockButton.showing) { this.placeLockParts(); }
		});
	},
	//* @protected
	find: function(inSender, inString) {
		//* Remembered so Next and Previous can re-issue the same word; the engine's finder goes on from its match.
		this._findString = inString;
		this.findAsk([inString]);
	},
	goToNext: function() {
		if (this._findString) { this.findAsk([this._findString]); }
	},
	//* T-674: the adapter's findInPage takes a second argument, backwards; the IPC's FindString always carried it.
	goToPrevious: function() {
		if (this._findString) { this.findAsk([this._findString, true]); }
	},
	//* The engine's answer is broadcast to every card, with no text in it (Codex review 2026-11-19: the notification
	//* channel is a public bus): this card takes one while it is in front (BrowserApp) with one of its searches out. The
	//* daemon answers in order, so the last answer is the last search's. A clear (an empty word) has no answer.
	findAsk: function(inArgs) {
		if (inArgs[0]) { this._findOut = (this._findOut || 0) + 1; }
		this.$.view.callBrowserAdapter("findInPage", inArgs);
	},
	findResult: function(inText) {
		if (!this._findOut || !this.$.findBar.showing) { return; }
		this._findOut--;
		var r = null;
		try { r = enyo.json.parse(inText); } catch (e) { r = null; }
		if (r) { this.$.findBar.setResult(r); }
	},
	//* Done: the page's match is cleared (an empty word), the page stays where the match put it.
	findClosed: function() {
		this._findString = "";
		this._findOut = 0;
		this.$.view.callBrowserAdapter("findInPage", [""]);
		this.refitView();   // the page takes the bar's row back
		// the window back to the page's way once the keyboard has gone (it grows back while resizing is still allowed)
		setTimeout(enyo.bind(this, function() {
			if (!this.$.findBar.showing) { enyo.keyboard.setResizesWindow(false); }
		}), 1500);
	},
	setEnableJavascript: function(inEnable) {
		this.viewCall("setEnableJavascript", [inEnable]);
	},
	setBlockPopups: function(inBlock) {
		this.viewCall("setBlockPopups", [inBlock]);
	},
	setAcceptCookies: function(inAccept) {
		this.viewCall("setAcceptCookies", [inAccept]);
	},
	clearHistory: function() {
		this.viewCall("clearHistory");
	},
	// OUR OWN service, not palm://com.palm.browserServer/ — see below.
	//
	// Upstream calls the stock browser daemon's name. That daemon is still running on this
	// device, because Jihad coexists with it rather than replacing it, so the upstream URI
	// SUCCEEDS and clears the STOCK browser's data while this browser's is untouched
	// (measured 2026-08-04: `{"returnValue":true}` came back and Jihad's cookies were all
	// still there). Silent, and it only became visible once cookie persistence worked.
	//
	// The daemon registers `palm://net.riverstonerelay.jihad-browser<variant>/` itself — the
	// same per-variant identity as the NPAPI MIME, the YAP socket, the upstart job and the
	// state dir. This is a SERVICE name, not part of the frozen BrowserAdapter call set, so
	// the contract cavekit-ui-shell.md R2 protects is untouched.
	clearCookies: function() {
		new PalmServiceBridge().call('palm://net.riverstonerelay.jihadBrowser/clearCookies', '{}');
	},
	clearCache: function() {
		new PalmServiceBridge().call('palm://net.riverstonerelay.jihadBrowser/clearCache', '{}');
	},
	isLoading: function() {
		return this.$.actionbar.getProgress() != 0;
	},
	viewCall: function(inMethod, inArgs) {
		if (window.PalmSystem) {
			var v = this.$.view;
			if (v[inMethod]) {
				v[inMethod].apply(v, inArgs);
			} else {
				v.callBrowserAdapter(inMethod, inArgs);
			}
		}
	},
	urlChanged: function(inOldUrl) {
		// T-711 review F6: a mailto:, tel: or sms: address set as the card's (a bookmark, a launch, the bar) opens its app
		// as goClick's does and never becomes the card's address: the address stays the page's, no load is shown
		var personal = enyo.uri.personalLink(this.url);
		if (personal) {
			this.url = this._committedUrl || inOldUrl || "";
			this.doUrlRedirected(enyo.uri.cleanPersonalLink(personal, 8192) || personal);   // T-712: cleaned once, here
			return;
		}
		// (isis logged every address here: into the system's log, which is not the browser's to fill with where a person goes or what they type: F-163)
		// Jihad's own pages open with the keyboard away, so the whole page shows: the address field
		// (focused on the start page, or by typing) gives up the focus (the owner, 2026-10-12).
		if (/^about:(settings|preferences|personas|addons)(?:[#?]|$)/.test(this.url || "") &&
				document.activeElement && document.activeElement.blur) {
			document.activeElement.blur();
		}
		this.$.view.setUrl(this.url);
		this.$.actionbar.setLoading(true);
		this.$.actionbar.setUrl(this.url);
		// Until the engine commits this url the page on screen is the previous one; a
		// padlock for the new address would be the old page's certificate under it.
		this.$.actionbar.setPending(this.url !== this._committedUrl);
	},
	searchPreferencesChanged: function() {
		this.$.actionbar.setSearchPreferences(this.searchPreferences);
	},
	defaultSearchChanged: function() {
		this.$.actionbar.setDefaultSearch(this.defaultSearch);
	},
	pageTitleChanged: function(inSender, inTitle, inUrl, inBack, inForward) {
		// (isis logged every page's address and title here: into the system's log, which is not the browser's to fill with where a person goes or what they type: F-163)
		// T-600: did this load put a real page up (not the interim about:blank of the engine's www. retry)?
		this._loadCommitted = !!inUrl && inUrl.indexOf("about:blank") !== 0;
		this._committedUrl = inUrl;
		this.$.actionbar.setPending(false);
		this.url = inUrl;
		this.title = inTitle || $L("Untitled");
		if (!this.$.dialog.isOpen) {
			this.$.actionbar.setUrl(this.url);
			this.$.actionbar.setTitle(this.title);
		}
		this.gotHistoryState(inBack, inForward);
		this.doPageTitleChanged(this.title, this.url);
	},
	gotHistoryState: function(inBack, inForward) {
		this.canGoBack = inBack;
		this.canGoForward = inForward;
		this.$.actionbar.setCanGoBack(inBack);
		this.$.actionbar.setCanGoForward(inForward);
	},
	//* T-642 / T-645: Reader View and Desktop Site, the app menu's two page entries
	//* (BrowserApp.js). Both are asked of the engine by opening an address — about:reader
	//* and about:desktopsite, see packaging/prefsui/content/jihadAboutReader.js and
	//* jihadSiteMode.js — so nothing is added to the adapter's call set.
	//*
	//* The address an about:reader url shows as an article, or "" for any other url.
	readerOriginal: function(inUrl) {
		var m = /^about:reader\?(?:[^#]*&)?url=([^&#]*)/i.exec(inUrl || ""), u = "";
		try { u = m ? decodeURIComponent(m[1]) : ""; } catch (e) { u = ""; }
		return /^https?:\/\//i.test(u) ? u : "";
	},
	//* What the app menu offers for the page the engine has committed: reader is "enter" on
	//* an http(s) page, "leave" in the reader, "" anywhere else; desktop is "on"/"off" on an
	//* http(s) page (this card's state), "" anywhere else.
	pageToolState: function() {
		var url = this._committedUrl || "";
		var web = /^https?:\/\//i.test(url);
		return {
			reader: web ? "enter" : (this.readerOriginal(url) ? "leave" : ""),
			desktop: web ? (this._desktopSite ? "on" : "off") : ""
		};
	},
	//* Into the reader from an http(s) page; out of it to the page it shows. Out is a step
	//* Back when that is where the page is (the reader was entered from it in this card),
	//* so the page comes back as it was left; otherwise the page is opened.
	toggleReader: function() {
		var url = this._committedUrl || "", original = this.readerOriginal(url);
		if (original) {
			if (this._readerFrom === original && this.canGoBack) {
				this.$.view.callBrowserAdapter("goBack");
			} else {
				this.setUrl(original);
			}
		} else if (/^https?:\/\//i.test(url)) {
			this._readerFrom = url;
			this.setUrl("about:reader?url=" + encodeURIComponent(url));
		}
	},
	//* Desktop site for THIS card, on or off, and the page loaded again with it. The engine
	//* loads the page itself under its own address (the about: address is never committed),
	//* so the address bar is left alone: only the view is pointed at the request.
	toggleDesktopSite: function() {
		var url = this._committedUrl || "";
		if (!/^https?:\/\//i.test(url)) { return; }
		this._desktopSite = !this._desktopSite;
		this.$.view.setUrl("about:desktopsite?on=" + (this._desktopSite ? "1" : "0") + "&url=" + encodeURIComponent(url));
		this.$.actionbar.setLoading(true);
	},
	goClick: function(inSender, inUrl) {
		// T-711, T-713 (cavekit-email-phone-links.md R4, R6): a mailto:, tel: or sms: address from the bar opens its app by
		// the system's handoff, as a tap on such a link does (onUrlRedirected: BrowserApp.openResource, which says when no
		// app opens it); it never becomes the card's address, and the page stays
		if (enyo.uri.personalLink(inUrl)) {
			// T-712: as its app is handed it (cleaned once, here); one too long passes on as written and the open says so
			this.doUrlRedirected(enyo.uri.cleanPersonalLink(enyo.uri.personalLink(inUrl), 8192) || enyo.uri.personalLink(inUrl));
			return;
		}
		//this.$.popup.openAtTap({centerX: 100, centerY: 100});
		this.setUrl(inUrl);
		//this.showHideTitle(true);
	},
	browserTap: function(inSender, inPosition, inEvent, inTapInfo) {
	},
	showPopup: function(inPopup) {
		var w = enyo.fetchControlSize(this).w;
		inPopup.applyStyle("max-width", w - 100);
		inPopup.openPopup();
	},
	showAlertDialog: function(inSender, inMsg) {
		this.$.alertDialog.validateComponents();
		this.$.alertMessage.setContent(inMsg);
		this.showPopup(this.$.alertDialog);
	},
	showConfirmDialog: function(inSender, inMsg) {
		this.$.confirmDialog.validateComponents();
		this.$.confirmMessage.setContent(inMsg);
		this.showPopup(this.$.confirmDialog);
	},
	showPromptDialog: function(inSender, inMsg, inDefaultValue) {
		this.$.promptDialog.validateComponents();
		this.$.promptMessage.setContent(inMsg);
		this.$.promptInput.setValue("");
		this.$.promptInput.setHint(inDefaultValue);
		this.showPopup(this.$.promptDialog);
	},
    showShareLinkDialog: function(inUrl, inTitle) {
        this.$.shareLinkDialog.init(inUrl, inTitle);
        this.showPopup(this.$.shareLinkDialog);
    },
	promptResponse: function(inAccept) {
		this.sendDialogResponse(this, inAccept, this.$.promptInput.getValue() || this.$.promptInput.getHint());
	},
	closePrompt: function() {
		this.$.promptInput.forceBlur();
	},
	showSSLConfirmDialog: function(inSender, inHost, inErrorCode, inCertFile) {
		this.$.sslDialog.validateComponents();
		this.$.viewCertButton.setDisabled(true);
		this.$.sslCertDialog.setCertFile(inCertFile);
		var msg;
		if (inErrorCode == 0) {
			msg = $L("The security certificate #{websiteName} sent is expired. Connecting to this site might put your confidential information at risk.");
		} else if (inErrorCode >= 2 && inErrorCode < 5) {
			msg = $L("The website #{websiteName} didn't send a security certificate to identify itself. Connecting to this site might put your confidential information at risk.");
		} else if (inErrorCode >= 5 && inErrorCode < 10) {
			msg = $L("The security certificate #{websiteName} sent could not be read completely. Connecting to this site might put your confidential information at risk.");
		} else if (inErrorCode >= 10 && inErrorCode < 18) {
			msg = $L("The security certificate #{websiteName} sent has some invalid information. Connecting to this site might put your confidential information at risk.");
		} else if (inErrorCode >= 18 && inErrorCode < 24) {
			msg = $L("The security certificate #{websiteName} sent has questionable signatures. Connecting to this site might put your confidential information at risk.");
		} else if (inErrorCode >= 24 && inErrorCode < 30) {
			msg = $L("The security certificate #{websiteName} sent is invalid. Connecting to this site might put your confidential information at risk.");
		} else if (inErrorCode == 30 || inErrorCode == 31 || inErrorCode == 50) {
			msg = $L("The security certificate #{websiteName} sent has inconsistent information in it. Connecting to this site might put your confidential information at risk.");
		}
		if (msg) {
			var m = msg.replace("#{websiteName}", inHost);
			this.$.sslConfirmMessage.setContent(m);
		}
		this.$.sslDialog.response = "0";
		this.$.sslDialog.openAtCenter();
	},
	closeSSLConfirmBox: function(inSender) {
		this.$.sslDialog.response = inSender.response;
		this.$.sslDialog.close();
	},
	sslConfirmResponse: function(inSender) {
		this.viewCall("sendDialogResponse", [inSender.response]);
	},
	enableViewSSLCertificate: function() {
		this.$.viewCertButton.setDisabled(false);
	},
	viewSSLCertificate: function(inSender) {
		this.$.sslCertDialog.validateComponents();
		this.$.sslCertDialog.openAtCenter();
	},
	// T-682 (cavekit-login-autofill.md R1): the daemon's word on this card's offer to save a login (JihadWebView's
	// onLoginOffer; the wire is components/jihadLogins.js's LoginOffer). "save" or "update": an offer stands, the key
	// shows, and its sheet opens by itself once (with the card in front: else when it comes there); the same word again
	// (the daemon says a standing offer again at pageFocused) is the same offer. "none": the key and the sheet go.
	loginOfferWord: function(inSender, inWord) {
		if (inWord === "none") {
			this._loginOffer = ""; this._loginSheetShown = false;
			this.$.actionbar.setLoginOffer("");
			if (this.$.loginSheet.isOpen) { this.$.loginSheet.close(); }
			return;
		}
		if (inWord === this._loginOffer) { return; }
		this._loginOffer = inWord; this._loginSheetShown = false;
		this.$.actionbar.setLoginOffer(inWord);
		this.openLoginSheetOnce();
	},
	//* The daemon went away (it ended, or it restarted): the offer it held went with it (cavekit-login-autofill.md R1),
	//* so the key and the sheet go now. A new daemon holds no offer and would never say "none" for one it never had.
	viewServerGone: function() {
		this.loginOfferWord(this, "none");
		// T-695: a daemon gone cannot say "0" for the page's full screen it had: the bars come back now
		this.setPageFullScreen(false, "the daemon went away");
	},
	//* BrowserApp's word that the card came to the front (true) or left it: an offer told meanwhile opens its sheet then.
	setCardInFront: function(inFront) {
		this._cardBehind = !inFront;
		if (inFront) { this.openLoginSheetOnce(); }
		else if (this.$.loginSheet.isOpen) { this.$.loginSheet.close(); }
	},
	openLoginSheetOnce: function() {
		if (!this._loginOffer || this._loginSheetShown || this._cardBehind) { return; }
		this._loginSheetShown = true;
		this.openLoginSheet();
	},
	//* The key was tapped.
	loginKeyClick: function() {
		if (this._loginOffer) { this.openLoginSheet(); }
	},
	openLoginSheet: function() {
		var update = this._loginOffer === "update";
		// the site the sheet names is the card's own address (the daemon holds an offer only while the card is on its site)
		var m = /^[a-z][a-z0-9+.-]*:\/\/([^\/?#:]+)/i.exec(this.url || "");
		this.$.loginSheetTitle.setContent(update ? $L("Update the saved password?") : $L("Save this login?"));
		this.$.loginSheetSite.setContent(enyo.string.escapeHtml(m ? m[1] : ""));
		this.$.loginSave.setCaption(update ? $L("Update") : $L("Save"));
		var key = this.$.actionbar.getLoginKeyControl();
		if (key && key.showing && key.hasNode()) {
			this.$.loginSheet.openAtControl(key, {left: -14, top: 38});
		} else {
			this.$.loginSheet.openAt({left: 8, top: 64});
		}
	},
	loginSheetSave: function() { this.answerLoginOffer(0); },
	loginSheetNever: function() { this.answerLoginOffer(1); },
	loginSheetLater: function() { this.answerLoginOffer(2); },
	//* The answer by its index (the daemon's popupMenuSelect routing): 0 Save, 1 Never for this site, 2 Not now. Save and
	//* Never are answered by the daemon's "none" (the key goes then, not before: a save that fails keeps the offer).
	answerLoginOffer: function(inIndex) {
		this.$.loginSheet.close();
		if (this._loginOffer) { this.$.view.callBrowserAdapter("selectPopupMenuItem", ["jihad-login-offer", inIndex]); }
	},
	//* The address bar's padlock was tapped. pageFocused first: the question goes over Luna,
	//* which cannot say which card is asking, and the daemon answers for the focused one.
	showPageCertificate: function() {
		this.$.view.callBrowserAdapter("pageFocused", [true]);
		this.$.certService.call({});
	},
	gotPageCertificate: function(inSender, inResponse) {
		if (inResponse && inResponse.returnValue && inResponse.secure && inResponse.subject) {
			this.$.sslCertDialog.showCertificate(inResponse);
			this.$.sslCertDialog.openAtCenter();
		} else {
			enyo.jihadToast.show("info", $L("No certificate information is available for this page."));
		}
	},
	closeSSLCertificate: function(inSender) {
		this.$.sslCertDialog.close();
	},
	showUserPasswordDialog: function(inSender, inMsg) {
		this.$.loginDialog.validateComponents();
		// A proxy's login (a 407) comes as "[proxy] <host:port> - <realm>" (cavekit-proxies-certs.md R5).
		var proxy = /^\[proxy\] /.test(String(inMsg || ""));
		var msg = proxy ? $L("The proxy {$serverName} requires a username and password")
		                : $L("The server {$serverName} requires a username and password");
		msg = enyo.macroize(msg, {serverName: proxy ? String(inMsg).slice(8) : inMsg});
		this.$.loginMessage.setContent(msg);
		this.showPopup(this.$.loginDialog);
	},
	loginResponse: function(inSender, inAccept) {
		this.sendDialogResponse(this, inAccept, this.$.userInput.getValue(), this.$.passwordInput.getValue());
	},
	sendDialogResponse: function(inSender, inAccepted) {
		this.log(inAccepted);
		if (inAccepted) {
			this.viewCall("acceptDialog", [].slice.call(arguments, 2));
		} else {
			this.viewCall("cancelDialog");
		}
	},
	closeLogin: function() {
		this.$.userInput.forceBlur();
		this.$.passwordInput.forceBlur();
	},
	openContextMenu: function(inSender, inEvent, inTapInfo) {
		if (inTapInfo.isLink || inTapInfo.isImage) {
			this.$.context.openAtTap(inEvent, inTapInfo);
			return true;
		}
		// Anything else is the page's own long-press. Not claimed: the engine then gets the
		// hold (the page's contextmenu event; a word selected under the finger, or a text
		// field focused) and reports what it found as a "page-hold" notification, which is
		// when the menu opens — see pageHold. Several cards share one daemon and all of them
		// hear that report, so only the card that is waiting for one acts on it.
		// (a link or image whose page listens for holds comes here too, its flags false and its addresses kept: T-690)
		// (and an email or phone link's three fields, T-708: the menu raised after the page's answer is that link's own)
		this._pageHold = {left: inEvent.pageX, top: inEvent.pageY, at: Date.now(), hit: {
			linkUrl: String(inTapInfo.linkUrl || ""), linkText: String(inTapInfo.linkText || ""),
			imageUrl: String(inTapInfo.imageUrl || ""), altText: String(inTapInfo.altText || ""), title: String(inTapInfo.title || ""),
			linkKind: String(inTapInfo.linkKind || ""), linkCopy: String(inTapInfo.linkCopy || ""),
			linkCopyRefused: String(inTapInfo.linkCopyRefused || "")}};
	},
	//* The engine's answer to a long-press this card passed on: {editable, selected}. The
	//* answer is broadcast to every card of this browser and names no card, so it is taken
	//* only by the one that is on screen and passed a hold on within the last four seconds —
	//* which, a finger being in one place, is one card. (The answer normally takes 0.1-0.5 s;
	//* once, on a card started seconds earlier, it was not acted on at 2.5 s.)
	pageHold: function(inText) {
		var h = this._pageHold, s = null;
		this._pageHold = null;
		if (!h || Date.now() - h.at > 4000 || (window.PalmSystem && PalmSystem.isActivated === false)) {
			return;
		}
		try { s = enyo.json.parse(inText); } catch (e) { s = null; }
		s = s || {};
		// T-690: a link or image whose page listens for holds had its event first and left it alone: the menu the card
		// would have raised at once (cavekit-image-menu.md R1)
		if (s.hit && h.hit && (h.hit.linkUrl || h.hit.imageUrl)) {
			h.hit.isLink = !!h.hit.linkUrl;
			h.hit.isImage = !!h.hit.imageUrl;
			this.$.context.openAtTap({pageX: h.left, pageY: h.top}, h.hit);
			return;
		}
		this.$.context.openForPage({left: h.left, top: h.top}, {
			editable: !!s.editable, readOnly: !!s.readOnly, selected: !!s.selected,
			canGoBack: !!this.canGoBack, canGoForward: !!this.canGoForward
		});
	},
	pageSelectAllClick: function() {
		this.$.view.callBrowserAdapter("selectAll");
	},
	//* Copy asks the engine for the selected text; it comes back by way of pageCopied. What
	//* the engine says about a copy is broadcast too, so the card remembers that it asked.
	pageCopyClick: function() {
		this._copyAsked = {at: Date.now(), cut: false};
		this.$.view.callBrowserAdapter("copy");
	},
	//* Cut is a copy, and then — only once the text is on the clipboard — the adapter's cut,
	//* which tells the engine to delete what it handed over (see pageCopied).
	pageCutClick: function() {
		this._copyAsked = {at: Date.now(), cut: true};
		this.$.view.callBrowserAdapter("copy");
	},
	//* The lightweight theme ("persona") on this view's action bar (ActionBar.applyTheme).
	applyTheme: function(theme) {
		this.$.actionbar.applyTheme(theme);
	},
	//* The copy this card asked for within the last five seconds, once.
	takeCopyAsked: function() {
		var a = this._copyAsked;
		this._copyAsked = null;
		return (a && Date.now() - a.at < 5000) ? a : null;
	},
	//* "Nothing is selected." and the like are for the card that asked.
	pageCopyEmpty: function() {
		return !!this.takeCopyAsked();
	},
	//* So is how a cut ended ("Cut.", or why not).
	pageCutResult: function() {
		var at = this._cutAsked;
		this._cutAsked = 0;
		return !!(at && Date.now() - at < 5000);
	},
	//* The engine has written the selected text where this card may load it: a one-call
	//* script in the app's own clip/ directory (a card can load a local file from nowhere
	//* else, and the clipboard is the card's to write). `inName` is that file's name.
	pageCopied: function(inName) {
		var asked = this.takeCopyAsked(), view = this.$.view, self = this, done = false;
		if (!asked || !/^copy-[0-9a-f-]+\.js$/.test(String(inName))) {
			return;
		}
		var s = document.createElement("script");
		var failed = function() {
			if (done) { return; }
			done = true;
			window.jihadClip = null;
			enyo.jihadToast.show("info", $L("The text could not be copied."));
		};
		window.jihadClip = function(inText) {
			if (done) { return; }
			done = true;
			window.jihadClip = null;
			if (!enyo.jihadSetClipboard(String(inText))) {
				enyo.jihadToast.show("info", $L("The text could not be copied."));
				return;
			}
			// True from this moment whatever the cut does; "Cut." replaces it if the
			// engine confirms the deletion (BrowserApp.gotNotification, "page-cut").
			enyo.jihadToast.show("info", $L("Copied."));
			if (asked.cut) {
				self._cutAsked = Date.now();
				view.callBrowserAdapter("cut");
			}
		};
		s.onload = function() {
			if (s.parentNode) { s.parentNode.removeChild(s); }
			failed();                       // it loaded and never called: not a clip script
		};
		s.onerror = function() {
			if (s.parentNode) { s.parentNode.removeChild(s); }
			failed();
		};
		s.src = "clip/" + inName;
		document.body.appendChild(s);
	},
	//* Paste: the clipboard is read here (only a card can) and typed into the focused field.
	//* Another app decides what is on the clipboard, so its size is bounded here: more than
	//* a quarter of a million characters is not something to push through a text field.
	//* One message to the engine holds 16 KB, and a longer string is dropped
	//* whole, so the text goes in pieces of at most 12000 bytes of UTF-8, never cut inside a
	//* surrogate pair.
	pagePasteClick: function() {
		var view = this.$.view;
		enyo.jihadGetClipboard(function(inText) {
			var parts, i;
			if (!inText) {
				enyo.jihadToast.show("info", $L("The clipboard is empty."));
			} else if (inText.length > 262144) {
				enyo.jihadToast.show("info", $L("The clipboard holds too much text to paste here."));
			} else {
				parts = enyo.jihadPasteChunks(String(inText));
				for (i = 0; i < parts.length; i++) {
					view.callBrowserAdapter("insertStringAtCursor", [parts[i]]);
				}
			}
		});
	},
	pageBookmarkClick: function() {
		this.doAddBookmark();
	},
	contextItemClick: function(inSender, inValue, inTapInfo, inPosition) {
		if (this[inValue]) {
			this[inValue](inTapInfo, inPosition);
		}
	},
	//* A link the PAGE showed, opened in a new card: web addresses only, as window.open is. The
	//* new card opens it as a typed address would (no page behind it), so a page's file: or
	//* data: link must not get there by a long-press (inspector 2026-10-07).
	newCardClick: function(inTapInfo) {
		var url = String((inTapInfo && inTapInfo.linkUrl) || "");
		if (!/^(https?|ftp):/i.test(url)) {
			this.warn("not opened in a new card (not a web address): " + url.slice(0, 80));
			return;
		}
		enyo.windows.openWindow("index.html", null, {url: url});
	},
	openNewCard: function() {
		enyo.windows.openWindow("index.html", null, null);
	},
	openNewCardWithIdentifier: function(inSender, inIdentifier) {
		enyo.windows.openWindow("index.html", null, {webviewId: inIdentifier});
	},
	copyLinkClick: function(inTapInfo) {
		enyo.dom.setClipboard(inTapInfo.linkUrl);
		var params = enyo.json.stringify({dontLaunch:true});
		enyo.windows.addBannerMessage($L("Link Copied to clipboard"), params);
	},
    //handler for the context menu shareLinkClick in BrowserContextMenu.js.
    //TODO: refactor these for a clearer abstraction. So you don't have to hunt
    //to see where it is being called.
	shareLinkClick: function(inTapInfo) {
		this.shareLink(inTapInfo.linkUrl, inTapInfo.linkText || inTapInfo.linkUrl);
	},
	shareLink: function(inUrl, inTitle) {
        this.showShareLinkDialog(inUrl, inTitle);
	},
	//* T-708 (cavekit-email-phone-links.md R1): Send Email, Call or Send Message opens the link as a tap on it does, by
	//* the system's handoff (onUrlRedirected: BrowserApp.openResource). An address the hit test cut (4096 bytes,
	//* wholeHoldAddress) is not the link and is not opened. T-712: the hit test gives it as its app is handed it (under
	//* 4096 bytes); one it could not give so is the link as written, refused here by the same rule (never opened raw).
	contactOpenClick: function(inTapInfo) {
		var url = this.wholeHoldAddress(inTapInfo && inTapInfo.linkUrl);
		if (!url || enyo.uri.cleanPersonalLink(url, 4095) === null) {
			enyo.jihadToast.show("info", $L("This link is too long to open from here; tap the link instead."), true);
			return;
		}
		this.doUrlRedirected(url);
	},
	//* T-708 (R2, R3): Copy Email Address or Copy Phone Number puts the daemon's copy (T-707: the addresses or numbers
	//* alone, joined by ", ") on the system clipboard; a refused copy (linkCopyRefused) leaves the clipboard as it was.
	//* Either is said. The words name the action alone: never an address or a number (R7).
	contactCopyClick: function(inTapInfo) {
		var t = inTapInfo || {}, email = t.linkKind === "email", copy = String(t.linkCopy || ""), why = String(t.linkCopyRefused || ""), word;
		if (copy.length > this.IMAGE_ADDRESS_MAX) {
			why = "long";
		}
		if (copy && !why) {
			if (enyo.jihadSetClipboard(copy)) {
				word = email ? $L("Email address copied") : $L("Phone number copied");
			} else {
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
		enyo.jihadToast.show("info", word, true);
	},
	// T-690 (cavekit-image-menu.md R3): the image's address as the system clipboard's text: the source the page SHOWS
	// (srcset and <picture> chosen, resolved against the page), from the daemon's getImageInfoAtPoint; the hold's own
	// address (an <img>'s src attribute) only when the daemon has no answer. A data: address longer than
	// IMAGE_ADDRESS_MAX is not copied.
	IMAGE_ADDRESS_MAX: 4096,
	//* The hold's own address when it is whole: the hit test gives an address up to 4096 bytes and cuts a longer
	//* one there, so one of that length or more is taken for incomplete and is not copied, opened or shared.
	wholeHoldAddress: function(inUrl) {
		var u = String(inUrl || "");
		return u.length >= this.IMAGE_ADDRESS_MAX ? "" : u;
	},
	copyImageAddressClick: function(inTapInfo, inPosition) {
		var self = this, done = false;
		var copy = function(inSrc) {
			if (done) { return; }
			done = true;
			var src = String(inSrc || "");
			if (!src) {
				enyo.jihadToast.show("info", $L("No image address was found there."), true);
			} else if (src.length > self.IMAGE_ADDRESS_MAX) {
				enyo.jihadToast.show("info", $L("This image's address is too long to copy; use Copy Image instead."), true);
			} else if (enyo.jihadSetClipboard(src)) {
				enyo.jihadToast.show("info", $L("Image address copied"), true);
			} else {
				enyo.jihadToast.show("info", $L("The image's address could not be copied."), true);
			}
		};
		this.viewCall("getImageInfoAtPoint", [inPosition.left, inPosition.top, function(inInfo) {
			copy(inInfo && inInfo.success && inInfo.src ? inInfo.src : self.wholeHoldAddress(inTapInfo && inTapInfo.imageUrl));
		}]);
		// a daemon that does not answer (one older than T-687) leaves the hold's own address
		setTimeout(function() { copy(self.wholeHoldAddress(inTapInfo && inTapInfo.imageUrl)); }, 3000);
	},
	// T-688 (cavekit-image-menu.md R2): the daemon puts the frame shown on the engine's clipboard and answers with the
	// image's address, which goes on the system's clipboard as text (another app, a plain field and the address bar
	// paste the address; a rich editor of a page in this browser, the picture)
	copyImageClick: function(inTapInfo, inPosition) {
		var done = false;
		this.viewCall("saveImageAtPoint", [inPosition.left, inPosition.top, "jihad:clipboard", function(inOk, inSrc) {
			if (done) { return; }
			done = true;
			if (inOk && inSrc && enyo.jihadSetClipboard(String(inSrc))) {
				enyo.jihadToast.show("info", $L("Image copied"), true);
			} else {
				enyo.jihadToast.show("info", $L("The image could not be copied") + (inOk ? "." : (inSrc ? ": " + inSrc + "." : ".")), true);
			}
		}]);
		setTimeout(function() { if (!done) { done = true; enyo.jihadToast.show("info", $L("The image could not be copied."), true); } }, 5000);
	},
	// T-689/T-690: one save of the held image by the daemon, with its end said once. A failure's answer carries why
	// (the storage full or not there, the image gone). A daemon that has not answered in a minute is said so; an
	// answer that still comes after that is not lost: a saved photo is said, a wallpaper's scratch file is ended (the
	// reviews of 2026-11-30).
	imageSave: function(inPosition, inDir, inFailWord, inThen) {
		var self = this, done = false;
		this.viewCall("saveImageAtPoint", [inPosition.left, inPosition.top, inDir, function(inOk, inPath) {
			if (done) {
				if (inOk && inPath) {
					if (inDir === "jihad:wallpaper") { self.viewCall("saveImageAtPoint", [0, 0, "jihad:done:" + inPath, function() {}]); }
					else { inThen(inPath); }
				}
				return;
			}
			done = true;
			if (inOk && inPath) { inThen(inPath); }
			else { enyo.jihadToast.show("info", self.imageFailWord(inFailWord, inOk ? "" : inPath), true); }
		}]);
		setTimeout(function() { if (!done) { done = true; enyo.jihadToast.show("info", self.imageFailWord(inFailWord, ""), true); } }, 60000);
	},
	copyToPhotosClick: function(inTapInfo, inPosition) {
		this.imageSave(inPosition, "/media/internal", $L("The image could not be saved to Photos"), function() {
			// where it went, in the Photos app's own terms (R4): the media index puts a file at the top of the media
			// storage into its album "Miscellaneous" (read on the device, 2026-11-29: com.palm.media.image.album:1)
			enyo.jihadToast.show("info", $L("Saved to Photos, in the album Miscellaneous"), true);
		});
	},
	shareImageClick: function(inTapInfo, inPosition) {
		this.viewCall("saveImageAtPoint", [inPosition.left, inPosition.top, "/tmp",
			enyo.hitch(this, "finishShareImage", inTapInfo)]);
	},
	// T-689 (cavekit-image-menu.md R5): the daemon writes the image into its own scratch folder ("jihad:wallpaper"), the
	// system's import makes its own copy of it, and "jihad:done:" has the daemon remove the scratch file: nothing of the
	// browser's is left on the media storage, whether the wallpaper was set or refused. Each wallpaper on its way is
	// kept by its own scratch path (two set one after the other do not take each other's), and one the system has not
	// answered for in half a minute is ended with a word.
	WALLPAPER_REFUSED: "The wallpaper could not be set: the system could not use this image.",
	setWallpaperClick: function(inTapInfo, inPosition) {
		this.imageSave(inPosition, "jihad:wallpaper", $L("The wallpaper could not be set"), enyo.bind(this, "startWallpaper"));
	},
	startWallpaper: function(inPath) {
		var self = this;
		this.wallpaperOps = this.wallpaperOps || {};
		this.wallpaperOps[inPath] = setTimeout(function() { self.endWallpaper(inPath, $L(self.WALLPAPER_REFUSED)); }, 30000);
		// no scale: the system fits the whole picture to the screen, as its own Photos app asks (with a scale and
		// no focus the 3.0.5 service crops a large picture at its own size)
		this.$.importWallpaperService.call({target: inPath});
	},
	// the wallpaper a service's answer belongs to: the request's own (its import's target, or the path put on the
	// preference's request), else the oldest still on its way
	wallpaperOf: function(inRequest) {
		var p = inRequest && (inRequest.jihadScratch || (inRequest.params && inRequest.params.target)), k;
		if (p && this.wallpaperOps && this.wallpaperOps[p]) { return p; }
		for (k in (this.wallpaperOps || {})) { return k; }
		return null;
	},
	endWallpaper: function(inPath, inWord) {
		if (!inPath || !this.wallpaperOps || !this.wallpaperOps[inPath]) { return; }   // ended already: one word
		clearTimeout(this.wallpaperOps[inPath]);
		delete this.wallpaperOps[inPath];
		this.viewCall("saveImageAtPoint", [0, 0, "jihad:done:" + inPath, function() {}]);
		enyo.jihadToast.show("info", inWord, true);
	},
	// why a save failed, as the daemon tells it (the storage full or not there, the image gone), after the card's words
	imageFailWord: function(inWord, inWhy) {
		return inWord + (inWhy ? ": " + inWhy + "." : ".");
	},
	openDialog: function(inTitle, inMessage) {
		this.$.dialog.validateComponents();
		this.$.dialogTitle.setContent(inTitle);
		this.$.dialogMessage.setContent(inMessage);
		this.$.dialog.openPopup();
	},
	finishShareImage: function(inTapInfo, inSuccess, inPath) {
		if (inSuccess) {
			// an address the hit test cut is no link to send: the picture goes as the attachment alone
			var url = this.wholeHoldAddress(inTapInfo.imageUrl);
			var defaultTitle = (!url || url.indexOf("data:") >= 0) ? $L("Picture Link") : $L("Picture at ") + url;
			var title = inTapInfo.title || inTapInfo.altText || defaultTitle;
			var msg = url ? $L("Here's a picture I think you'll like: <a href='{$src}'>{$title}</a>") : $L("Here's a picture I think you'll like.");
			msg = enyo.macroize(msg, {src: url, title: title});
			var s = url.lastIndexOf("/") + 1;
			var params = {
				summary: $L("Check out this picture..."),
				text: msg,
				attachments: [{name: url.substring(s), path: inPath}]
			};
			this.$.launchApplicationService.call({id: "com.palm.app.email", params: params});
		} else {
			var p = enyo.json.stringify({dontLaunch:true});
			enyo.windows.addBannerMessage($L("Error Sharing Image"),p);
		}
	},
	importedWallpaper: function(inSender, inResponse, inRequest) {
		var path = this.wallpaperOf(inRequest), r;
		if (!inResponse || !inResponse.wallpaper) { this.endWallpaper(path, $L(this.WALLPAPER_REFUSED)); return; }
		r = this.$.setWallpaperService.call({wallpaper: inResponse.wallpaper});
		if (r) { r.jihadScratch = path; }
	},
	wallpaperSet: function(inSender, inResponse, inRequest) {
		this.endWallpaper(this.wallpaperOf(inRequest), $L("Wallpaper set"));
	},
	// the system refused the picture (not one its import reads) or the preference: the wallpaper stays as it was
	wallpaperError: function(inSender, inResponse, inRequest) {
		this.endWallpaper(this.wallpaperOf(inRequest), $L(this.WALLPAPER_REFUSED));
	},
	goBack: function() {
		if (this.canGoBack) {
			this.$.view.callBrowserAdapter("goBack");
		} else {
			this.doClose();
		}
	},
	//* Home goes to the page configured in Preferences (default
	//* https://lite.duckduckgo.com/lite/), by exactly the path a typed address takes
	//* (ActionBar onLoad -> goClick).
	goHome: function() {
		this.setUrl(enyo.jihadChrome.loadHome());
	},
	goForward: function() {
		this.$.view.callBrowserAdapter("goForward");
	},
	reloadClick: function() {
	if(this.isErrorLoadFailed === true) {
		this.isErrorLoadFailed = false;
		this.setUrl(this.failedLoadUrl);
	}
	else
		this.$.view.callBrowserAdapter("reloadPage");
		//this.$.view.setZoom(this.$.view.getZoom() + 0.1);
	},
	stopClick: function() {
		this.log();
		this.$.view.callBrowserAdapter("stopLoad");
		this.$.actionbar.setProgress(0);
	},
	// The engine's own downloads, passed up to the app (BrowserApp.js keeps the list).
	engineDownloadStart: function(inSender, inUrl) { this.doEngineDownloadStart(inUrl); },
	engineDownloadProgress: function(inSender, inUrl, inReceived, inTotal) { this.doEngineDownloadProgress(inUrl, inReceived, inTotal); },
	engineDownloadFinished: function(inSender, inUrl, inMimeType, inPath) { this.doEngineDownloadFinished(inUrl, inMimeType, inPath); },
	engineDownloadError: function(inSender, inUrl, inMessage) { this.doEngineDownloadError(inUrl, inMessage); },
	loadStarted: function() {
	   // T-695: a load (a new page, or this one again) while the page's full screen was on: the bars come back, so they can
	   // never stay hidden over a page that is not in full screen
	   this.setPageFullScreen(false, "a page load started");
	   // R5: a new page is not searched with the old word
	   if (this.$.findBar.showing) { this.$.findBar.close(); }
	   this._lastProgress = 0;
	   if (this._timeoutHandle != null) {
		   clearTimeout(this._timeoutHandle);
		   this._timeoutHandle = null;
	   }
	   this.isErrorLoadFailed = false;
	   this._loadCommitted = false;
	   this.$.actionbar.setLoadFailed(false);
	   this.$.actionbar.setLoading(true);
	},
	loadProgress: function(inSender, inProgress) {
		if (this._lastProgress < inProgress) {
			this.$.actionbar.setProgress(inProgress);
			this._lastProgress = inProgress;

			if (inProgress === 100) {
				this._timeoutHandle = setTimeout(enyo.hitch(this, "clearProgress"), 1000);
			}
		}
	},
	loadStopped: function() {
		this.doPageLoadStopped(this.url);
		// T-600: a load that ended on a real page without an error took the page view back: the error panel leaves.
		// Not on the engine's own www. retry, whose first stop is an empty about:blank (the panel blinked off for
		// the retry's lookup and a tap on it fell through; found 2026-11-09)
		if (!this.isErrorLoadFailed && this._loadCommitted && this.$.loadError.showing) { this.$.loadError.hide(); }
	},
	//* T-600: the panel's Try Again — the load that failed, again; the panel stays until the result is known.
	loadErrorRetry: function() {
		this.reloadClick();
	},
	loadErrorSettings: function(inSender, inAppId) {
		this.$.launchApplicationService.call({id: inAppId});
	},
	//* T-602: a video started or stopped (BrowserApp.videoPlaying). The button shows while one plays; 3 s after it
	//* stops (the next episode, a seek) the lock and the button go.
	setVideoPlaying: function(inOn) {
		if (this._lockOffTimer) { clearTimeout(this._lockOffTimer); this._lockOffTimer = null; }
		if (inOn) {
			this.placeLockParts();
			this.$.lockButton.show();
		} else {
			this._lockOffTimer = setTimeout(enyo.bind(this, function() { this._lockOffTimer = null; this.dropScreenLock(); }), 3000);
		}
	},
	dropScreenLock: function() {
		this._locked = false;
		this.$.lockShield.hide(); this.$.lockNotice.hide(); this.$.lockButton.hide();
		this.$.lockButton.removeClass("jihad-lock-on");
	},
	//* T-695 (cavekit-youtube-acceleration.md R1, "plays full screen"): the page put an element into HTML5 full screen (on)
	//* or took it out (BrowserApp.pageFullScreen; a load start, the daemon gone and the view leaving put it back too). The
	//* element fills the view by itself; here the card's own bars leave (css/browser.css .jihad-page-fullscreen: their own
	//* showing state is not touched, so the find bar comes back with its word and its count) and the system is asked for a
	//* full-screen card (enyo.setFullScreen, framework/source/palm/system/system.js: the status bar hidden, this window
	//* only). Out, both come back as they were: a system full screen the card already had is left on.
	setPageFullScreen: function(inOn, inWhy) {
		var on = !!inOn;
		if (on === !!this._pageFullScreen) { return; }
		this._pageFullScreen = on;
		if (on) { this._systemFullScreenBefore = !!this._systemFullScreen; }
		if (!this._systemFullScreenBefore) { this.setSystemFullScreen(on); }
		this.addRemoveClass("jihad-page-fullscreen", on);
		this.refitView();   // the engine's view takes the new height; the lock follows the view
		enyo.log("[T-695] page full screen " + (on ? "on" : "off") + " (" + inWhy + "): bars " + (on ? "hidden" : "back") +
			", system full screen " + (this._systemFullScreen ? "on" : "off"));
	},
	//* The card's system full screen through Enyo's own call, remembered so the page's full screen can put it back as it was.
	setSystemFullScreen: function(inOn) {
		this._systemFullScreen = !!inOn;
		enyo.setFullScreen(this._systemFullScreen);
	},
	isPageFullScreen: function() {
		return !!this._pageFullScreen;
	},
	//* T-695: the back gesture while the page's element is in full screen (BrowserApp.backHandler, first): the adapter's
	//* goBack, which the daemon takes for "leave the page's full screen" then and does not navigate. Sent even with no
	//* history behind the page, where goBack would close the page to the start page. The bars come back with the "0".
	pageFullScreenBack: function() {
		if (!this._pageFullScreen) { return false; }
		this.$.view.callBrowserAdapter("goBack");
		enyo.log("[T-695] back gesture in the page's full screen: goBack sent to leave it, the card stays");
		return true;
	},
	placeLockParts: function() {
		var b = this.$.view.hasNode() ? this.$.view.getBounds() : null;
		if (!b) { return; }
		// From the Atlas app's e71fea8: players keep Exit Fullscreen and their settings in the top right corner, so in
		// landscape the lock sits halfway down the view's right edge, its notice beside it; portrait keeps the corner.
		var land = window.innerWidth > window.innerHeight;
		this.$.lockButton.applyStyle("top", (land ? b.top + Math.round((b.height - 48) / 2) : b.top + 12) + "px");
		this.$.lockNotice.applyStyle("top", (land ? Math.round((b.height - 34) / 2) : 18) + "px");
		this.$.lockShield.applyStyle("top", b.top + "px");
		this.$.lockShield.applyStyle("height", b.height + "px");
	},
	lockButtonClick: function(inSender, inEvent) {
		if (this._locked) { return this.lockShieldClick(inSender, inEvent); }
		this._locked = true;
		this.placeLockParts();
		this.$.lockButton.addClass("jihad-lock-on");
		this.$.lockShield.show();
		this.showLockNotice($L("Screen locked"), "locked");
		return true;
	},
	lockShieldClick: function(inSender, inEvent) {
		if (!this._locked) { return true; }
		if (this._noticeStage !== "ask") { this.showLockNotice($L("Screen locked"), "locked"); }
		return true;
	},
	lockNoticeClick: function(inSender, inEvent) {
		if (this._noticeStage === "locked") { this.showLockNotice($L("Unlock controls? Tap again"), "ask"); }
		else if (this._noticeStage === "ask") {
			this._locked = false;
			this.$.lockShield.hide(); this.$.lockNotice.hide();
			this.$.lockButton.removeClass("jihad-lock-on");
		}
		return true;
	},
	showLockNotice: function(inText, inStage) {
		this._noticeStage = inStage;
		this.$.lockNotice.setContent(inText);
		this.$.lockNotice.show();
		if (this._noticeTimer) { clearTimeout(this._noticeTimer); }
		this._noticeTimer = setTimeout(enyo.bind(this, function() { this._noticeTimer = null; this._noticeStage = null; this.$.lockNotice.hide(); }), 3000);
	},
	//* T-600: the error panel over the view, sized to it.
	showLoadError: function(inCode, inUrl) {
		var b = this.$.view.hasNode() ? this.$.view.getBounds() : null;
		this.$.loadError.setError(inCode, inUrl, b);
	},
	loadCompleted: function() {
		// empty
	},
	clearProgress: function() {
		this.$.actionbar.setProgress(0);
		this.$.actionbar.setLoading(false);
		this._timeoutHandle = null;
	},
	browserError: function(inSender, inErrorCode, inMsg) {
		// What is on screen now is an error, not the site in the address bar: no padlock.
		// (A cancelled load is not an error and leaves the page that was there.)
		if (inErrorCode !== this.WebKitErrors.ERR_WK_FLOADER_CANCELLED) {
			this.$.actionbar.setLoadFailed(true);
		}
		
		// T-600 (2026-11-09): in place of isis's modal dialog over whatever was on screen, the card's own panel takes
		// the page view's place with the cause in plain words and Try Again (LoadErrorView.js). A cancelled load
		// is not an error. The failed address is kept so Try Again loads it, not what the view shows.
		if (inErrorCode !== this.WebKitErrors.ERR_WK_FLOADER_CANCELLED) {
			// the failing address rides in the message (BasicWebView: "<message>: <failingURL>"): a card opened on a
			// link that fails has no address of its own yet (this.url is still about:blank; found 2026-11-09)
			var m = /^[^:]*: (.+)$/.exec(inMsg || "");
			var failing = m ? m[1] : "";
			var own = this.url && this.url.indexOf("about:") !== 0 ? this.url : "";
			var bare = function(u) { return u.replace(/^(\w+:\/\/)www\./i, "$1").replace(/\/$/, ""); };
			this.isErrorLoadFailed = true;
			// Try Again: the failing address (a failed link leaves this.url on the page it came from), unless it is
			// the card's own address with the engine's www. guess added: then what the user asked for
			this.failedLoadUrl = failing ? (own && bare(own) === bare(failing) ? own : failing) : own;
			this.showLoadError(inErrorCode, failing || own);
			this.log("load failed: " + inErrorCode + " " + inMsg);
		}
		this.clearProgress();
	},
	createPageImages: function() {
		var t = (new Date()).getTime();
		var w = 90;
		var h = 120;
		var p = "/var/luna/data/browser/icons/";
		var thumbnail = p + "thumbnail-" + t + ".png";
		var icon32 = p + "icon32-" + t + ".png";
		var icon64 = p + "icon64-" + t + ".png";
		this.viewCall("saveViewToFile", [thumbnail, 0, 0, w, h]);
		this.viewCall("generateIconFromFile", [thumbnail, icon64, 0, 0, w, h]);
		//FIXME: resize the icon or thumbnail?
		this.viewCall("resizeImage", [icon64, icon32, 32, 32]);
		return {thumbnailFile: thumbnail, iconFile32: icon32, iconFile64: icon64};
		return {};
	},
	deleteImages: function(inImages) {
		for (var i=0, image; image=inImages[i]; i++) {
			this.log(image);
			this.viewCall("deleteImage", [image]);
		}
	}
})
