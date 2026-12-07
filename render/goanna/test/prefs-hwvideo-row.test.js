// Copyright 2026 NotAlexNoyle.
// Licensed under the Apache License, Version 2.0; see ../../../LICENSE.
//
// The settings page's "Hardware video decoding" row (T-696, cavekit-youtube-acceleration.md R1: "A setting turns
// hardware decoding off, and it is on by default only when the criteria above are met"), checked on this PC:
// `node render/goanna/test/prefs-hwvideo-row.test.js`. The page's table is read from
// packaging/prefsui/content/preferences.js as it is (as tools/device/finger/prefs-finger-walk.sh reads it), not
// copied. What the row does to a video on the device is the finger script settings-hwvideo-row.
"use strict";
const fs = require("fs");
const path = require("path");

const ROOT = path.join(__dirname, "../../..");
const read = function (p) { return fs.readFileSync(path.join(ROOT, p), "utf8"); };
const PREF = "media.jihad-omx.enabled";

// the page's PANES table, the names it uses (identityText, blockerUpdate…) answered by a stub
const src = read("packaging/prefsui/content/preferences.js");
let i = src.indexOf("[", src.indexOf("const PANES = [")), d = 0, j = i;
for (; j < src.length; j++) { if (src[j] === "[") d++; else if (src[j] === "]" && --d === 0) break; }
const code = "(" + src.slice(i, j + 1) + ")";
const scope = new Proxy({}, {has: function (t, k) { return !(k in globalThis) && k !== "code"; }, get: function () { return function () {}; }});
// eslint-disable-next-line no-new-func
const PANES = new Function("scope", "code", "with (scope) { return eval(code); }")(scope, code);

let failed = 0, n = 0;
function check(what, ok, why) {
	n++;
	if (ok) { console.log("ok   " + what); } else { failed++; console.log("FAIL " + what + (why ? "\n  " + why : "")); }
}

const found = [];
for (const p of PANES) {
	if (!p.groups) continue;
	for (const g of p.groups) for (const r of g.rows) if (r.pref === PREF) found.push({pane: p.id, group: g.title, row: r});
}
check("one row of the page names " + PREF, found.length === 1, found.length + " rows name it");
const f = found[0] || {pane: "", group: "", row: {}};
check("it stands in General, Browsing (Pale Moon's place for hardware acceleration)",
	f.pane === "general" && f.group === "Browsing", "found in " + f.pane + ", " + f.group);
check("it is a checkbox, not inverted", f.row.type === "bool" && !f.row.invert, "type " + f.row.type + ", invert " + f.row.invert);
check("its words: Hardware video decoding", f.row.label === "Hardware video decoding", "label: " + f.row.label);
check("its hint says what it does and when it applies",
	/^Plays H\.264 video on the TouchPad's own decoder: smoother, less battery\./.test(f.row.help || "") &&
	/Applies to videos opened after the change\.$/.test(f.row.help || ""), "help: " + f.row.help);

// the row's pref has an entry, or the page shows the row as not available (prefExists); its value is the default
const plat = read("packaging/prefs/jihad-platform-prefs.js");
const lines = plat.split("\n").filter(function (l) { return l.indexOf('pref("' + PREF + '"') === 0; });
check("the platform prefs give it one default", lines.length === 1, lines.length + " lines");
check("the default stays off (R1's criteria are not all met)", lines.length === 1 && /,\s*false\);\s*$/.test(lines[0]), lines[0]);

// the engine's own default, so the entry changes nothing, and where it is read (the decoder list a video's reader
// makes when it loads: hence "applies to videos opened after the change", no restart)
const patch = read("build/desktop/patches/0145-media-a-decoder-module-for-the-HP-TouchPad-s-hardwar.patch");
check("the engine's own default is off too (MediaPrefs.h)",
	/DECL_MEDIA_PREF\("media\.jihad-omx\.enabled",\s*PDMJihadOmxEnabled,\s*bool,\s*false\)/.test(patch));
const at = patch.indexOf("PDMFactory::CreatePDMs()");
check("the engine reads it where a video's decoder list is made (PDMFactory::CreatePDMs)",
	at >= 0 && patch.indexOf("if (MediaPrefs::PDMJihadOmxEnabled())", at) > at);

console.log(failed ? failed + " of " + n + " failed" : "all " + n + " passed");
process.exit(failed ? 1 : 0);
