// Copyright 2026 NotAlexNoyle.
// Licensed under the Apache License, Version 2.0; see ../../../LICENSE.
//
// JihadUrl — address-bar input handling for the Mojo front-end.
//
// Turns what the user typed into either a navigation or a search, mirroring the
// Enyo-1.0 shell's URLSearch.go()/looksLikeHost() (../../../app/source/URLSearch.js)
// and the Mochi shell's normalizeUrl() (../../../app-mochi/source/JihadBrowser.js) so
// all three variants resolve the same input the same way. Pure string handling — it
// touches neither the adapter nor any Luna service.
var JihadUrl = {

	//* Schemes the address bar loads as typed. javascript:/vbscript: are excluded on
	//* purpose: typing one is treated as a search, never as an in-page eval.
	isNavigableScheme: function (scheme) {
		switch (scheme) {
		case "http": case "https": case "ftp": case "file":
		case "about": case "mailto": case "tel": case "sms": case "data":
		case "view-source": case "ws": case "wss": case "rtsp":
			return true;
		default:
			return false;
		}
	},

	//* T-711, T-713 (cavekit-email-phone-links.md R4, R6): a mailto:, tel: or sms: address as the system's handoff
	//* takes it, its scheme in small letters and its spaces escaped (the system's list matches "^mailto:" as written);
	//* "" for any other text. Such an address opens its app (MainAssistant.openUrl), never a page.
	personalLink: function (text) {
		var v = this.trim(text);
		var m = /^(mailto|tel|sms):/i.exec(v);
		return m ? m[1].toLowerCase() + ":" + v.slice(m[0].length).replace(/ /g, "%20") : "";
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

	//* Heuristic from URLSearch.looksLikeHost: does the raw input denote a host
	//* (=> navigate) rather than search terms?
	looksLikeHost: function (text) {
		var v = this.trim(text);
		if (!v || /\s/.test(v)) {
			return false;
		}
		if (/^localhost(:\d+)?([\/?#].*)?$/i.test(v)) {
			return true;
		}
		if (/^\d{1,3}(\.\d{1,3}){3}(:\d+)?([\/?#].*)?$/.test(v)) {
			return true;
		}
		// host.tld[:port][/path...] — the final label is a 2+ letter TLD.
		return /^[a-z0-9]([a-z0-9\-]*[a-z0-9])?(\.[a-z0-9]([a-z0-9\-]*[a-z0-9])?)*\.[a-z]{2,}(:\d+)?([\/?#].*)?$/i.test(v);
	},

	//* Search with the engine chosen on the settings page (JihadChromePrefs caches the choice;
	//* this file loads before it, hence the lookup at call time). DuckDuckGo when there is no
	//* choice yet, matching the other two variants' default.
	searchUrl: function (text) {
		var v = this.trim(text);
		if (typeof JihadChromePrefs !== "undefined" && JihadChromePrefs.searchUrl) {
			return JihadChromePrefs.searchUrl(v);
		}
		return "https://lite.duckduckgo.com/lite/?q=" + encodeURIComponent(v);
	},

	//* Address-bar entry -> the URL to open, or "" when there is nothing to do.
	normalize: function (text) {
		var v = this.trim(text);
		if (!v) {
			return "";
		}
		var m = v.match(/^([a-z][a-z0-9+.\-]*):/i);
		if (m && this.isNavigableScheme(m[1].toLowerCase())) {
			return v;
		}
		// Note the order: an UNRECOGNISED scheme falls through to the host test rather
		// than going straight to search, exactly as URLSearch.go() does — otherwise
		// "localhost:8080" and "ftp.example.com:21" parse as scheme "localhost" /
		// "ftp.example.com" and get searched for instead of opened.
		if (this.looksLikeHost(v)) {
			// A schemeless host is a navigation, not a search; default it to http://
			// and let the site redirect to https.
			return "http://" + v;
		}
		return this.searchUrl(v);
	},

	trim: function (text) {
		return (text === undefined || text === null ? "" : String(text))
			.replace(/^\s+|\s+$/g, "");
	}
};
