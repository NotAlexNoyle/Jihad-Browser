// Host check: the sliced compile and the sliced index build against the code of before, on the bundled lists.
const fs = require("fs"), vm = require("vm");
const [oldPath, newPath, l1, l2] = process.argv.slice(2);
function load(path) {
  let src = fs.readFileSync(path, "utf8").replace(/^Cu\.import\(.*$/mg, "").replace(/^const \{[^}]*\} = Components;$/mg, "");
  src += "\n;this.__x = {compile, HostSet, KeyedBlob, kvText, mapToObj, buildIndexSliced: (typeof buildIndexSliced !== 'undefined' ? buildIndexSliced : null), drive: (typeof drive !== 'undefined' ? drive : null), joinedSliced: (typeof joinedSliced !== 'undefined' ? joinedSliced : null), kvTextSliced: (typeof kvTextSliced !== 'undefined' ? kvTextSliced : null), pairsOf: (typeof pairsOf !== 'undefined' ? pairsOf : null)};";
  let stub = new Proxy(function () {}, {get: (t, k) => k === Symbol.toPrimitive ? () => "" : stub, apply: () => stub, construct: () => stub});
  let ctx = {setTimeout, setInterval: () => 0, clearTimeout, Date, Math, JSON, Map, Set, Array, Object, RegExp, String, Uint32Array, Int32Array, Uint8Array, ArrayBuffer, console,
             Components: stub, Cc: stub, Ci: stub, Cu: stub, Cr: stub, Services: stub, XPCOMUtils: stub, FileUtils: stub, NetUtil: stub};
  ctx.this = ctx; vm.createContext(ctx);
  vm.runInContext(src, ctx, {filename: path});
  return ctx.__x;
}
const texts = [fs.readFileSync(l1, "utf8"), fs.readFileSync(l2, "utf8")];
function norm(r, x) {
  let c = Object.assign({}, r.counts); delete c.ms; delete c.slices; delete c.longestSliceMs; delete c.finishMs;
  return JSON.stringify({hosts: Array.from(r.hosts), tp: Array.from(r.tp), exc: Array.from(r.excHosts), typed: x.mapToObj(r.typed), paths: x.mapToObj(r.paths),
                         excRules: x.mapToObj(r.excRules), css: r.css, site: r.site, excSel: r.excSel, gh: r.gh, counts: c});
}
const A = load(oldPath), B = load(newPath);
A.compile(texts.slice(), (ra) => B.compile(texts.slice(), (rb) => {
  let a = norm(ra, A), b = norm(rb, B);
  console.log("compile: old", a.length, "bytes, new", b.length, "bytes,", a === b ? "IDENTICAL" : "DIFFERENT",
              "| new: slices", rb.counts.slices, "longest", rb.counts.longestSliceMs, "ms, finish", rb.counts.finishMs, "ms, hosts", rb.hosts.size, "rules", rb.counts.rules);
  let blobs = [["hosts", Array.from(rb.hosts).join("\n"), false], ["tp", Array.from(rb.tp).join("\n"), false], ["exc", Array.from(rb.excHosts).join("\n"), false],
               ["paths.kv", B.kvText(B.mapToObj(rb.paths)), true], ["excrules.kv", B.kvText(B.mapToObj(rb.excRules)), true], ["site.kv", B.kvText(rb.site), true],
               ["empty", "", false], ["one", "a.example", false], ["trailing newline", "a.example\nb.example\n", false], ["kv with a line without a tab", "a\t[1]\nnotab\nb\t[2]", true]];
  B.drive(B.joinedSliced(rb.hosts), (t) => console.log("hosts joined in slices:", t === Array.from(rb.hosts).join("\n") ? "IDENTICAL" : "DIFFERENT"));
  B.drive(B.joinedSliced(new Set()), (t) => console.log("an empty set joined:", t === "" ? "IDENTICAL" : "DIFFERENT"));
  B.drive(B.kvTextSliced(rb.paths), (t) => console.log("paths.kv in slices:", t === A.kvText(A.mapToObj(rb.paths)) ? "IDENTICAL" : "DIFFERENT"));
  B.drive(B.kvTextSliced(rb.excRules), (t) => console.log("excrules.kv in slices:", t === A.kvText(A.mapToObj(rb.excRules)) ? "IDENTICAL" : "DIFFERENT"));
  B.drive(B.kvTextSliced(B.pairsOf(rb.site)), (t) => console.log("site.kv in slices:", t === A.kvText(rb.site) ? "IDENTICAL" : "DIFFERENT"));
  let i = 0;
  (function next() {
    if (i >= blobs.length) return;
    let [name, blob, keyed] = blobs[i++];
    let ref = keyed ? new A.KeyedBlob(blob) : new A.HostSet(blob);
    B.buildIndexSliced(blob, keyed, (idx) => {
      let same = idx && idx.mask === ref.mask && idx.size === ref.size && Buffer.from(idx.hashes.buffer).equals(Buffer.from(ref.hashes.buffer)) && Buffer.from(idx.offsets.buffer).equals(Buffer.from(ref.offsets.buffer));
      console.log("index", name + ":", ref.size, "entries,", ref.mask + 1, "slots,", same ? "IDENTICAL" : "DIFFERENT");
      next();
    });
  })();
}));
