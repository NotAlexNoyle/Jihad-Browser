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
	name: "BrowserContextMenu",
	kind: "PopupSelect",
	published: {
		view: ""
	},
	events: {
		onItemClick: ""
	},
	tapInfo: {link: true, image: true},
	linkItems: [
		{caption: $L("Open In New Card"), value:"newCardClick"},
		{caption: $L("Share Link"), value:"shareLinkClick"},
		{caption: $L("Copy URL"), value:"copyLinkClick"}
	],
	imageItems: [
		// T-690 (cavekit-image-menu.md R1, R3): the address of the source shown, asked of the daemon (getImageInfoAtPoint)
		// T-688: the picture itself onto the engine's clipboard (a rich editor's Paste takes it), its address as text
		{caption: $L("Copy Image"), value: "copyImageClick"},
		{caption: $L("Copy Image Address"), value: "copyImageAddressClick"},
		{caption: $L("Copy To Photos"), value: "copyToPhotosClick"},
		{caption: $L("Share Image"), value: "shareImageClick"},
		{caption: $L("Set Wallpaper"), value: "setWallpaperClick"}
	],
	// T-708 (cavekit-email-phone-links.md R1): an email or phone link's own two entries, by the daemon's linkKind (T-707),
	// in place of the web link's
	contactItems: {
		email: [
			{caption: $L("Send Email"), value: "contactOpenClick"},
			{caption: $L("Copy Email Address"), value: "contactCopyClick"}
		],
		tel: [
			{caption: $L("Call"), value: "contactOpenClick"},
			{caption: $L("Copy Phone Number"), value: "contactCopyClick"}
		],
		sms: [
			{caption: $L("Send Message"), value: "contactOpenClick"},
			{caption: $L("Copy Phone Number"), value: "contactCopyClick"}
		]
	},
	//* Every long press's menu (a link's, an image's, an email or phone link's, the page's own) is Enyo's own popup in
	//* Enyo's own look: a worn Persona colours the bar and not this menu (cavekit-image-menu.md R1,
	//* cavekit-email-phone-links.md R1). The Persona's popup rules (BrowserApp.applyThemeColors) pass this class by.
	create: function() {
		this.inherited(arguments);
		this.addClass("jihad-hold-menu");
	},
	openAtTap: function(inEvent, inTapInfo) {
		this.tapPosition = {left: inEvent.pageX, top: inEvent.pageY};
		this.tapInfo = inTapInfo;
		if (!this.view) {
			return;
		}
		var items = this.makeItems();
		if (items) {
			this.setItems(items);
			this.openNear(this.tapPosition);
		}
	},
	//* The long-press menu on anything that is not a link or an image: what a desktop browser
	//* offers on a right-click. `inState` is what the engine found under the finger —
	//* {editable, selected} — plus what this card knows: {canGoBack, canGoForward}.
	//* The values are method names on the Browser kind, as for links and images.
	openForPage: function(inPosition, inState) {
		var s = inState || {}, items = [];
		if (s.editable) {
			// A field that takes no edits (read-only, disabled) is for copying only.
			if (!s.readOnly) {
				items.push({caption: $L("Paste"), value: "pagePasteClick"});
			}
			if (s.selected) {
				items.push({caption: $L("Copy"), value: "pageCopyClick"});
				if (!s.readOnly) {
					items.push({caption: $L("Cut"), value: "pageCutClick"});
				}
			}
			items.push({caption: $L("Select All"), value: "pageSelectAllClick"});
		} else {
			if (s.selected) {
				items.push({caption: $L("Copy"), value: "pageCopyClick"});
			}
			items.push({caption: $L("Select All"), value: "pageSelectAllClick"});
			if (s.canGoBack) {
				items.push({caption: $L("Back"), value: "goBack"});
			}
			if (s.canGoForward) {
				items.push({caption: $L("Forward"), value: "goForward"});
			}
			items.push({caption: $L("Reload"), value: "reloadClick"});
			items.push({caption: $L("Add Bookmark"), value: "pageBookmarkClick"});
			items.push({caption: $L("Find on Page"), value: "showFind"});
		}
		this.tapPosition = inPosition;
		this.tapInfo = {};
		this.setItems(items);
		this.openNear(this.tapPosition);
	},
	makeItems: function() {
		var items;
		var kind = String(this.tapInfo.linkKind || "");
		if (this.tapInfo.isLink && kind && Object.prototype.hasOwnProperty.call(this.contactItems, kind)) {
			items = [].concat(this.contactItems[kind]);
		} else if (this.tapInfo.isLink) {
			var uri = enyo.uri.parseUri(this.tapInfo.linkUrl);
			if (uri.scheme && enyo.uri.isValidScheme(uri)) {
				items = [].concat(this.linkItems);
			}
		}
		if (this.tapInfo.isImage) {
			items = (items || []).concat(this.imageItems);
		}
		return items;
	},
	menuItemClick: function(inSender) {
		this.doItemClick(inSender.getValue(), this.tapInfo, this.tapPosition);
		this.close();
	}
});
