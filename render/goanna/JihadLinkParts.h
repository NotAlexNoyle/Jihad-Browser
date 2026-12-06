/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/. */
//
// JihadLinkParts.h: an email or phone link's kind and parts, read in one place (2026-12-06, T-707,
// cavekit-email-phone-links.md R2, R3, R5).
//
// A hold on a mailto:, tel: or sms: link offers Copy Email Address or Copy Phone Number in three shells, and the Email
// app's new message wants the link's fields: read three times in three shells' JavaScript they would come out three
// ways. The daemon reads them here, once, from the link's whole address (the hit test's linkUrl is cut at 4096 bytes,
// this is given the uncut one), and the hit test tells each card the result (JihadHoldAnswer.h). Pure std C++ so a
// host test builds it alone (render/goanna/test/linkparts_test.cpp). Never logs: every part is a person's address,
// number or words.
//
// The rules, as the kit has them:
// - mailto: (RFC 6068): the recipients are the address part's and then each `to` field's, in the link's order; they
//   are told apart at the link's own commas before any escape is undone (an escaped comma belongs to its address),
//   except a comma inside a quoted name or a (comment) ("Doe, John" <j@d.c>: a quote written raw or as %22, a
//   backslash before a quote keeping it inside); a quote or a parenthesis never closed and every raw comma divides.
//   Field names in any case (?To=, ?SUBJECT=); `to`, `cc` and `bcc` fields that come again are added in order; the
//   first `subject` and the first `body` are kept; every other field is dropped (no attachment, sender or account).
//   A '#' ends the link's text (RFC 6068 escapes a '#' in an address or a field).
// - tel: (RFC 3966): the number as the link writes it (its +, digits and separators), without the link's parameters
//   (what follows a ';') and without a query; a '#' stays, it is a key on the dial pad.
// - sms: (RFC 5724): the numbers at the link's own commas, each without its parameters, and the `body` field; a '#'
//   ends the link's text, as in a mailto: (a fragment is no part of a number).
// - tel:// and sms:// (a "//" some pages write) are the scheme alone. A mailto: keeps it: "//a" is a valid local part.
// - Escapes are undone as UTF-8; a '+' stays a '+' (these are not form fields). An escape that is not UTF-8 (an
//   overlong form, a surrogate, a lone or missing continuation byte, past U+10FFFF) is U+FFFD, never the character an
//   overlong form spells: %C0%8A is not a line break and %C0%AC is not a comma.
// - A line break or control character: C0, DEL, C1, and U+2028 and U+2029 (the line and paragraph separators).
// - A recipient or number: blanks around it dropped (space, tab, no-break space, the U+2000..U+200A spaces, the
//   ideographic space), an empty one dropped, one with an <address> read as the last such address outside quotes and
//   comments ("Name <a@b.c> (work)" is a@b.c). One holding a line break or control character, a bidi or invisible
//   format character (U+200B..U+200F, U+202A..U+202E, U+2060..U+2064, U+2066..U+2069, U+FEFF: an address shown
//   reversed or with a hidden part), or an escape that is not UTF-8, is left out and counted (leftOut), so the card can
//   say why nothing was copied when none is left.
// - The recipients (an email link's `to`) or the numbers are collected only while together they fit the clipboard's
//   bound: past it, collection stops and `past` is set (the copy is refused as "long").
// - The subject: a run of line breaks and control characters becomes one space (a subject is one line). The body: its
//   line breaks kept as "\n" (CR LF, CR, LF, U+2028, U+2029), a tab kept, every other control character dropped.
#pragma once
#include <cstddef>
#include <string>
#include <vector>

namespace jihad {

struct LinkParts {
  enum Kind { kOther = 0, kEmail, kTel, kSms };
  Kind kind = kOther;
  std::vector<std::string> to;       // email: the address part's recipients, then each `to` field's; addresses alone
  std::vector<std::string> cc, bcc;  // email
  std::string subject;               // email
  std::string body;                  // email and sms
  std::vector<std::string> numbers;  // tel: the one number; sms: each number
  size_t leftOut = 0;                // recipients of `to` (email) or numbers (tel, sms) left out as unsafe
  bool past = false;                 // `to` or `numbers` stopped at the clipboard's bound: they hold what fit
  size_t units = 0;                  // `to` or `numbers` joined by ", ", as a card counts characters
};

// The clipboard's bound (cavekit-image-menu.md R3, cavekit-email-phone-links.md R2, R3): 4096 characters as the card
// counts them (a JavaScript string's length: a character past U+FFFF is two), the unit of the bound's other checks.
static const size_t kLinkCopyMax = 4096;

// The length of UTF-8 text as a card counts it (a JavaScript string's length).
inline size_t Utf16Length(const std::string& s) {
  size_t n = 0;
  for (unsigned char c : s) {
    if ((c & 0xC0) != 0x80) ++n;   // a character's first byte
    if (c >= 0xF0) ++n;            // past U+FFFF: two
  }
  return n;
}

namespace linkparts_detail {

inline int Hex(unsigned char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  return -1;
}

inline void AppendReplacement(std::string* out) { out->append("\xEF\xBF\xBD"); }

// Percent-escapes undone (a '%' without two hex digits stays a '%'), the bytes read as UTF-8: a sequence that is not
// UTF-8 becomes U+FFFD (one for each maximal part, as the WHATWG decoder has it) and *bad is set.
inline std::string Decode(const char* s, size_t n, bool* bad) {
  std::string b;
  b.reserve(n);
  for (size_t i = 0; i < n; ++i) {
    if (s[i] == '%' && i + 2 < n) {
      const int hi = Hex((unsigned char)s[i + 1]), lo = Hex((unsigned char)s[i + 2]);
      if (hi >= 0 && lo >= 0) { b.push_back((char)(hi * 16 + lo)); i += 2; continue; }
    }
    b.push_back(s[i]);
  }
  std::string out;
  out.reserve(b.size());
  const unsigned char* u = (const unsigned char*)b.data();
  const size_t m = b.size();
  size_t i = 0;
  while (i < m) {
    const unsigned char c = u[i];
    if (c < 0x80) { out.push_back((char)c); ++i; continue; }
    int need = 0;
    unsigned char lo = 0x80, hi = 0xBF;   // the second byte's range; the later ones are 80..BF
    if (c >= 0xC2 && c <= 0xDF) need = 1;
    else if (c == 0xE0) { need = 2; lo = 0xA0; }
    else if ((c >= 0xE1 && c <= 0xEC) || c == 0xEE || c == 0xEF) need = 2;
    else if (c == 0xED) { need = 2; hi = 0x9F; }   // never a surrogate
    else if (c == 0xF0) { need = 3; lo = 0x90; }
    else if (c >= 0xF1 && c <= 0xF3) need = 3;
    else if (c == 0xF4) { need = 3; hi = 0x8F; }   // never past U+10FFFF
    else { AppendReplacement(&out); *bad = true; ++i; continue; }   // C0, C1, F5..FF, or a continuation byte alone
    size_t j = i + 1;
    int k = 0;
    for (; k < need && j < m; ++k, ++j) {
      if (u[j] < lo || u[j] > hi) break;
      lo = 0x80; hi = 0xBF;
    }
    if (k == need) { out.append(b, i, j - i); i = j; }
    else { AppendReplacement(&out); *bad = true; i = j; }   // the byte that broke it is read again as a lead
  }
  return out;
}

inline unsigned char At(const std::string& s, size_t i) { return i < s.size() ? (unsigned char)s[i] : 0; }

// A line break or control character starting at s[i] (C0, DEL, C1 as C2 80..C2 9F, U+2028 and U+2029 as E2 80 A8/A9):
// its code point, *len its bytes; else -1.
inline int ControlAt(const std::string& s, size_t i, size_t* len) {
  const unsigned char c = At(s, i);
  *len = 1;
  if (c < 0x20 || c == 0x7F) return c;
  if (c == 0xC2 && At(s, i + 1) >= 0x80 && At(s, i + 1) <= 0x9F) { *len = 2; return At(s, i + 1); }
  if (c == 0xE2 && At(s, i + 1) == 0x80 && (At(s, i + 2) == 0xA8 || At(s, i + 2) == 0xA9)) {
    *len = 3;
    return 0x2000 + At(s, i + 2) - 0x80;   // 0x2028, 0x2029
  }
  return -1;
}

// A bidi or invisible format character at s[i]: U+200B..U+200F, U+202A..U+202E, U+2060..U+2064, U+2066..U+2069, U+FEFF.
inline bool FormatAt(const std::string& s, size_t i) {
  const unsigned char a = At(s, i), b = At(s, i + 1), c = At(s, i + 2);
  if (a == 0xE2 && b == 0x80) return (c >= 0x8B && c <= 0x8F) || (c >= 0xAA && c <= 0xAE);
  if (a == 0xE2 && b == 0x81) return (c >= 0xA0 && c <= 0xA4) || (c >= 0xA6 && c <= 0xA9);
  return a == 0xEF && b == 0xBB && c == 0xBF;
}

// What leaves a recipient or number out: a line break, a control or a format character.
inline bool HasUnsafe(const std::string& s) {
  size_t len;
  for (size_t i = 0; i < s.size(); ++i) if (ControlAt(s, i, &len) >= 0 || FormatAt(s, i)) return true;
  return false;
}

// A blank's bytes at s[i] (0 when none): space, tab, U+00A0, U+2000..U+200A, U+3000.
inline size_t BlankAt(const std::string& s, size_t i) {
  const unsigned char a = At(s, i), b = At(s, i + 1), c = At(s, i + 2);
  if (a == ' ' || a == '\t') return 1;
  if (a == 0xC2 && b == 0xA0) return 2;
  if (a == 0xE2 && b == 0x80 && c >= 0x80 && c <= 0x8A) return 3;
  if (a == 0xE3 && b == 0x80 && c == 0x80) return 3;
  return 0;
}

// A blank's bytes ending just before s[z] (0 when none).
inline size_t BlankBefore(const std::string& s, size_t z) {
  if (z >= 1 && BlankAt(s, z - 1) == 1) return 1;
  if (z >= 2 && BlankAt(s, z - 2) == 2) return 2;
  if (z >= 3 && BlankAt(s, z - 3) == 3) return 3;
  return 0;
}

inline std::string Trim(const std::string& s) {
  size_t a = 0, z = s.size(), k;
  while (a < z && (k = BlankAt(s, a)) && a + k <= z) a += k;
  while (z > a && (k = BlankBefore(s, z)) && z - k >= a) z -= k;
  return s.substr(a, z - a);
}

// The last <address> outside quotes and comments, [*a, *z) in s; false when there is none. With a quote or a
// parenthesis never closed, the last '<' before the last '>' (quotes and comments not told apart).
inline bool AngleAddress(const std::string& s, size_t* a, size_t* z) {
  size_t open = std::string::npos;
  bool found = false, inQuote = false;
  int depth = 0;
  for (size_t i = 0; i < s.size(); ++i) {
    const char c = s[i];
    if (inQuote || depth) {
      if (c == '\\') { ++i; continue; }
      if (inQuote && c == '"') inQuote = false;
      else if (depth && c == '(') ++depth;
      else if (depth && c == ')') --depth;
      continue;
    }
    if (c == '"') inQuote = true;
    else if (c == '(') depth = 1;
    else if (c == '<') open = i;
    else if (c == '>' && open != std::string::npos) { *a = open + 1; *z = i; found = true; open = std::string::npos; }
  }
  if (!inQuote && !depth) return found;
  const size_t gt = s.rfind('>');
  if (gt == std::string::npos || gt == 0) return false;
  const size_t lt = s.rfind('<', gt - 1);
  if (lt == std::string::npos) return false;
  *a = lt + 1; *z = gt;
  return true;
}

// Where a list goes: the list, and for the copy's own list (`to`, `numbers`) the parts that count and bound it.
struct Into {
  std::vector<std::string>* list;
  LinkParts* copy;   // nullptr for cc and bcc
};

// One recipient or number, its escapes still in: decoded, trimmed, a named address read as its address (email only).
// Added when something is left and it fits the bound; counted in leftOut when it is unsafe; nothing when it is blank.
inline void AddOne(const char* s, size_t n, bool named, Into into) {
  if (into.copy && into.copy->past) return;
  bool bad = false;
  std::string v = Trim(Decode(s, n, &bad));
  if (v.empty()) return;
  if (bad || HasUnsafe(v)) { if (into.copy) ++into.copy->leftOut; return; }   // the whole recipient, its name too
  size_t a, z;
  if (named && AngleAddress(v, &a, &z)) {
    v = Trim(v.substr(a, z - a));
    if (v.empty()) return;
  }
  if (into.copy) {
    const size_t add = (into.list->empty() ? 0 : 2) + Utf16Length(v);
    if (into.copy->units + add > kLinkCopyMax) { into.copy->past = true; return; }
    into.copy->units += add;
  }
  into.list->push_back(v);
}

// The byte a link's token stands for (an escape's byte, or the character), *len its length in the link.
inline int TokenAt(const char* s, size_t n, size_t i, size_t* len) {
  if (s[i] == '%' && i + 2 < n) {
    const int hi = Hex((unsigned char)s[i + 1]), lo = Hex((unsigned char)s[i + 2]);
    if (hi >= 0 && lo >= 0) { *len = 3; return hi * 16 + lo; }
  }
  *len = 1;
  return (unsigned char)s[i];
}

// The raw commas that divide an email list: not inside a quoted name or a (comment), each read whether written or
// escaped; when a quote or a parenthesis is never closed, every raw comma.
inline std::vector<size_t> EmailCommas(const char* s, size_t n) {
  std::vector<size_t> cuts;
  bool inQuote = false;
  int depth = 0;
  size_t len;
  for (size_t i = 0; i < n; i += len) {
    const int c = TokenAt(s, n, i, &len);
    if (inQuote || depth) {
      if (c == '\\') { if (i + len < n) { size_t l2; TokenAt(s, n, i + len, &l2); len += l2; } continue; }
      if (inQuote && c == '"') inQuote = false;
      else if (depth && c == '(') ++depth;
      else if (depth && c == ')') --depth;
      continue;
    }
    if (c == '"') inQuote = true;
    else if (c == '(') depth = 1;
    else if (len == 1 && c == ',') cuts.push_back(i);
  }
  if (inQuote || depth) {
    cuts.clear();
    for (size_t i = 0; i < n; ++i) if (s[i] == ',') cuts.push_back(i);
  }
  return cuts;
}

// The list at the link's own commas (the escapes still in), each one as AddOne; a phone number cut at its ';'.
inline void AddList(const char* s, size_t n, bool named, bool cutParams, Into into) {
  std::vector<size_t> cuts;
  if (named) cuts = EmailCommas(s, n);
  else for (size_t i = 0; i < n; ++i) if (s[i] == ',') cuts.push_back(i);
  cuts.push_back(n);
  size_t a = 0;
  for (size_t i : cuts) {
    if (into.copy && into.copy->past) return;   // past the bound: the rest is not read
    size_t z = i;
    if (cutParams)
      for (size_t k = a; k < i; ++k) if (s[k] == ';') { z = k; break; }
    AddOne(s + a, z - a, named, into);
    a = i + 1;
  }
}

// A field's name, decoded and lowered (ASCII); "" when it is not plain text.
inline std::string FieldName(const char* s, size_t n) {
  bool bad = false;
  std::string v = Decode(s, n, &bad);
  if (bad || HasUnsafe(v)) return std::string();
  for (char& c : v) if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
  return v;
}

inline std::string Subject(const char* s, size_t n) {
  bool bad = false;
  const std::string v = Decode(s, n, &bad);
  std::string out;
  out.reserve(v.size());
  bool inRun = false;
  size_t len;
  for (size_t i = 0; i < v.size(); i += len) {
    if (ControlAt(v, i, &len) < 0) { out.push_back(v[i]); inRun = false; len = 1; continue; }
    if (!inRun) out.push_back(' ');
    inRun = true;
  }
  return out;
}

inline std::string Body(const char* s, size_t n) {
  bool bad = false;
  const std::string v = Decode(s, n, &bad);
  std::string out;
  out.reserve(v.size());
  size_t len;
  for (size_t i = 0; i < v.size(); i += len) {
    const int c = ControlAt(v, i, &len);
    if (c < 0) { out.push_back(v[i]); len = 1; continue; }
    if (c == '\r') { out.push_back('\n'); if (At(v, i + 1) == '\n') len = 2; continue; }
    if (c == '\n' || c == 0x2028 || c == 0x2029) { out.push_back('\n'); continue; }
    if (c == '\t') out.push_back('\t');
    // every other control character dropped
  }
  return out;
}

inline bool StartsNoCase(const char* s, size_t n, const char* word) {
  size_t i = 0;
  for (; word[i]; ++i) {
    if (i >= n) return false;
    char c = s[i];
    if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
    if (c != word[i]) return false;
  }
  return true;
}

// Each name=value of a query (fields at '&', a name at its first '='), handed to f(name, value, valueLength).
template <class F>
inline void EachField(const char* s, size_t n, F f) {
  size_t a = 0;
  for (size_t i = 0; i <= n; ++i) {
    if (i < n && s[i] != '&') continue;
    size_t eq = a;
    while (eq < i && s[eq] != '=') ++eq;
    if (eq > a) f(FieldName(s + a, eq - a), eq < i ? s + eq + 1 : s + i, eq < i ? i - eq - 1 : 0);
    a = i + 1;
  }
}

}  // namespace linkparts_detail

// Reads a mailto:, tel: or sms: address (its scheme in any case) into *out. False, and out->kind kOther, for any
// other address; the parts of a link it reads may all be empty (a bare mailto:).
inline bool ReadLinkParts(const char* url, size_t n, LinkParts* out) {
  using namespace linkparts_detail;
  *out = LinkParts();
  if (!url) return false;
  size_t at;
  if (StartsNoCase(url, n, "mailto:")) { out->kind = LinkParts::kEmail; at = 7; }
  else if (StartsNoCase(url, n, "tel:")) { out->kind = LinkParts::kTel; at = 4; }
  else if (StartsNoCase(url, n, "sms:")) { out->kind = LinkParts::kSms; at = 4; }
  else return false;
  const char* s = url + at;
  size_t len = n - at;
  if (out->kind != LinkParts::kTel)   // a fragment ends a mailto: or sms: link; a tel: number keeps its '#'
    for (size_t i = 0; i < len; ++i) if (s[i] == '#') { len = i; break; }
  if (out->kind == LinkParts::kEmail) {
    size_t q = 0;
    while (q < len && s[q] != '?') ++q;
    const Into to = {&out->to, out}, cc = {&out->cc, nullptr}, bcc = {&out->bcc, nullptr};
    AddList(s, q, /*named*/true, /*cutParams*/false, to);
    if (q < len) {
      bool haveSubject = false, haveBody = false;
      EachField(s + q + 1, len - q - 1, [&](const std::string& name, const char* v, size_t vn) {
        if (name == "to") AddList(v, vn, true, false, to);
        else if (name == "cc") AddList(v, vn, true, false, cc);
        else if (name == "bcc") AddList(v, vn, true, false, bcc);
        else if (name == "subject" && !haveSubject) { out->subject = Subject(v, vn); haveSubject = true; }
        else if (name == "body" && !haveBody) { out->body = Body(v, vn); haveBody = true; }
        // anything else (attach, from, in-reply-to, ...) is dropped: R5
      });
    }
    return true;
  }
  if (len >= 2 && s[0] == '/' && s[1] == '/') { s += 2; len -= 2; }   // tel:// and sms://
  size_t q = 0;
  while (q < len && s[q] != '?') ++q;
  const Into numbers = {&out->numbers, out};
  if (out->kind == LinkParts::kTel) {
    size_t z = 0;
    while (z < q && s[z] != ';') ++z;
    AddOne(s, z, /*named*/false, numbers);
    return true;
  }
  AddList(s, q, /*named*/false, /*cutParams*/true, numbers);
  if (q < len) {
    bool haveBody = false;
    EachField(s + q + 1, len - q - 1, [&](const std::string& name, const char* v, size_t vn) {
      if (name == "body" && !haveBody) { out->body = Body(v, vn); haveBody = true; }
    });
  }
  return true;
}

// What Copy Email Address or Copy Phone Number puts on the clipboard: an email link's recipients (cc and bcc are not
// among them) or a phone link's numbers, in the link's order, joined by ", ". Returns nullptr with *text set when
// there is something to copy; else why not, *text emptied: "long" (past kLinkCopyMax), "none" (the link names no
// recipient or number), "unsafe" (each one it names was left out: a line break, a control or format character, or an
// escape that is not UTF-8).
inline const char* LinkCopyRefused(const LinkParts& p, std::string* text) {
  text->clear();
  if (p.past) return "long";
  const std::vector<std::string>& list = p.kind == LinkParts::kEmail ? p.to : p.numbers;
  if (p.kind == LinkParts::kOther || list.empty()) return p.leftOut ? "unsafe" : "none";
  for (size_t i = 0; i < list.size(); ++i) { if (i) text->append(", "); text->append(list[i]); }
  return nullptr;
}

}  // namespace jihad
