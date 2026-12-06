// Copyright 2026 NotAlexNoyle. Apache-2.0.
//
// The engine saves a page's download itself ([jihad-dl] in the daemon's log) and reports it over
// the adapter's download callbacks: downloadStart(url), downloadProgress(url, soFar, total),
// downloadFinished(url, mimeType, path), downloadError(url, message), invoked by name on the
// <object> node's eventListener (BrowserAdapter::InvokeEventListener). Enyo 1.0's WebView has no
// methods of those names, so this shell never heard of such a download and its Downloads tab
// stayed empty while the Mochi and Mojo shells listed theirs (found 2026-11-08 by the finger
// suite's download-list script). This kind adds them and publishes them as events; the Mochi
// shell's JihadWebView.js is the same thing in Enyo 2.
enyo.kind({
	name: "JihadWebView",
	kind: enyo.WebView,
	events: {
		//* (inUrl)
		onDownloadStart: "",
		//* (inUrl, inReceived, inTotal)
		onDownloadProgress: "",
		//* (inUrl, inMimeType, inPath)
		onDownloadFinished: "",
		//* (inUrl, inMessage)
		onDownloadError: "",
		//* (inWord) T-682: the daemon's word on this card's offer to save a login: "save", "update" or "none"
		onLoginOffer: ""
	},
	// The system's URL handoffs (2026-11-28). enyo.WebView reads /usr/palm/command-resource-handlers.json by XHR
	// (addSystemRedirects), which the window server refuses an app installed under /media/cryptofs ("isAllowedFileAccess:
	// *** NOT ALLOWING FILE ACCESS ***"): the empty answer, parsed, was the "Uncaught SyntaxError: Unexpected end of
	// input, index.html:0" of every launch, and none of the system's handoffs (mailto:, tel:, sms:, the redirects to
	// apps) reached the engine. This browser's own service reads the file and answers with it (systemRedirects, the
	// daemon's JihadLunaService); the framework's own gotSystemRedirects takes it as the XHR's answer would have been.
	// The service is the daemon's: a card begun before the daemon has registered it asks again, five times 2 s apart.
	addSystemRedirects: function(inTry) {
		if (!window.PalmSystem || !window.PalmServiceBridge) return;
		var self = this, n = inTry || 0, req = new PalmServiceBridge();
		this.jihadRedirectsReq = req;   // kept: a bridge collected before its answer never answers
		req.onservicecallback = function(inText) {
			self.jihadRedirectsReq = null;
			var r = null;
			try { r = enyo.json.parse(inText); } catch (e) {}
			if (r && r.returnValue && r.handlers) {
				self.gotSystemRedirects(null, {responseText: enyo.json.stringify(r.handlers)});
			} else if (n < 5) {
				setTimeout(function() { self.addSystemRedirects(n + 1); }, 2000);
			} else {
				enyo.log("[Jihad] the system's handoffs were not read: " + (r && r.errorText));
			}
		};
		req.call("palm://net.riverstonerelay.jihadBrowser/systemRedirects", "{}");
	},
	// enyo.WebView is a wrapper: the plugin node's eventListener is its INNER BasicWebView (`view`,
	// BasicWebView.rendered), so a callback the adapter invokes by name is looked up on that object,
	// never on this kind. The four are bound onto it here (found 2026-11-08: the list stayed empty
	// with the methods on the wrapper alone).
	create: function() {
		this.inherited(arguments);
		var inner = this.$.view;
		if (inner) {
			inner.downloadStart = enyo.bind(this, "downloadStart");
			inner.downloadProgress = enyo.bind(this, "downloadProgress");
			inner.downloadFinished = enyo.bind(this, "downloadFinished");
			inner.downloadError = enyo.bind(this, "downloadError");
			// and the lock's message: flashGestureLockChange runs on the inner view and calls its own
			// showFlashLockedMessage, the framework's modal Popup. With the method on this wrapper alone
			// the Popup still came, and its scrim took the tap after the one that engaged a movie: the
			// second tap of a first double tap never reached the adapter, so no keyboard came (found
			// 2026-11-16, Fancy Pants in the games round: its keys never arrived).
			inner.showFlashLockedMessage = enyo.bind(this, "showFlashLockedMessage");
			// T-682: the adapter's actionData(dataType, data) (YAP msgActionData), which the daemon uses for the card's
			// own offer to save a login (components/jihadLogins.js, LoginOffer: the wire's whole shape)
			inner.actionData = enyo.bind(this, "actionData");
			// T-708: the framework's eventFired (BasicWebView) hands the menu its own copy of the hit test, which names
			// only the fields it knew of: an email or phone link's three of the daemon's (T-707: linkKind, linkCopy,
			// linkCopyRefused) are put on that copy before it goes on (the menu: BrowserContextMenu.makeItems)
			var fired = inner.eventFired, held = inner.doMousehold, hit = null;
			if (fired && held) {
				inner.eventFired = function(inEvent, inInfo) {
					hit = inInfo;
					try { return fired.apply(this, arguments); } finally { hit = null; }
				};
				inner.doMousehold = function(inEvent, inTapInfo) {
					if (hit && inTapInfo) {
						inTapInfo.linkKind = String(hit.linkKind || "");
						inTapInfo.linkCopy = String(hit.linkCopy || "");
						inTapInfo.linkCopyRefused = String(hit.linkCopyRefused || "");
					} else {
						// a framework that raises the hold by another way: the menu is the web link's (no data here)
						enyo.log("[T-708] hold fields: a hold came without the hit test (the framework's eventFired was not the way)");
					}
					return held.apply(this, arguments);
				};
				inner.doMousehold._dispatcher = true;   // dispatched to as the generated event method is (kernel/Component.js)
			} else {
				enyo.log("[T-708] hold fields: wrapper not installed (framework differs)");
			}
		}
	},
	downloadStart: function(inUrl) {
		this.doDownloadStart(inUrl);
	},
	downloadProgress: function(inUrl, inReceived, inTotal) {
		this.doDownloadProgress(inUrl, inReceived, inTotal);
	},
	downloadFinished: function(inUrl, inMimeType, inPath) {
		this.doDownloadFinished(inUrl, inMimeType, inPath);
	},
	downloadError: function(inUrl, inMessage) {
		this.doDownloadError(inUrl, inMessage);
	},
	actionData: function(inType, inData) {
		if (inType === "jihad-login-offer" && (inData === "save" || inData === "update" || inData === "none")) {
			this.doLoginOffer(inData);
		}
	},
	// (through flashGestureLockChange) the framework's BasicWebView answers an engaged movie with an
	// enyo Popup ("Tap outside or pinch when finished"). Open, the popup stands between the touches and
	// the movie: modal, its scrim took the release of the tap that engaged the movie (since T-289 the
	// first tap engages); non-modal, the drag that followed lost its moves (Enyo read 2 where Mochi and
	// Mojo read 16, finger suite 2026-11-08). The same words as the daemon's own toast: a plain DOM
	// node no touch can land on (pointer-events none), and nothing of enyo's dispatcher in the way.
	showFlashLockedMessage: function() {
		if (enyo.jihadToast) {
			enyo.jihadToast.show("flash", $L("Tap outside or pinch when finished"));
		}
	}
});
