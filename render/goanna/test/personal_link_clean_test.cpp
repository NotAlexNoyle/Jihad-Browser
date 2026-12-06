/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/. */
//
// personal_link_clean_test.cpp: the address a mailto:, sms: or tel: link's app is handed (JihadLinkParts.h
// CleanPersonalLink, T-712, cavekit-email-phone-links.md R5) against the shared cases (personal-link-clean.json, which
// each shell's cleanPersonalLink passes too: personal_link_clean_test.cjs). For each case: the output, refused or not
// one of these; the output inside the bound, the same when cleaned again (the shells clean the daemon's again); read by
// ReadLinkParts as the link was (its body a beginning of the link's) and as the case's parts; and the hold's answer
// giving it as linkUrl under 4096 bytes, or the link cut at 4096 as before when it cannot be. The host alone:
//
//   g++ -std=gnu++17 -fno-exceptions -fno-rtti -Wall -Wextra -O1 -I render/goanna
//       render/goanna/test/personal_link_clean_test.cpp -o "$SCRATCH/personal_link_clean_test" &&
//   "$SCRATCH/personal_link_clean_test" render/goanna/test/personal-link-clean.json
//
// (from Jihad-Browser/). Exits 0 when every check passes.
#include "JihadHoldAnswer.h"
#include "JihadLinkParts.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <strings.h>
#include <utility>
#include <vector>

using jihad::LinkParts;

// Every allocation counted (review F1: what reading a multi-MB link costs): the bytes live, and the most at once.
static size_t g_live = 0, g_peak = 0;
void* operator new(size_t n) {
  size_t* p = (size_t*)malloc(n + 16);
  if (!p) abort();
  p[0] = n;
  g_live += n;
  if (g_live > g_peak) g_peak = g_live;
  return (char*)p + 16;
}
void* operator new[](size_t n) { return operator new(n); }
void operator delete(void* q) noexcept {
  if (!q) return;
  size_t* p = (size_t*)((char*)q - 16);
  g_live -= p[0];
  free(p);
}
void operator delete[](void* q) noexcept { operator delete(q); }
void operator delete(void* q, size_t) noexcept { operator delete(q); }
void operator delete[](void* q, size_t) noexcept { operator delete(q); }
using jihad::PersonalLinkClean;

static int g_fail = 0, g_pass = 0;

static void Check(bool cond, const std::string& what) {
  if (cond) { ++g_pass; return; }
  if (++g_fail <= 40) fprintf(stderr, "FAIL %s\n", what.c_str());
}

// A JSON value, enough for the cases' file and the hold's answer.
struct J {
  enum T { kNull, kBool, kNum, kStr, kArr, kObj } t = kNull;
  bool b = false;
  double n = 0;
  std::string s;
  std::vector<J> a;
  std::vector<std::pair<std::string, J>> o;
  const J* Get(const char* k) const {
    for (const auto& kv : o) if (kv.first == k) return &kv.second;
    return nullptr;
  }
};

static void Utf8(unsigned cp, std::string* out) {
  if (cp < 0x80) out->push_back((char)cp);
  else if (cp < 0x800) { out->push_back((char)(0xC0 | cp >> 6)); out->push_back((char)(0x80 | (cp & 0x3F))); }
  else if (cp < 0x10000) {
    out->push_back((char)(0xE0 | cp >> 12)); out->push_back((char)(0x80 | ((cp >> 6) & 0x3F)));
    out->push_back((char)(0x80 | (cp & 0x3F)));
  } else {
    out->push_back((char)(0xF0 | cp >> 18)); out->push_back((char)(0x80 | ((cp >> 12) & 0x3F)));
    out->push_back((char)(0x80 | ((cp >> 6) & 0x3F))); out->push_back((char)(0x80 | (cp & 0x3F)));
  }
}

static void Blank(const char*& p, const char* e) { while (p < e && (*p == ' ' || *p == '\n' || *p == '\r' || *p == '\t')) ++p; }

static bool Hex4(const char* p, const char* e, unsigned* v) {
  if (e - p < 4) return false;
  *v = 0;
  for (int i = 0; i < 4; ++i) {
    const int h = jihad::linkparts_detail::Hex((unsigned char)p[i]);
    if (h < 0) return false;
    *v = *v * 16 + (unsigned)h;
  }
  return true;
}

static bool Parse(const char*& p, const char* e, J* out);

static bool ParseString(const char*& p, const char* e, std::string* out) {
  if (p >= e || *p != '"') return false;
  ++p;
  while (p < e && *p != '"') {
    if (*p != '\\') { out->push_back(*p++); continue; }
    if (++p >= e) return false;
    const char c = *p++;
    switch (c) {
      case '"': case '\\': case '/': out->push_back(c); break;
      case 'b': out->push_back('\b'); break;
      case 'f': out->push_back('\f'); break;
      case 'n': out->push_back('\n'); break;
      case 'r': out->push_back('\r'); break;
      case 't': out->push_back('\t'); break;
      case 'u': {
        unsigned v, w;
        if (!Hex4(p, e, &v)) return false;
        p += 4;
        if (v >= 0xD800 && v <= 0xDBFF && e - p >= 6 && p[0] == '\\' && p[1] == 'u' && Hex4(p + 2, e, &w) &&
            w >= 0xDC00 && w <= 0xDFFF) {
          v = 0x10000 + ((v - 0xD800) << 10) + (w - 0xDC00);
          p += 6;
        }
        Utf8(v, out);
        break;
      }
      default: return false;
    }
  }
  if (p >= e) return false;
  ++p;
  return true;
}

static bool Parse(const char*& p, const char* e, J* out) {
  Blank(p, e);
  if (p >= e) return false;
  if (*p == '"') { out->t = J::kStr; return ParseString(p, e, &out->s); }
  if (*p == '[' || *p == '{') {
    const bool obj = *p == '{';
    out->t = obj ? J::kObj : J::kArr;
    ++p;
    Blank(p, e);
    if (p < e && *p == (obj ? '}' : ']')) { ++p; return true; }
    for (;;) {
      std::string key;
      if (obj) {
        Blank(p, e);
        if (!ParseString(p, e, &key)) return false;
        Blank(p, e);
        if (p >= e || *p++ != ':') return false;
      }
      J v;
      if (!Parse(p, e, &v)) return false;
      if (obj) out->o.emplace_back(key, v);
      else out->a.push_back(v);
      Blank(p, e);
      if (p < e && *p == ',') { ++p; continue; }
      if (p < e && *p == (obj ? '}' : ']')) { ++p; return true; }
      return false;
    }
  }
  if (!strncmp(p, "true", 4)) { out->t = J::kBool; out->b = true; p += 4; return true; }
  if (!strncmp(p, "false", 5)) { out->t = J::kBool; p += 5; return true; }
  if (!strncmp(p, "null", 4)) { p += 4; return true; }
  char* end = nullptr;
  out->n = strtod(p, &end);
  if (end == p) return false;
  out->t = J::kNum;
  p = end;
  return true;
}

// A case's text: a string, or a list of pieces (a string, or [string, count]).
static std::string Text(const J* j) {
  if (!j) return std::string();
  if (j->t == J::kStr) return j->s;
  std::string out;
  for (const J& piece : j->a) {
    if (piece.t == J::kStr) out += piece.s;
    else for (int i = 0; i < (int)piece.a[1].n; ++i) out += piece.a[0].s;
  }
  return out;
}

static std::vector<std::string> List(const J* j) {
  std::vector<std::string> out;
  if (j) for (const J& v : j->a) out.push_back(Text(&v));
  return out;
}

// Each lead byte followed by its continuation bytes (the shape only: enough to tell a cut character).
static bool ValidUtf8(const std::string& s) {
  for (size_t i = 0; i < s.size();) {
    const unsigned char c = (unsigned char)s[i];
    size_t need;
    if (c < 0x80) need = 0;
    else if (c >= 0xC2 && c <= 0xDF) need = 1;
    else if (c >= 0xE0 && c <= 0xEF) need = 2;
    else if (c >= 0xF0 && c <= 0xF4) need = 3;
    else return false;
    for (size_t k = 1; k <= need; ++k) if (i + k >= s.size() || ((unsigned char)s[i + k] & 0xC0) != 0x80) return false;
    i += need + 1;
  }
  return true;
}

static std::string Join(const std::vector<std::string>& v) {
  std::string s;
  for (size_t i = 0; i < v.size(); ++i) { if (i) s += "|"; s += v[i]; }
  return s;
}

// A body as the Email app's markup should get it: & < > " ' as entities, a line break a <br>, a tab and a space that
// follows a space or starts a line &nbsp; (written here apart from the rule).
static std::string Markup(const std::string& t) {
  std::string out;
  bool lineStart = true, afterSpace = false;
  for (char c : t) {
    if (c == '\t' || (c == ' ' && (lineStart || afterSpace))) out += "&nbsp;";
    else switch (c) {
      case '&': out += "&amp;"; break;
      case '<': out += "&lt;"; break;
      case '>': out += "&gt;"; break;
      case '"': out += "&quot;"; break;
      case '\'': out += "&#39;"; break;
      case '\n': out += "<br>"; break;
      default: out += c;
    }
    lineStart = c == '\n';
    afterSpace = c == ' ';
  }
  return out;
}

// Markup that is text alone: no '<' but a <br>'s, no '&' but an entity's, no line break.
static bool MarkupSafe(const std::string& h) {
  static const char* const kOk[] = {"<br>", "&amp;", "&lt;", "&gt;", "&quot;", "&#39;", "&nbsp;"};
  for (size_t i = 0; i < h.size(); ++i) {
    if (h[i] == '\n' || h[i] == '\r' || h[i] == '>') { if (h[i] != '>' || i < 3 || h.compare(i - 3, 4, "<br>")) return false; }
    if (h[i] != '<' && h[i] != '&') continue;
    bool ok = false;
    for (const char* k : kOk) if (!h.compare(i, strlen(k), k)) ok = true;
    if (!ok) return false;
  }
  return true;
}

static bool NoControl(const std::string& s) {
  for (unsigned char c : s) if (c < 0x20 || c == 0x7F) return false;
  return true;
}

// An address without its body field (always the last).
static std::string Head(const std::string& u) {
  const size_t q = u.find('?');
  if (q == std::string::npos) return u;
  size_t b = u.find("?body=", q);
  if (b == std::string::npos) b = u.find("&body=", q);
  return b == std::string::npos ? u : u.substr(0, b);
}

static PersonalLinkClean Clean(const std::string& u, size_t bound, std::string* out) {
  return jihad::CleanPersonalLink(u.data(), u.size(), bound, out);
}

static void OneCase(const J& c, int* hold) {
  const std::string name = Text(c.Get("name")), in = Text(c.Get("input"));
  const size_t bound = (size_t)c.Get("bound")->n;
  std::string out;
  const PersonalLinkClean r = Clean(in, bound, &out);
  if (c.Get("other")) { Check(r == PersonalLinkClean::kOther && out.empty(), name + ": not one of these"); return; }
  if (c.Get("refused")) { Check(r == PersonalLinkClean::kRefused && out.empty(), name + ": refused"); }
  else {
    const std::string want = Text(c.Get("expected"));
    Check(r == PersonalLinkClean::kClean && out == want,
          name + ": the address\n  got:  [" + out.substr(0, 300) + "] " + std::to_string(out.size()) + " bytes\n  want: [" +
          want.substr(0, 300) + "] " + std::to_string(want.size()) + " bytes");
  }
  if (r == PersonalLinkClean::kClean) {
    std::string again, shell;
    Check(out.size() <= bound && (!ValidUtf8(in) || ValidUtf8(out)), name + ": inside the bound, UTF-8");
    // cleaned again (as nothing does: the shells open the daemon's as given) it is never refused, its recipients and
    // subject the same; only a mailto:'s body would change (its markup escaped twice), so it is cleaned once
    Check(Clean(out, bound, &again) == PersonalLinkClean::kClean && Head(again) == Head(out) &&
          (Head(out) != out && out.compare(0, 7, "mailto:") == 0 ? true : again == out),
          name + ": cleaned again, not refused, the same but a mailto:'s body");
    Check(Clean(out, 8192, &shell) == PersonalLinkClean::kClean && Head(shell) == Head(out), name + ": not refused by a shell (8192)");
    // read as the link was: every part the same (a mailto:'s recipients as the handoff reads them, those left out
    // gone), the body a beginning of the link's (a mailto:'s as its markup)
    LinkParts a, b;
    const size_t all = (size_t)-1;
    jihad::HandoffText t;
    const bool mailto = in.size() >= 7 && !strncasecmp(in.c_str(), "mailto:", 7);
    jihad::ReadLinkParts(in.data(), in.size(), &a, mailto ? bound : all, mailto ? &t : nullptr);
    if (mailto) {
      a.subject = jihad::linkparts_detail::Subject(t.subject, t.subjectN);
      a.body = jihad::linkparts_detail::Body(t.body, t.bodyN);
    }
    jihad::ReadLinkParts(out.data(), out.size(), &b, all);
    const std::string body = mailto ? Markup(a.body) : a.body;
    Check(a.kind == b.kind && a.to == b.to && a.cc == b.cc && a.bcc == b.bcc && a.numbers == b.numbers &&
          a.subject == b.subject && (mailto ? b.leftOut == 0 : a.leftOut == b.leftOut) &&
          body.compare(0, b.body.size(), b.body) == 0,
          name + ": read as the link was (to " + Join(b.to) + ", subject [" + b.subject.substr(0, 60) + "])");
    if (mailto) Check(MarkupSafe(b.body) && NoControl(b.subject), name + ": the body text in markup, the subject one line");
    if (const J* parts = c.Get("parts")) {   // b read without the clipboard's bound
      const bool mail = b.kind == LinkParts::kEmail;
      Check((!mail || (b.to == List(parts->Get("to")) && b.cc == List(parts->Get("cc")) &&
                       b.bcc == List(parts->Get("bcc")) && b.subject == Text(parts->Get("subject")))) &&
            (mail || b.numbers == List(parts->Get("numbers"))) && b.body == Text(parts->Get("body")),
            name + ": its parts (to " + Join(b.to) + ", cc " + Join(b.cc) + ", bcc " + Join(b.bcc) + ", numbers " +
            Join(b.numbers) + ", subject [" + b.subject.substr(0, 60) + "], body " + std::to_string(b.body.size()) +
            " bytes)");
    }
  }
  // the hold's answer: linkUrl the address cleaned under 4096 bytes, or the link cut at 4096 as before
  if (ValidUtf8(in) && in.find('\0') == std::string::npos && !in.empty()) {
    jihad::HoldFacts f;
    f.x = 1; f.y = 2; f.tag = "A"; f.href = in;
    const std::string ans = jihad::HoldAnswerJson(f, false);
    J j;
    const char* p = ans.data();
    const bool parsed = Parse(p, ans.data() + ans.size(), &j);
    std::string hc, want;
    if (Clean(in, jihad::kHoldAddressMax - 1, &hc) == PersonalLinkClean::kClean) want = hc;
    else {
      size_t n = in.size() > jihad::kHoldAddressMax ? jihad::kHoldAddressMax : in.size();
      while (n > 0 && n < in.size() && ((unsigned char)in[n] & 0xC0) == 0x80) --n;
      want = in.substr(0, n);
    }
    const J* link = parsed ? j.Get("linkUrl") : nullptr;
    Check(link && link->s == want && (hc.empty() || link->s.size() < jihad::kHoldAddressMax),
          name + ": the hold's linkUrl");
    ++*hold;
  }
}

// Review F1: a multi-MB link costs the handoff a few times its bound, never the link's size: the most allocated at once
// while cleaning it (beyond the link itself) under 80 times the bound, and its time.
static void Cost() {
  struct Big { const char* what; std::string url; const char* want; };   // want: the address, or "!" refused
  std::string lists = "mailto:a@b.c?";
  for (int i = 0; i < 130; ++i) lists += "&to=" + std::string(30000, ',');
  std::string toolong = "mailto:?";
  for (int i = 0; i < 130; ++i) toolong += "&to=" + std::string(40000, ',');
  const Big big[] = {
    {"4 million commas in one list", "mailto:" + std::string(4000000, ','), "!"},
    {"a,a,... 4 MB", [] { std::string u = "mailto:"; for (int i = 0; i < 2000000; ++i) u += "a,"; return u; }(), "!"},
    {"130 lists of 30000 commas", lists, "mailto:a@b.c"},
    {"130 lists of 40000 commas", toolong, "!"},
    {"one 4 MB recipient", "mailto:" + std::string(4000000, 'a'), "!"},
    {"a 4.5 MB body", [] { std::string u = "mailto:a@b.c?body="; for (int i = 0; i < 500000; ++i) u += "%E2%82%AC"; return u; }(), nullptr},
    {"a 4 MB subject of controls", [] { std::string u = "mailto:a@b.c?subject="; for (int i = 0; i < 1400000; ++i) u += "%00"; return u + "&body=x"; }(),
     "mailto:a@b.c?subject=%20&body=x"},
    {"a 4 MB field name", "mailto:a@b.c?" + std::string(4000000, 'x') + "=1&subject=s", "mailto:a@b.c?subject=s"},
    {"a million fields", [] { std::string u = "mailto:a@b.c?"; for (int i = 0; i < 1000000; ++i) u += "&x=1"; return u + "&body=y"; }(),
     "mailto:a@b.c?body=y"},
  };
  for (const Big& b : big) {
    std::string out;
    out.reserve(9000);
    const size_t base = g_live;
    g_peak = g_live;
    const auto t0 = std::chrono::steady_clock::now();
    const PersonalLinkClean r = Clean(b.url, 8192, &out);
    const long ms = (long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count();
    const size_t peak = g_peak - base;
    const bool right = !b.want ? (r == PersonalLinkClean::kClean && out.size() > 8000 && out.size() <= 8192)
                     : !strcmp(b.want, "!") ? r == PersonalLinkClean::kRefused : (r == PersonalLinkClean::kClean && out == b.want);
    fprintf(stderr, "cost: %-28s %8zu bytes: %s, %zu bytes at most allocated, %ld ms\n", b.what, b.url.size(),
            r == PersonalLinkClean::kRefused ? "refused" : "handed on", peak, ms);
    Check(right && peak < 80 * 8192 && ms < 500, std::string("cost: ") + b.what);
  }
  // the hold menu's copy (T-707) reads as it did: unbounded in its list's commas, bounded in what it keeps
  std::string many = "mailto:";
  for (int i = 0; i < 2000000; ++i) many += "a,";
  const size_t base = g_live;
  g_peak = g_live;
  LinkParts p;
  jihad::ReadLinkParts(many.data(), many.size(), &p);
  fprintf(stderr, "cost: the copy's reading of a,a,... 4 MB: %zu bytes at most allocated (its list's commas)\n", g_peak - base);
}

int main(int argc, char** argv) {
  const char* path = argc > 1 ? argv[1] : "render/goanna/test/personal-link-clean.json";
  FILE* fp = fopen(path, "rb");
  if (!fp) { fprintf(stderr, "cannot read %s\n", path); return 2; }
  std::string text;
  char buf[65536];
  size_t got;
  while ((got = fread(buf, 1, sizeof buf, fp)) > 0) text.append(buf, got);
  fclose(fp);
  J root;
  const char* p = text.data();
  if (!Parse(p, text.data() + text.size(), &root) || !root.Get("cases")) { fprintf(stderr, "cannot parse %s\n", path); return 2; }
  int hold = 0;
  const std::vector<J>& cases = root.Get("cases")->a;
  for (const J& c : cases) OneCase(c, &hold);
  Cost();
  fprintf(stderr, "%zu cases, %d hold answers; %d passed, %d failed\n", cases.size(), hold, g_pass, g_fail);
  return g_fail ? 1 : 0;
}
