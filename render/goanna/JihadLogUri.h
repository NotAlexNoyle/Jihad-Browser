/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/. */
//
// JihadLogUri.h: an address as the daemon's log shows it (2026-11-28, T-686, cavekit-login-autofill.md R5).
//
// The login sweep found its test passwords in every shell's daemon log: a login form sent by GET puts the username and
// password in the address's query, and the log wrote the whole address (openUrl, link clicked, the content nav's
// re-drive, load done, titleAndUrl). The log never holds what a person types, so every address it writes goes through
// LogUri: the query and the fragment are cut to their length (a search's words, a form's fields, an OAuth token in the
// fragment), and so is a user:password@ before the host. The card, the engine and the history still get the whole
// address; this is the log's copy only. Kept whole: about: (the browser's own pages; their queries are the browser's,
// about:logins?filter=HOST is what a finger script waits for) and an address with no query, fragment or user part.
// A data: or javascript: address is a page's or a person's text from its first character: its scheme and length only.
// A mailto:, tel: or sms: address is a person's from its first character (an address, a number, a subject, a body:
// cavekit-email-phone-links.md R7): its scheme and length only, as a data: address.
#pragma once
#include <cstring>
#include <string>
#include <strings.h>

namespace jihad {

// "mailto", "tel" or "sms" for an address of one of those schemes (in any case), else nullptr: the links that open
// the system's Email, Phone and Messaging apps and are never pages (T-711, T-713)
inline const char* PersonalLinkScheme(const char* u) {
  if (!u) return nullptr;
  if (!strncasecmp(u, "mailto:", 7)) return "mailto";
  if (!strncasecmp(u, "tel:", 4)) return "tel";
  if (!strncasecmp(u, "sms:", 4)) return "sms";
  return nullptr;
}

inline std::string LogUri(const char* u) {
  if (!u) return "(null)";
  const size_t n = strlen(u);
  if (!strncmp(u, "about:", 6)) return n > 300 ? std::string(u, 300) + "..." : std::string(u);
  if (const char* k = PersonalLinkScheme(u)) {
    const size_t at = strlen(k) + 1;
    return std::string(k) + ":<" + std::to_string(n - at) + " bytes>";
  }
  if (!strncmp(u, "data:", 5) || !strncmp(u, "javascript:", 11)) {
    const char* c = strchr(u, ':');
    return std::string(u, c - u + 1) + "<" + std::to_string(n - (c - u + 1)) + " bytes>";
  }
  const size_t cut = strcspn(u, "?#");
  std::string head(u, cut);
  // a user:password@ before the host: in the authority (between "//" and the next '/'), the last '@'
  const size_t s = head.find("://");
  if (s != std::string::npos) {
    const size_t a = s + 3, slash = head.find('/', a);
    const size_t at = head.rfind('@', slash == std::string::npos ? std::string::npos : slash);
    if (at != std::string::npos && at >= a && (slash == std::string::npos || at < slash))
      head.replace(a, at - a, "<" + std::to_string(at - a) + " bytes>");
  }
  if (head.size() > 300) head = head.substr(0, 300) + "...";
  if (cut < n) head += std::string(1, u[cut]) + "<" + std::to_string(n - cut - 1) + " bytes>";
  return head;
}
inline std::string LogUri(const std::string& u) { return LogUri(u.c_str()); }

}  // namespace jihad
