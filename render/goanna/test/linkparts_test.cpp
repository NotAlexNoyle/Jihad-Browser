/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/. */
//
// linkparts_test.cpp: the email and phone link reader (JihadLinkParts.h, T-707) against the rules of
// cavekit-email-phone-links.md R2 (Copy Email Address), R3 (Copy Phone Number) and R5 (the message's fields), against
// hostile links (escaped CR/LF and U+2028, %00, bidi and invisible characters, overlong and broken UTF-8, huge
// fields), and the hit test's answer composed from them (JihadHoldAnswer.h): parsed back as JSON, its fields those
// the adapter's schema names, a web link's answer as before T-707, the message's bound. The host alone, no engine:
//
//   g++ -std=gnu++17 -fno-exceptions -fno-rtti -Wall -Wextra -O1 -I render/goanna
//       render/goanna/test/linkparts_test.cpp -o "$SCRATCH/linkparts_test" && "$SCRATCH/linkparts_test"
//
// (from Jihad-Browser/; the daemon's own flags: gnu++17, no exceptions, no RTTI). Exits 0 when every check passes.
#include "JihadHoldAnswer.h"
#include "JihadLinkParts.h"

#include <chrono>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

using jihad::LinkParts;

static int g_fail = 0, g_pass = 0;

#define CHECK(cond, what)                                                         \
  do {                                                                            \
    if (cond) ++g_pass;                                                           \
    else { ++g_fail; fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, what); } \
  } while (0)

static LinkParts Read(const std::string& u) {
  LinkParts p;
  jihad::ReadLinkParts(u.c_str(), u.size(), &p);
  return p;
}

// The copy's text, or "!" and the reason it was refused.
static std::string Copy(const std::string& u) {
  LinkParts p = Read(u);
  std::string t;
  const char* why = jihad::LinkCopyRefused(p, &t);
  return why ? std::string("!") + why : t;
}

static void Eq(const std::string& got, const std::string& want, const char* what) {
  if (got == want) { ++g_pass; return; }
  ++g_fail;
  fprintf(stderr, "FAIL %s\n  got:  [%s]\n  want: [%s]\n", what, got.c_str(), want.c_str());
}

static std::string Join(const std::vector<std::string>& v) {
  std::string s;
  for (size_t i = 0; i < v.size(); ++i) { if (i) s += "|"; s += v[i]; }
  return s;
}

// Valid UTF-8 (the strict form the reader promises: no overlong, no surrogate, nothing past U+10FFFF).
static bool ValidUtf8(const std::string& s) {
  const unsigned char* u = (const unsigned char*)s.data();
  size_t i = 0, n = s.size();
  while (i < n) {
    unsigned char c = u[i];
    if (c < 0x80) { ++i; continue; }
    int need; unsigned char lo = 0x80, hi = 0xBF;
    if (c >= 0xC2 && c <= 0xDF) need = 1;
    else if (c == 0xE0) { need = 2; lo = 0xA0; }
    else if ((c >= 0xE1 && c <= 0xEC) || c == 0xEE || c == 0xEF) need = 2;
    else if (c == 0xED) { need = 2; hi = 0x9F; }
    else if (c == 0xF0) { need = 3; lo = 0x90; }
    else if (c >= 0xF1 && c <= 0xF3) need = 3;
    else if (c == 0xF4) { need = 3; hi = 0x8F; }
    else return false;
    for (int k = 1; k <= need; ++k) {
      if (i + k >= n || u[i + k] < lo || u[i + k] > hi) return false;
      lo = 0x80; hi = 0xBF;
    }
    i += need + 1;
  }
  return true;
}

// No C0, DEL, C1 control or U+2028/U+2029 line break; `allow` lists the C0 ones a field may keep (a body's "\n\t").
static bool NoControl(const std::string& s, const char* allow) {
  for (size_t i = 0; i < s.size(); ++i) {
    unsigned char c = (unsigned char)s[i];
    if ((c < 0x20 && (!c || !strchr(allow, c))) || c == 0x7F) return false;
    if (c == 0xC2 && i + 1 < s.size() && (unsigned char)s[i + 1] >= 0x80 && (unsigned char)s[i + 1] <= 0x9F) return false;
    if (s.compare(i, 3, "\xE2\x80\xA8") == 0 || s.compare(i, 3, "\xE2\x80\xA9") == 0) return false;
  }
  return true;
}

// No bidi or invisible format character (U+200B..200F, U+202A..202E, U+2060..2064, U+2066..2069, U+FEFF), written
// independently of the reader: each code point encoded and looked for.
static bool NoFormat(const std::string& s) {
  static const unsigned kRanges[][2] = {{0x200B, 0x200F}, {0x202A, 0x202E}, {0x2060, 0x2064}, {0x2066, 0x2069},
                                        {0xFEFF, 0xFEFF}};
  for (const auto& r : kRanges)
    for (unsigned cp = r[0]; cp <= r[1]; ++cp) {
      const char e[4] = {(char)(0xE0 | (cp >> 12)), (char)(0x80 | ((cp >> 6) & 0x3F)), (char)(0x80 | (cp & 0x3F)), 0};
      if (s.find(e) != std::string::npos) return false;
    }
  return true;
}

// A strict JSON reader for the hit test's flat answer: an object of string, true/false and integer values. False on
// anything else (a bad escape, a raw control character, a trailing byte). Strings come back decoded (\uXXXX to UTF-8).
static bool ParseAnswer(const std::string& j, std::map<std::string, std::string>* out) {
  size_t i = 0;
  auto ws = [&]() { while (i < j.size() && (j[i] == ' ' || j[i] == '\n')) ++i; };
  auto str = [&](std::string* s) -> bool {
    if (i >= j.size() || j[i] != '"') return false;
    for (++i; i < j.size(); ++i) {
      const unsigned char c = (unsigned char)j[i];
      if (c == '"') { ++i; return true; }
      if (c < 0x20) return false;
      if (c != '\\') { s->push_back((char)c); continue; }
      if (++i >= j.size()) return false;
      const char e = j[i];
      if (e == '"' || e == '\\' || e == '/') s->push_back(e);
      else if (e == 'n') s->push_back('\n');
      else if (e == 't') s->push_back('\t');
      else if (e == 'r') s->push_back('\r');
      else if (e == 'u') {
        if (i + 4 >= j.size()) return false;
        unsigned v = 0;
        for (int k = 1; k <= 4; ++k) {
          const int h = jihad::linkparts_detail::Hex((unsigned char)j[i + k]);
          if (h < 0) return false;
          v = v * 16 + h;
        }
        i += 4;
        if (v >= 0xD800 && v <= 0xDFFF) return false;   // the answer never writes a surrogate
        if (v < 0x80) s->push_back((char)v);
        else if (v < 0x800) { s->push_back((char)(0xC0 | (v >> 6))); s->push_back((char)(0x80 | (v & 0x3F))); }
        else { s->push_back((char)(0xE0 | (v >> 12))); s->push_back((char)(0x80 | ((v >> 6) & 0x3F)));
               s->push_back((char)(0x80 | (v & 0x3F))); }
      } else return false;
    }
    return false;
  };
  ws();
  if (i >= j.size() || j[i++] != '{') return false;
  for (bool first = true;; first = false) {
    ws();
    if (i < j.size() && j[i] == '}' && first) { ++i; break; }
    std::string k, v;
    if (!str(&k)) return false;
    ws();
    if (i >= j.size() || j[i++] != ':') return false;
    ws();
    if (i < j.size() && j[i] == '"') { if (!str(&v)) return false; }
    else if (!j.compare(i, 4, "true")) { v = "true"; i += 4; }
    else if (!j.compare(i, 5, "false")) { v = "false"; i += 5; }
    else {
      const size_t a = i;
      if (i < j.size() && j[i] == '-') ++i;
      while (i < j.size() && j[i] >= '0' && j[i] <= '9') ++i;
      if (i == a) return false;
      v = j.substr(a, i - a);
    }
    if (out->count(k)) return false;
    (*out)[k] = v;
    ws();
    if (i < j.size() && j[i] == ',') { ++i; continue; }
    if (i < j.size() && j[i] == '}') { ++i; break; }
    return false;
  }
  ws();
  return i == j.size();
}

// The fields the adapter's schema names (render/adapter/BrowserAdapter.cpp kJihadHitTestSchema): an answer with any
// other is rejected whole.
static bool SchemaKeys(const std::map<std::string, std::string>& m) {
  static const char* const kNames[] = {"isNull", "isLink", "isImage", "x", "y", "bounds", "element", "title",
                                       "linkText", "linkUrl", "linkTitle", "linkKind", "linkCopy", "linkCopyRefused",
                                       "altText", "imageUrl", "editable", "selected"};
  for (const auto& kv : m) {
    bool ok = false;
    for (const char* n : kNames) ok = ok || kv.first == n;
    if (!ok) return false;
  }
  return true;
}

static void KindAndScheme() {
  CHECK(Read("mailto:a@b.c").kind == LinkParts::kEmail, "mailto: is an email link");
  CHECK(Read("MAILTO:a@b.c").kind == LinkParts::kEmail, "the scheme in any case");
  CHECK(Read("tel:+1555").kind == LinkParts::kTel, "tel: is a phone link");
  CHECK(Read("TeL:+1555").kind == LinkParts::kTel, "TeL: in any case");
  CHECK(Read("sms:+1555").kind == LinkParts::kSms, "sms: is a message link");
  LinkParts p;
  CHECK(!jihad::ReadLinkParts("http://a@b.c/", 13, &p) && p.kind == LinkParts::kOther, "a web link is none of them");
  CHECK(!jihad::ReadLinkParts("mailtox:a@b.c", 13, &p), "mailtox: is not mailto:");
  CHECK(!jihad::ReadLinkParts("tel", 3, &p), "tel with no colon");
  CHECK(!jihad::ReadLinkParts("smsto:+1", 8, &p), "smsto: is another scheme (out of scope)");
  CHECK(!jihad::ReadLinkParts(nullptr, 0, &p), "no address");
  CHECK(!jihad::ReadLinkParts("mailto:a@b.c", 6, &p), "the length given is the length read");
}

// R2: Copy Email Address
static void R2() {
  // first criterion: the address alone, no scheme, no fields
  Eq(Copy("mailto:user@example.com?subject=Hi&body=There"), "user@example.com", "R2.1 no scheme, no fields");
  // second: escapes undone as UTF-8, '+' stays, blanks around dropped
  Eq(Copy("mailto:user%40example.com"), "user@example.com", "R2.2 %40 is @");
  Eq(Copy("mailto:%C3%A9l%C3%A8ve@exemple.fr"), "\xC3\xA9l\xC3\xA8ve@exemple.fr", "R2.2 escaped non-ASCII as written");
  Eq(Copy("mailto:\xC3\xA9l\xC3\xA8ve@exemple.fr"), "\xC3\xA9l\xC3\xA8ve@exemple.fr", "R2.2 unescaped UTF-8 kept");
  Eq(Copy("mailto:user+tag@example.com"), "user+tag@example.com", "R2.2 a + stays a +");
  Eq(Copy("mailto:user%2Btag@example.com"), "user+tag@example.com", "R2.2 an escaped + is a +");
  Eq(Copy("mailto:%20%20a@b.c%20%09"), "a@b.c", "R2.2 blanks around dropped (space, tab)");
  Eq(Copy("mailto:a@b.c,%20,,d@e.f,"), "a@b.c, d@e.f", "R2.2 blank recipients dropped");
  Eq(Copy("mailto:100%@b.c"), "100%@b.c", "a % with no two hex digits stays");
  Eq(Copy("mailto:a%4@b.c"), "a%4@b.c", "a % with one hex digit stays");
  Eq(Copy("mailto:a@b.c%4"), "a@b.c%4", "a % at the end stays");
  // third: a named recipient is its address alone
  Eq(Copy("mailto:Jane%20Doe%20%3Cjane@example.com%3E"), "jane@example.com", "R2.3 Name <a@b.c>");
  Eq(Copy("mailto:%22Doe%2C%20Jane%22%20%3Cjane@example.com%3E,b@c.d"), "jane@example.com, b@c.d",
     "R2.3 a quoted name with an escaped comma is one recipient");
  Eq(Copy("mailto:%3C%20x@y.z%20%3E"), "x@y.z", "R2.3 <a@b.c> blanks inside dropped");
  Eq(Copy("mailto:Name%20%3C%3E"), "!none", "R2.3 an empty <> is no recipient");
  Eq(Copy("mailto:a%3Cb@c.d"), "a<b@c.d", "R2.3 a < with no > is the text as written");
  // fourth: several, in order, at the link's own commas; `to` in any case; not cc/bcc
  Eq(Copy("mailto:a@b.c,d@e.f"), "a@b.c, d@e.f", "R2.4 two in the address part, comma and space");
  Eq(Copy("mailto:a%2Cb@c.d"), "a,b@c.d", "R2.4 an escaped comma belongs to its address");
  Eq(Copy("mailto:a@b.c?to=d@e.f&To=g@h.i,j@k.l&TO=m@n.o"), "a@b.c, d@e.f, g@h.i, j@k.l, m@n.o",
     "R2.4 the address part then each to field, any case, in order");
  Eq(Copy("mailto:?to=only@to.field"), "only@to.field", "R2.4 a recipient named only in to");
  Eq(Copy("mailto:a@b.c?cc=c@c.c&bcc=b@b.b"), "a@b.c", "R2.4 cc and bcc are not copied");
  Eq(Copy("mailto:?%54o=x@y.z"), "x@y.z", "an escaped field name is its name");
  // fifth: no recipient at all
  Eq(Copy("mailto:"), "!none", "R2.5 bare mailto:");
  Eq(Copy("mailto:?subject=Hi&body=There"), "!none", "R2.5 only a subject and a body");
  Eq(Copy("mailto:?cc=a@b.c&bcc=d@e.f"), "!none", "R2.5 only cc and bcc");
  Eq(Copy("mailto:?to=&to=%20"), "!none", "R2.5 blank to fields");
  // sixth: control characters left out, the others copied; none left is told apart
  {
    LinkParts p = Read("mailto:a@b.c,evil%0D%0ABcc:x@y.z,d@e.f");
    std::string t;
    CHECK(!jihad::LinkCopyRefused(p, &t) && t == "a@b.c, d@e.f" && p.leftOut == 1, "R2.6 an escaped CR LF left out");
  }
  Eq(Copy("mailto:a%0A@b.c"), "!unsafe", "R2.6 the only recipient has a line break");
  Eq(Copy("mailto:a%00@b.c"), "!unsafe", "R2.6 %00");
  Eq(Copy("mailto:a%09b@c.d"), "!unsafe", "R2.6 a tab inside");
  Eq(Copy("mailto:a%7F@b.c"), "!unsafe", "R2.6 DEL");
  Eq(Copy("mailto:a%C2%85@b.c"), "!unsafe", "R2.6 a C1 control (NEL)");
  Eq(Copy("mailto:Na%0Ame%20%3Ca@b.c%3E"), "!unsafe", "R2.6 a control in the name leaves the recipient out");
  Eq(Copy("mailto:a@b.c\r\n"), "!unsafe", "raw CR LF (the engine strips them first; left out if not)");
  Eq(Copy("mailto:?to=a%0D@b.c&to=ok@b.c"), "ok@b.c", "R2.6 a to field's unsafe recipient left out");
  // overlong and broken UTF-8: never the character it spells, the recipient left out
  Eq(Copy("mailto:a%C0%8A@b.c"), "!unsafe", "overlong LF");
  Eq(Copy("mailto:a%C0%ACb@c.d"), "!unsafe", "overlong comma: no split, left out");
  Eq(Copy("mailto:a%E0%80%AC@b.c"), "!unsafe", "3-byte overlong comma");
  Eq(Copy("mailto:a%ED%A0%80@b.c"), "!unsafe", "a surrogate");
  Eq(Copy("mailto:a%F4%90%80%80@b.c"), "!unsafe", "past U+10FFFF");
  Eq(Copy("mailto:a%E2%82@b.c"), "!unsafe", "a sequence cut short");
  Eq(Copy("mailto:a%80@b.c"), "!unsafe", "a continuation byte alone");
  Eq(Copy("mailto:a%FF@b.c,ok@b.c"), "ok@b.c", "FF left out, the other copied");
  // F1: U+2028 and U+2029 are line breaks
  Eq(Copy("mailto:a%E2%80%A8b@c.d"), "!unsafe", "R2.6 an escaped U+2028 line separator");
  Eq(Copy("mailto:a%E2%80%A9b@c.d,ok@b.c"), "ok@b.c", "R2.6 an escaped U+2029 paragraph separator left out");
  Eq(Copy("mailto:a\xE2\x80\xA8" "b@c.d"), "!unsafe", "R2.6 a raw U+2028");
  // F2: bidi and invisible format characters leave a recipient out, each range at both ends
  Eq(Copy("mailto:%E2%80%AEmoc.liame@a"), "!unsafe", "U+202E right-to-left override");
  {
    static const char* const kFormat[] = {"%E2%80%8B", "%E2%80%8F", "%E2%80%AA", "%E2%80%AE", "%E2%81%A0", "%E2%81%A4",
                                          "%E2%81%A6", "%E2%81%A9", "%EF%BB%BF"};
    int left = 0;
    for (const char* f : kFormat) left += Copy(std::string("mailto:a") + f + "b@c.d,ok@b.c") == "ok@b.c";
    CHECK(left == 9, "U+200B, 200F, 202A, 202E, 2060, 2064, 2066, 2069, FEFF each leave the recipient out");
  }
  Eq(Copy("mailto:a%E2%80%90b@c.d"), "a\xE2\x80\x90" "b@c.d", "U+2010 (a hyphen) is no format character");
  Eq(Copy("mailto:a%E2%81%A5b@c.d"), "a\xE2\x81\xA5" "b@c.d", "U+2065, between the ranges, is not left out");
  Eq(Copy("mailto:a%E2%80%AFb@c.d"), "a\xE2\x80\xAF" "b@c.d", "U+202F, after the bidi range, is not left out");
  // F3: a comma inside a quoted name or a comment divides nothing; the last <address>, blanks or a comment after it
  Eq(Copy("mailto:\"Doe, John\" <j@d.c>"), "j@d.c", "R2.3 a raw comma in a raw quoted name");
  Eq(Copy("mailto:%22Doe,%20John%22%20%3Cj@d.c%3E,b@c.d"), "j@d.c, b@c.d", "R2.3 a raw comma inside %22 quotes");
  Eq(Copy("mailto:%22a%5C%22b,%20c%22%20%3Cx@y.z%3E,k@l.m"), "x@y.z, k@l.m", "R2.3 an escaped quote stays inside");
  Eq(Copy("mailto:John%20%3Cj@x.com%3E%20(work)"), "j@x.com", "R2.3 a comment after the <address>");
  Eq(Copy("mailto:John%20%3Cj@x.com%3E%20%20"), "j@x.com", "R2.3 blanks after the <address>");
  Eq(Copy("mailto:J%20%3Cj@x.com%3E%20(work,%20home),k@y.z"), "j@x.com, k@y.z", "R2.3 a raw comma in a comment");
  Eq(Copy("mailto:%3Cj@x.com%3E%20(a%3Eb)"), "j@x.com", "R2.3 a '>' in a comment is not the address's");
  Eq(Copy("mailto:%3Cj@x.com%3E%20(was%20%3Ck@y.z%3E)"), "j@x.com", "R2.3 an <address> inside a comment is comment");
  Eq(Copy("mailto:%22a%3Cb%3E%22%20%3Cc@d.e%3E"), "c@d.e", "R2.3 a <...> in a quoted name is not the address");
  Eq(Copy("mailto:%22a@b.c,d@e.f"), "\"a@b.c, d@e.f", "a quote never closed: every raw comma divides");
  Eq(Copy("mailto:(a@b.c,d@e.f"), "(a@b.c, d@e.f", "a parenthesis never closed: every raw comma divides");
  Eq(Copy("mailto:%22Jane%20%3Cj@x.com%3E"), "j@x.com", "a quote never closed: the last <...> still read");
  // F4: the wider blanks around an address
  Eq(Copy("mailto:%C2%A0a@b.c%E3%80%80"), "a@b.c", "no-break space and ideographic space trimmed");
  Eq(Copy("mailto:%E2%80%80%E2%80%8Aa@b.c%E2%80%85"), "a@b.c", "U+2000..U+200A trimmed");
  Eq(Copy("mailto:%E2%80%8Ba@b.c"), "!unsafe", "U+200B is no blank: a format character, left out");
  Eq(Copy("mailto:%C2%A0%20%C2%A0"), "!none", "only blanks: no recipient");
  Eq(Copy("tel:%C2%A0+1555%E3%80%80"), "+1555", "a number's wider blanks trimmed");
  // seventh: the bound, 4096 characters as a card counts them
  {
    std::string local(4096 - 4, 'x');   // "x...x@b.c" is 4096 characters
    Eq(Copy("mailto:" + local + "@b.c"), local + "@b.c", "R2.7 exactly 4096 is copied");
    Eq(Copy("mailto:" + local + "y@b.c"), "!long", "R2.7 4097 is not");
    std::string two = std::string(2047, 'a') + "," + std::string(2047, 'b');   // 2047 + ", " + 2047 = 4096
    Eq(Copy("mailto:" + two), std::string(2047, 'a') + ", " + std::string(2047, 'b'),
       "R2.7 the joining comma and space count, 4096 copied");
    std::string two1 = std::string(2048, 'a') + "," + std::string(2047, 'b');
    Eq(Copy("mailto:" + two1), "!long", "R2.7 one more is past it");
    std::string astral, astralText;
    for (int i = 0; i < 2048; ++i) { astral += "%F0%9F%98%80"; astralText += "\xF0\x9F\x98\x80"; }   // U+1F600: two each
    Eq(Copy("mailto:" + astral), astralText, "R2.7 2048 characters past U+FFFF are 4096 as a card counts: copied");
    Eq(Copy("mailto:" + astral + "a"), "!long", "R2.7 and one more is past it");
  }
}

// R3: Copy Phone Number
static void R3() {
  Eq(Copy("tel:+1-201-555-0123"), "+1-201-555-0123", "R3.1 the number as written");
  Eq(Copy("tel:+1-201-555-0123;ext=1234;isub=99"), "+1-201-555-0123", "R3.1 no parameters");
  Eq(Copy("tel:%2B1%20(201)%20555.0123"), "+1 (201) 555.0123", "R3.1 escapes undone, separators kept");
  Eq(Copy("tel:7042;phone-context=example.com"), "7042", "R3.1 a local number without its context");
  Eq(Copy("tel:*100#"), "*100#", "a dial-pad # stays");
  Eq(Copy("tel:+1555?x=y"), "+1555", "a query is not the number");
  Eq(Copy("TEL:%20+1555%20"), "+1555", "blanks around dropped");
  // second: sms numbers, no body, no number's parameters, several joined
  Eq(Copy("sms:+15551234?body=Hi%20there"), "+15551234", "R3.2 an sms number without the body");
  Eq(Copy("sms:+15551234;via=x,+16661234?body=a"), "+15551234, +16661234", "R3.2 several, no parameters");
  Eq(Copy("sms:%2B1555,%20,+1666"), "+1555, +1666", "R3.2 escapes undone, blank numbers dropped");
  Eq(Copy("sms://+1555"), "+1555", "sms:// written by a page");
  Eq(Copy("sms:+1555#x?body=y"), "+1555", "F9: a '#' ends an sms: link, number and all");
  Eq(Read("sms:+1555#x?body=y").body, "", "F9: the fragment's ?body= is the fragment's");
  Eq(Read("sms:+1555?body=y#z").body, "y", "F9: a fragment after the body");
  // third: no number
  Eq(Copy("tel:"), "!none", "R3.3 tel:");
  Eq(Copy("tel://"), "!none", "R3.3 tel://");
  Eq(Copy("tel:;ext=1"), "!none", "R3.3 only a parameter");
  Eq(Copy("sms:?body="), "!none", "R3.3 sms:?body=");
  Eq(Copy("sms:?&body="), "!none", "R3.3 sms:?&body=");
  Eq(Copy("sms:"), "!none", "R3.3 sms:");
  Eq(Copy("sms:;x=y?body=a"), "!none", "R3.3 a number that is only its parameters");
  Eq(Copy("tel:+1%0A555"), "!unsafe", "R3.3 an escaped line break in a tel number");
  Eq(Copy("tel:+1%00555"), "!unsafe", "R3.3 %00 in a tel number");
  {
    LinkParts p = Read("sms:+1%00555,+1666");
    std::string t;
    CHECK(!jihad::LinkCopyRefused(p, &t) && t == "+1666" && p.leftOut == 1, "R3.3 an sms number with %00 left out");
  }
  Eq(Copy("sms:+1%C0%AC555"), "!unsafe", "overlong comma in a number");
  // fourth: the bound
  Eq(Copy("tel:" + std::string(4096, '5')), std::string(4096, '5'), "R3.4 4096 digits copied");
  Eq(Copy("tel:" + std::string(4097, '5')), "!long", "R3.4 4097 digits not");
  Eq(Copy("sms:" + std::string(2047, '5') + "," + std::string(2048, '6')), "!long", "R3.4 numbers together past it");
}

// R5: the message's fields (and the sms body of R6)
static void R5() {
  LinkParts p = Read("mailto:a@b.c,d@e.f?to=g@h.i&cc=c1@x.y,c2@x.y&CC=c3@x.y&bcc=b1@x.y&BCC=Bob%20%3Cb2@x.y%3E"
                     "&Subject=Hello%20%C3%A9t%C3%A9+%26%20more&body=Line%201%0D%0ALine%202%0ALine%203%0D"
                     "&attach=/etc/passwd&from=evil@x.y&in-reply-to=%3Cid%3E&subject=second&body=second");
  Eq(Join(p.to), "a@b.c|d@e.f|g@h.i", "R5.1/R5.2 recipients in To");
  Eq(Join(p.cc), "c1@x.y|c2@x.y|c3@x.y", "R5.2 cc fields added in order, any case");
  Eq(Join(p.bcc), "b1@x.y|b2@x.y", "R5.2 bcc fields, a named one as its address");
  Eq(p.subject, "Hello \xC3\xA9t\xC3\xA9+& more", "R5.1 subject: escapes as UTF-8, + stays, first one kept");
  Eq(p.body, "Line 1\nLine 2\nLine 3\n", "R5.1 body: line breaks kept (CR LF, LF, CR), first one kept");
  CHECK(p.leftOut == 0, "nothing left out");
  // R5.4: the five fields only; anything else is nowhere in the parts
  const std::string all = Join(p.to) + Join(p.cc) + Join(p.bcc) + p.subject + p.body;
  CHECK(all.find("passwd") == std::string::npos && all.find("evil") == std::string::npos &&
        all.find("<id>") == std::string::npos, "R5.4 attach, from, in-reply-to dropped");
  // R5.3: a bare mailto: is an empty new message
  LinkParts bare = Read("mailto:");
  CHECK(bare.kind == LinkParts::kEmail && bare.to.empty() && bare.cc.empty() && bare.bcc.empty() &&
        bare.subject.empty() && bare.body.empty(), "R5.3 bare mailto: has no part");
  // control characters: a subject is one line; a body keeps line breaks and tabs only
  Eq(Read("mailto:?subject=a%0D%0Ab%00c%09d").subject, "a b c d", "subject: a run of controls is one space");
  Eq(Read("mailto:?body=a%00b%09c%07d%C2%85e%7Ff").body, "ab\tcdef", "body: NUL, BEL, C1, DEL dropped; tab kept");
  Eq(Read("mailto:?body=%C0%8A").body, "\xEF\xBF\xBD\xEF\xBF\xBD", "body: an overlong LF is no line break");
  Eq(Read("mailto:?body=%E2%9C%93").body, "\xE2\x9C\x93", "body: UTF-8 undone");
  Eq(Read("mailto:?subject=a%E2%80%A8b%E2%80%A9%0Ac").subject, "a b c", "F1: U+2028/2029 in a subject: a space");
  Eq(Read("mailto:?body=a%E2%80%A8b%E2%80%A9c").body, "a\nb\nc", "F1: U+2028/2029 in a body: a line break");
  Eq(Read("mailto:?body=1+1").body, "1+1", "R5.1 a body's + stays a +");
  Eq(Read("mailto:?body=a=b%3Dc").body, "a=b=c", "body: '=' after the first is the value's");
  Eq(Read("mailto:a@b.c?body=x#frag").body, "x", "a '#' ends the link");
  Eq(Read("mailto:?SUBJECT=Caps&BODY=Caps").subject + Read("mailto:?SUBJECT=Caps&BODY=Caps").body, "CapsCaps",
     "field names in capitals");
  Eq(Read("mailto:?subject&body=x").subject, "", "a field with no '=' is empty");
  // sms body (R6's handoff reads it here too)
  LinkParts s = Read("sms:+1555,+1666?body=Hi%20there%0Ayou&Body=second");
  Eq(Join(s.numbers), "+1555|+1666", "sms numbers");
  Eq(s.body, "Hi there\nyou", "sms body, line break kept, first kept");
  Eq(Read("sms:+1555?&body=x").body, "x", "sms:?&body=");
  Eq(Read("tel:+1555?body=x").body, "", "a tel link has no body");
}

static jihad::HoldFacts Facts(const std::string& href, const std::string& text = "", const std::string& img = "",
                              const std::string& alt = "") {
  jihad::HoldFacts f;
  f.x = 10; f.y = 20; f.tag = "A"; f.href = href; f.linkText = text; f.imgSrc = img; f.imgAlt = alt;
  return f;
}

// The answer as JSON, parsed back; empty map when it does not parse or has a field the schema does not name.
static std::map<std::string, std::string> Parsed(const std::string& json) {
  std::map<std::string, std::string> m;
  if (!ParseAnswer(json, &m) || !SchemaKeys(m) || !ValidUtf8(json)) { m.clear(); m["!"] = json.substr(0, 120); }
  return m;
}

// F7: the hit test's answer (JihadHoldAnswer.h)
static void Answer() {
  // a web link's and an image's answer, byte for byte the answer before T-707
  Eq(jihad::HoldAnswerJson(Facts("https://e.com/a?b=\"c\"", "Hi \"you\"\n"), false),
     "{\"isNull\":false,\"x\":10,\"y\":20,\"isLink\":true,\"isImage\":false,\"editable\":false,\"element\":\"A\","
     "\"linkUrl\":\"https://e.com/a?b=\\\"c\\\"\",\"linkText\":\"Hi \\\"you\\\"\\u000a\"}", "a web link's answer as before");
  Eq(jihad::HoldAnswerJson(Facts("https://e.com/", "", "https://e.com/i.png", "alt"), false),
     "{\"isNull\":false,\"x\":10,\"y\":20,\"isLink\":true,\"isImage\":true,\"editable\":false,\"element\":\"A\","
     "\"linkUrl\":\"https://e.com/\",\"imageUrl\":\"https://e.com/i.png\",\"altText\":\"alt\"}", "an image in a web link");
  Eq(jihad::HoldAnswerJson(Facts("https://e.com/", "Hi"), true),
     "{\"isNull\":false,\"x\":10,\"y\":20,\"isLink\":false,\"isImage\":false,\"editable\":false,\"element\":\"A\","
     "\"linkUrl\":\"https://e.com/\",\"linkText\":\"Hi\"}", "withheld: the flags false, the rest kept");
  {
    jihad::HoldFacts f = Facts("", "", "https://e.com/i.png");
    f.tag = "IMG";
    f.editable = false;
    Eq(jihad::HoldAnswerJson(f, false),
       "{\"isNull\":false,\"x\":10,\"y\":20,\"isLink\":false,\"isImage\":true,\"editable\":false,\"element\":\"IMG\","
       "\"imageUrl\":\"https://e.com/i.png\"}", "an image alone");
  }
  {
    std::string longUrl = "https://e.com/" + std::string(5000, 'x');
    const std::string a = jihad::HoldAnswerJson(Facts(longUrl), false);
    CHECK(a.find(std::string(4096 - 14, 'x') + "\"") != std::string::npos && a.find("linkKind") == std::string::npos,
          "a web address cut at 4096 bytes, no T-707 field");
  }
  // an email link with every field: the three fields, parsed back
  {
    const std::string u = "mailto:jane@example.com,Bob%20%3Cbob@example.org%3E?To=x@example.net&cc=c@example.com"
                          "&BCC=b@example.com&Subject=Hello&body=Line%201%0D%0ALine%202&attach=/etc/passwd";
    auto m = Parsed(jihad::HoldAnswerJson(Facts(u, "Mail us"), false));
    Eq(m["linkKind"], "email", "mailto: linkKind");
    Eq(m["linkCopy"], "jane@example.com, bob@example.org, x@example.net", "mailto: linkCopy, parsed back");
    // T-712: linkUrl is the address the Email app is handed (the addresses alone, attach dropped, the body as markup)
    CHECK(!m.count("linkCopyRefused") && m["linkText"] == "Mail us" && m["isLink"] == "true" &&
          m["linkUrl"] == "mailto:jane@example.com,bob@example.org,x@example.net?cc=c@example.com&bcc=b@example.com"
                          "&subject=Hello&body=Line%201%3Cbr%3ELine%202",
          "mailto: the link's own fields kept, linkUrl cleaned");
    auto w = Parsed(jihad::HoldAnswerJson(Facts(u, "Mail us"), true));
    CHECK(w["isLink"] == "false" && w["linkKind"] == "email" && w["linkCopy"] == m["linkCopy"],
          "withheld mailto: flags false, the three fields kept for the card");
  }
  // the JSON round trip of a quote and a backslash, and '+'
  Eq(Parsed(jihad::HoldAnswerJson(Facts("mailto:%22a%5C%22@b.c"), false))["linkCopy"], "\"a\\\"@b.c",
     "mailto:%22a%5C%22@b.c round trip");
  Eq(Parsed(jihad::HoldAnswerJson(Facts("mailto:a+1@b.c?body=1+1"), false))["linkCopy"], "a+1@b.c", "a + round trip");
  Eq(Parsed(jihad::HoldAnswerJson(Facts("mailto:%C3%A9@b.c"), false))["linkCopy"], "\xC3\xA9@b.c", "UTF-8 round trip");
  // a tel: link with parameters, an sms: link with a body
  {
    auto t = Parsed(jihad::HoldAnswerJson(Facts("tel:+1-201-555-0123;ext=1234"), false));
    CHECK(t["linkKind"] == "tel" && t["linkCopy"] == "+1-201-555-0123", "tel: kind and copy without its parameters");
    auto s = Parsed(jihad::HoldAnswerJson(Facts("sms:+15551234,+15556789?body=On%20my%20way"), false));
    CHECK(s["linkKind"] == "sms" && s["linkCopy"] == "+15551234, +15556789", "sms: kind and the numbers, no body");
  }
  // the reasons
  Eq(Parsed(jihad::HoldAnswerJson(Facts("mailto:?subject=Hi"), false))["linkCopyRefused"], "none", "refused: none");
  Eq(Parsed(jihad::HoldAnswerJson(Facts("tel:%0A"), false))["linkCopyRefused"], "unsafe", "refused: unsafe");
  Eq(Parsed(jihad::HoldAnswerJson(Facts("tel:" + std::string(5000, '5')), false))["linkCopyRefused"], "long",
     "refused: long");
  CHECK(!Parsed(jihad::HoldAnswerJson(Facts("mailto:?subject=Hi"), false)).count("linkCopy"), "no linkCopy when refused");
  // F8: a list inside the bound beside a long link and image: the link's words give way first, never linkUrl
  {
    // one recipient of n x U+4E2D (3 bytes each, inside the 4096-character bound throughout) beside a 4096-byte
    // linkUrl, a 4096-byte imageUrl and 256 bytes of alt text: find the first n whose copy fits only once the link's
    // words give way, and the first n that does not fit even without them
    const std::string img = "https://e.com/" + std::string(5000, 'i'), alt(300, 'a'), words(300, 'w');
    auto href = [](int n) { std::string h = "mailto:"; for (int i = 0; i < n; ++i) h += "%E4%B8%AD"; return h + "@b.c"; };
    const size_t field = strlen(",\"linkText\":\"\"") + 256;
    int squeezeN = -1, longN = -1;
    for (int n = 2000; n < 4000 && longN < 0; n += 1) {
      const std::string bare = jihad::HoldAnswerJson(Facts(href(n), "", img, alt), false);
      const bool copied = Parsed(bare).count("linkCopy") != 0;
      if (squeezeN < 0 && copied && bare.size() + field > jihad::kHoldAnswerMax) squeezeN = n;
      if (!copied) longN = n;
    }
    CHECK(squeezeN > 0 && longN > squeezeN, "F8: both sizes found inside the bound");
    const std::string a = jihad::HoldAnswerJson(Facts(href(squeezeN), words, img, alt), false);
    auto m = Parsed(a);
    CHECK(a.size() <= jihad::kHoldAnswerMax && m.count("linkCopy") && jihad::Utf16Length(m["linkCopy"]) ==
          (size_t)squeezeN + 4, "F8: the copy given whole, the answer inside one message");
    CHECK(m["linkUrl"].size() == 4096 && m["imageUrl"].size() == 4096 && m["altText"].size() == 256,
          "F8: linkUrl, imageUrl and altText untouched (linkUrl only ever cut at 4096)");
    CHECK(m["linkText"].size() < 256, "F8: the link's words cut to make room");
    const std::string b = jihad::HoldAnswerJson(Facts(href(longN), words, img, alt), false);
    auto mb = Parsed(b);
    CHECK(mb["linkCopyRefused"] == "long" && mb["linkText"] == std::string(256, 'w') && b.size() <= jihad::kHoldAnswerMax,
          "F8: too long even without the words: refused as long, the words kept whole");
    const std::string c = jihad::HoldAnswerJson(Facts(href(longN - 1), words, img, alt), false);
    CHECK(Parsed(c).count("linkCopy") && !Parsed(c).count("linkText") && c.size() <= jihad::kHoldAnswerMax,
          "F8: one character less: the words given way entirely, the copy kept");
  }
}

// Hostile and huge: invariants under random links, and time stays linear
static void Hostile() {
  uint32_t seed = 12345;
  auto rnd = [&seed]() { seed = seed * 1103515245u + 12345u; return (seed >> 16) & 0x7FFF; };
  static const char* const kBits[] = {"%0D", "%0A", "%00", "%C0%8A", "%C0%AC", "%E2%82", "%ED%A0%80", "%F4%90%80%80",
                                      "%80", "%FF", "%2C", "%3C", "%3E", "%22", "%5C", ",", "?", "&", "=", "#", ";",
                                      "to=", "cc=", "body=", "subject=", "%20", " ", "+", "@", "a", "b", "%C3%A9",
                                      "%F0%9F%98%80", "\\", "\"", "%C2%85", "%7F", "%", "%4", "\x01", "\xC3", "\xFF"};
  const size_t nb = sizeof kBits / sizeof kBits[0];
  static const char* const kSchemes[] = {"mailto:", "tel:", "sms:", "MAILTO:", "tel://", "sms://"};
  int bad = 0, answers = 0;
  for (int round = 0; round < 20000; ++round) {
    std::string u = kSchemes[rnd() % 6];
    const int parts = rnd() % 24;
    for (int k = 0; k < parts; ++k) u += kBits[rnd() % nb];
    LinkParts p = Read(u);
    std::string t;
    const char* why = jihad::LinkCopyRefused(p, &t);
    bool ok = p.kind != LinkParts::kOther && ValidUtf8(t) && NoControl(t, "") && ValidUtf8(p.subject) &&
              NoControl(p.subject, "") && ValidUtf8(p.body) && NoControl(p.body, "\n\t") &&
              (why ? t.empty() : !t.empty() && jihad::Utf16Length(t) <= jihad::kLinkCopyMax);
    for (const auto* list : {&p.to, &p.cc, &p.bcc, &p.numbers})
      for (const std::string& r : *list)
        ok = ok && !r.empty() && ValidUtf8(r) && NoControl(r, "") && NoFormat(r) && r.front() != ' ' &&
             r.back() != ' ';
    ok = ok && NoFormat(t);
    // the hit test's answer for it: parses, names only the schema's fields, inside one message, the copy as read
    // (for a link the engine could give: its href is converted from UTF-16, so always valid UTF-8; raw broken bytes
    // above test the reader alone)
    if (ValidUtf8(u)) {
      ++answers;
      const std::string a = jihad::HoldAnswerJson(Facts(u, "w\"\\\n"), (round & 1) != 0);
      std::map<std::string, std::string> m;
      ok = ok && ParseAnswer(a, &m) && SchemaKeys(m) && ValidUtf8(a) && a.size() <= jihad::kHoldAnswerMax &&
           m.count("linkKind") && (why ? m["linkCopyRefused"] == why && !m.count("linkCopy")
                                       : m["linkCopy"] == t && !m.count("linkCopyRefused"));
    }
    if (!ok && bad++ < 5) fprintf(stderr, "FAIL hostile invariant on [%s]\n", u.c_str());
  }
  CHECK(bad == 0, "20000 random hostile links: copy, subject, body and every recipient valid UTF-8, no control or "
                  "format character; each answer parses, inside the schema and one message");
  CHECK(answers > 5000, "enough random links reached the answer");
  fprintf(stderr, "%d random answers parsed\n", answers);

  // huge fields: a 4 MB body, 200000 recipients, 1 MB of escapes; each read stays fast and bounded
  auto ms = [](std::chrono::steady_clock::time_point a) {
    return (long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - a).count();
  };
  std::string huge = "mailto:a@b.c?body=";
  for (int i = 0; i < 1 << 20; ++i) huge += "x%0A";   // 4 MB of text, a million line breaks
  auto t0 = std::chrono::steady_clock::now();
  LinkParts hp = Read(huge);
  std::string ht;
  CHECK(!jihad::LinkCopyRefused(hp, &ht) && ht == "a@b.c" && hp.body.size() == (size_t)(2 << 20),
        "a 4 MB body: the address still copied, the body read whole");
  std::string many = "mailto:";
  for (int i = 0; i < 200000; ++i) many += "a@b.c,";
  LinkParts mp = Read(many);
  std::string mt;
  const char* mw = jihad::LinkCopyRefused(mp, &mt);
  CHECK(mw && !strcmp(mw, "long") && mt.empty() && mp.past && mp.to.size() == 585,
        "200000 recipients: past the bound, collection stopped at what fits (5 + 584 x 7 = 4093 characters)");
  std::string esc = "tel:";
  for (int i = 0; i < 1 << 18; ++i) esc += "%C0%8A";
  LinkParts ep = Read(esc);
  std::string et;
  const char* ew = jihad::LinkCopyRefused(ep, &et);
  CHECK(ew && !strcmp(ew, "unsafe") && et.empty(), "1.5 MB of overlong line breaks: unsafe, nothing copied");
  const long took = ms(t0);
  fprintf(stderr, "huge fields read in %ld ms\n", took);
  CHECK(took < 5000, "the huge links read in linear time");
}

int main() {
  KindAndScheme();
  R2();
  R3();
  R5();
  Answer();
  Hostile();
  fprintf(stderr, "%d passed, %d failed\n", g_pass, g_fail);
  return g_fail ? 1 : 0;
}
