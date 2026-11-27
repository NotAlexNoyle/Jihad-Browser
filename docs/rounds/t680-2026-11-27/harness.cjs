// Host harness for jihadLogins.js's LoginOffer (T-680): the engine's services mocked, the clock by hand.
"use strict";
const fs = require("fs"), vm = require("vm");
const SRC = process.argv[2];
let now = 1e12, timers = [], tseq = 0, logs = [], told = [];
const clock = {
  setTimeout: (fn, ms) => { timers.push({ id: ++tseq, at: now + ms, fn, every: 0 }); return tseq; },
  setInterval: (fn, ms) => { timers.push({ id: ++tseq, at: now + ms, fn, every: ms }); return tseq; },
  clear: id => { timers = timers.filter(t => t.id !== id); },
  advance: ms => {
    const end = now + ms;
    for (;;) {
      const due = timers.filter(t => t.at <= end && t.every < 86400000).sort((a, b) => a.at - b.at)[0];
      if (!due) break;
      now = due.at;
      if (due.every) due.at += due.every; else timers = timers.filter(t => t !== due);
      due.fn();
    }
    now = end;
  }
};
const observers = {};
const store = { logins: [], disabled: new Set(), calls: [] };
function mkLogin(o) { return Object.assign({ formSubmitURL: "", username: "", password: "", usernameField: "", passwordField: "", timesUsed: 1, timeLastUsed: 0, QueryInterface() { return this; } }, o); }
const Services = {
  console: { logStringMessage: s => logs.push(s) },
  prefs: { getBoolPref: n => { if (n in prefs) return prefs[n]; throw new Error("unset"); }, getIntPref: () => 180, getCharPref: () => "", addObserver() {}, clearUserPref() {} },
  io: { newURI: spec => { const u = new URL(spec); return { scheme: u.protocol.replace(":", ""), host: u.hostname, prePath: u.origin, spec: u.href }; } },
  eTLD: { getBaseDomain: uri => { if (/^[\d.]+$/.test(uri.host) || uri.host.indexOf(".") < 0) throw new Error("no base domain"); return uri.host.split(".").slice(-2).join("."); } },
  obs: {
    addObserver: (o, t) => { (observers[t] = observers[t] || []).push(o); },
    notifyObservers: (s, t, d) => { if (t === "jihad-login-offer") told.push(d + "@" + s.id); (observers[t] || []).forEach(o => o.observe(s, t, d)); }
  },
  els: { addSystemEventListener() {}, removeSystemEventListener() {} },
  wm: { getOuterWindowWithId: id => winById[id] || null },
  logins: {
    getLoginSavingEnabled: h => !store.disabled.has(h),
    setLoginSavingEnabled: (h, on) => { store.calls.push("saving " + h + " " + on); if (on) store.disabled.delete(h); else store.disabled.add(h); },
    findLogins: (c, h) => store.logins.filter(l => l.hostname === h),
    addLogin: li => { store.calls.push("add " + li.username); store.logins.push(mkLogin(li)); },
    modifyLogin: (old, bag) => { store.calls.push("modify " + old.username + " " + Object.keys(bag.p).sort().join(",")); for (const k in bag.p) { if (k === "timesUsedIncrement") old.timesUsed += bag.p[k]; else old[k] = bag.p[k]; } }
  }
};
let prefs = {};
const Cc = {
  "@mozilla.org/hash-property-bag;1": { createInstance: () => ({ p: {}, setProperty(k, v) { this.p[k] = v; } }) },
  "@mozilla.org/login-manager/loginInfo;1": { createInstance: () => ({ init(h, a, r, u, p, uf, pf) { Object.assign(this, { hostname: h, formSubmitURL: a, username: u, password: p, usernameField: uf, passwordField: pf }); } }) },
  "@mozilla.org/security/pk11tokendb;1": { getService: () => ({ getInternalKeyToken: () => ({ needsLogin: () => lockedStore, isLoggedIn: () => false }) }) }
};
let lockedStore = false;
const Cu = {
  import: url => /PrivateBrowsingUtils/.test(url) ? { PrivateBrowsingUtils: { isContentWindowPrivate: w => !!w.private } } : /FormHistory/.test(url) ? { FormHistory: { update() {}, search() {} } } : {},
  getWeakReference: o => ({ get: () => o.dead ? null : o })
};
const ctx = vm.createContext({
  Components: { classes: Cc, interfaces: new Proxy({}, { get: (t, k) => k }), utils: Cu, ID: x => x },
  Services, XPCOMUtils: { generateQI: () => function () { return this; }, generateNSGetFactory: () => null },
  setTimeout: clock.setTimeout, clearTimeout: clock.clear, setInterval: clock.setInterval, clearInterval: clock.clear,
  Date: class extends Date { static now() { return now; } }, console
});
vm.runInContext(fs.readFileSync(SRC, "utf8"), ctx, { filename: SRC });
const comp = vm.runInContext("new JihadLogins()", ctx);
const LO = vm.runInContext("LoginOffer", ctx);

// the page's side
let wseq = 100; const winById = {};
function mkWin(top) {
  const w = { id: ++wseq, listeners: {}, private: false, dead: false,
    addEventListener(t, fn) { (this.listeners[t] = this.listeners[t] || []).push(fn); },
    fire(t, ev) { const l = this.listeners[t] || []; this.listeners[t] = []; l.forEach(fn => fn(ev || {})); },
    QueryInterface() { return this; }, getInterface() { return { outerWindowID: this.id }; } };
  w.top = top || w; w.frames = [];
  winById[w.id] = w;
  return w;
}
function mkDoc(win, url, formSpec, nullPrincipal) {
  const u = new URL(url), web = /^https?:$/.test(u.protocol) && !nullPrincipal;
  const doc = { defaultView: win, documentURI: url, forms: [], querySelectorAll: () => [],
    nodePrincipal: { isSystemPrincipal: false, isNullPrincipal: !web, isCodebasePrincipal: web, originNoSuffix: web ? u.origin : "" } };
  if (formSpec) {
    const form = { ownerDocument: doc, action: new URL(formSpec.action || url, url).href, getAttribute: () => null };
    const inp = (type, name, value) => ({ localName: "input", type, name, id: "", value: value || "", disabled: false, form, ownerDocument: doc, getAttribute: () => null, events: 0, isConnected: true, dispatchEvent() { this.events++; return true; } });
    form.user = formSpec.noUser ? null : inp("text", formSpec.user || "user", formSpec.u);
    form.pw = inp("password", formSpec.pw || "pass", formSpec.p);
    form.elements = [form.user, form.pw].filter(Boolean);
    doc.forms.push(form);
  }
  win.document = doc;
  // a new document: the window's listeners are the old document's
  win.listeners = {};
  comp.observe(doc, "document-element-inserted", null);
  return doc;
}
const tap = win => (observers["jihad-formfill-tap"] || []).forEach(o => o.observe({ QueryInterface() { return this; }, data: "probe " + win.top.id + " 5 5" }, "jihad-formfill-tap", null));
const typed = el => (observers["jihad-formfill-typed"] || []).forEach(o => o.observe(el, "jihad-formfill-typed", null));
const submit = doc => comp.notify(doc.forms[0], doc.defaultView, { prePath: new URL(doc.forms[0].action).origin }, {});
const answer = (win, word) => (observers["jihad-login-offer-answer"] || []).forEach(o => o.observe(win, "jihad-login-offer-answer", word));
const destroyed = win => { win.dead = true; (observers["outer-window-destroyed"] || []).forEach(o => o.observe({ QueryInterface() { return this; }, data: win.id }, "outer-window-destroyed", null)); };

let fails = 0, group = "", checks = 0, allLogs = [];
function reset(name) { allLogs = allLogs.concat(logs, told); group = name; told = []; logs = []; store.logins = []; store.disabled = new Set(); store.calls = []; prefs = { "jihad.logins.offer": true }; lockedStore = false; LO.byTop.clear(); LO.acted.clear(); }
function eq(what, got, want) {
  checks++;
  const g = JSON.stringify(got), w = JSON.stringify(want);
  if (g !== w) { fails++; console.log("FAIL [" + group + "] " + what + ": got " + g + ", want " + w); }
}
const A = "http://site.example", LOGIN = A + "/login.html", F = { u: "alice", p: "pw-one" };
function login(win, spec, opts) {   // a login page, a person's tap, the submission
  const d = mkDoc(win, (opts && opts.url) || LOGIN, Object.assign({}, F, spec));
  if (!(opts && opts.noTap)) tap(win);
  submit(d);
  return d;
}

reset("accepted"); { const w = mkWin();
  login(w); eq("nothing told at the submission", told, []);
  mkDoc(w, A + "/home.html"); eq("nothing told before the load", told, []);
  w.fire("load"); eq("told at the load", told, ["save@" + w.id]);
  LO.personSent(w); answer(w, "later"); eq("not now: nothing told, the offer stands", [told.length, LO.byTop.size], [1, 1]);
  mkDoc(w, A + "/more.html"); w.fire("load"); eq("a further page of the site", told.length, 1);
  answer(w, "save"); eq("saved", [store.calls, told[1], LO.byTop.size], [["add alice"], "none@" + w.id, 0]);
  eq("the saved login", [store.logins[0].hostname, store.logins[0].formSubmitURL, store.logins[0].password], [A, A, "pw-one"]);
  answer(w, "save"); eq("an answer with no offer", store.calls.length, 1); }

reset("refused"); { const w = mkWin();
  login(w); mkDoc(w, LOGIN + "?error=1", F); w.fire("load");
  eq("the same form again", [told, LO.byTop.size], [[], 0]); }

reset("another form on the next page"); { const w = mkWin();
  login(w); mkDoc(w, A + "/home.html", { user: "q", pw: "newpass", action: A + "/other" }); w.fire("load");
  eq("offered", told, ["save@" + w.id]); }

reset("no page"); { const w = mkWin();
  login(w); clock.advance(3999); eq("not yet", told, []);
  clock.advance(2); eq("offered at four seconds", told, ["save@" + w.id]);
  mkDoc(w, LOGIN, F); w.fire("load"); eq("taken back when the form shows again", told[1], "none@" + w.id); }

reset("a slow page"); { const w = mkWin();
  login(w); clock.advance(1000); mkDoc(w, A + "/home.html");
  clock.advance(3500); eq("a page begun: as long again", told, []);
  clock.advance(4000); eq("offered as it stands", told, ["save@" + w.id]);
  w.fire("load"); eq("its load changes nothing", [told.length, LO.byTop.size], [1, 1]); }

reset("a slow refused page"); { const w = mkWin();
  login(w); clock.advance(1000); mkDoc(w, LOGIN, F);
  clock.advance(9500); eq("the form again, not loaded yet", [told, LO.byTop.size], [[], 0]); }

reset("the site left"); { const w = mkWin();
  login(w); mkDoc(w, A + "/home.html"); w.fire("load");
  mkDoc(w, "http://www.site.example/x"); eq("another host of the site keeps it", told.length, 1);
  mkDoc(w, "http://other.example/"); eq("another site", [told[1], LO.byTop.size], ["none@" + w.id, 0]); }

reset("left before the page loaded"); { const w = mkWin();
  login(w); mkDoc(w, "about:blank"); eq("dropped, nothing told", [told, LO.byTop.size], [[], 0]);
  clock.advance(6000); eq("and nothing later", told, []); }

reset("back to a page of another site"); { const w = mkWin();
  const other = mkDoc(w, "http://other.example/"); const keep = w.listeners;
  login(w); mkDoc(w, A + "/home.html"); w.fire("load"); eq("told", told.length, 1);
  (keep.pageshow || []).forEach(fn => fn({ persisted: true })); eq("the offer goes", told[1], "none@" + w.id); void other; }

reset("never"); { const w = mkWin(), w2 = mkWin();
  login(w); mkDoc(w, A + "/home.html"); w.fire("load");
  login(w2, { u: "bob" }); mkDoc(w2, A + "/home.html"); w2.fire("load");
  answer(w, "never");
  eq("on the list, both cards told", [store.calls, told.slice(2).sort(), LO.byTop.size], [["saving " + A + " false"], ["none@" + w.id, "none@" + w2.id].sort(), 0]);
  login(w); clock.advance(6000); eq("a later login there offers nothing", told.length, 4); }

reset("update"); { const w = mkWin();
  store.logins.push(mkLogin({ hostname: A, formSubmitURL: A, username: "alice", password: "old" }));
  login(w); mkDoc(w, A + "/home.html"); w.fire("load"); eq("an update", told, ["update@" + w.id]);
  answer(w, "save");
  eq("the saved login changed, none added", [store.logins.length, store.logins[0].password, store.logins[0].timesUsed, store.logins[0].timeLastUsed === now], [1, "pw-one", 2, true]); }

reset("sent as saved"); { const w = mkWin();
  store.logins.push(mkLogin({ hostname: A, formSubmitURL: A, username: "alice", password: "pw-one" }));
  login(w); clock.advance(6000);
  eq("nothing offered, its use noted", [told, store.calls, store.logins[0].timesUsed], [[], ["modify alice timeLastUsed,timesUsedIncrement"], 2]); }

reset("a newer login"); { const w = mkWin();
  login(w); mkDoc(w, A + "/home.html"); w.fire("load");
  login(w, { u: "carol" }); eq("the standing offer goes at the submission", told, ["save@" + w.id, "none@" + w.id]);
  mkDoc(w, A + "/home.html"); w.fire("load"); answer(w, "save");
  eq("the newer one is the one saved", [told[2], store.calls], ["save@" + w.id, ["add carol"]]); }

reset("the card closed"); { const w = mkWin();
  login(w); mkDoc(w, A + "/home.html"); w.fire("load"); destroyed(w);
  eq("gone, no one told", [told.length, LO.byTop.size], [1, 0]);
  const w2 = mkWin(); login(w2); destroyed(w2); clock.advance(6000); eq("a held login goes too", told.length, 1); }

reset("another card"); { const w = mkWin(), w2 = mkWin();
  mkDoc(w2, A + "/home.html"); login(w); mkDoc(w, A + "/home.html"); w.fire("load"); w2.fire("load");
  eq("its own card only", told, ["save@" + w.id]); }

reset("a script's submission"); { const w = mkWin();
  login(w, null, { noTap: true }); clock.advance(6000); eq("no person: nothing", [told, LO.byTop.size], [[], 0]);
  const d = mkDoc(w, LOGIN, F); typed(d.forms[0].pw); submit(d); clock.advance(6000);
  eq("a typed password: offered", told, ["save@" + w.id]);
  LO.byTop.clear(); told = [];
  mkDoc(w, LOGIN, F); tap(w); const d2 = mkDoc(w, LOGIN, F); submit(d2); clock.advance(6000);
  eq("a tap on the page before is not this page's", told, []);
  const d3 = mkDoc(w, LOGIN, F); tap(w); clock.advance(2500); submit(d3); clock.advance(6000);
  eq("a tap long ago is not the submission's", told, []); }

reset("switches"); { const w = mkWin();
  prefs["signon.rememberSignons"] = false; login(w); clock.advance(6000); eq("remember off", told, []);
  prefs = { "jihad.logins.offer": true }; lockedStore = true; login(w); clock.advance(6000); eq("the key store locked", told, []);
  lockedStore = false; w.private = true; login(w); clock.advance(6000); eq("a private context", told, []);
  w.private = false; const d = mkDoc(w, LOGIN, F, true); tap(w); submit(d); clock.advance(6000); eq("no origin of its own", told, []);
  login(w); mkDoc(w, A + "/home.html"); w.fire("load"); lockedStore = true; answer(w, "save");
  eq("Save with the key store locked: kept, nothing stored", [store.calls, LO.byTop.size, told.length], [[], 1, 1]); }

reset("frames"); { const top = mkWin(), fr = mkWin(top);
  mkDoc(top, "http://other.example/"); const d = mkDoc(fr, LOGIN, F); tap(fr); submit(d); clock.advance(6000);
  eq("a frame of another site: nothing", told, []);
  mkDoc(top, A + "/page.html"); const d2 = mkDoc(fr, LOGIN, F); tap(fr); submit(d2);
  mkDoc(fr, A + "/done.html"); fr.fire("load");
  eq("a frame of the page's own site: its top window's card", told, ["save@" + top.id]); }

reset("no username field"); { const w = mkWin();
  store.logins.push(mkLogin({ hostname: A, formSubmitURL: A, username: "alice", password: "old", usernameField: "user" }));
  const d = mkDoc(w, A + "/change.html", { noUser: true, pw: "new2", p: "pw-two" }); tap(w); submit(d);
  mkDoc(w, A + "/changed.html"); w.fire("load"); answer(w, "save");
  eq("the one saved login updated", [told[0], store.logins.length, store.logins[0].password, store.logins[0].username], ["update@" + w.id, 1, "pw-two", "alice"]); }

const said = allLogs.concat(logs, told).join("\n");
eq("no username or password in any log line or word told", /alice|bob|carol|pw-one|pw-two|\bold\b/.test(said), false);
if (process.argv[3]) console.log(said);
reset("the offer off"); { const w = mkWin();
  prefs = {}; login(w); clock.advance(6000); eq("jihad.logins.offer off: nothing held, nothing told", told, []);
  eq("  and the card was asked as before", logs.some(l => /asking about|ask: /.test(l)), true);
}
// T-681 (cavekit-login-autofill.md R2): several saved logins
reset("several logins"); { const w = mkWin(); w.Event = function () {};
  const A = "http://192.168.1.245:8077";
  store.logins = [mkLogin({ hostname: A, username: "old", password: "pw-old", timeLastUsed: 100 }), mkLogin({ hostname: A, username: "new", password: "pw-new", timeLastUsed: 300 }),
                  mkLogin({ hostname: A, username: "mid", password: "pw-mid", timeLastUsed: 200 }), mkLogin({ hostname: A, username: "new", password: "pw-dup", timeLastUsed: 50 })];
  prefs["signon.autofillForms"] = true;
  const d = mkDoc(w, A + "/login.html", {});
  vm.runInContext("fillForm", ctx)(d, d.forms[0]);
  eq("the one used last is filled", [d.forms[0].user.value, d.forms[0].pw.value], ["new", "pw-new"]);
  eq("  with the page's input and change events", [d.forms[0].user.events, d.forms[0].pw.events], [2, 2]);
  const d2 = mkDoc(w, A + "/login.html", { u: "mid" });
  vm.runInContext("fillForm", ctx)(d2, d2.forms[0]);
  eq("a username already typed narrows them to its own", d2.forms[0].pw.value, "pw-mid");
  const Offer = vm.runInContext("Offer", ctx);
  const d3 = mkDoc(w, A + "/login.html", {}); d3.activeElement = d3.forms[0].user;
  const lg = Offer.loginsFor(d3.forms[0].user, true);
  eq("the username field lists the usernames, the last used first, none twice", lg && lg.logins.map(l => l.username), ["new", "mid", "old"]);
  d3.activeElement = d3.forms[0].pw;
  eq("its password field lists none (the form has a username field)", Offer.loginsFor(d3.forms[0].pw, true), null);
  const d4 = mkDoc(w, A + "/login.html", { noUser: true }); d4.activeElement = d4.forms[0].pw;
  eq("a password-only form's password field lists them on a tap", (Offer.loginsFor(d4.forms[0].pw, true) || {}).kind, "pw");
  eq("  and not while typing", Offer.loginsFor(d4.forms[0].pw, false), null);
  prefs["signon.autofillForms"] = false;
  const d5 = mkDoc(w, A + "/login.html", {}); d5.activeElement = d5.forms[0].user;
  vm.runInContext("fillForm", ctx)(d5, d5.forms[0]);
  eq("Fill in logins off: nothing filled", d5.forms[0].pw.value, "");
  eq("  and the list offered all the same", (Offer.loginsFor(d5.forms[0].user, true) || { logins: [] }).logins.length, 3);
  w.private = true;
  eq("a private context lists none", Offer.loginsFor(d5.forms[0].user, true), null);
  eq("no username or password in the log", logs.concat(allLogs).some(l => /pw-(old|new|mid|dup)|"(old|new|mid)"/.test(String(l))), false);
}
// T-685 (cavekit-login-autofill.md R3): a login a script sends, no form submitted
const A3 = "http://192.168.1.245:8077";
function scripted(name, then) {
  reset(name); const w = mkWin();
  const d = mkDoc(w, A3 + "/spa.html", {});
  const fm = d.forms[0]; fm.user.value = "bob"; fm.pw.value = "s3cret-r3";
  typed(fm.pw);
  return then(w, d, fm);
}
scripted("R3: a new page of the site", (w, d, fm) => {
  tap(w); clock.advance(1200);
  const d2 = mkDoc(w, A3 + "/home.html", null); w.fire("load");
  eq("offered when the page that follows has loaded", told, ["save@" + w.id]);
  answer(w, "save");
  eq("  Save stores it, username and all", store.logins.map(l => [l.username, l.password, l.formSubmitURL]), [["bob", "s3cret-r3", A3]]);
});
scripted("R3: the password field there again", (w, d, fm) => {
  tap(w); clock.advance(1200);
  const d2 = mkDoc(w, A3 + "/spa.html?again", null); d2.querySelectorAll = sel => /password/.test(sel) ? [{ name: "pass", id: "", type: "password" }] : [];
  w.fire("load");
  eq("a refused login: nothing offered", told, []);
});
scripted("R3: the address changed, no new page", (w, d, fm) => {
  tap(w); clock.advance(1000);
  d.documentURI = A3 + "/spa.html#signed-in"; fm.pw.isConnected = false;
  clock.advance(5000);
  eq("offered at the watch's end", told, ["save@" + w.id]);
});
scripted("R3: nothing moved", (w, d, fm) => {
  tap(w); clock.advance(6000);
  eq("the field still there at five seconds: nothing", told, []);
});
scripted("R3: no press on the page", (w, d, fm) => {
  const d2 = mkDoc(w, A3 + "/home.html", null); w.fire("load"); clock.advance(6000);
  eq("a page left with nothing pressed: nothing", told, []);
});
scripted("R3: a form submitted too", (w, d, fm) => {
  tap(w); submit(d); clock.advance(500);
  const d2 = mkDoc(w, A3 + "/home.html", null); w.fire("load"); clock.advance(6000);
  eq("offered once, as R1's", told, ["save@" + w.id]);
});
scripted("R3: the field emptied first", (w, d, fm) => {
  fm.pw.value = ""; tap(w); const d2 = mkDoc(w, A3 + "/home.html", null); w.fire("load");
  eq("a password typed and deleted: nothing", told, []);
});
scripted("R3: another site", (w, d, fm) => {
  tap(w); const d2 = mkDoc(w, "http://example.org/", null); w.fire("load"); clock.advance(6000);
  eq("the card went to another site: nothing", told, []);
});
reset("R3: the offer off"); { const w = mkWin(); const d = mkDoc(w, A3 + "/spa.html", {}); d.forms[0].pw.value = "x"; typed(d.forms[0].pw);
  prefs = {}; tap(w); const d2 = mkDoc(w, A3 + "/home.html", null); w.fire("load"); clock.advance(6000);
  eq("jihad.logins.offer off: no watch", told, []);
}
eq("no R3 username or password in any log line", allLogs.concat(logs).some(l => /bob|s3cret-r3/.test(String(l))), false);
console.log(checks + " checks, " + allLogs.concat(logs).filter(l => /^logins:/.test(l)).length + " log lines");
console.log(fails ? fails + " FAILED" : "all passed");
// nothing typed in any log line of the whole run (the last group's logs; each group's are checked below by rerun)
process.exitCode = fails ? 1 : 0;
