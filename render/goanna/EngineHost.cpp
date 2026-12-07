/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Jihad Browser — Goanna embedding runtime host (T-013). See EngineHost.h.
 */
#include "EngineHost.h"

#include "nsXULAppAPI.h"             // XRE_InitEmbedding2 / XRE_TermEmbedding
#include "nsIFile.h"
#include "nsIWebBrowser.h"
#include "nsComponentManagerUtils.h" // do_CreateInstance
#include "nsXPCOM.h"                  // NS_NewNativeLocalFile
#include "nsStringGlue.h"            // nsCString / nsDependentCString (frozen API)
#include "nsIPrefBranch.h"           // default mobile prefs
#include "nsIStyleSheetService.h"    // menu rollover highlight (no native theme here)
#include "nsIIOService.h"            //  ... its data: URI
#include "nsServiceManagerUtils.h"   // do_GetService
#include "nsThreadUtils.h"           // NS_IsMainThread
#include "DialogService.h"           // InstallDialogService (dialog interception)
#include "DownloadService.h"         // InstallDownloadService (download handoff)
#include "JihadUserAgent.h"          // JIHAD_USER_AGENT (shared UA string)
// the clock hold's switch (T-500, jihad.cpu.hold), read by JihadBrowserServer.cpp's hold; defined here so
// the desktop tests, which link this file and not the server, link (T-387)
bool gJihadClockHoldEnabled = true;
bool gJihadViewportFollow = true;     // T-499: the layout viewport follows a page's overflow (jihad.viewport.followOverflow); BrowserPageGoanna.cpp reads it
#include "JihadRuntimePaths.h"       // the ONE runtime-state dir (T-057 / R8)
#include <sys/stat.h>               // chmod (menu highlight sheet)
#include <dirent.h>                 // bundle fingerprint (stale startup cache)
#include <vector>                   // the browser's process groups (the memory guard)
#include <time.h>
#include <stdio.h>                  // the system clipboard file (JihadWriteSystemClipboard)
#include <stdint.h>
#include <unistd.h>                 // access (bundled child-process loader probe)
#include "JihadCrashReport.h"        // re-arm the fatal-signal dump after engine init
#include "EngineCompat.h"           // the engine's jihad_* exports: which optional ones are present
#include "nsIObserver.h"             // per-domain UA override (http-on-modify-request)
#include "nsIObserverService.h"
#include "nsIDirectoryService.h"     // nsIDirectoryServiceProvider (profile dir — cookie persistence)
#include "nsIXULAppInfo.h"           // app identity: the add-on compatibility contract
#include "nsIXULRuntime.h"
#include "nsIPlatformInfo.h"
#include "nsXPCOMCIDInternal.h"      // XULAPPINFO_SERVICE_CONTRACTID / XULRUNTIME_…
#include "nsIComponentRegistrar.h"   // RegisterFactory (override the stock app-info)
#include "nsIFactory.h"
#include "nsServiceManagerUtils.h"
#include "nsIInterfaceRequestorUtils.h"
#include "nsIComponentManager.h"     // GetClassObject (evict the stock app-info factory)  // do_GetService (app-info readback probe)
#include "nsIHttpChannel.h"
#include "nsIConsoleService.h"       // chrome-JS error visibility (T-067 / R6)
#include "nsIConsoleListener.h"
#include "nsIScriptError.h"
#include "nsIURI.h"
#include "nsISupportsImpl.h"         // NS_IMPL_ISUPPORTS
#ifndef JIHAD_OFFSCREEN_ONLY
#include <gdk/gdk.h>                 // gdk_display_get_default (widget-probe display guard)
#endif
#include <string>
#include <cstring>                   // strstr/strchr for JihadPerDomainUaForUrl
#include <algorithm>                 // std::min for the kernel-formula memory estimate (T-634)
#include <cstdio>                    // /proc/meminfo poll (memory-pressure watcher)
#include <cstdlib>                   // getenv/atol (JIHAD_MEM_LOW_KB, profile dir)
#include <ctime>                     // clock_gettime (watcher rate-limit)
#include <signal.h>                  // kill (the memory shedding's players)
#include <pthread.h>                 // the memory guard's thread (T-672)
#include <atomic>                    // its critical flag
#include <malloc.h>                  // malloc_trim (what glibc's arena still holds: dlopen's own, little else)
#include "nsIClipboard.h"            // T-688: the engine's clipboard where the headless widget has none
#include "nsITransferable.h"
#include "nsIArray.h"
#include "nsISupportsPrimitives.h"
#include "nsIInputStream.h"
#include "nsIStringStream.h"
#include "nsComponentManagerUtils.h"
#include <map>

// jemalloc (T-493, 2026-10-16): the allocator is linked INTO this program (MOZ_GLUE_IN_PROGRAM —
// build-daemon-arm.sh), so every malloc/free in the process is jemalloc's and the engine's own
// purge is the one that matters: jemalloc_free_dirty_pages returns the freed runs' pages to the
// kernel (madvise). malloc_trim stays for glibc's arena, which nothing but the loader uses now.
// Weak: the desktop engine builds without jemalloc (build/desktop/mozconfig.goanna) and its tests
// link this file (T-387); there the purge is glibc's alone.
extern "C" void jemalloc_free_dirty_pages(void) __attribute__((weak));
static void jihadPurgeHeap(const char* why) {
  if (jemalloc_free_dirty_pages) jemalloc_free_dirty_pages();
  int glibc = malloc_trim(0);
  fprintf(stderr, "[jihad-bs] %s: heap purged (%s%s)\n", why,
          jemalloc_free_dirty_pages ? "jemalloc dirty pages returned" : "no jemalloc in this build",
          glibc ? ", glibc's arena trimmed too" : "");
}
void jihad::JihadPurgeHeap(const char* why) { jihadPurgeHeap(why); }
#include <cctype>                    // tolower (case-insensitive host match)

// From nsEmbedCID.h; inlined to avoid include-path churn across SDK layouts.
#define JIHAD_NS_WEBBROWSER_CONTRACTID "@mozilla.org/embedding/browser/nsWebBrowser;1"

namespace jihad {

// --- per-domain User-Agent overrides --------------------------------------------------------
// Many modern sites serve degraded or endlessly-reloading content to the Goanna/Firefox-52 UA
// (google.com is the worst offender) but work when shown a newer Firefox UA. Gecko has this
// (UserAgentOverrides.jsm + general.useragent.override.<host> prefs), but that machinery is wired
// up by nsBrowserGlue, which this bare embedding does not run — so the prefs never take effect.
// Instead we register our OWN http-on-modify-request observer that rewrites the outgoing
// User-Agent header per host. The domain→Firefox-version choices are ported from Basilisk /
// Pale-Moon's uaoverrides.inc (MPL-2.0, © Moonchild Productions / the Pale Moon team — see NOTICE);
// the version is the site-compat token, high enough that the site serves a working page but not so
// high it assumes engine features UXP lacks. SiteSpecificUserAgent-style sub-domain walk-up is done
// in jihadUaForHost so google.com also covers mail/drive/docs.google.com, reddit.com covers www., etc.
struct JihadUaRule { const char* domain; const char* ua; };
static const JihadUaRule kJihadUaTable[] = {
  { "google.com",     "Mozilla/5.0 (X11; Linux armv7l; rv:128.0) Gecko/20100101 Firefox/128.0" },   // round-2 experiment (was Firefox/71.0)
  { "gstatic.com",    "Mozilla/5.0 (X11; Linux armv7l; rv:71.0) Gecko/20100101 Firefox/71.0" },
  { "googleapis.com", "Mozilla/5.0 (X11; Linux armv7l; rv:61.9) Gecko/20100101 Firefox/61.9" },
  // youtube.com: no row here since T-497 (2026-10-16) — components/jihadUserAgent.js's rule table
  // (jihad.ua.sites) gives it a MOBILE Firefox identity, header and navigator.userAgent together,
  // so YouTube serves its mobile site (3.0 MB of script against the desktop page's 13.7 MB).
  { "bing.com",       "Mozilla/5.0 (X11; Linux armv7l; rv:128.0) Gecko/20100101 Firefox/128.0" },   // round-2 experiment (was Firefox/52.9)
  { "yahoo.com",      "Mozilla/5.0 (X11; Linux armv7l; rv:99.9) Gecko/20100101 Firefox/99.9" },
  { "live.com",       "Mozilla/5.0 (X11; Linux armv7l; rv:52.9) Gecko/20100101 Firefox/52.9" },
  { "outlook.com",    "Mozilla/5.0 (X11; Linux armv7l; rv:52.9) Gecko/20100101 Firefox/52.9" },
  { "instagram.com",  "Mozilla/5.0 (X11; Linux armv7l; rv:68.0) Gecko/20100101 Firefox/68.0" },
  { "dropbox.com",    "Mozilla/5.0 (X11; Linux armv7l; rv:68.9) Gecko/20100101 Firefox/68.9" },
  { "reddit.com",     "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "facebook.com",   "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "twitter.com",    "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "x.com",          "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "github.com",     "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "amazon.com",     "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "wikipedia.org",  "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "linkedin.com",   "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "twitch.tv",      "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "netflix.com",    "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "tiktok.com",     "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "discord.com",    "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "wordpress.com",  "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "zoom.us",        "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "slack.com",      "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "jit.si",         "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "jitsi.org",      "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "whatsapp.com",   "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "telegram.org",   "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "spotify.com",    "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "gitlab.com",     "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "microsoft.com",  "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  { "office.com",     "Mozilla/5.0 (X11; Linux armv7l; rv:78.0) Gecko/20100101 Firefox/78.0" },
  // Cloudflare's bot check (cavekit-modern-web.md R3): a row for challenges.cloudflare.com was here
  // 2026-10-15/16 and never passed — a modern header on the challenge host against a frame whose
  // navigator.userAgent was the top document's is a bot signal of our own making. The check keys on
  // the SITE's identity, header and script together; that is the learned identity of
  // components/jihadUserAgent.js (a "cf-mitigated: challenge" response learns the site), which
  // covers the challenge host as the learned page's subresource. This table stays hand-curated.
  { "etsy.com",       "Mozilla/5.0 (X11; Linux armv7l; rv:128.0) Gecko/20100101 Firefox/128.0" },   // round-2 experiment: DataDome passed
  // ROUND 2's EXPERIMENT (cavekit-modern-web.md R6, 2026-10-15/16): seven of thirty visits were
  // stopped by bot detection and youtube.com served "update your browser", all to tokens of
  // Firefox 52.9-78. A Firefox/128 token was tried on those hosts. It MADE google.com (its
  // /sorry/ CAPTCHA before), bing.com (its "I'm not a robot"), etsy.com (DataDome's
  // "Verification Required") and youtube.com render their real pages — those four rows above are
  // edited in place to 128 and stay. It changed nothing for Cloudflare's "Performing security
  // verification" (medium.com, britannica.com; the challenge fingerprints the engine, not the
  // token), Startpage (now a JS challenge), eBay (its error page) or old Reddit (a login gate):
  // those rows were removed again. The base UA (JihadUserAgent.h) still says Firefox/52.9 — moving
  // it is the owner's decision; these four say what it would gain.
};

// Return the override UA for a host, walking up the sub-domain chain (www.reddit.com -> reddit.com),
// or nullptr if no rule matches. Matches on a full label boundary so "notgoogle.com" never matches.
static const char* jihadUaForHost(const nsACString& hostCStr) {
  std::string h(hostCStr.BeginReading(), hostCStr.Length());
  if (!h.empty() && h[h.size() - 1] == '.') h.erase(h.size() - 1);   // FQDN trailing dot (google.com.)
  while (!h.empty()) {
    for (size_t i = 0; i < sizeof(kJihadUaTable) / sizeof(kJihadUaTable[0]); ++i)
      if (h == kJihadUaTable[i].domain) return kJihadUaTable[i].ua;
    size_t dot = h.find('.');
    if (dot == std::string::npos) break;
    h.erase(0, dot + 1);
  }
  return nullptr;
}

// Public (see EngineHost.h): the daemon's tick went quiet, took up work again, or has a plugin's frames to carry.
void JihadNotifyPace(const char* pace) {
  nsCOMPtr<nsIObserverService> obs = do_GetService("@mozilla.org/observer-service;1");
  if (!obs) return;
  NS_ConvertASCIItoUTF16 data(pace);
  obs->NotifyObservers(nullptr, "jihad-daemon-pace", data.get());
}

// Public (see EngineHost.h): a card connected or left → "jihad-client-connected" /
// "jihad-client-disconnected", the client count as the data string.
void JihadNotifyClients(bool connected, int clients) {
  nsCOMPtr<nsIObserverService> obs = do_GetService("@mozilla.org/observer-service;1");
  if (!obs) return;
  char buf[16]; snprintf(buf, sizeof buf, "%d", clients);
  NS_ConvertASCIItoUTF16 data(buf);
  obs->NotifyObservers(nullptr, connected ? "jihad-client-connected" : "jihad-client-disconnected", data.get());
  // The last card gone: what its pages held stays resident otherwise (round 2c, 2026-10-15: the
  // daemon climbed to 589 MB by the YouTube visit and sat at 500-580 MB for every visit after,
  // cards closed in between — the engine keeps its caches until told, and the glibc build of
  // the time could not give fragmented pages back). Ask the engine to drop what it can (the same
  // reaction as the low-memory guardrail's) and purge the heap, once, now that nothing is on
  // screen to suffer it.
  if (!connected && clients == 0) {
    obs->NotifyObservers(nullptr, "memory-pressure", u"heap-minimize");
    jihadPurgeHeap("last card gone: caches dropped");
  }
}

// Public (see EngineHost.h): extract the host from a URL string and return its per-domain UA
// override, so LoadUrl can pin the docShell customUserAgent (navigator.userAgent) to the same value
// the request-header observer sends — otherwise client-side UA gating sees a stale FF52 (F-240).
const char* JihadPerDomainUaForUrl(const char* url) {
  if (!url) return nullptr;
  const char* p = strstr(url, "://");
  p = p ? p + 3 : url;
  // The authority ends at the first '/', '?' or '#'. Only an '@' WITHIN the authority is userinfo —
  // an '@' in the query (e.g. ?email=a@b) is not (Codex F-269).
  const char* end = p;
  while (*end && *end != '/' && *end != '?' && *end != '#') ++end;
  for (const char* q = p; q < end; ++q) if (*q == '@') { p = q + 1; break; }
  // host = authority minus any :port, lowercased to match the normalized ascii host the observer
  // sees (host matching must be case-insensitive: HTTPS://GOOGLE.COM should match — F-269).
  std::string host;
  for (const char* q = p; q < end && *q != ':'; ++q) host += (char)tolower((unsigned char)*q);
  if (host.empty()) return nullptr;
  nsDependentCString h(host.c_str());
  return jihadUaForHost(h);
}

// Do Not Track. UXP removed the DNT header (and navigator.doNotTrack) from the engine; the pref
// `privacy.donottrackheader.enabled` still exists in its defaults and the settings page offers
// it as "Send a Do Not Track signal" — a row that changed nothing (device 2026-10-06: the header
// never left the device with the pref on). The daemon sends the header itself, from the same
// observer, so the row means what it says. Read per request: the page flips the pref live.
static bool jihadDntEnabled() {
  nsCOMPtr<nsIPrefBranch> prefs = do_GetService("@mozilla.org/preferences-service;1");
  bool on = false;
  if (prefs) prefs->GetBoolPref("privacy.donottrackheader.enabled", &on);
  return on;
}

class JihadUaOverride final : public nsIObserver {
public:
  NS_DECL_ISUPPORTS
  NS_IMETHOD Observe(nsISupports* aSubject, const char* aTopic, const char16_t*) override {
    nsCOMPtr<nsIHttpChannel> chan = do_QueryInterface(aSubject);
    if (!chan) return NS_OK;
    if (jihadDntEnabled()) chan->SetRequestHeader(NS_LITERAL_CSTRING("DNT"), NS_LITERAL_CSTRING("1"), false);
    nsCOMPtr<nsIURI> uri; chan->GetURI(getter_AddRefs(uri));
    if (!uri) return NS_OK;
    nsAutoCString host; uri->GetAsciiHost(host);
    if (host.IsEmpty()) return NS_OK;
    const char* ua = jihadUaForHost(host);
    if (ua) chan->SetRequestHeader(NS_LITERAL_CSTRING("User-Agent"), nsDependentCString(ua), false);
    return NS_OK;
  }
private:
  ~JihadUaOverride() {}
};
NS_IMPL_ISUPPORTS(JihadUaOverride, nsIObserver)

// The content blocker (components/jihadContentBlocker.js) says when its lists are in: the parse
// of its 3 MB cache leaves the heap holding freed pages (+26 MB resident beyond the 12 MB JS heap
// on the glibc build, device 2026-10-15). The purge returns them, as the low-memory guardrail does
// under pressure (cavekit-content-blocking.md R6).
class JihadBlockerTrim final : public nsIObserver {
public:
  NS_DECL_ISUPPORTS
  NS_IMETHOD Observe(nsISupports*, const char* aTopic, const char16_t*) override {
    if (strcmp(aTopic, "jihad-blocker-installed") == 0) {
      jihadPurgeHeap("blocker installed");
    }
    return NS_OK;
  }
private:
  ~JihadBlockerTrim() {}
};
NS_IMPL_ISUPPORTS(JihadBlockerTrim, nsIObserver)

static void jihadRegisterUaOverride() {
  static bool s_registered = false;
  if (s_registered) return;
  nsCOMPtr<nsIObserverService> obs = do_GetService("@mozilla.org/observer-service;1");
  if (!obs) return;
  { nsCOMPtr<nsIObserver> t = new JihadBlockerTrim(); obs->AddObserver(t, "jihad-blocker-installed", false); }
  nsCOMPtr<nsIObserver> o = new JihadUaOverride();
  // ownsWeak=false: the observer service keeps a strong ref for the process lifetime.
  if (NS_SUCCEEDED(obs->AddObserver(o, "http-on-modify-request", false))) s_registered = true;
}

// The memory guard's thread (T-672; jihadGuardThreadMain, below): stopped and joined by Shutdown.
static std::atomic<bool> sJihadGuardThreadStop(false);
static pthread_t sJihadGuardThread;
static bool sJihadGuardThreadUp = false;

EngineHost::~EngineHost()
{
  Shutdown();
}

// Defined below (with the app-info service itself); declared here because the
// directory provider is the earliest hook we own and calls it. See GetFile().
static void InstallAppInfoServiceEarly();

// ── profile directory provider ──────────────────────────────────────────────
// Without a profile dir ("ProfD"/"ProfLD"), the cookie service, permission
// manager, and disk cache have nowhere to persist — cookies become memory-only
// and die with the daemon. That is exactly the failure Atlas hit on WPE: every
// restart lost consent/login cookies, so consent-gated modern sites bounced to
// their consent wall on each launch. Provide a writable profile dir so
// cookies.sqlite + the disk cache survive restarts. Both halves are derived and
// validated by JihadRuntimePaths.h — $APP/profile and $APP/cache on cryptofs,
// where isis and Atlas both put them ($JIHAD_PROFILE_DIR / $JIHAD_CACHE_DIR
// override, R8-guarded). See the block in Init() for why there is no longer a
// <greDir>/../profile fallback.
class JihadDirProvider final : public nsIDirectoryServiceProvider
{
public:
  NS_DECL_ISUPPORTS
  // Two directories, not one. Gecko already splits the profile into a DURABLE
  // half and a DISPOSABLE half, and we answer each from the storage that suits
  // it (see RuntimeCacheDir() in JihadRuntimePaths.h for the measured numbers):
  //   ProfD  -> $APP/profile   durable: cookies.sqlite, prefs.js, permissions
  //   ProfLD -> $APP/cache     disposable: cache2, startupCache
  // Both on cryptofs, where isis and Atlas both put them (see JihadRuntimePaths.h
  // for the citations and the VFAT file-locking reason). /var is NOT used for
  // either: 49.6 MB free, shared with system state. aLocal falls back to aProfile
  // when there is no separate cache dir, so behaviour degrades rather than breaks.
  JihadDirProvider(nsIFile* aProfile, nsIFile* aLocal)
      : mProfile(aProfile), mLocal(aLocal ? aLocal : aProfile) {}

  NS_IMETHOD GetFile(const char* aProp, bool* aPersistent, nsIFile** aResult) override
  {
    // EARLIEST EMBEDDER HOOK. This is the only callback we own that runs INSIDE
    // NS_InitXPCOM2, i.e. before XRE_InitEmbedding2 fires "app-startup" and lets
    // chrome JS run. That ordering matters for exactly one thing: Services.jsm
    // caches `Services.appinfo` on first access (defineLazyGetter), and whatever
    // resolves it first wins for the life of the process — so registering our
    // nsIXULAppInfo after app-startup is too late for JS even though the
    // component manager is correct (measured: do_GetService returns ours while
    // AddonManager still reads undefined). Registering here gets in first.
    // RETRIED on every call, not attempted once: the FIRST GetFile happens before
    // the component manager exists (NS_GetComponentRegistrar returns
    // NS_ERROR_NOT_INITIALIZED, measured), so a one-shot attempt always lost the
    // race. GetFile is called many times during startup; this takes the first one
    // that can succeed, which is still comfortably before app-startup JS runs.
    // Costs one already-registered bool test per call afterwards.
    InstallAppInfoServiceEarly();
    *aPersistent = true;
    // The four profile keys nsXULAppAPI.h documents for embedders that pick the
    // profile BEFORE XRE_InitEmbedding. "ProfDS"/"ProfLDS" are the *startup*
    // aliases nsXREDirProvider falls back to for consumers that run before a
    // profile is "selected" — the startup cache is one (StartupCache::Init asks
    // for ProfLDS), so omitting them left it homeless.
    nsIFile* src = nullptr;
    if (!strcmp(aProp, "ProfD") ||          // NS_APP_USER_PROFILE_50_DIR
        !strcmp(aProp, "ProfDS")) {         // NS_APP_PROFILE_DIR_STARTUP
      src = mProfile;
    } else if (!strcmp(aProp, "ProfLD") ||  // NS_APP_USER_PROFILE_LOCAL_50_DIR
               !strcmp(aProp, "ProfLDS")) { // NS_APP_PROFILE_LOCAL_DIR_STARTUP
      src = mLocal;
    }
    if (src) {
      nsCOMPtr<nsIFile> f;
      if (NS_SUCCEEDED(src->Clone(getter_AddRefs(f))) && f) {
        f.forget(aResult);
        return NS_OK;
      }
    }
    return NS_ERROR_FAILURE;
  }

private:
  ~JihadDirProvider() {}
  nsCOMPtr<nsIFile> mProfile;   // ProfD  — durable  ($APP/profile)
  nsCOMPtr<nsIFile> mLocal;     // ProfLD — disposable ($APP/cache)
};
NS_IMPL_ISUPPORTS(JihadDirProvider, nsIDirectoryServiceProvider)

// Held (deliberately leaked) for the process lifetime — XRE keeps a raw pointer
// to the provider, so it must outlive the embedding.
static JihadDirProvider* sJihadDirProvider = nullptr;

// ── application identity: nsIXULAppInfo + nsIXULRuntime ─────────────────────
//
// WHY THIS EXISTS AT ALL — it is the fix for a hard device crash, and the
// prerequisite for add-ons.
//
// UXP registers a stock nsXULAppInfo (toolkit/xre/nsAppRunner.cpp, static module
// "Apprunner"), so `@mozilla.org/xre/app-info;1` RESOLVES even in an embedding.
// But its interface map is conditional:
//
//     NS_INTERFACE_MAP_ENTRY_CONDITIONAL(nsIXULAppInfo, gAppData || XRE_IsContentProcess())
//
// and `gAppData` is only ever set by XRE_main() from application.ini. We come up
// through XRE_InitEmbedding2(), which never touches it — so QI(nsIXULAppInfo)
// returns NS_NOINTERFACE and the service exposes nsIXULRuntime ONLY.
//
// Services.jsm swallows exactly that (toolkit/modules/Services.jsm:21-33: get the
// nsIXULRuntime, try to QI to nsIXULAppInfo, ignore NS_NOINTERFACE), so
// `Services.appinfo` exists but every nsIXULAppInfo attribute on it is undefined.
// AddonManager.jsm:770-781 then does:
//
//     try { oldAppVersion = Services.prefs.getCharPref(PREF_EM_LAST_APP_VERSION);
//           appChanged = Services.appinfo.version != oldAppVersion; } catch (e) {}
//     if (appChanged !== false)
//       Services.prefs.setCharPref(PREF_EM_LAST_APP_VERSION, Services.appinfo.version);
//
// On a fresh profile the getCharPref throws (no default argument), so appChanged
// stays `undefined`, `undefined !== false` is true, and it walks into
// setCharPref(pref, undefined) — a null `char*` — which is the
// NS_ERROR_ILLEGAL_VALUE [nsIPrefBranch.setCharPref] logged on both desktop and
// device. On the TouchPad the failure downstream of it is a SIGSEGV inside
// XRE_NotifyProfile()'s DoStartup(), which killed the daemon before it could
// serve (device runs 2026-08-01: last breadcrumb "XRE_NotifyProfile", EXIT=139;
// with the notify skipped it comes up and serves normally).
//
// So the daemon supplies its OWN app identity, unconditionally implementing
// nsIXULAppInfo + nsIPlatformInfo + nsIXULRuntime and taking over both contract
// IDs. Every value comes from JihadUserAgent.h — the same place the UA product
// token comes from — because appinfo.version and the UA's product version are the
// same fact, and an add-on's <em:targetApplication> range is checked against it.
//
// NOT solved by leaving $JIHAD_NO_PROFILE_NOTIFY set: XRE_NotifyProfile is what
// arms the profile keys, and without it nsCookieService never opens cookies.sqlite
// — i.e. it would cost exactly the persistence the profile work exists to deliver.
class JihadAppInfo final : public nsIXULAppInfo, public nsIXULRuntime
{
public:
  NS_DECL_ISUPPORTS
  NS_DECL_NSIPLATFORMINFO
  NS_DECL_NSIXULAPPINFO
  NS_DECL_NSIXULRUNTIME
  JihadAppInfo() : mLogConsoleErrors(false) {}
private:
  ~JihadAppInfo() {}
  bool mLogConsoleErrors;
};

// nsIXULAppInfo inherits nsIPlatformInfo, so the ambiguous nsISupports has to be
// disambiguated exactly as the stock nsXULAppInfo does.
NS_IMPL_ADDREF(JihadAppInfo)
NS_IMPL_RELEASE(JihadAppInfo)
NS_INTERFACE_MAP_BEGIN(JihadAppInfo)
  NS_INTERFACE_MAP_ENTRY_AMBIGUOUS(nsISupports, nsIXULAppInfo)
  NS_INTERFACE_MAP_ENTRY(nsIPlatformInfo)
  NS_INTERFACE_MAP_ENTRY(nsIXULAppInfo)
  NS_INTERFACE_MAP_ENTRY(nsIXULRuntime)
NS_INTERFACE_MAP_END

// --- nsIXULAppInfo: the add-on compatibility contract -----------------------
NS_IMETHODIMP JihadAppInfo::GetVendor(nsACString& r)  { r.AssignLiteral(JIHAD_APP_VENDOR);  return NS_OK; }
NS_IMETHODIMP JihadAppInfo::GetName(nsACString& r)    { r.AssignLiteral(JIHAD_APP_NAME);    return NS_OK; }
NS_IMETHODIMP JihadAppInfo::GetID(nsACString& r)      { r.AssignLiteral(JIHAD_APP_ID);      return NS_OK; }
NS_IMETHODIMP JihadAppInfo::GetVersion(nsACString& r) { r.AssignLiteral(JIHAD_APP_VERSION); return NS_OK; }
NS_IMETHODIMP JihadAppInfo::GetAppBuildID(nsACString& r) { r.AssignLiteral(JIHAD_APP_BUILD_ID); return NS_OK; }
// UAName is what Gecko would splice into a default UA. Ours is fully overridden
// (general.useragent.override), so this is only ever read by chrome JS; keep it
// equal to the UA's product token rather than letting a second spelling exist.
NS_IMETHODIMP JihadAppInfo::GetUAName(nsACString& r)  { r.AssignLiteral(JIHAD_APP_NAME);    return NS_OK; }

// --- nsIPlatformInfo: the ENGINE's version, not the product's ---------------
// MOZILLA_VERSION comes from the engine's own mozilla-config.h (6.9.0 here), so
// it tracks whatever UXP this daemon was built against and cannot drift.
// Extensions range against this separately from the app version.
NS_IMETHODIMP JihadAppInfo::GetPlatformVersion(nsACString& r) { r.AssignLiteral(MOZILLA_VERSION); return NS_OK; }
NS_IMETHODIMP JihadAppInfo::GetPlatformBuildID(nsACString& r) { r.AssignLiteral(JIHAD_APP_BUILD_ID); return NS_OK; }

// --- nsIXULRuntime ----------------------------------------------------------
NS_IMETHODIMP JihadAppInfo::GetInSafeMode(bool* r)  { *r = false; return NS_OK; }
NS_IMETHODIMP JihadAppInfo::GetLogConsoleErrors(bool* r) { *r = mLogConsoleErrors; return NS_OK; }
NS_IMETHODIMP JihadAppInfo::SetLogConsoleErrors(bool v)  { mLogConsoleErrors = v; return NS_OK; }
NS_IMETHODIMP JihadAppInfo::GetOS(nsACString& r) { r.AssignLiteral("Linux"); return NS_OK; }
// TARGET_XPCOM_ABI is the engine build's own ABI tag ("arm-eabi-gcc3" on device,
// "x86_64-gcc3" on the desktop harness). It gates XPIs carrying binary XPCOM
// components, so it must be the real one, not a guess.
NS_IMETHODIMP JihadAppInfo::GetXPCOMABI(nsACString& r) {
#ifdef TARGET_XPCOM_ABI
  r.AssignLiteral(TARGET_XPCOM_ABI); return NS_OK;
#else
  r.Truncate(); return NS_ERROR_NOT_AVAILABLE;
#endif
}
// The engine is built --enable-default-toolkit=cairo-headless and the daemon
// renders through PuppetWidget offscreen; report that rather than a GTK it does
// not have.
NS_IMETHODIMP JihadAppInfo::GetWidgetToolkit(nsACString& r) {
#if defined(MOZ_WIDGET_TOOLKIT)
  r.AssignLiteral(MOZ_WIDGET_TOOLKIT);
#else
  r.AssignLiteral("headless");
#endif
  return NS_OK;
}
// Single process, always: e10s is off in this embedding, so there is no content
// child to be and nothing to spawn.
NS_IMETHODIMP JihadAppInfo::GetProcessType(uint32_t* r) { *r = 0 /* GeckoProcessType_Default */; return NS_OK; }
NS_IMETHODIMP JihadAppInfo::GetProcessID(uint32_t* r)   { *r = (uint32_t)getpid(); return NS_OK; }
NS_IMETHODIMP JihadAppInfo::GetUniqueProcessID(uint64_t* r) { *r = (uint64_t)getpid(); return NS_OK; }
NS_IMETHODIMP JihadAppInfo::EnsureContentProcess()      { return NS_ERROR_NOT_IMPLEMENTED; }
NS_IMETHODIMP JihadAppInfo::GetAccessibilityEnabled(bool* r) { *r = false; return NS_OK; }
NS_IMETHODIMP JihadAppInfo::GetIs64Bit(bool* r) { *r = (sizeof(void*) == 8); return NS_OK; }
// No compatibility.ini and no updater: there is no "restart" for us to invalidate
// caches across. Report success rather than failing a caller that is only asking
// us to remember something for next boot — the startup cache is rebuilt from the
// (disposable) ProfLD tree anyway.
NS_IMETHODIMP JihadAppInfo::InvalidateCachesOnRestart() { return NS_OK; }
NS_IMETHODIMP JihadAppInfo::GetReplacedLockTime(PRTime* r) { *r = 0; return NS_OK; }
NS_IMETHODIMP JihadAppInfo::GetLastRunCrashID(nsAString& r) { r.Truncate(); return NS_OK; }
NS_IMETHODIMP JihadAppInfo::GetIsReleaseOrBeta(bool* r)  { *r = true;  return NS_OK; }
// "Official branding" means the vendor's trademarked branding, which this build
// deliberately does not carry (cavekit-licensing-branding.md R3 stripped it).
NS_IMETHODIMP JihadAppInfo::GetIsOfficialBranding(bool* r) { *r = false; return NS_OK; }
NS_IMETHODIMP JihadAppInfo::GetIsOfficial(bool* r)        { *r = false; return NS_OK; }
NS_IMETHODIMP JihadAppInfo::GetDefaultUpdateChannel(nsACString& r) { r.AssignLiteral("default"); return NS_OK; }
NS_IMETHODIMP JihadAppInfo::GetDistributionID(nsACString& r) { r.Truncate(); return NS_OK; }
NS_IMETHODIMP JihadAppInfo::GetWindowsDLLBlocklistStatus(bool* r) { *r = false; return NS_OK; }

// We register under the STOCK app-info CID, {95d89e3e-a169-41a3-8e56-719978e15b12}
// (toolkit/xre/nsAppRunner.cpp APPINFO_CID), rather than minting our own.
//
// WHY, and this is the whole reason the first attempt failed: re-pointing the
// CONTRACT id is not enough to reach chrome JS. `Cc["@mozilla.org/xre/app-info;1"]`
// builds an nsJSCID, and nsJSCID::NewID (js/xpconnect/src/XPCJSID.cpp) resolves a
// contract string to a CID *eagerly* — `registrar->ContractIDToCID(str, &cid)`
// then `InitWithName(*cid, str)` — so from that moment the JS object is pinned to
// a CID and getService() never consults the contract table again. Remapping the
// contract therefore fixes C++ callers and silently misses JS ones. Measured
// exactly that: with only the contract remapped, do_GetService() returned our
// object at both probe points while AddonManager still read undefined, and our
// GetVersion() was never called from JS at all.
//
// Owning the CID makes both routes land here. It means UNREGISTERING the stock
// factory first (the component manager refuses a duplicate CID with
// NS_ERROR_FACTORY_EXISTS), which is safe this early: the stock service is a
// gAppData-less stub that cannot answer nsIXULAppInfo, nothing has had a reason
// to hold it, and any cached service instance is dropped with its factory entry.
#define JIHAD_APPINFO_CID \
  { 0x95d89e3e, 0xa169, 0x41a3, \
    { 0x8e, 0x56, 0x71, 0x99, 0x78, 0xe1, 0x5b, 0x12 } }
static const nsCID kJihadAppInfoCID = JIHAD_APPINFO_CID;

// Factory returning the one process-wide instance (same shape as the dialog
// service's singleton factory in DownloadService.cpp).
class JihadAppInfoFactory final : public nsIFactory {
public:
  NS_IMETHOD QueryInterface(const nsIID& aIID, void** aResult) override {
    if (!aResult) return NS_ERROR_NULL_POINTER;
    if (aIID.Equals(NS_GET_IID(nsISupports)) || aIID.Equals(NS_GET_IID(nsIFactory))) {
      *aResult = static_cast<nsIFactory*>(this);
      AddRef();
      return NS_OK;
    }
    *aResult = nullptr;
    return NS_NOINTERFACE;
  }
  NS_IMETHOD_(MozExternalRefCountType) AddRef(void) override  { return 2; }
  NS_IMETHOD_(MozExternalRefCountType) Release(void) override { return 1; }
  NS_IMETHOD CreateInstance(nsISupports* aOuter, const nsIID& aIID, void** aResult) override {
    if (aOuter) return NS_ERROR_NO_AGGREGATION;
    if (!mInstance) { mInstance = new JihadAppInfo(); NS_ADDREF(mInstance); }
    return mInstance->QueryInterface(aIID, aResult);
  }
  NS_IMETHOD LockFactory(bool) override { return NS_OK; }
private:
  JihadAppInfo* mInstance = nullptr;   // deliberately leaked: process lifetime
};
static JihadAppInfoFactory& AppInfoFactory() { static JihadAppInfoFactory f; return f; }

// Re-point BOTH contract IDs at our implementation. Registering a contract that
// already exists re-maps it (the same override the helper-app dialog and the
// transfer service use), so the stock gAppData-less nsXULAppInfo stops being
// reachable through either name. MUST run before XRE_NotifyProfile(): that is
// what starts the add-on manager, and Services.appinfo is a lazy getter that
// caches the first object it resolves.
static bool InstallAppInfoService()
{
  static bool sRegistered = false;
  if (sRegistered) return true;          // the early hook may have done it already
  // Not an error during the earliest retries — the component manager simply does
  // not exist yet (NS_ERROR_NOT_INITIALIZED). Silent: the caller retries.
  nsCOMPtr<nsIComponentRegistrar> reg;
  if (NS_FAILED(NS_GetComponentRegistrar(getter_AddRefs(reg))) || !reg) return false;
  // Evict the stock factory so the CID is free (see the CID comment above).
  nsCOMPtr<nsIComponentManager> cm;
  if (NS_SUCCEEDED(NS_GetComponentManager(getter_AddRefs(cm))) && cm) {
    nsCOMPtr<nsIFactory> stock;
    if (NS_SUCCEEDED(cm->GetClassObject(kJihadAppInfoCID, NS_GET_IID(nsIFactory),
                                        getter_AddRefs(stock))) && stock) {
      reg->UnregisterFactory(kJihadAppInfoCID, stock);
    }
  }
  // First call registers the CID and points the app-info contract at it.
  nsresult rv1 = reg->RegisterFactory(kJihadAppInfoCID, "Jihad App Info",
                                      XULAPPINFO_SERVICE_CONTRACTID, &AppInfoFactory());
  // The second contract must be aliased with a NULL factory. Passing the factory
  // again re-registers the same CID, which nsComponentManagerImpl rejects with
  // NS_ERROR_FACTORY_EXISTS ("if a null factory is passed in, this call just
  // wants to reset the contract ID to point to an existing CID entry" —
  // xpcom/components/nsComponentManager.cpp).
  nsresult rv2 = reg->RegisterFactory(kJihadAppInfoCID, "Jihad App Info",
                                      XULRUNTIME_SERVICE_CONTRACTID, nullptr);
  if (NS_FAILED(rv1) || NS_FAILED(rv2)) {
    fprintf(stderr, "[jihad-bs] appinfo: RegisterFactory failed (app-info=0x%x runtime=0x%x)\n",
            (unsigned)rv1, (unsigned)rv2);
    return false;
  }

  sRegistered = true;
  return true;
}

// One-shot wrapper for the earliest hook (JihadDirProvider::GetFile). Silent on
// failure: at that point in XPCOM startup a diagnostic write is not necessarily
// safe, and Init()'s explicit call reports properly a moment later.
static void InstallAppInfoServiceEarly()
{
  static bool sDone = false;
  if (sDone) return;
  sDone = InstallAppInfoService();
  if (sDone) fprintf(stderr, "[jihad-bs] appinfo: registered early (before app-startup JS)\n");
}

// READ IT BACK, exactly the way chrome JS does. Registering a factory over an
// existing contract id is an override, and an override that silently did not take
// is invisible until something downstream crashes — the same reason the adapter
// build reads its own identity strings back out of the .so.
//
// This replicates Services.jsm's getter verbatim (toolkit/modules/Services.jsm:21-33):
// getService(nsIXULRuntime) on the app-info contract, then QI to nsIXULAppInfo.
// If that sequence yields our identity here but `Services.appinfo.version` is still
// undefined in JS, the divergence is on the JS side, not in the component manager —
// which is precisely the distinction worth being able to make from a log.
static void ProbeAppInfo(const char* when)
{
  nsCOMPtr<nsIXULRuntime> rt = do_GetService(XULAPPINFO_SERVICE_CONTRACTID);
  if (!rt) {
    fprintf(stderr, "[jihad-bs] appinfo[%s]: contract does not resolve at all\n", when);
    return;
  }
  nsCOMPtr<nsIXULAppInfo> ai = do_QueryInterface(rt);
  if (!ai) {
    fprintf(stderr, "[jihad-bs] appinfo[%s]: resolves, but QI(nsIXULAppInfo) FAILS "
                    "(this is the stock gAppData-less nsXULAppInfo)\n", when);
    return;
  }
  nsCString v, id;
  ai->GetVersion(v);
  ai->GetID(id);
  fprintf(stderr, "[jihad-bs] appinfo[%s]: id=%s version=%s platform=%s\n",
          when, id.get(), v.get(), MOZILLA_VERSION);
}

// ── nsIClipboardHelper (T-067 / cavekit-input-bridging R6) ──────────────────────────────────
//
// The headless widget module (build/desktop/patches/0006) registers five contracts and its own
// comment concedes "theme, clipboard, idle, … are still TODO". One of those omissions is not
// cosmetic: `@mozilla.org/widget/clipboardhelper;1` is fetched at TOP LEVEL by
// `chrome://global/content/config.js`:
//
//     const gClipboardHelper = Components.classes[nsClipboardHelper_CONTRACTID].getService(...)
//
// With no registration, `Components.classes[...]` is `undefined`, the `.getService` throws a
// TypeError, and the whole script aborts at line 21 — so `gPrefHash`, `ShowPrefs` and every other
// definition below it never come into existence. That, not the input path, is why about:config's
// button did nothing even once its `oncommand` was firing (measured: the click reached
// `ShowPrefs@config.js:346`, which then died on `gPrefHash is undefined`).
//
// Registering it here rather than in the engine keeps this a daemon change with no libxul
// rebuild. The CID is ours: nothing in a headless build claims that contract, so this is a fresh
// registration, not the kind of override that the app-info work found JS caches defeat.
//
// SCOPE: at first this only stored the copied text in-process, so that chrome which merely *asks
// for the service* stops dying. Since 2026-11-18 it also puts the text on the system clipboard
// (JihadWriteSystemClipboard below).
// The interface is declared here rather than included: nsIClipboardHelper.idl carries a
// `%{C++ #include "nsString.h"}` block, and nsString.h is an INTERNAL string header that this
// frozen-API daemon cannot compile against ("Internal string headers are not available from
// external-linkage code"). Two pure virtuals in IDL order after nsISupports is the entire ABI,
// and `const nsAString&` is a pointer either way — the same external/internal string equivalence
// DialogService already relies on to implement nsIPromptService.
#define JIHAD_NS_ICLIPBOARDHELPER_IID \
  { 0x438307fd, 0x0c68, 0x4d79, { 0x92, 0x2a, 0xf6, 0xcc, 0x95, 0x50, 0xcd, 0x02 } }

class nsIClipboardHelper : public nsISupports {
public:
  NS_DECLARE_STATIC_IID_ACCESSOR(JIHAD_NS_ICLIPBOARDHELPER_IID)
  NS_IMETHOD CopyStringToClipboard(const nsAString& aString, int32_t aClipboardID) = 0;
  NS_IMETHOD CopyString(const nsAString& aString) = 0;
};
NS_DEFINE_STATIC_IID_ACCESSOR(nsIClipboardHelper, JIHAD_NS_ICLIPBOARDHELPER_IID)

static nsCString& JihadClipboardText() { static nsCString s; return s; }

// THE SYSTEM CLIPBOARD (2026-11-18, cavekit-site-data.md R2: about:logins' Copy username / Copy password).
// On the device the system clipboard is a file, /var/tmp/webkit-clipboard: the card WebKit's
// SharedClipboardFile, plain UTF-8 text, written at each copy and read at each paste by every card
// (docs/rounds/t658-2026-11-16; a script writing it straight is read by the card's next Paste). Only
// chrome reaches this service (about:logins, about:config); a page's own copy goes through the card's
// long-press menu (jihadPageCommands.js). Written beside the file and renamed over it, as libWebKitLuna
// does (it imports rename), so a paste never reads half a text. On a desktop build nothing is written.
static bool JihadWriteSystemClipboard(const nsCString& aText) {
#if defined(__arm__)
  // The temporary file is made by mkstemp: an unpredictable name, created exclusively, never a link another process
  // laid in /var/tmp (sticky, world-writable) for this root daemon to write through (Codex review 2026-11-19: the
  // name was "<file>.jihad-<pid>", opened with fopen "w", and chmod followed it).
  static const char kPath[] = "/var/tmp/webkit-clipboard";
  char tmp[] = "/var/tmp/webkit-clipboard.XXXXXX";
  int fd = mkstemp(tmp);
  if (fd < 0) return false;
  bool ok = fchmod(fd, 0644) == 0;
  const char* p = aText.get(); size_t left = aText.Length();
  while (ok && left) { ssize_t w = write(fd, p, left); if (w <= 0) ok = false; else { p += w; left -= (size_t)w; } }
  ok = (close(fd) == 0) && ok;
  if (ok) ok = rename(tmp, kPath) == 0;
  if (!ok) unlink(tmp);
  return ok;
#else
  (void)aText;
  return true;
#endif
}

class JihadClipboardHelper final : public nsIClipboardHelper {
public:
  NS_DECL_ISUPPORTS
  NS_IMETHOD CopyStringToClipboard(const nsAString& aString, int32_t) override {
    return CopyString(aString);
  }
  NS_IMETHOD CopyString(const nsAString& aString) override {
    JihadClipboardText() = NS_ConvertUTF16toUTF8(aString);
    return JihadWriteSystemClipboard(JihadClipboardText()) ? NS_OK : NS_ERROR_FAILURE;
  }
private:
  ~JihadClipboardHelper() {}
};
NS_IMPL_ISUPPORTS(JihadClipboardHelper, nsIClipboardHelper)

// {0f0d1e2a-7c44-4b8e-9d3a-5b6c7e8f9a01} — Jihad-owned; no headless build registers this contract.
#define JIHAD_CLIPBOARDHELPER_CID \
  { 0x0f0d1e2a, 0x7c44, 0x4b8e, { 0x9d, 0x3a, 0x5b, 0x6c, 0x7e, 0x8f, 0x9a, 0x01 } }
static const nsCID kJihadClipboardHelperCID = JIHAD_CLIPBOARDHELPER_CID;

class JihadClipboardHelperFactory final : public nsIFactory {
public:
  NS_IMETHOD QueryInterface(const nsIID& aIID, void** aResult) override {
    if (!aResult) return NS_ERROR_NULL_POINTER;
    if (aIID.Equals(NS_GET_IID(nsISupports)) || aIID.Equals(NS_GET_IID(nsIFactory))) {
      *aResult = static_cast<nsIFactory*>(this);
      AddRef();
      return NS_OK;
    }
    *aResult = nullptr;
    return NS_NOINTERFACE;
  }
  NS_IMETHOD_(MozExternalRefCountType) AddRef(void) override  { return 2; }
  NS_IMETHOD_(MozExternalRefCountType) Release(void) override { return 1; }
  NS_IMETHOD CreateInstance(nsISupports* aOuter, const nsIID& aIID, void** aResult) override {
    if (aOuter) return NS_ERROR_NO_AGGREGATION;
    if (!mInstance) { mInstance = new JihadClipboardHelper(); NS_ADDREF(mInstance); }
    return mInstance->QueryInterface(aIID, aResult);
  }
  NS_IMETHOD LockFactory(bool) override { return NS_OK; }
private:
  JihadClipboardHelper* mInstance = nullptr;   // deliberately leaked: process lifetime
};
static JihadClipboardHelperFactory& ClipboardHelperFactory()
{ static JihadClipboardHelperFactory f; return f; }

// T-688 (cavekit-image-menu.md R2): the engine's own clipboard, which the headless widget module does not provide
// ("@mozilla.org/widget/clipboard;1" ABSENT in every daemon log): Copy Image puts a picture here for the engine's paste
// into a rich editor to take (its <img>, and a page's paste handler's file). Process-wide, one global clipboard, no
// selection or find clipboard. An image flavor's stream is kept as its bytes and handed out as a fresh stream at every
// read (a stream read once is empty: a second paste would get nothing). Text the engine copies here (a page's own copy
// command) stays here: the system's clipboard is the card's and the clipboard helper's, as before.
class JihadClipboard final : public nsIClipboard {
public:
  NS_DECL_ISUPPORTS
  NS_IMETHOD SetData(nsITransferable* aTrans, nsIClipboardOwner*, int32_t aWhich) override {
    if (aWhich != kGlobalClipboard || !aTrans) return NS_ERROR_FAILURE;
    mData.clear();
    nsCOMPtr<nsIArray> flavors;
    if (NS_FAILED(aTrans->FlavorsTransferableCanExport(getter_AddRefs(flavors))) || !flavors) return NS_ERROR_FAILURE;
    uint32_t n = 0; flavors->GetLength(&n);
    for (uint32_t i = 0; i < n; ++i) {
      nsCOMPtr<nsISupportsCString> f;
      flavors->QueryElementAt(i, NS_GET_IID(nsISupportsCString), getter_AddRefs(f));
      if (!f) continue;
      nsAutoCString flavor; f->GetData(flavor);
      nsCOMPtr<nsISupports> data; uint32_t len = 0;
      if (NS_FAILED(aTrans->GetTransferData(flavor.get(), getter_AddRefs(data), &len)) || !data) continue;
      Entry e; e.len = len;
      nsCOMPtr<nsIInputStream> in = do_QueryInterface(data);
      if (in && strncmp(flavor.get(), "image/", 6) == 0) {
        char buf[16384]; uint32_t got = 0;
        while (NS_SUCCEEDED(in->Read(buf, sizeof buf, &got)) && got > 0) e.bytes.append(buf, got);
        e.isStream = true;
      } else {
        e.obj = data;
      }
      mData[flavor.get()] = e;
    }
    return NS_OK;
  }
  NS_IMETHOD GetData(nsITransferable* aTrans, int32_t aWhich) override {
    if (aWhich != kGlobalClipboard || !aTrans) return NS_ERROR_FAILURE;
    nsCOMPtr<nsIArray> flavors;
    if (NS_FAILED(aTrans->FlavorsTransferableCanImport(getter_AddRefs(flavors))) || !flavors) return NS_ERROR_FAILURE;
    uint32_t n = 0; flavors->GetLength(&n);
    for (uint32_t i = 0; i < n; ++i) {
      nsCOMPtr<nsISupportsCString> f;
      flavors->QueryElementAt(i, NS_GET_IID(nsISupportsCString), getter_AddRefs(f));
      if (!f) continue;
      nsAutoCString flavor; f->GetData(flavor);
      auto it = mData.find(flavor.get());
      if (it == mData.end()) continue;
      if (it->second.isStream) {
        nsCOMPtr<nsIStringInputStream> st = do_CreateInstance("@mozilla.org/io/string-input-stream;1");
        if (!st || NS_FAILED(st->SetData(it->second.bytes.data(), (int32_t)it->second.bytes.size()))) continue;
        aTrans->SetTransferData(flavor.get(), st, sizeof(nsIInputStream*));
      } else {
        aTrans->SetTransferData(flavor.get(), it->second.obj, it->second.len);
      }
      return NS_OK;   // the first flavor the reader takes that is held, as the platforms' clipboards answer
    }
    return NS_OK;
  }
  NS_IMETHOD EmptyClipboard(int32_t aWhich) override { if (aWhich == kGlobalClipboard) mData.clear(); return NS_OK; }
  NS_IMETHOD HasDataMatchingFlavors(const char** aList, uint32_t aLen, int32_t aWhich, bool* aOut) override {
    *aOut = false;
    if (aWhich != kGlobalClipboard) return NS_OK;
    for (uint32_t i = 0; i < aLen && !*aOut; ++i) if (aList[i] && mData.count(aList[i])) *aOut = true;
    return NS_OK;
  }
  NS_IMETHOD SupportsSelectionClipboard(bool* aOut) override { *aOut = false; return NS_OK; }
  NS_IMETHOD SupportsFindClipboard(bool* aOut) override { *aOut = false; return NS_OK; }
private:
  ~JihadClipboard() {}
  struct Entry { std::string bytes; nsCOMPtr<nsISupports> obj; uint32_t len = 0; bool isStream = false; };
  std::map<std::string, Entry> mData;
};
NS_IMPL_ISUPPORTS(JihadClipboard, nsIClipboard)

// {5e4c2b1a-9d3f-4a7e-8c61-2f0b9e7d4a13}: Jihad-owned
static const nsCID kJihadClipboardCID = { 0x5e4c2b1a, 0x9d3f, 0x4a7e, { 0x8c, 0x61, 0x2f, 0x0b, 0x9e, 0x7d, 0x4a, 0x13 } };

class JihadClipboardFactory final : public nsIFactory {
public:
  NS_IMETHOD QueryInterface(const nsIID& aIID, void** aResult) override {
    if (!aResult) return NS_ERROR_NULL_POINTER;
    if (aIID.Equals(NS_GET_IID(nsISupports)) || aIID.Equals(NS_GET_IID(nsIFactory))) { *aResult = static_cast<nsIFactory*>(this); return NS_OK; }
    *aResult = nullptr;
    return NS_NOINTERFACE;
  }
  NS_IMETHOD_(MozExternalRefCountType) AddRef(void) override  { return 2; }
  NS_IMETHOD_(MozExternalRefCountType) Release(void) override { return 1; }
  NS_IMETHOD CreateInstance(nsISupports* aOuter, const nsIID& aIID, void** aResult) override {
    if (aOuter) return NS_ERROR_NO_AGGREGATION;
    if (!mInstance) { mInstance = new JihadClipboard(); NS_ADDREF(mInstance); }
    return mInstance->QueryInterface(aIID, aResult);
  }
  NS_IMETHOD LockFactory(bool) override { return NS_OK; }
private:
  JihadClipboard* mInstance = nullptr;   // deliberately leaked: process lifetime
};

static void InstallClipboard()
{
  nsCOMPtr<nsIClipboard> have = do_GetService("@mozilla.org/widget/clipboard;1");
  if (have) return;                     // a toolkit that provides one wins (desktop GTK)
  static JihadClipboardFactory f;
  nsCOMPtr<nsIComponentRegistrar> reg;
  if (NS_FAILED(NS_GetComponentRegistrar(getter_AddRefs(reg))) || !reg) return;
  nsresult rv = reg->RegisterFactory(kJihadClipboardCID, "Jihad Clipboard", "@mozilla.org/widget/clipboard;1", &f);
  fprintf(stderr, "[jihad-bs] clipboard: %s (headless widget module does not provide one; T-688)\n",
          NS_SUCCEEDED(rv) ? "registered" : "REGISTRATION FAILED");
}

static void InstallClipboardHelper()
{
  nsCOMPtr<nsIClipboardHelper> have = do_GetService("@mozilla.org/widget/clipboardhelper;1");
  if (have) return;                     // a toolkit that already provides one wins (desktop GTK)
  nsCOMPtr<nsIComponentRegistrar> reg;
  if (NS_FAILED(NS_GetComponentRegistrar(getter_AddRefs(reg))) || !reg) return;
  nsresult rv = reg->RegisterFactory(kJihadClipboardHelperCID, "Jihad Clipboard Helper",
                                     "@mozilla.org/widget/clipboardhelper;1",
                                     &ClipboardHelperFactory());
  fprintf(stderr, "[jihad-bs] clipboardhelper: %s (headless widget module does not provide one)\n",
          NS_SUCCEEDED(rv) ? "registered" : "REGISTRATION FAILED");
}

// ── chrome-JS console bridge (T-067 / cavekit-input-bridging R6) ────────────────────────────
//
// WHY: nothing in this embedding listens to the console service, so EVERY error thrown by
// chrome JavaScript is discarded. That is not a small gap — `about:addons` renders a
// `<parsererror>`, `about:config`'s warning button does nothing, and in both cases the engine
// knows exactly why and we were throwing the explanation away. Two device round-trips were spent
// guessing at symptoms a single console line would have named.
//
// SCOPE, deliberate: only messages whose source is OUR chrome are printed. Errors from web content
// are the site's business, would be high-volume on real browsing, and could echo page data into the
// log, which F-163 forbids. $JIHAD_JS_CONSOLE=all lifts the filter for a debugging session; =0
// turns the bridge off entirely. A page's own console for a diagnosis is the web-compat component's
// (components/jihadWebCompat.js, T-721): jihad.compat.consoleHosts names the hosts, empty by default,
// and it writes their pages' errors, warnings, uncaught exceptions and media states as plain console
// messages ("compat: page [host] ..."), which this filter passes as the component's own, already
// scrubbed (an address in a message cut to its scheme and host; a script's source to its scheme,
// host and path's length, its last segment kept only when it is a .js file's name), cut to 300
// bytes and held to 50 console and 30 media lines a 10 s.
//
// F-8 tightening — the first version of this filter passed `about:` wholesale and passed EVERY
// empty source, and both are reachable by content: `about:blank` (and `about:srcdoc`) are the
// source name of script in a content-created iframe, and a script error raised from eval/data:
// carries no source name at all. Either one echoes page-controlled text into the persistent device
// log, which is the exact leak class the filter exists to prevent. So: chrome:// and resource://
// always; `about:` only for the specific chrome pages this browser drives (content cannot navigate
// to those); and an empty source only when the message is NOT an nsIScriptError — a plain
// nsIConsoleMessage comes from XPCOM internals (the chrome registry, NSS), never from page JS.
class JihadConsoleListener final : public nsIConsoleListener
{
public:
  NS_DECL_ISUPPORTS
  NS_IMETHOD Observe(nsIConsoleMessage* aMessage) override
  {
    if (!aMessage) return NS_OK;
    nsCOMPtr<nsIScriptError> err = do_QueryInterface(aMessage);
    nsAutoString src;
    if (err) err->GetSourceName(src);
    NS_ConvertUTF16toUTF8 src8(src);
    if (!sAll) {
      const char* s = src8.get();
      bool ours;
      if (!s || !*s) {
        ours = !err;                       // internal console message, not script (F-8)
      } else if (!strncmp(s, "chrome://", 9) || !strncmp(s, "resource://", 11)) {
        ours = true;
      } else {
        // The chrome about: pages we actually drive. NOT a prefix match on "about:" — that
        // admits about:blank, i.e. content (F-8).
        ours = !strcmp(s, "about:config") || !strcmp(s, "about:addons") ||
               !strcmp(s, "about:preferences") || !strcmp(s, "about:support");
      }
      if (!ours) return NS_OK;
    }
    // nsIConsoleMessage::message is `wstring`, not AString — it hands back a malloc'd
    // char16_t* the caller owns (unlike nsIScriptError::sourceName, which is AString).
    char16_t* raw = nullptr;
    aMessage->GetMessageMoz(&raw);
    // line AND column: a minified bundle is one line, and "line 2" of it names nothing — the
    // column, with the same file fetched on the host, names the call that threw (2026-10-16: the
    // NS_ERROR_NOT_INITIALIZED six sites throw from one-line bundles). An XPCOM result thrown to a
    // page comes with column 0 (its Exception object has none); for those the web-compat
    // component's trace mode (jihad.compat.trace) names the call from inside the page.
    uint32_t line = 0, col = 0;
    if (err) { err->GetLineNumber(&line); err->GetColumnNumber(&col); }
    fprintf(stderr, "[jihad-bs] js-console %s:%u:%u %s\n",
            src8.get() && *src8.get() ? src8.get() : "(no source)", line, col,
            raw ? NS_ConvertUTF16toUTF8(nsDependentString(raw)).get() : "");
    if (raw) NS_Free(raw);
    return NS_OK;
  }
  static bool sAll;
private:
  ~JihadConsoleListener() {}
};
bool JihadConsoleListener::sAll = false;
NS_IMPL_ISUPPORTS(JihadConsoleListener, nsIConsoleListener)

void JihadStallSamplerInit();   // GoannaRenderPage.cpp: $JIHAD_STALL_SAMPLER=<ms>, the stall sampler (diagnosis)

static void InstallConsoleListener()
{
  const char* e = getenv("JIHAD_JS_CONSOLE");
  if (e && *e && !strcmp(e, "0")) return;
  JihadConsoleListener::sAll = (e && !strcmp(e, "all"));
  nsCOMPtr<nsIConsoleService> cs = do_GetService("@mozilla.org/consoleservice;1");
  if (!cs) { fprintf(stderr, "[jihad-bs] js-console: no console service\n"); return; }
  RefPtr<JihadConsoleListener> l = new JihadConsoleListener();
  cs->RegisterListener(l);
  fprintf(stderr, "[jihad-bs] js-console bridge on (%s)\n",
          JihadConsoleListener::sAll ? "ALL sources" : "chrome/resource/about only");
}

// T-067 (cavekit-input-bridging R6): which widget components does this build actually have?
//
// The headless toolkit (build/desktop/patches/0006) registers FIVE widget contracts — app shell,
// screen manager, transferable, format converter, gfxinfo — and its own comment says "theme,
// clipboard, idle, … are still TODO". The desktop GTK2 build registers all of them. That is the
// single structural difference between the configuration where synthesized XUL input works
// (desktop) and the one where it SIGSEGV'd (device), so the missing set is evidence, not trivia:
// XUL frames are the heaviest users of nsITheme and the drag service, which is why HTML pages
// never noticed. Printed once at init, unconditionally, because a device round-trip costs five
// minutes and this is the cheapest possible way to make the difference visible in the daemon log.
static void ProbeWidgetComponents()
{
#ifndef JIHAD_OFFSCREEN_ONLY
  // Desktop GTK2 build with NO X server: getting the drag-service/clipboard
  // contracts CONSTRUCTS GTK widgets against a null display → gdk_window_new
  // assertion → SIGSEGV (found 2026-08-02: the no-X round-trip had not run since
  // this probe landed in T-067). The probe is diagnostics, not a dependency —
  // skip it rather than crash the daemon it exists to diagnose. The device
  // (JIHAD_OFFSCREEN_ONLY, headless toolkit) has no GTK and probes safely.
  // Checked on the OPENED display, not just $DISPLAY (review F15): DISPLAY=:99
  // with no Xvfb behind it crashes identically.
  const char* disp = getenv("DISPLAY");
  if (!disp || !*disp || !gdk_display_get_default()) {
    fprintf(stderr, "[jihad-bs] widget-probe skipped (GTK build, no usable display)\n");
    return;
  }
#endif
  static const char* kContracts[] = {
    "@mozilla.org/chrome/chrome-native-theme;1",   // nsITheme — every -moz-appearance XUL widget
    "@mozilla.org/widget/dragservice;1",           // EventStateManager drag-gesture path
    "@mozilla.org/widget/clipboard;1",
    "@mozilla.org/widget/lookandfeel;1",
    "@mozilla.org/widget/idleservice;1",
    "@mozilla.org/widget/appshell/headless;1",     // present: the control for this probe
    "@mozilla.org/gfx/screenmanager;1",            // present: the control for this probe
    nullptr
  };
  for (int i = 0; kContracts[i]; ++i) {
    nsCOMPtr<nsISupports> s = do_GetService(kContracts[i]);
    fprintf(stderr, "[jihad-bs] widget-probe %-46s %s\n", kContracts[i], s ? "PRESENT" : "ABSENT");
  }
}

// ── startup breadcrumbs ─────────────────────────────────────────────────────
// The TouchPad has no debugger and no core dumps: when the daemon dies during
// engine bring-up, the ONLY evidence is what reached the log before it went. A
// SIGSEGV inside this function is otherwise indistinguishable from one three
// steps later, which costs a device round-trip per hypothesis. Unbuffered stderr,
// one line per step, so the last line printed names the step that was running.
// Cheap enough to leave on permanently (a dozen writes, once per process).
static void initStep(const char* what) {
  fprintf(stderr, "[jihad-bs] init: %s\n", what);
  fflush(stderr);
}

// ── the startup cache must not outlive the scripts it was compiled from ──────────────────────
// The engine keeps COMPILED chrome scripts (JS components, .jsm modules, XUL) in
// <ProfLD>/startupCache, keyed by path alone. A desktop application throws that cache away when
// its version or build id changes (nsAppRunner's compatibility check). An embedder has no such
// check, and this one keeps ProfLD in $APP/cache, which an upgrade does not touch.
//
// Measured 2026-10-05: a changed components/jihadPrint.js was on disk, the daemon had been
// restarted, and it ran the PREVIOUS version out of the cache. That version had no dry-run
// branch, so a test meant to send nothing printed a sheet on a real printer. The same would
// happen to every script changed by an upgrade.
//
// So the bundle is fingerprinted and the fingerprint kept beside the cache; a different
// fingerprint, or none, removes the cache before the engine can read it. The fingerprint is:
//   - the bundle id: <gre>/jihad-bundle.id, one line written by make-device-bundle.sh from the
//     CONTENT of every file in the bundle. This is what an upgrade changes.
//   - size and modification time of every file directly in the GRE directory (the engine
//     library, the daemon, the manifests) and of this project's own components/jihad*: the
//     files a developer pushes by hand, which the bundle id knows nothing about.
// About seventy stat() calls. Fingerprinting every script (two thousand files) was tried first
// and measured on the device at 1.3 to 2.9 s per start; cryptofs is slow at this.
static void FingerprintDir(const std::string& dir, const std::string& rel, const char* prefix,
                           uint64_t* sum, unsigned* files) {
  DIR* d = opendir(dir.c_str());
  if (!d) return;
  const size_t plen = prefix ? strlen(prefix) : 0;
  while (struct dirent* e = readdir(d)) {
    if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
    if (plen && strncmp(e->d_name, prefix, plen) != 0) continue;
    const std::string path = dir + "/" + e->d_name;
    const std::string name = rel.empty() ? std::string(e->d_name) : rel + "/" + e->d_name;
    struct stat st;
    if (lstat(path.c_str(), &st) != 0 || !S_ISREG(st.st_mode)) continue;
    // FNV-1a over "name|size|mtime"; the per-file values are ADDED, so the order readdir
    // happens to return them in does not matter.
    char rec[64];
    snprintf(rec, sizeof rec, "|%lld|%lld", (long long)st.st_size, (long long)st.st_mtime);
    uint64_t h = 1469598103934665603ULL;
    for (const char* c = name.c_str(); *c; ++c) { h ^= (unsigned char)*c; h *= 1099511628211ULL; }
    for (const char* c = rec; *c; ++c)          { h ^= (unsigned char)*c; h *= 1099511628211ULL; }
    *sum += h;
    ++*files;
  }
  closedir(d);
}

static void DropStaleStartupCache(const char* greDir, const std::string& cacheDir) {
  struct timespec t0; clock_gettime(CLOCK_MONOTONIC, &t0);
  uint64_t sum = 0; unsigned files = 0;
  const std::string gre(greDir);
  FingerprintDir(gre, "", nullptr, &sum, &files);
  FingerprintDir(gre + "/components", "components", "jihad", &sum, &files);
  // T-597: the files the bundle names in jihad-watch.list (the engine's loose files this branch changes and this
  // project's chrome, make-device-bundle.sh): a binding pushed by hand under a running daemon changes their size or
  // time without changing the bundle id, and must drop the cache all the same
  if (FILE* wl = fopen((gre + "/jihad-watch.list").c_str(), "r")) {
    char line[512];
    while (fgets(line, sizeof line, wl)) {
      line[strcspn(line, "\r\n")] = 0;
      if (!line[0] || strstr(line, "..")) continue;
      struct stat st;
      if (stat((gre + "/" + line).c_str(), &st) != 0 || !S_ISREG(st.st_mode)) continue;
      char rec[600];
      snprintf(rec, sizeof rec, "%s|%lld|%lld", line, (long long)st.st_size, (long long)st.st_mtime);
      uint64_t h = 1469598103934665603ULL;
      for (const char* c = rec; *c; ++c) { h ^= (unsigned char)*c; h *= 1099511628211ULL; }
      sum += h;
      ++files;
    }
    fclose(wl);
  }
  char id[80] = "";
  if (FILE* f = fopen((gre + "/jihad-bundle.id").c_str(), "r")) {
    if (!fgets(id, sizeof id, f)) id[0] = 0;
    fclose(f);
    id[strcspn(id, "\r\n")] = 0;
  }
  {
    uint64_t h = 1469598103934665603ULL;
    for (const char* c = id; *c; ++c) { h ^= (unsigned char)*c; h *= 1099511628211ULL; }
    sum += h;
  }
  char now[32]; snprintf(now, sizeof now, "%016llx", (unsigned long long)sum);
  struct timespec t1; clock_gettime(CLOCK_MONOTONIC, &t1);
  const long ms = (t1.tv_sec - t0.tv_sec) * 1000L + (t1.tv_nsec - t0.tv_nsec) / 1000000L;

  const std::string stampPath = cacheDir + "/startupCache.bundle";
  char was[32] = "";
  if (FILE* f = fopen(stampPath.c_str(), "r")) {
    if (!fgets(was, sizeof was, f)) was[0] = 0;
    fclose(f);
    was[strcspn(was, "\r\n")] = 0;
  }
  if (!strcmp(was, now)) {
    fprintf(stderr, "[jihad-bs] startup cache: bundle unchanged (id %s, %u files, %s, %ld ms) — kept\n",
            id[0] ? id : "none", files, now, ms);
    return;
  }
  // Remove the cache FIRST and record the fingerprint only once it is gone: a failure in
  // between leaves no stamp, and the next start tries again.
  const std::string dir = cacheDir + "/startupCache";
  unsigned removed = 0; bool clean = true;
  if (DIR* d = opendir(dir.c_str())) {
    while (struct dirent* e = readdir(d)) {
      if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
      const std::string path = dir + "/" + e->d_name;
      struct stat st;
      if (lstat(path.c_str(), &st) != 0 || !S_ISREG(st.st_mode)) continue;
      if (unlink(path.c_str()) == 0) ++removed; else clean = false;
    }
    closedir(d);
  }
  if (clean) {
    if (FILE* f = fopen(stampPath.c_str(), "w")) { fprintf(f, "%s\n", now); fclose(f); }
  }
  fprintf(stderr, "[jihad-bs] startup cache: bundle %s (id %s, %u files, %s -> %s, %ld ms) — %u cached file(s) %s\n",
          was[0] ? "CHANGED" : "not seen before", id[0] ? id : "none", files, was[0] ? was : "none", now, ms,
          removed, clean ? "dropped" : "could NOT be dropped");
}

bool
EngineHost::Init(const char* greDir)
{
  if (mInited) {
    return true;
  }
  if (!greDir || !*greDir) {
    return false;
  }

  // ── NPAPI plugin search path (addons R7), set BEFORE the engine starts ──────
  // nsPluginHost reads MOZ_PLUGIN_PATH once during its first scan, so this has to
  // be in the environment before XRE comes up, not after.
  //
  // Three directories, in precedence order:
  //   <profile>/plugins   user-installed, variant-scoped, removed with the profile
  //                       by this variant's prerm (Gecko's own convention)
  //   kSystemPluginDir    the device's own NPAPI plugin folder for the stock browser SERVER,
  //                       where the HP Flash plugin app installs libflashplayer.so — READ
  //                       ONLY, and only if it exists (owner decision 2026-10-02,
  //                       cavekit-addons-extensions.md R7). Until then nothing we shipped
  //                       gave a user Flash: the profile folder is empty after an install and
  //                       every Flash run had depended on a hand-copied library. Nothing is
  //                       copied or written there; removing that app removes Flash from us.
  //   <greDir>/plugins    anything shipped in the bundle
  // /usr/lib/BrowserPlugins is still NOT scanned: that is LunaSysMgr's adapter-shim folder
  // (BrowserAdapter*.so), not content plugins. The profile directory is created so the path
  // is real rather than aspirational — an absent directory is silently skipped and looks
  // identical to a plugin that failed to load. The profile comes first, and a Flash copy
  // there REPLACES the system one rather than joining it (see below).
  if (!getenv("MOZ_PLUGIN_PATH")) {
    const std::string& prof = jihad::RuntimeProfileDir();
    std::string path;
    if (!prof.empty()) {
      std::string pdir = prof + "/plugins";
      mkdir(pdir.c_str(), 0755);          // harmless if it exists
      path = pdir;
    }
    // The system folder is skipped when the profile already has its own libflashplayer.so:
    // the plugin host does NOT fold two copies at different paths into one — with both
    // scanned, about:plugins listed both files under one "Adobe Flash" and every MIME type
    // twice (seen on the device 2026-10-02). Flash is the only thing that folder holds.
    struct stat sysSt;
    const bool ownFlash = !prof.empty() && access((prof + "/plugins/libflashplayer.so").c_str(), R_OK) == 0;
    if (!ownFlash && stat(jihad::kSystemPluginDir, &sysSt) == 0 && S_ISDIR(sysSt.st_mode)) {
      if (!path.empty()) path += ":";
      path += jihad::kSystemPluginDir;
    }
    if (!path.empty()) path += ":";
    path += std::string(greDir) + "/plugins";
    setenv("MOZ_PLUGIN_PATH", path.c_str(), 0);
    printf("[jihad-bs] plugin search path: %s\n", path.c_str());
  }

  // ── How the OOP plugin host gets launched (addons R7) ───────────────────────
  // XRE execs the NPAPI child as <greDir>/plugin-container directly. That binary
  // is cross-built against the bundled glibc 2.23 but its PT_INTERP names the
  // SYSTEM loader (/lib/ld-linux.so.3, webOS's glibc 2.8), so exec'ing it as-is
  // resolves the wrong libc and it dies before main(). Launch it the same way the
  // upstart job launches this daemon: through our own loader, with an explicit
  // library path.
  //
  // A /bin/sh wrapper doing the same re-exec is NOT an alternative, and the
  // reason is worth keeping: the child inherits LD_LIBRARY_PATH pointing at the
  // bundled tree (the job sets it, and GeckoChildProcessHost sets it again from
  // gGREBinPath), so /bin/sh — itself a 2.8 binary — loads OUR 2.23 libc and
  // segfaults instantly. The parent then sees the IPC socketpair's peer close
  // ("pipe error (58): Connection reset by peer") and LoadModule returns null.
  //
  // Set only when the loader is actually present, so desktop builds — where the
  // binary runs against the system loader as usual — are untouched.
  if (!getenv("MOZ_CHILD_PROCESS_LOADER")) {
    std::string loader = std::string(greDir) + "/ld-2.23.so";
    if (access(loader.c_str(), X_OK) == 0) {
      setenv("MOZ_CHILD_PROCESS_LOADER", loader.c_str(), 0);
      setenv("MOZ_CHILD_PROCESS_LOADER_PATH", greDir, 0);
      printf("[jihad-bs] child process loader: %s (library-path %s)\n",
             loader.c_str(), greDir);
    }
  }

  // The plugin child's own free-running repaint timer (patch 0026) is OFF unless asked for.
  // Measured 2026-10-06 on jihad-anim.swf: Flash invalidates itself at its content rate (~28/s),
  // so that timer and the daemon's pull were second and third producers beating against it —
  // 34 draws/s for 30 fps content, a gap histogram spread from <16 to 55 ms. With Flash as the
  // only producer the gaps gather in one bucket (32-39 ms) and each tick does a third less
  // work. The daemon still asks for a frame when the plugin goes quiet (requestNextPluginFrame),
  // so a plugin that never invalidates itself is drawn, slowly, and a wedged one recovers.
  // The child reads this from the environment it inherits; an explicit value still wins (A/B).
  setenv("JIHAD_PLUGIN_SELF_DRIVE", "0", 0);

  initStep("resolving greDir");
  nsCOMPtr<nsIFile> dir;
  nsresult rv = NS_NewNativeLocalFile(nsDependentCString(greDir),
                                      /* followLinks */ true,
                                      getter_AddRefs(dir));
  if (NS_FAILED(rv) || !dir) {
    return false;
  }

  // greDir doubles as the application directory for this headless embedder.
  // Provide a PROFILE dir ("ProfD"/"ProfLD") so cookies.sqlite, permissions,
  // and the disk cache persist across daemon restarts — without it the cookie
  // service is memory-only and consent/login cookies die with the process
  // (the Atlas WPE consent-bounce lesson).
  //
  // F-5: $JIHAD_PROFILE_DIR was the ONE path environment variable that bypassed
  // JihadRuntimePaths.h entirely — taken on trust, with no R8 user-volume check
  // and no ownership/mode validation, while $JIHAD_DUMP, $JIHAD_INJECT and
  // $JIHAD_DOWNLOAD_DIR all went through the shared helpers. Both halves are now
  // derived there and nothing but the leaf names appears at this call site:
  //   RuntimeProfileDir()  ProfD  — durable: cookies.sqlite, prefs, permissions
  //   RuntimeCacheDir()    ProfLD — disposable: cache2, startupCache
  // Both resolve to the app's own directory on cryptofs, which is where isis
  // (CookieJarPath/CachePath under /media/cryptofs/.browser) and Atlas (netdata/
  // netcache/cookies.db in its app deviceroot) both put them — see the header for
  // the VFAT locking reason that decided it. Each honours its env override
  // through RuntimeResolvePath (canonicalised, R8-guarded) and is created and
  // validated before it is handed to the engine: a symlink planted at either path
  // is refused, and /media/internal is refused unconditionally.
  //
  // There is deliberately NO fallback to <greDir>/../profile any more. That was
  // the pre-T-057 location, and now that the daemon RUNS IN PLACE from the app
  // bundle it would resolve to $APP/deviceroot/profile — next to the engine
  // binaries, where a profile has no business being. Degrading to memory-only
  // cookies with a loud line is the honest outcome.
  initStep("resolving the profile + cache dirs");
  {
    const std::string& profDir  = jihad::RuntimeProfileDir();
    const std::string& cacheDir = jihad::RuntimeCacheDir();
    fprintf(stderr, "[jihad-bs] profile ProfD=%s ProfLD=%s\n",
            profDir.empty()  ? "(none — cookies memory-only)" : profDir.c_str(),
            cacheDir.empty() ? "(none — disk cache off)"      : cacheDir.c_str());
    nsCOMPtr<nsIFile> prof, local;
    if (!profDir.empty() &&
        NS_SUCCEEDED(NS_NewNativeLocalFile(nsDependentCString(profDir.c_str()),
                                           true, getter_AddRefs(prof))) && prof) {
      prof->Normalize();
      if (!cacheDir.empty() &&
          NS_SUCCEEDED(NS_NewNativeLocalFile(nsDependentCString(cacheDir.c_str()),
                                             true, getter_AddRefs(local))) && local) {
        local->Normalize();
      } else {
        local = nullptr;   // provider falls back to ProfD; cache2 shares the profile tree
      }
      sJihadDirProvider = new JihadDirProvider(prof, local);
      NS_ADDREF(sJihadDirProvider);
    }
    if (!cacheDir.empty()) {
      initStep("checking the startup cache against the bundle");
      DropStaleStartupCache(greDir, cacheDir);
    }
  }
  initStep("XRE_InitEmbedding2");
  rv = XRE_InitEmbedding2(dir, dir, sJihadDirProvider);
  mInited = NS_SUCCEEDED(rv);
  initStep(mInited ? "XRE_InitEmbedding2 OK" : "XRE_InitEmbedding2 FAILED");
  // Which of our own engine exports this libxul has (a missing optional one is otherwise
  // silent — its feature just falls back). docs/ENGINE.md.
  if (mInited) jihad::ReportEngineExports();
  // RE-ARM the fatal-signal dump. SpiderMonkey installs its own SIGSEGV handler
  // during engine init (the wasm/asm.js bounds-check trap) and replaces ours, so
  // the install in main() no longer covers anything from here on — which is
  // exactly the window the device crash lives in. Measured: without this, a fault
  // after engine init produced no report at all. See JihadCrashReport.h.
  jihad::JihadInstallCrashHandler();

  // Override "@mozilla.org/prompter;1" so content dialogs (alert/confirm/prompt)
  // are captured by our sink instead of trying to open a chrome dialog window,
  // which is absent in the headless daemon and would otherwise hang the load.
  // With no sink installed the default is deny/OK — the engine never blocks.
  if (mInited) {
    initStep("InstallDialogService");
    InstallDialogService();
    initStep("InstallDownloadService");
    InstallDownloadService();
    // MUST precede XRE_NotifyProfile(): DoStartup() runs the add-on manager,
    // whose very first act is to read Services.appinfo.version — and without a
    // real nsIXULAppInfo that is `undefined`, which is what crashed the daemon on
    // device. See the JihadAppInfo block above for the full chain.
    initStep("InstallAppInfoService (nsIXULAppInfo/nsIXULRuntime)");
    if (!InstallAppInfoService())
      fprintf(stderr, "[jihad-bs] WARNING: could not register the app-info service — "
                      "the add-on manager will fail and may take the process with it\n");
    ProbeAppInfo("late-backstop");
    ProbeWidgetComponents();   // T-067/R6 — see the comment on the function
    InstallConsoleListener();  // T-067/R6 — chrome JS errors were being discarded entirely
    JihadStallSamplerInit();   // off unless $JIHAD_STALL_SAMPLER is set (the stall rounds)
    {  // the clock hold (T-500): jihad.cpu.hold, default on — JihadBrowserServer.cpp's tick loop
      nsCOMPtr<nsIPrefBranch> p = do_GetService("@mozilla.org/preferences-service;1");
      bool on = true;
      if (p && NS_SUCCEEDED(p->GetBoolPref("jihad.cpu.hold", &on))) ::gJihadClockHoldEnabled = on;
      bool follow = true;
      if (p && NS_SUCCEEDED(p->GetBoolPref("jihad.viewport.followOverflow", &follow))) ::gJihadViewportFollow = follow;
      if (!::gJihadClockHoldEnabled) fprintf(stderr, "[jihad-bs] clock hold off by pref (jihad.cpu.hold)\n");
    }
    InstallClipboardHelper();  // T-067/R6 — without it chrome/global/content/config.js aborts
    InstallClipboard();        // T-688: Copy Image's picture for the engine's own paste
    // ── announce the profile ────────────────────────────────────────────────
    // XRE_InitEmbedding2 takes the directory provider but does NOT arm it:
    // nsXREDirProvider::GetFile short-circuits EVERY profile key with
    //   if (!mProfileNotified) return NS_ERROR_FAILURE;
    // BEFORE it ever consults the embedder's provider, and mProfileNotified is
    // only set by XRE_NotifyProfile()/DoStartup(). So without this call
    // NS_GetSpecialDirectory("ProfD") fails process-wide, and every consumer
    // that keys off it silently degrades to memory-only — nsCookieService takes
    // its "couldn't get cookie file" branch in InitDBStates(), which is exactly
    // why cookies.sqlite was never created and cookies died with the daemon
    // (browser-services R2). nsXULAppAPI.h documents this call as mandatory for
    // scenario 1 (profile chosen before XRE_InitEmbedding): "XRE_NotifyProfile
    // should be called immediately after XRE_InitEmbedding".
    // It also fires profile-do-change / profile-after-change, the notifications
    // profile-scoped services wait on. Called BEFORE the pref block below
    // because DoStartup() runs Preferences::ResetAndReadUserPrefs(), which would
    // otherwise discard the runtime prefs we set here.
    //
    // KILL SWITCH (device bring-up): $JIHAD_NO_PROFILE_NOTIFY=1 skips this call.
    // It exists because XRE_NotifyProfile is the single heaviest thing engine
    // init does — DoStartup() re-reads user prefs, starts the JS Add-on Manager
    // and fires profile-do-change/profile-after-change, i.e. it runs a large
    // amount of GRE JavaScript that the desktop dist has in full and the trimmed
    // device bundle may not. Setting the switch turns a "does the daemon come up
    // at all" question into ONE run instead of a rebuild-and-reflash cycle. With
    // it set, cookies degrade to memory-only (that is exactly what this call was
    // added to fix), so it is a diagnostic, never a shipping configuration.
    const char* noNotify = getenv("JIHAD_NO_PROFILE_NOTIFY");
    if (sJihadDirProvider && !(noNotify && *noNotify && strcmp(noNotify, "0"))) {
      jihad::JihadMaybeTestCrash();   // $JIHAD_TEST_CRASH — proves the handler fires
    initStep("XRE_NotifyProfile (DoStartup: prefs + addons + profile-after-change)");
      XRE_NotifyProfile();
      initStep("XRE_NotifyProfile returned");
    } else if (sJihadDirProvider) {
      initStep("XRE_NotifyProfile SKIPPED ($JIHAD_NO_PROFILE_NOTIFY) — cookies will be memory-only");
    }
    // Mobile-browser defaults. <meta name=viewport> is off by default on desktop
    // Goanna; a webOS phone browser must honor it (drives msgMetaViewportSet).
    initStep("preferences-service");
    nsCOMPtr<nsIPrefBranch> pb =
      do_GetService("@mozilla.org/preferences-service;1");
    if (pb) pb->SetBoolPref("dom.meta-viewport.enabled", true);
    // Force devicePixelRatio = 1.0 so 1 CSS px == 1 buffer (device) px. The shared
    // framebuffer the adapter hands us IS in device pixels, and RenderDocument scales
    // content by AppUnitsPerDevPixel/60 == 1/DPR. Left on "auto", the device context
    // derives a DPR from the fixed 1024x768 screen (DPR 1.333 = 1024/768), so content
    // rendered at 1/1.333 = 0.75 filled only 75% of the buffer (white bars) and text
    // laid out at the wrong width. Pinning DPR=1 makes the page fill the buffer at 1:1;
    // user pinch-zoom is still handled separately via setZoomAndScroll (full zoom).
    if (pb) pb->SetCharPref("layout.css.devPixelsPerPx", "1.0");
    // Set the complete, identifiable UA HERE via general.useragent.override. NB on
    // goanna.js: the loose $greDir/goanna.js IS loaded by libpref (proven on-device —
    // the F-235 surfacecache cap appended there fixed the blank-degradation, and gfx
    // "Once" prefs snapshot it before Init returns), BUT a UA override placed only
    // there did NOT stick for navigator.userAgent under this embedding — the observed
    // fallback was the branding-stripped engine default "Mozilla/5.0 (X11; Linux
    // armv7l; rv:6.9) Goanna/ /6.9". Setting it as a runtime pref makes
    // nsHttpHandler::PrefsChanged pick it up reliably. SetUserAgentOverride ignores
    // the empty setUserAgent the adapter sends at connect, so this value sticks.
    //   Tokens: webOS/TouchPad platform; Goanna/6.9 (engine); UXP/<commit> (build);
    //   Firefox/52.9 (site-compat, ESR52 base); ECMAScript/2024 (JS level UXP b2594a4
    //   supports: Object.groupBy, Promise.withResolvers, String.isWellFormed, ...).
    // Keep JIHAD_UA in sync with build/webos-oe/make-device-bundle.sh docs and NOTICE.
    initStep("general.useragent.override");
    if (pb) pb->SetCharPref("general.useragent.override", JIHAD_USER_AGENT);
    // Menu/popup rollover highlight. This build has NO native theme (cairo-headless;
    // nsNativeThemeGTK reports every widget unsupported — patch 0008), so a XUL menuitem's
    // :hover state, which the platform theme normally draws, paints nothing at all: rows
    // gave no feedback under the finger and there was no indication of what a lift would
    // pick. Register an AGENT-level sheet that draws it ourselves, keyed on the
    // `_moz-menuactive` attribute XUL sets on the item under the pointer. Agent level so it
    // cannot be overridden by document CSS and needs no chrome package of its own.
    initStep("menu highlight sheet");
    {
      // Written to a real FILE and registered as file://, not a data: URI: a percent-encoded
      // data:text/css sheet registered with rv=0 and then did nothing at all — not even a
      // rule that painted EVERY menuitem — so its body was never parsed. A file is also
      // inspectable on the device when a style question comes up again.
      std::string cssPath = jihad::RuntimeResolvePath("1", "jihad-menu.css");
      bool wrote = false;
      if (!cssPath.empty()) {
        FILE* f = fopen(cssPath.c_str(), "wb");
        if (f) {
          static const char kCss[] =
            "menuitem[_moz-menuactive=\"true\"],\n"
            "menu[_moz-menuactive=\"true\"] {\n"
            "  background-color: #3d6fb4 !important;\n"
            "  color: #ffffff !important;\n"
            "}\n"
            "menuitem[_moz-menuactive=\"true\"][disabled=\"true\"] {\n"
            "  background-color: transparent !important;\n"
            "  color: GrayText !important;\n"
            "}\n";
          wrote = fwrite(kCss, 1, sizeof(kCss) - 1, f) == sizeof(kCss) - 1;
          fclose(f);
          chmod(cssPath.c_str(), 0644);
        }
      }
      nsCOMPtr<nsIStyleSheetService> sss =
        do_GetService("@mozilla.org/content/style-sheet-service;1");
      nsCOMPtr<nsIIOService> ios = do_GetService("@mozilla.org/network/io-service;1");
      if (wrote && sss && ios) {
        nsCOMPtr<nsIURI> uri;
        nsAutoCString spec("file://");
        spec.Append(cssPath.c_str());
        if (NS_SUCCEEDED(ios->NewURI(spec, nullptr, nullptr, getter_AddRefs(uri))) && uri) {
          nsresult rvS = sss->LoadAndRegisterSheet(uri, nsIStyleSheetService::AGENT_SHEET);
          fprintf(stderr, "[jihad-bs] menu highlight sheet: %s rv=0x%x\n",
                  cssPath.c_str(), (unsigned)rvS);
        }
      } else {
        fprintf(stderr, "[jihad-bs] menu highlight sheet: NOT registered (wrote=%d)\n", (int)wrote);
      }
    }
    // Per-domain User-Agent overrides so modern sites serve working content (see jihadUaTable).
    initStep("registering the per-domain UA observer");
    jihadRegisterUaOverride();
    // NOTE: the low-RAM (512 MB) memory + repaint tuning prefs are NOT set here — a SetIntPref at
    // this point is too late for the "Once"-style gfx prefs (image.mem.surfacecache.max_size_kb,
    // layout.frame_rate), which gfxPlatform snapshots during XRE_InitEmbedding2 BEFORE this returns
    // (Codex F-235). They live in goanna.js instead (loaded before gfx init), appended from TWO
    // places since 2026-08-10 (T-111): the device-only values still inline in
    // build/webos-oe/make-device-bundle.sh, and the eleven that back about:preferences rows, which
    // moved to packaging/prefs/jihad-platform-prefs.js so the DESKTOP build appends them too.
    // The read-back below still checks a value from the inline block, so it stays a valid probe.
    // Critically, the stock surfacecache cap is 1 GB, which
    // is catastrophic on a 512 MB device (the surface memory grows until the live render is evicted
    // to near-blank); goanna.js overrides it to a small bounded value.
    // Read-back check (inspector P3): confirm the goanna.js low-RAM block actually
    // loaded by reading one of its prefs. Logs the live value — if it prints the
    // stock default (1048576 = 1 GB) the loose-pref load is broken and every
    // low-RAM pref is dead; investigate before trusting memory behavior.
    if (pb) {
      int32_t sc = -1;
      pb->GetIntPref("image.mem.surfacecache.max_size_kb", &sc);
      fprintf(stderr, "[jihad-bs] prefs check: surfacecache.max_size_kb=%d (%s)\n",
              sc, sc == 32768 ? "goanna.js low-RAM block ACTIVE"
                              : "UNEXPECTED — goanna.js block missing/stale?");
      bool tiles = false;
      pb->GetBoolPref("layers.enable-tiles", &tiles);
      fprintf(stderr, "[jihad-bs] prefs check: layers.enable-tiles=%d\n", (int)tiles);
    }
    // NOTE: PSM/NSS (TLS) is force-initialized on the main thread in
    // GoannaRenderPage::LoadUrl (it is not registered yet this early at engine init).
    initStep("engine init complete");
  }
  return mInited;
}

already_AddRefed<nsIWebBrowser>
EngineHost::CreateBrowser()
{
  if (!mInited) {
    return nullptr;
  }
  nsCOMPtr<nsIWebBrowser> webBrowser =
    do_CreateInstance(JIHAD_NS_WEBBROWSER_CONTRACTID);
  return webBrowser.forget();
}

void
EngineHost::Shutdown()
{
  if (!mInited) {
    return;
  }
  // Clear the process-global service sinks before XPCOM teardown so a late
  // prompt/download callback can never call through a dangling sink pointer
  // (Codex P0). These services are driven on the embedding (main) thread, and
  // the sink must only be set/cleared from that thread; clearing here is the
  // process-lifetime backstop even if a caller forgot to clear its own sink.
  // F-9: abort anything still downloading FIRST, while the sink is still
  // installed — that is what lets each interrupted download deliver its terminal
  // msgDownloadError and delete its own "<target>.part" + placeholder instead of
  // leaving them as residue (R8). Nothing in the engine will call us back after
  // this, so the service terminates them itself rather than waiting.
  // The memory guard's thread stops before anything of the engine goes: it may ask the JS engine to stop a script, and
  // that context is torn down below (Codex review 2026-11-19).
  if (sJihadGuardThreadUp) { sJihadGuardThreadStop = true; pthread_join(sJihadGuardThread, nullptr); sJihadGuardThreadUp = false; }
  ShutdownDownloadService();
  ShutdownDialogService();
  SetDownloadSink(nullptr);
  // CAUTION (Codex P1): XRE_TermEmbedding tears down the process-wide runtime.
  // The caller MUST have released every nsIWebBrowser and listener first. In the
  // daemon this is invoked once at process exit, after BrowserPageManager has
  // destroyed all pages; it must never run while any BrowserPage/nsIWebBrowser
  // is still live. A future revision should track outstanding instances and
  // assert the count is zero here.
  XRE_TermEmbedding();
  mInited = false;
}

// ── low-memory guardrail ────────────────────────────────────────────────────
// Ported patterns: Palm BrowserServer memchute watcher (doMemWatch — timed poll,
// malloc_trim + tiered purge) and Atlas WPE's memory budget lesson (the budget
// must sit near the REAL free memory or the engine grows past what the system
// can commit and dies before it ever purges — exactly the 512 MB Pre 3 risk).
// Goanna already has the reaction machinery: the "memory-pressure" observer
// notification drives JS GC/CC, image surface discard, and cache eviction
// (nsMemoryImpl/FlushMemory subscribers) — we just have to FIRE it, because in
// this bare embedding nothing else watches system memory.

// Available-memory estimate in kB: MemFree + Buffers + (Cached - Shmem). The
// webOS 3 kernel (2.6.35) predates MemAvailable, and its Cached INCLUDES
// shmem/tmpfs pages, which are NOT reclaimable — and this device leans on them
// (the YAP shared framebuffers are SysV shm). Counting them would over-estimate
// headroom and let the guardrail miss the OOM it exists to prevent (inspector
// P3). Same /proc/meminfo fields the Palm BrowserServer getMemInfo read.
static long jihadAvailableKb() {
  FILE* f = fopen("/proc/meminfo", "r");
  if (!f) return -1;
  char line[128]; long freeKb = 0, buffersKb = 0, cachedKb = 0, shmemKb = 0; int got = 0;
  while (got < 4 && fgets(line, sizeof(line), f)) {
    long v = 0;
    if (sscanf(line, "MemFree: %ld", &v) == 1)      { freeKb = v;    ++got; }
    else if (sscanf(line, "Buffers: %ld", &v) == 1) { buffersKb = v; ++got; }
    else if (sscanf(line, "Cached: %ld", &v) == 1)  { cachedKb = v;  ++got; }
    else if (sscanf(line, "Shmem: %ld", &v) == 1)   { shmemKb = v;   ++got; }
  }
  fclose(f);
  long reclaimable = cachedKb - shmemKb; if (reclaimable < 0) reclaimable = 0;
  return freeKb + buffersKb + reclaimable;
}

// T-634 (Herrie 93b783c6f32, Atlas 6dc2cca, an experiment): the kernel's own MemAvailable formula (3.14+), computed
// from 2.6.35's fields: MemFree less the reserve (each zone's high watermark), plus the file LRU and the reclaimable
// slab, each less the part the kernel keeps (half, at most the low watermark). Shmem is on the anon LRU since 2.6.28,
// so it is not counted. JIHAD_MEM_AVAILABLE=kernel makes the guard use it; =log only logs both estimates.
static long jihadAvailableKbKernel() {
  long freeKb = -1, activeFile = 0, inactiveFile = 0, srecl = 0, v;
  FILE* f = fopen("/proc/meminfo", "r");
  if (!f) return -1;
  char line[128];
  while (fgets(line, sizeof(line), f)) {
    if (sscanf(line, "MemFree: %ld", &v) == 1) freeKb = v;
    else if (sscanf(line, "Active(file): %ld", &v) == 1) activeFile = v;
    else if (sscanf(line, "Inactive(file): %ld", &v) == 1) inactiveFile = v;
    else if (sscanf(line, "SReclaimable: %ld", &v) == 1) srecl = v;
  }
  fclose(f);
  long lowPages = 0, highPages = 0;
  if (FILE* z = fopen("/proc/zoneinfo", "r")) {
    while (fgets(line, sizeof(line), z)) {
      if (sscanf(line, " low %ld", &v) == 1) lowPages += v;
      else if (sscanf(line, " high %ld", &v) == 1) highPages += v;
    }
    fclose(z);
  }
  if (freeKb < 0) return -1;
  const long lowKb = lowPages * 4, reserveKb = highPages * 4, pagecache = activeFile + inactiveFile;
  long avail = freeKb - reserveKb;
  avail += pagecache - std::min(pagecache / 2, lowKb);
  avail += srecl - std::min(srecl / 2, lowKb);
  return avail < 0 ? 0 : avail;
}

static int jihadMemAvailableMode() {   // 0 upstream (the sum above), 1 the kernel's formula, 2 log both
  static int mode = -1;
  if (mode < 0) {
    const char* v = getenv("JIHAD_MEM_AVAILABLE");
    mode = !v ? 0 : !strcmp(v, "kernel") ? 1 : !strcmp(v, "log") ? 2 : 0;
  }
  return mode;
}

// Pages swapped in since boot (/proc/vmstat pswpin, 4 kB each), or -1.
// Pages swapped in AND out since boot: 2026-11-08's stall was the swap-OUT storm (200-1400 pages a second, the
// kernel making room for the browser's heaps and the video's cache pages) that saturated the eMMC beside the swap-ins.
static long jihadSwapInPages() {
  FILE* f = fopen("/proc/vmstat", "r");
  if (!f) return -1;
  char line[96]; long in = -1, out = -1, v;
  while (fgets(line, sizeof(line), f)) {
    if (in < 0 && sscanf(line, "pswpin %ld", &v) == 1) in = v;
    else if (out < 0 && sscanf(line, "pswpout %ld", &v) == 1) out = v;
    if (in >= 0 && out >= 0) break;
  }
  fclose(f);
  return in < 0 ? -1 : in + (out > 0 ? out : 0);
}

static long jihadRssKb(const char* statusPath) {
  FILE* f = fopen(statusPath, "r");
  if (!f) return 0;
  char line[128]; long v = 0;
  while (fgets(line, sizeof(line), f)) if (sscanf(line, "VmRSS: %ld", &v) == 1) break;
  fclose(f);
  return v;
}

// This daemon's Flash players: its children whose command line names plugin-container. With kill set they are
// ended (the engine sees the channel close and shows its crashed-plugin box). Returns their resident kB, or with
// kill the number ended.
static long jihadOwnPlayers(bool kill_) {
  DIR* d = opendir("/proc");
  if (!d) return 0;
  const pid_t self = getpid(); long total = 0;
  while (struct dirent* e = readdir(d)) {
    if (e->d_name[0] < '1' || e->d_name[0] > '9') continue;
    char path[64]; snprintf(path, sizeof(path), "/proc/%s/stat", e->d_name);
    FILE* f = fopen(path, "r");
    if (!f) continue;
    char buf[512]; size_t n = fread(buf, 1, sizeof(buf) - 1, f); fclose(f); buf[n] = 0;
    const char* rp = strrchr(buf, ')');   // the command name may hold spaces and parentheses: read past the last ')'
    int ppid = 0; char st = 0;
    if (!rp || sscanf(rp + 1, " %c %d", &st, &ppid) != 2 || ppid != self) continue;
    snprintf(path, sizeof(path), "/proc/%s/cmdline", e->d_name);
    f = fopen(path, "r");
    if (!f) continue;
    n = fread(buf, 1, sizeof(buf) - 1, f); fclose(f); buf[n] = 0;
    for (size_t i = 0; i < n; ++i) if (!buf[i]) buf[i] = ' ';
    if (!strstr(buf, "plugin-container")) continue;
    if (kill_) { if (kill((pid_t)atol(e->d_name), SIGKILL) == 0) ++total; }
    else { snprintf(path, sizeof(path), "/proc/%s/status", e->d_name); total += jihadRssKb(path); }
  }
  closedir(d);
  return total;
}

// The browser as a whole (cavekit-device-headroom.md R1, 2026-11-08): the shells' daemons and their players share the
// RAM, and two of them (173 + 176 MB) drove the system into a swap storm on the eMMC — every page fault of every
// process waiting on the card's queue, the USB link gone for 80 s — while neither alone held its share. Their
// resident kB together, and the pid of the daemon whose group (itself and its players) is the largest: that one sheds.
static long jihadBrowserTotalKb(pid_t* largest) {
  struct Group { pid_t pid; long kb; };
  std::vector<Group> groups; std::vector<std::pair<pid_t, long>> players;   // a player's parent, its kB
  DIR* d = opendir("/proc");
  if (!d) { if (largest) *largest = 0; return 0; }
  while (struct dirent* e = readdir(d)) {
    if (e->d_name[0] < '1' || e->d_name[0] > '9') continue;
    char path[64]; snprintf(path, sizeof(path), "/proc/%s/cmdline", e->d_name);
    FILE* f = fopen(path, "r");
    if (!f) continue;
    char buf[512]; size_t n = fread(buf, 1, sizeof(buf) - 1, f); fclose(f); buf[n] = 0;
    for (size_t i = 0; i < n; ++i) if (!buf[i]) buf[i] = ' ';
    const bool daemon = strstr(buf, "jihad-browserserver") != nullptr;
    const bool player = !daemon && strstr(buf, "plugin-container") != nullptr;
    if (!daemon && !player) continue;
    snprintf(path, sizeof(path), "/proc/%s/status", e->d_name);
    const long kb = jihadRssKb(path);
    const pid_t pid = (pid_t)atol(e->d_name);
    if (daemon) { groups.push_back({pid, kb}); continue; }
    snprintf(path, sizeof(path), "/proc/%s/stat", e->d_name);
    f = fopen(path, "r");
    if (!f) continue;
    n = fread(buf, 1, sizeof(buf) - 1, f); fclose(f); buf[n] = 0;
    const char* rp = strrchr(buf, ')'); int ppid = 0; char st = 0;
    if (rp && sscanf(rp + 1, " %c %d", &st, &ppid) == 2) players.push_back({(pid_t)ppid, kb});
  }
  closedir(d);
  long total = 0, bestKb = -1; pid_t best = 0;
  for (Group& g : groups) {
    for (auto& p : players) if (p.first == g.pid) g.kb += p.second;
    total += g.kb;
    if (g.kb > bestKb || (g.kb == bestKb && g.pid < best)) { bestKb = g.kb; best = g.pid; }
  }
  if (largest) *largest = best;
  return total;
}

static bool (*sJihadShedPageHook)() = nullptr;
void EngineHost::SetShedPageHook(bool (*hook)()) { sJihadShedPageHook = hook; }
static bool (*sJihadAllBehindHook)() = nullptr;
void EngineHost::SetAllBehindHook(bool (*hook)()) { sJihadAllBehindHook = hook; }

// ── the guard's thread (T-672, cavekit-eaglercraft.md R6, cavekit-device-headroom.md R1) ─────────────────────────────
// The guard above runs from the pump, between tasks. EaglercraftX 1.8.8's start is tasks of minutes: it grew this
// daemon from 340 to 621 MB while the device's free memory fell to 30-40 MB, and the Adreno 220, whose kernel driver
// allocates from that free memory, hung for good (round t666-2026-11-18: every card and the system UI stuck until a
// reboot). "Available" (free plus the page cache) stayed over 98 MB, so the budget rule never fired either. This thread
// reads the same /proc numbers every 2 s whatever the main thread is doing: this daemon and its players past the budget
// (half the RAM) while MemFree itself is under the free floor stops the running content script (engine patch 0124's
// jihad_js_stop_scripts, the slow-script dialog's "Stop script") and marks the state critical, so the pump's guard,
// running again, stops the page (sJihadShedPageHook) after its flush, as it does for any shed.
extern "C" void jihad_js_stop_scripts() __attribute__((weak));
static std::atomic<bool> sJihadGuardThreadCritical(false);
static long sJihadGuardBudgetKb = 0, sJihadGuardFreeFloorKb = 0;

static long jihadMemFreeKb() {
  FILE* f = fopen("/proc/meminfo", "r");
  if (!f) return -1;
  char line[128]; long v = -1;
  while (fgets(line, sizeof(line), f)) if (sscanf(line, "MemFree: %ld", &v) == 1) break;
  fclose(f);
  return v;
}

static void* jihadGuardThreadMain(void*) {
  int64_t lastStopMs = -100000;
  while (!sJihadGuardThreadStop) {
    for (int i = 0; i < 10 && !sJihadGuardThreadStop; i++) usleep(200000);   // 2 s, woken within 0.2 s to stop
    if (sJihadGuardThreadStop) break;
    const long own = jihadRssKb("/proc/self/status");
    if (own < sJihadGuardBudgetKb / 2) continue;           // far below: no /proc scan for the players
    const long freeKb = jihadMemFreeKb();
    if (freeKb < 0 || freeKb >= sJihadGuardFreeFloorKb) continue;
    const long players = jihadOwnPlayers(false);
    if (own + players <= sJihadGuardBudgetKb) continue;
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    const int64_t now = (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
    if (now - lastStopMs < 10000) continue;
    lastStopMs = now;
    fprintf(stderr, "[jihad-bs] memory guard (thread): this daemon %ld kB, its players %ld kB (budget %ld), %ld kB free "
            "(floor %ld): stopping the running content script, the page to be stopped\n",
            own, players, sJihadGuardBudgetKb, freeKb, sJihadGuardFreeFloorKb);
    sJihadGuardThreadCritical = true;
    if (jihad_js_stop_scripts) jihad_js_stop_scripts();
  }
  return nullptr;
}

// A guard threshold: the environment word (a test run's) first, else the device pref (cavekit-device-headroom.md R1:
// "the floor and order are in the device prefs", packaging/prefs/jihad-platform-prefs.js), else the default; a value
// outside lo..hi, or 0 where the default is computed, is the default. Resolved once, at the first poll (the pref
// service is up: the engine is).
static long jihadGuardKb(const char* env, const char* pref, long dflt, long lo, long hi) {
  if (const char* e = getenv(env)) { long v = atol(e); if (v >= lo && v <= hi) return v; }
  nsCOMPtr<nsIPrefBranch> pb = do_GetService("@mozilla.org/preferences-service;1");
  int32_t pv = 0;
  if (pb && NS_SUCCEEDED(pb->GetIntPref(pref, &pv)) && pv >= lo && pv <= hi && pv != 0) return pv;
  return dflt;
}

void
EngineHost::CheckMemoryPressure()
{
  if (!mInited) return;
  int64_t now = 0;
  // int64_t: tv_sec*1000 in 32-bit `long` wraps negative at 24.86 days of uptime, and then
  // `now - mMemPollMs` overflows to a small positive that is always < 5000 — the low-memory
  // guardrail would silently stop running on exactly the long-uptime device that needs it.
  // Resetting the members would not recover it either, since `now - 0` is then negative too.
  { struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    now = (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000; }
  if (now - mMemPollMs < 5000) return;   // poll /proc/meminfo at most every 5 s
  mMemPollMs = now;

  // default 48 MB — headroom for one paint + GC on a 512 MB device. The ceiling was raised from 256 MB to 1 GB on
  // 2026-08-04, purely so the reaction is REACHABLE on a machine with headroom: a guardrail that cannot be exercised is
  // one nobody can trust (an 8-site session on the TouchPad moved available memory by only 35 MB). A sanity bound on
  // an override, not a safety property.
  static const long lowKb = jihadGuardKb("JIHAD_MEM_LOW_KB", "jihad.memory.flushKb", 49152, 8192, 1048576);
  long avail = jihadAvailableKb();
  if (jihadMemAvailableMode()) {
    const long availK = jihadAvailableKbKernel();
    if (jihadMemAvailableMode() == 2 || avail < 2 * lowKb || availK < 2 * lowKb)
      fprintf(stderr, "[jihad-bs] memory estimate: %ld kB (sum), %ld kB (kernel formula)\n", avail, availK);
    if (jihadMemAvailableMode() == 1 && availK >= 0) avail = availK;
  }

  // Past the flush (cavekit-device-headroom.md R1; EngineHost.h): the floor, or swapping in without pause.
  static const long floorKb = jihadGuardKb("JIHAD_MEM_FLOOR_KB", "jihad.memory.floorKb", 24576, 4096, 1048576);
  // Measured with render/goanna/test/jihad-memhog.html (2026-11-07, Enyo, 700 MB at 10 MB/s): the kernel held
  // "available" at 45-55 MB by swapping, so the floor alone never fires; swap-in ran 200-4300 pages per 5 s, on and
  // off, so 640 twice running came 6 s late. A page load swaps in for one poll; the shedding wants two running.
  // (The 256 of that day was the swap-in alone; with the swap-out counted since 2026-11-08 the threshold is 1024.)
  // 1024 (4 MB per poll) since 2026-11-08: at 256 the kernel's ordinary swapping-out of idle daemons while a feed page
  // grew read as a storm and stopped the page; the two witnessed storms ran 1000-7000 pages per poll.
  static const long swapPages = jihadGuardKb("JIHAD_MEM_SWAPIN_PAGES", "jihad.memory.swapinPages", 1024, 16, 1000000);
  // Only the main consumer sheds: a 245 MB YouTube page must not be stopped because another app made the system
  // swap. The larger of 128 MB and 35 % of the RAM (330 MB on the TouchPad), this daemon and its players together.
  static long shareKb = -1, budgetKb = -1;
  if (shareKb < 0) {
    long totalKb = 0; FILE* mf = fopen("/proc/meminfo", "r");
    if (mf) { char ln[96]; while (fgets(ln, sizeof(ln), mf)) if (sscanf(ln, "MemTotal: %ld", &totalKb) == 1) break; fclose(mf); }
    long dflt = totalKb * 35 / 100; if (dflt < 131072) dflt = 131072;
    shareKb = jihadGuardKb("JIHAD_MEM_SHARE_KB", "jihad.memory.shareKb", dflt, 0, 4194304);
    // The budget (Atlas's lesson, above): past half the RAM with under twice the flush threshold left, waiting for the
    // swap to show it costs the system 20 s stalls (the 2026-11-07 test: the flushes of a 700 MB heap held the
    // application manager up to 22 s before the swap rule fired). JIHAD_MEM_BUDGET_KB.
    budgetKb = jihadGuardKb("JIHAD_MEM_BUDGET_KB", "jihad.memory.budgetKb", totalKb / 2 > 131072 ? totalKb / 2 : 131072, 0, 4194304);
    // oom_adj and the CPU priority are set at the daemon's start (Main.cpp), not here: this runs at the first page's
    // tick, and an idle daemon read oom_adj 0 (2026-11-07)
    // The free floor (T-672): MemFree itself, which the GPU's driver draws on. 64 MB: the hang came with it at 30-40 MB.
    sJihadGuardFreeFloorKb = jihadGuardKb("JIHAD_MEM_FREE_FLOOR_KB", "jihad.memory.freeFloorKb", 65536, 4096, 1048576);
    sJihadGuardBudgetKb = budgetKb;
    fprintf(stderr, "[jihad-bs] memory guard: flush under %ld kB, shed past %ld kB of this daemon and its players when under %ld kB, "
            "swapping in or out over %ld pages per 5 s twice running, past %ld kB with under %ld kB left, or past %ld kB with "
            "under %ld kB free (also from a thread of its own, every 2 s)\n",
            lowKb, shareKb, floorKb, swapPages, budgetKb, 2 * lowKb, budgetKb, sJihadGuardFreeFloorKb);
    if (pthread_create(&sJihadGuardThread, nullptr, jihadGuardThreadMain, nullptr) == 0) sJihadGuardThreadUp = true;
    else fprintf(stderr, "[jihad-bs] memory guard: its thread did not start\n");
  }
  // A daemon whose every card has been behind another for 5 s gives back what it holds for them, once (2026-11-28,
  // flash-two-shells): two shells' movies hold 335-372 MB together, over the share (330 MB), and the swap-out they
  // cause (docs/rounds/review-2026-11-28/swap-why: 16710 pages out against 6470 in over the four runs, bursts of 2400 a
  // second with the CPUs waiting on the disk 41-66 %) had the guard end the movie in front. The engine's own low-memory
  // flush and the heap's purge, as the guard's flush does, its resident size said before and after. A card come back
  // in front pays only for what it draws again. jihad.memory.flushBehind (on; false is off).
  {
    static int64_t behindSinceMs = 0; static bool behindFlushed = false;
    const bool behind = sJihadAllBehindHook && sJihadAllBehindHook();
    if (!behind) { behindSinceMs = 0; behindFlushed = false; }
    else if (!behindSinceMs) behindSinceMs = now;
    else if (!behindFlushed && now - behindSinceMs >= 5000) {
      behindFlushed = true;
      bool on = true;
      nsCOMPtr<nsIPrefBranch> pb = do_GetService("@mozilla.org/preferences-service;1");
      if (pb) pb->GetBoolPref("jihad.memory.flushBehind", &on);
      if (on) {
        const long before = jihadRssKb("/proc/self/status");
        nsCOMPtr<nsIObserverService> obs = do_GetService("@mozilla.org/observer-service;1");
        if (obs) obs->NotifyObservers(nullptr, "memory-pressure", u"low-memory");
        jihadPurgeHeap("every card behind");
        fprintf(stderr, "[jihad-bs] every card behind for 5 s: caches flushed, this daemon %ld -> %ld kB\n", before, jihadRssKb("/proc/self/status"));
      }
    }
  }
  long swapIn = jihadSwapInPages(), dIn = 0;
  if (swapIn >= 0 && mSwapIn0 >= 0 && swapIn >= mSwapIn0) dIn = swapIn - mSwapIn0;
  mSwapIn0 = swapIn;
  mSwapHot = dIn > swapPages ? mSwapHot + 1 : 0;
  bool critical = (avail >= 0 && avail < floorKb) || mSwapHot >= 2;
  if (!critical && avail >= 0 && avail < 2 * lowKb && jihadRssKb("/proc/self/status") + jihadOwnPlayers(false) > budgetKb) critical = true;
  // the free floor (T-672), and what the guard's thread found while the main thread was in a task. A page whose script
  // the thread stopped stays critical until it is shed, even when the flush that follows brings MemFree back over the
  // floor or the daemon back under the budget: the memhog page, left holding its memory, was shed only on the thread's
  // second call 25 s later, and EaglercraftX, its extraction's temporaries freed, was left a dead screen with no word of
  // why (device 2026-11-19); about:stopped says what happened and offers the page again.
  const bool threadStopped = sJihadGuardThreadCritical;
  if (threadStopped) critical = true;
  if (!critical) {
    const long freeKb = jihadMemFreeKb();
    if (freeKb >= 0 && freeKb < sJihadGuardFreeFloorKb && jihadRssKb("/proc/self/status") + jihadOwnPlayers(false) > budgetKb) critical = true;
  }
  if (!critical) { mShedStep = 0; mShedSpent = false; }
  // the flush has had its chance (at least 5 s ago, below), and the last step 10 s
  else if (mMemNotifyMs && now - mMemNotifyMs >= 5000 && now - mShedMs >= 10000) {
    const long own = jihadRssKb("/proc/self/status"), players = jihadOwnPlayers(false);
    pid_t largest = 0; const long all = jihadBrowserTotalKb(&largest);
    const bool mine = own + players >= shareKb, whole = all >= shareKb && largest == getpid();
    if ((mine || whole || threadStopped) && !mShedSpent) {
      mShedMs = now;
      fprintf(stderr, "[jihad-bs] memory shed: %ld kB available (floor %ld), %ld pages swapped in or out over the last 5 s (%d polls running); "
              "this daemon %ld kB, its players %ld kB; the browser's processes together %ld kB%s\n", avail, floorKb, dIn, mSwapHot, own, players,
              all, whole && !mine ? " (this daemon the largest of them)" : "");
      long ended = (mShedStep == 0 && players > 0) ? jihadOwnPlayers(true) : 0;
      if (ended > 0) fprintf(stderr, "[jihad-bs] memory shed: ended %ld Flash player(s)\n", ended);
      else if (sJihadShedPageHook && sJihadShedPageHook()) { fprintf(stderr, "[jihad-bs] memory shed: a page stopped\n"); sJihadGuardThreadCritical = false; }
      else {
        // nothing of this daemon's left to stop: another collection would only stall the system again (11 s of the
        // application manager's, 2026-11-07); the stopped page's own collections are the component's (below)
        fprintf(stderr, "[jihad-bs] memory shed: nothing left of this daemon's to stop\n");
        mShedSpent = true;
        sJihadGuardThreadCritical = false;
        jihadPurgeHeap("memory shed");
        return;
      }
      mShedStep = 1;
      mMemNotifyMs = now;   // and what was let go is collected now
      nsCOMPtr<nsIObserverService> obs = do_GetService("@mozilla.org/observer-service;1");
      if (obs) obs->NotifyObservers(nullptr, "memory-pressure", u"low-memory");
      // the full collection (cycle collection, GC, again) that frees a stopped page: components/jihadContentBlocker.js
      if (obs) obs->NotifyObservers(nullptr, "jihad-memory-shed", nullptr);
      jihadPurgeHeap("memory shed");
      return;
    }
  }
  if (avail < 0 || (avail >= lowKb && !critical)) return;

  // Throttle the reaction: repeated pressure notifications thrash the GC (the
  // memchute watcher throttled for the same reason; Atlas's aggressive-purge
  // regression was over-frequent pressure handling).
  if (now - mMemNotifyMs < 30000) return;
  mMemNotifyMs = now;
  fprintf(stderr, "[jihad-bs] memory pressure: %ld kB available (flush under %ld kB%s), %ld pages swapped in or out over 5 s — flushing engine caches\n",
          avail, lowKb, avail < lowKb ? "" : "; the guard's budget or swap rule", dIn);
  nsCOMPtr<nsIObserverService> obs = do_GetService("@mozilla.org/observer-service;1");
  if (obs) obs->NotifyObservers(nullptr, "memory-pressure", u"low-memory");
  jihadPurgeHeap("memory pressure");   // return freed heap pages to the kernel (memchute pattern)
}

} // namespace jihad
