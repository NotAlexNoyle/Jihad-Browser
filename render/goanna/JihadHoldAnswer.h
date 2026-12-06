/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/. */
//
// JihadHoldAnswer.h: the hit test's answer to a hold, as the card gets it (2026-12-06, T-707). GoannaRenderPage's
// HitTestAt finds what is under the finger in the engine and hands it here as UTF-8; this composes the JSON, so the
// host test (render/goanna/test/linkparts_test.cpp) proves the answer itself: a web link's answer as it was before
// T-707, an email or phone link's three fields, the withheld answer, the message's bound.
//
// The answer travels in one YAP message to the adapter, which checks it against its own schema (BrowserAdapter.cpp
// kJihadHitTestSchema): a field the schema does not name and the whole answer is rejected, and the card gets an empty
// one (round 11 of the image menu: an "imageUrlCut" field, and a hold on a long data: image raised the page's menu).
#pragma once
#include "JihadLinkParts.h"
#include <cstdio>
#include <cstring>
#include <string>

namespace jihad {

// The two addresses whole up to 4096 bytes (the clipboard's bound, cavekit-image-menu.md R3; the answer stays far
// inside a message's 16 KB): they were cut at 512 and the cards opened, shared and copied the cut ones as if whole (a
// signed address of a content network is longer; the review of 2026-11-30). One cut even so is 4096 bytes long, and a
// card takes an address of that length for incomplete. No field says so (the schema, above).
static const size_t kHoldAddressMax = 4096;
static const size_t kHoldWordsMax = 256;     // a link's words, an image's alt text
// One YAP message is 16384 bytes, a few of them its header; a string that does not fit is sent EMPTY, and an empty
// answer raises no menu at all.
static const size_t kHoldAnswerMax = 16000;

// JSON string escape for the answer (quotes, backslash, control characters as \u00XX), the input read to its first NUL
// (as the engine's C string was) and cut at maxLen bytes, never inside a UTF-8 sequence (pbnjson would reject the whole
// document). The values are a page's (href, alt, text), so this is load-bearing, not cosmetic.
inline void JsonEscape(const std::string& in, std::string* out, size_t maxLen) {
  const char* s = in.c_str();
  size_t n = strlen(s);
  if (n > maxLen) {
    n = maxLen;
    while (n > 0 && ((unsigned char)s[n] & 0xC0) == 0x80) --n;
  }
  for (size_t i = 0; i < n; ++i) {
    const unsigned char c = (unsigned char)s[i];
    switch (c) {
      case '"':  out->append("\\\""); break;
      case '\\': out->append("\\\\"); break;
      default:
        if (c < 0x20) { char b[8]; snprintf(b, sizeof b, "\\u%04x", c); out->append(b); }
        else out->push_back((char)c);
    }
  }
}

// What the engine found under the finger, as UTF-8.
struct HoldFacts {
  int x = 0, y = 0;
  bool editable = false;
  std::string tag;        // the element's tag name
  std::string href;       // the nearest link's whole address, or ""
  std::string linkText;   // its words
  std::string imgSrc;     // the image's source shown, or ""
  std::string imgAlt;     // its alt text
};

// The answer. withheld: the page listens for the hold (T-690), so isLink and isImage are false and the rest is kept for
// the card to remember. An email or phone link adds (T-707, cavekit-email-phone-links.md R1-R3) linkKind ("email",
// "tel", "sms") and either linkCopy (what Copy Email Address or Copy Phone Number puts on the clipboard) or
// linkCopyRefused ("none", "unsafe", "long": JihadLinkParts.h LinkCopyRefused). A web link's answer is as it was.
inline std::string HoldAnswerJson(const HoldFacts& f, bool withheld) {
  char buf[160];
  snprintf(buf, sizeof buf, "{\"isNull\":false,\"x\":%d,\"y\":%d,\"isLink\":%s,\"isImage\":%s,\"editable\":%s,\"element\":\"",
           f.x, f.y, !withheld && !f.href.empty() ? "true" : "false", !withheld && !f.imgSrc.empty() ? "true" : "false",
           f.editable ? "true" : "false");
  std::string out(buf);
  JsonEscape(f.tag, &out, 32);
  out += "\"";
  LinkParts parts;
  const char* refused = nullptr;
  const bool linkKind = !f.href.empty() && ReadLinkParts(f.href.data(), f.href.size(), &parts);
  // T-712 (cavekit-email-phone-links.md R5): an email or phone link's linkUrl is the address its app is given (Send
  // Email, Call, Send Message open it), shorter than 4096 bytes so a card takes it for whole. One that cannot be
  // given in that (its recipients, subject or number alone past it) is cut at 4096 as before: the card says so.
  std::string clean;
  if (linkKind && CleanPersonalLink(f.href.data(), f.href.size(), kHoldAddressMax - 1, &clean) != PersonalLinkClean::kClean)
    clean.clear();
  if (!f.href.empty()) {
    out += ",\"linkUrl\":\"";
    JsonEscape(clean.empty() ? f.href : clean, &out, kHoldAddressMax);
    out += "\"";
  }
  std::string text, tail, kind, copy;   // the link's words apart: they are what gives way to the copy
  if (!f.linkText.empty()) JsonEscape(f.linkText, &text, kHoldWordsMax);
  if (!f.imgSrc.empty()) { tail += ",\"imageUrl\":\""; JsonEscape(f.imgSrc, &tail, kHoldAddressMax); tail += "\""; }
  if (!f.imgAlt.empty()) { tail += ",\"altText\":\"";  JsonEscape(f.imgAlt, &tail, kHoldWordsMax);  tail += "\""; }
  if (linkKind) {
    kind = parts.kind == LinkParts::kEmail ? ",\"linkKind\":\"email\""
         : parts.kind == LinkParts::kTel   ? ",\"linkKind\":\"tel\"" : ",\"linkKind\":\"sms\"";
    std::string plain;
    refused = LinkCopyRefused(parts, &plain);
    if (!refused) JsonEscape(plain, &copy, plain.size());   // no control character, no NUL: never cut, never \u
  }
  // The copy inside one message (kHoldAnswerMax). A list inside the clipboard's bound may still not fit beside a long
  // link and image: the link's words are cut first, to nothing if need be (a card's title or share text, the copy is
  // what the hold is for); then the copy is refused as "long". Never linkUrl: a card takes an address shorter than
  // 4096 bytes for whole, and would open or share a cut mailto: as the link.
  bool words = !f.linkText.empty();   // the linkText field written, as before T-707
  if (linkKind && !refused) {
    const size_t fixed = out.size() + tail.size() + kind.size() + copy.size() + strlen(",\"linkCopy\":\"\"}");
    const size_t field = strlen(",\"linkText\":\"\"");
    const std::string whole = text;
    size_t cut = f.linkText.size() < kHoldWordsMax ? f.linkText.size() : kHoldWordsMax;
    while (words && fixed + field + text.size() > kHoldAnswerMax) {
      if (cut == 0) { words = false; break; }   // cut to nothing: the field left out
      text.clear();
      JsonEscape(f.linkText, &text, --cut);
    }
    if (fixed + (words ? field + text.size() : 0) > kHoldAnswerMax) {   // too long even without them
      refused = "long";
      words = !f.linkText.empty();
      text = whole;
    }
  }
  if (words) { out += ",\"linkText\":\""; out += text; out += "\""; }
  out += tail;
  out += kind;
  if (linkKind) {
    if (refused) { out += ",\"linkCopyRefused\":\""; out += refused; out += "\""; }
    else         { out += ",\"linkCopy\":\"";        out += copy;    out += "\""; }
  }
  out += "}";
  return out;
}

}  // namespace jihad
