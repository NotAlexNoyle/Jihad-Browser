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
// - The address handed to the link's app is CleanPersonalLink's (T-712, at the end of this file).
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
#include <cstdint>
#include <cstring>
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

// Where a list goes: the list, and for the copy's own list (`to`, `numbers`) the parts that count and bound it. For the
// handoff (T-712, CleanPersonalLink) `to`, `cc` and `bcc` all count, under one bound in the address's bytes.
struct Into {
  std::vector<std::string>* list;
  LinkParts* copy;   // nullptr for cc and bcc (the copy)
  size_t max;        // the bound: kLinkCopyMax characters for the copy; the address's bytes for the handoff
  size_t sep;        // what one more recipient's separator counts: ", " for the copy, "," for the handoff
  bool handoff;      // the handoff's reading (T-712)
};

// T-712: a recipient list (the address part, or one to, cc or bcc field) longer in the link than this many times the
// handoff's bound is not read: the handoff is refused (the reading's cost stays a few times the bound).
static const size_t kHandoffListPerBound = 4;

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
  // T-712 (review F3): the Email app divides its To, Cc and Bcc at every ',' and ';' after undoing escapes
  // (Composition.js _setFromURL): a recipient holding one would arrive as two, so the handoff leaves it out (the copy
  // keeps it)
  if (into.handoff && v.find_first_of(",;") != std::string::npos) { ++into.copy->leftOut; return; }
  if (into.copy) {
    // each recipient's characters and its separator: for the handoff never more than its bytes once escaped, so
    // one past the bound is an address past it
    const size_t add = (into.list->empty() ? 0 : into.sep) + Utf16Length(v);
    if (into.copy->units + add > into.max) { into.copy->past = true; return; }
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
  if (into.copy && into.copy->past) return;
  if (into.handoff && n > kHandoffListPerBound * into.max) { into.copy->past = true; return; }   // never divided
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

// A field's name, decoded and lowered (ASCII); "" when it is not plain text, or longer in the link than any of the
// five names can be (seven characters, each escaped: a long name is never decoded).
inline std::string FieldName(const char* s, size_t n) {
  if (n > 21) return std::string();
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

// What the handoff's reading (T-712, CleanPersonalLink) keeps of a mailto:'s first subject and first body: where they
// are in the link, read later one character at a time only as far as the address's bound reaches.
struct HandoffText {
  const char* subject = nullptr;
  size_t subjectN = 0;
  const char* body = nullptr;
  size_t bodyN = 0;
};

// Reads a mailto:, tel: or sms: address (its scheme in any case) into *out. False, and out->kind kOther, for any
// other address; the parts of a link it reads may all be empty (a bare mailto:). copyMax bounds `to` or `numbers` as
// the clipboard's. With handoff (a mailto:, T-712): `to`, `cc` and `bcc` under one bound of copyMax bytes (past it,
// `past` and the reading stops), a list longer than kHandoffListPerBound times it not read, a recipient holding ',' or
// ';' left out, and the subject and body not read but found (*handoff).
inline bool ReadLinkParts(const char* url, size_t n, LinkParts* out, size_t copyMax = kLinkCopyMax,
                          HandoffText* handoff = nullptr) {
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
    const bool h = handoff != nullptr;
    const Into to = {&out->to, out, copyMax, h ? 1u : 2u, h};
    const Into cc = {&out->cc, h ? out : nullptr, h ? copyMax : 0, 1, h}, bcc = {&out->bcc, h ? out : nullptr, h ? copyMax : 0, 1, h};
    AddList(s, q, /*named*/true, /*cutParams*/false, to);
    if (q < len) {
      bool haveSubject = false, haveBody = false;
      EachField(s + q + 1, len - q - 1, [&](const std::string& name, const char* v, size_t vn) {
        if (name == "to") AddList(v, vn, true, false, to);
        else if (name == "cc") AddList(v, vn, true, false, cc);
        else if (name == "bcc") AddList(v, vn, true, false, bcc);
        else if (name == "subject" && !haveSubject) {
          haveSubject = true;
          if (h) { handoff->subject = v; handoff->subjectN = vn; } else out->subject = Subject(v, vn);
        } else if (name == "body" && !haveBody) {
          haveBody = true;
          if (h) { handoff->body = v; handoff->bodyN = vn; } else out->body = Body(v, vn);
        }
        // anything else (attach, from, in-reply-to, ...) is dropped: R5
      });
    }
    return true;
  }
  if (len >= 2 && s[0] == '/' && s[1] == '/') { s += 2; len -= 2; }   // tel:// and sms://
  size_t q = 0;
  while (q < len && s[q] != '?') ++q;
  const Into numbers = {&out->numbers, out, copyMax, 2, false};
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

// T-712 (cavekit-email-phone-links.md R5): the address a mailto:, sms: or tel: link is handed to its app as, by the
// daemon (8192 bytes: the YAP packet's), in the hold's answer (under 4096) and by each shell (8192: app/source/util.js
// cleanPersonalLink, app-mochi/source/JihadWebView.js, app-mojo/app/models/jihad-url.js, which give the same output;
// render/goanna/test/personal-link-clean.json holds the cases both sides pass).
// - A mailto: is rebuilt from ReadLinkParts' reading, so the Email app gets what the hold menu reads: "mailto:", the
//   `to` addresses alone (each recipient's addr-spec, a name or comment gone, one left out by the reader dropped, and
//   one holding ',' or ';', which the Email app would divide in two), then "?cc=", "&bcc=" (likewise), "&subject=" (a
//   run of line breaks and control characters one space) and "&body=" as there are any; every other field and a '#'
//   with what follows dropped; nothing left, a bare "mailto:". Each is escaped as encodeURIComponent does ('@' kept in
//   an address). The reading stops at the bound (review F1): recipients past it refuse the address, a list longer than
//   kHandoffListPerBound times it is not divided, and the subject and body are read only as far as they are written.
// - The body is HTML in com.palm.app.email's new message (Compose.js puts it into a RichText as markup): a page's
//   <img onerror> would run inside the Email app. So it is handed on as text: & < > " ' written as &amp; &lt; &gt;
//   &quot; &#39;, each line break (CR LF, CR, LF, U+2028, U+2029) as <br>, a tab and a space that follows a space or
//   starts a line as &nbsp; (the RichText folds them), other control characters dropped.
// - An sms: is "sms:", the numbers part as written (sms:// the scheme alone) and "?body=" with the first body when it is
//   not empty; its other fields and a '#' dropped. Its escapes are made ones decodeURIComponent takes: a '%' without
//   two hex digits written %25, escapes that are not UTF-8 written as U+FFFD (%EF%BF%BD) each time Decode reads one.
//   The Messaging app does not read an sms: address's body as markup (it reads no launch's address at all). A tel: is
//   as written, its '#' a dial-pad key.
// - The bound in bytes: the body, always last, is cut to fit at a whole character (never inside an escape, a
//   character's escapes or bytes, an entity or a <br>). When what is left without the body is still past the bound,
//   refused. An &nbsp; is never cut either.
enum class PersonalLinkClean { kOther = 0, kClean, kRefused };

namespace linkparts_detail {

// One piece of an sms: as handed on, from s[i] (n its end): the bytes of the link it takes (returned) and what is
// written for it (*tok): a character's escapes or bytes as written, "%25" for a '%' without two hex digits,
// "%EF%BF%BD" for escapes that are not UTF-8 (one each time Decode writes U+FFFD). Raw bytes that are not UTF-8 (never
// from the engine, whose addresses come from UTF-16) are kept one by one.
inline size_t CleanToken(const char* s, size_t n, size_t i, std::string* tok) {
  const unsigned char c = (unsigned char)s[i];
  auto escAt = [s, n](size_t k) -> int {   // the byte of an escape at s[k], or -1
    if (k + 2 >= n || s[k] != '%') return -1;
    const int hi = Hex((unsigned char)s[k + 1]), lo = Hex((unsigned char)s[k + 2]);
    return hi >= 0 && lo >= 0 ? hi * 16 + lo : -1;
  };
  int need = 0;
  unsigned char lo = 0x80, hi = 0xBF;
  auto lead = [&need, &lo, &hi](unsigned char b) {   // as Decode: the bytes that follow and the first one's range
    need = 0; lo = 0x80; hi = 0xBF;
    if (b >= 0xC2 && b <= 0xDF) need = 1;
    else if (b == 0xE0) { need = 2; lo = 0xA0; }
    else if ((b >= 0xE1 && b <= 0xEC) || b == 0xEE || b == 0xEF) need = 2;
    else if (b == 0xED) { need = 2; hi = 0x9F; }
    else if (b == 0xF0) { need = 3; lo = 0x90; }
    else if (b >= 0xF1 && b <= 0xF3) need = 3;
    else if (b == 0xF4) { need = 3; hi = 0x8F; }
    else return false;
    return true;
  };
  if (c == '%') {
    const int b = escAt(i);
    if (b < 0) { tok->assign("%25"); return 1; }
    if (b < 0x80) { tok->assign(s + i, 3); return 3; }
    size_t j = i + 3;
    int k = 0;
    if (lead((unsigned char)b))
      for (; k < need; ++k, j += 3) {
        const int nb = escAt(j);
        if (nb < lo || nb > hi) break;
        lo = 0x80; hi = 0xBF;
      }
    if (need && k == need) tok->assign(s + i, j - i);
    else tok->assign("%EF%BF%BD");
    return j - i;
  }
  if (c < 0x80) { tok->assign(1, (char)c); return 1; }
  size_t j = i + 1;
  int k = 0;
  if (lead(c))
    for (; k < need && j < n; ++k, ++j) {
      const unsigned char nb = (unsigned char)s[j];
      if (nb < lo || nb > hi) break;
      lo = 0x80; hi = 0xBF;
    }
  if (!need || k < need) { tok->assign(1, (char)c); return 1; }
  tok->assign(s + i, j - i);
  return j - i;
}

// s[0, n) as handed on (CleanToken), appended to *out while the part appended stays within max bytes.
inline void AppendClean(const char* s, size_t n, std::string* out, size_t max = (size_t)-1) {
  std::string tok;
  size_t used = 0;
  for (size_t i = 0; i < n;) {
    i += CleanToken(s, n, i, &tok);
    if (used + tok.size() > max) return;
    used += tok.size();
    out->append(tok);
  }
}

// UTF-8 text escaped as encodeURIComponent does (A-Z a-z 0-9 - _ . ! ~ * ' ( ) kept, every other byte %XX), with at
// an '@' kept too (an address).
inline void UriEncode(const std::string& s, bool at, std::string* out) {
  static const char kHexUp[] = "0123456789ABCDEF";
  for (unsigned char c : s) {
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || (c && strchr("-_.!~*'()", c)) ||
        (at && c == '@'))
      out->push_back((char)c);
    else { out->push_back('%'); out->push_back(kHexUp[c >> 4]); out->push_back(kHexUp[c & 15]); }
  }
}

// A code point's UTF-8 escaped as UriEncode does.
inline void AppendEncoded(uint32_t c, std::string* out) {
  std::string u;
  if (c < 0x80) u.push_back((char)c);
  else if (c < 0x800) { u.push_back((char)(0xC0 | c >> 6)); u.push_back((char)(0x80 | (c & 0x3F))); }
  else if (c < 0x10000) {
    u.push_back((char)(0xE0 | c >> 12)); u.push_back((char)(0x80 | ((c >> 6) & 0x3F))); u.push_back((char)(0x80 | (c & 0x3F)));
  } else {
    u.push_back((char)(0xF0 | c >> 18)); u.push_back((char)(0x80 | ((c >> 12) & 0x3F)));
    u.push_back((char)(0x80 | ((c >> 6) & 0x3F))); u.push_back((char)(0x80 | (c & 0x3F)));
  }
  UriEncode(u, false, out);
}

// s[0, n) one character at a time as Decode reads it (escapes undone, the bytes read as UTF-8, U+FFFD for each part
// that is not), handed to f(code point) until f returns false: the text is never built whole (T-712, review F1).
template <class F>
inline void EachChar(const char* s, size_t n, F f) {
  size_t i = 0, len;
  while (i < n) {
    const int c = TokenAt(s, n, i, &len);
    i += len;
    if (c < 0x80) { if (!f((uint32_t)c)) return; continue; }
    int need = 0;
    int lo = 0x80, hi = 0xBF;
    if (c >= 0xC2 && c <= 0xDF) need = 1;
    else if (c == 0xE0) { need = 2; lo = 0xA0; }
    else if ((c >= 0xE1 && c <= 0xEC) || c == 0xEE || c == 0xEF) need = 2;
    else if (c == 0xED) { need = 2; hi = 0x9F; }
    else if (c == 0xF0) { need = 3; lo = 0x90; }
    else if (c >= 0xF1 && c <= 0xF3) need = 3;
    else if (c == 0xF4) { need = 3; hi = 0x8F; }
    else { if (!f(0xFFFD)) return; continue; }   // C0, C1, F5..FF, or a continuation byte alone
    uint32_t cp = (uint32_t)c & (need == 1 ? 0x1F : need == 2 ? 0x0F : 0x07);
    int k = 0;
    while (k < need && i < n) {
      const int b = TokenAt(s, n, i, &len);
      if (b < lo || b > hi) break;   // that byte is read again as a lead
      cp = cp << 6 | (uint32_t)(b & 0x3F);
      i += len; ++k; lo = 0x80; hi = 0xBF;
    }
    if (!f(k == need ? cp : 0xFFFD)) return;
  }
}

// A line break or control character as ControlAt has them: C0, DEL, C1, U+2028, U+2029.
inline bool IsControl(uint32_t c) { return c < 0x20 || c == 0x7F || (c >= 0x80 && c <= 0x9F) || c == 0x2028 || c == 0x2029; }

// A first body (its escapes still in) written as text in the Email app's markup and escaped, appended to *out one
// character at a time while the part appended stays within max bytes: the body as Body reads it (line breaks one each,
// a tab kept, other control characters gone), & < > " ' as entities, a line break a <br>, a tab and a space that
// follows a space or starts a line &nbsp; (the RichText would fold them, review F4).
inline void AppendBodyHtml(const char* s, size_t n, std::string* out, size_t max) {
  size_t used = 0;
  bool afterCR = false, lineStart = true, afterSpace = false;
  std::string tok;
  EachChar(s, n, [&](uint32_t c) {
    if (afterCR) { afterCR = false; if (c == '\n') return true; }   // CR LF: one line break
    if (c == '\r') { afterCR = true; c = '\n'; }
    tok.clear();
    if (c == '\n' || c == 0x2028 || c == 0x2029) tok = "%3Cbr%3E";
    else if (c == '\t' || (c == ' ' && (lineStart || afterSpace))) tok = "%26nbsp%3B";
    else if (IsControl(c)) return true;   // dropped
    else if (c == '&') tok = "%26amp%3B";
    else if (c == '<') tok = "%26lt%3B";
    else if (c == '>') tok = "%26gt%3B";
    else if (c == '"') tok = "%26quot%3B";
    else if (c == '\'') tok = "%26%2339%3B";
    else AppendEncoded(c, &tok);
    if (used + tok.size() > max) return false;
    used += tok.size();
    out->append(tok);
    lineStart = tok == "%3Cbr%3E";
    afterSpace = c == ' ';
    return true;
  });
}

}  // namespace linkparts_detail

// The address to hand a mailto:, sms: or tel: link's app (*out) within bound bytes: kClean; kRefused (*out empty) when
// it cannot fit without its body; kOther for any other address.
inline PersonalLinkClean CleanPersonalLink(const char* url, size_t n, size_t bound, std::string* out) {
  using namespace linkparts_detail;
  out->clear();
  if (!url) return PersonalLinkClean::kOther;
  const bool mail = StartsNoCase(url, n, "mailto:");
  const bool tel = !mail && StartsNoCase(url, n, "tel:");
  if (!mail && !tel && !StartsNoCase(url, n, "sms:")) return PersonalLinkClean::kOther;
  if (tel) {   // as written
    out->assign("tel:").append(url + 4, n - 4);
    if (out->size() <= bound) return PersonalLinkClean::kClean;
    out->clear();
    return PersonalLinkClean::kRefused;
  }
  std::string head, body;
  bool any = false;
  auto field = [&](const char* name) { head += any ? "&" : "?"; any = true; head += name; head += "="; };
  if (mail) {
    // read under the bound (review F1): a recipient past it, or a list too long to divide, and it is refused
    LinkParts p;
    HandoffText t;
    ReadLinkParts(url, n, &p, bound, &t);
    if (p.past) return PersonalLinkClean::kRefused;
    auto list = [&](const std::vector<std::string>& v) {
      for (size_t i = 0; i < v.size(); ++i) { if (i) head += ","; UriEncode(v[i], true, &head); }
    };
    head = "mailto:";
    list(p.to);
    if (!p.cc.empty()) { field("cc"); list(p.cc); }
    if (!p.bcc.empty()) { field("bcc"); list(p.bcc); }
    if (t.subjectN) {   // as Subject reads it (a run of control characters one space), stopping once past the bound
      field("subject");
      bool run = false;
      EachChar(t.subject, t.subjectN, [&](uint32_t c) {
        if (!IsControl(c)) { AppendEncoded(c, &head); run = false; }
        else if (!run) { head += "%20"; run = true; }
        return head.size() <= bound;
      });
    }
    if (head.size() > bound) return PersonalLinkClean::kRefused;
    if (t.bodyN && head.size() + 6 < bound) AppendBodyHtml(t.body, t.bodyN, &body, bound - head.size() - 6);
  } else {
    const char* s = url + 4;
    size_t len = n - 4;
    for (size_t i = 0; i < len; ++i) if (s[i] == '#') { len = i; break; }
    if (len >= 2 && s[0] == '/' && s[1] == '/') { s += 2; len -= 2; }   // sms://
    size_t q = 0;
    while (q < len && s[q] != '?') ++q;
    const char* bv = nullptr;
    size_t bn = 0;
    bool haveBody = false;
    if (q < len)
      EachField(s + q + 1, len - q - 1, [&](const std::string& name, const char* v, size_t vn) {
        if (name == "body" && !haveBody) { haveBody = true; bv = v; bn = vn; }
      });
    head = "sms:";
    AppendClean(s, q, &head);
    if (head.size() > bound) return PersonalLinkClean::kRefused;
    if (bn && head.size() + 6 < bound) AppendClean(bv, bn, &body, bound - head.size() - 6);
  }
  *out = head;
  if (!body.empty()) { field("body"); *out = head + body; }
  return PersonalLinkClean::kClean;
}

}  // namespace jihad
