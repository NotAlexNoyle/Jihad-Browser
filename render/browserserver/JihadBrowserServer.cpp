/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/. */
/* Jihad Browser — JihadBrowserServer implementation. See header. */
namespace jihad { void GpuDumpRestart(); }   // GoannaRenderPage.cpp (T-502 round 133)
namespace jihad { void MarkInputLatency(); }   // BrowserPageGoanna.cpp (T-506: input to the first changed frame)
namespace jihad { void jihadTimelineMain(const char* what, long ms); void jihadTimelineMark(const char* what); }   // BrowserPageGoanna.cpp (T-515, T-631)
#include "JihadBrowserServer.h"
#include "../goanna/JihadRuntimePaths.h"   // the ONE runtime-state dir (T-057 / R8)
// A card connected or left → the engine side tells the components (render/goanna/EngineHost.cpp;
// declared here as a plain prototype: EngineHost.h carries XPCOM headers this side is not built with).
namespace jihad { void JihadNotifyClients(bool connected, int clients); }
#include "JihadLunaService.h"              // LunaServiceReadWebosProxy (a card opened)
#include "../goanna/JihadFrameLock.h"      // T-515: the express lane's frame lock
#include "../goanna/JihadLogUri.h"         // T-686: an address as the log shows it
#include <dlfcn.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <time.h>
#include <YapDefs.h>                       // kMaxMsgLen (the inject pan's packets)
#include <thread>
#include <mutex>
#include <algorithm>
#include <string>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <sys/time.h>                      // gettimeofday: the timeline's "card connected" stamp (T-555)
#include <sys/resource.h>                  // getrusage(RUSAGE_THREAD): a long tick's major faults
#include <sys/syscall.h>                   // SYS_gettid: the main thread's /proc/self/task entry
#include <cerrno>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>

#include "../goanna/JihadGpuLog.h"   // T-512: JIHAD_GPU_LOG

// Cadence clock. Deliberately CLOCK_MONOTONIC and deliberately not the goanna side's
// jihadNowMs(), which is gettimeofday(): a wall-clock step (NTP, the user setting the time)
// would show up as one absurd frame period and poison a min/avg/max that is being read to
// decide whether motion is even.
static int64_t jihadTickNowMs() {
  struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
  return (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

// T-584 (2026-11-28), with JIHAD_TICK_LONG_MS only: where a long tick's wall time went that was not this thread's CPU.
// beat3 saw ticks of 226-265 ms with 38-42 ms of CPU and no major fault, each at a plugin lane's opening. Three
// readings, each a cause of its own: the time the thread stood runnable on the run queue (schedstat's second field:
// the other processes had the cores), its voluntary and involuntary switches, and what it was seen doing every 10 ms
// while the tick ran past 50 ms (its state and wchan, the kernel function it slept in: a futex is a lock, kgsl the GPU).
static std::atomic<int64_t> gJihadTickT0{0};
static std::atomic<int> gJihadMainTid{0};
static std::mutex gJihadWaitMu;
static std::map<std::string, int> gJihadWaits;   // "state wchan" -> samples, under gJihadWaitMu
static void jihadWaitSampler() {
  for (;;) {
    usleep(10000);
    const int64_t t0 = gJihadTickT0.load();
    const int tid = gJihadMainTid.load();
    if (!t0 || !tid || jihadTickNowMs() - t0 < 50) continue;
    char p[64], b[512];
    char st = '?';
    snprintf(p, sizeof p, "/proc/self/task/%d/stat", tid);
    if (FILE* f = fopen(p, "r")) {
      const size_t n = fread(b, 1, sizeof b - 1, f); b[n] = 0; fclose(f);
      const char* r = strrchr(b, ')');
      if (r && r[1] == ' ') st = r[2];
    }
    char wc[64] = "";
    snprintf(p, sizeof p, "/proc/self/task/%d/wchan", tid);
    if (FILE* f = fopen(p, "r")) { const size_t n = fread(wc, 1, sizeof wc - 1, f); wc[n] = 0; fclose(f); }
    std::string k(1, st); k += ' '; k += (wc[0] && strcmp(wc, "0")) ? wc : "-";
    std::lock_guard<std::mutex> l(gJihadWaitMu);
    gJihadWaits[k]++;
  }
}
static int64_t jihadRunDelayUs(int tid) {   // schedstat: on-CPU ns, run-queue ns, timeslices
  char p[64]; snprintf(p, sizeof p, "/proc/self/task/%d/schedstat", tid);
  unsigned long long on = 0, wait = 0, n = 0;
  FILE* f = fopen(p, "r");
  if (!f) return -1;
  const int got = fscanf(f, "%llu %llu %llu", &on, &wait, &n);
  fclose(f);
  return got >= 2 ? (int64_t)(wait / 1000) : -1;
}
// EngineHost is only forwarded by reference (forward-declared), so this
// dispatch layer stays free of XPCOM/engine headers.

// ---- ProxySink: route one page's msg* to its client proxy ------------------
void ProxySink::msgPainted(int32_t key)      { mSrv->msgPainted(mProxy, key); }
void ProxySink::msgLoadStarted()             { mSrv->msgLoadStarted(mProxy); }
void ProxySink::msgLoadProgress(int32_t p)   { mSrv->msgLoadProgress(mProxy, p); }
void ProxySink::msgLoadStopped()             { mSrv->msgLoadStopped(mProxy); }
void ProxySink::msgLocationChanged(const char* uri, bool b, bool f) { mSrv->msgLocationChanged(mProxy, uri, b, f); }
void ProxySink::msgTitleChanged(const char* t) { mSrv->msgTitleChanged(mProxy, t); }
void ProxySink::msgTitleAndUrlChanged(const char* title, const char* uri, bool b, bool f) { mSrv->msgTitleAndUrlChanged(mProxy, title, uri, b, f); }
void ProxySink::msgEditorFocused(bool focused, int fieldType, int fieldActions) { mSrv->msgEditorFocused(mProxy, focused, fieldType, fieldActions); }
void ProxySink::msgCopySuccessResponse(int queryNum, bool success) { mSrv->msgCopySuccessResponse(mProxy, queryNum, success); }
void ProxySink::msgContentsSizeChanged(int32_t w, int32_t h) { mSrv->msgContentsSizeChanged(mProxy, w, h); }
void ProxySink::msgScrolledTo(int32_t x, int32_t y) { mSrv->msgScrolledTo(mProxy, x, y); }
void ProxySink::msgMetaViewportSet(double is, double mn, double mx, int32_t w, int32_t h, bool us) { mSrv->msgMetaViewportSet(mProxy, is, mn, mx, w, h, us); }
void ProxySink::msgFailedLoad(const char* d, int32_t c, const char* u, const char* desc) { mSrv->msgFailedLoad(mProxy, d, c, u, desc); }
void ProxySink::msgSetMainDocumentError(const char* d, int32_t c, const char* u, const char* desc) { mSrv->msgSetMainDocumentError(mProxy, d, c, u, desc); }
void ProxySink::msgUpdateGlobalHistory(const char* u, bool reload) { mSrv->msgUpdateGlobalHistory(mProxy, u, reload); }
void ProxySink::msgSmartZoomCalculateResponseSimple(int32_t px, int32_t py, int32_t l, int32_t t, int32_t r, int32_t b,
                                                    int32_t spot) {
  mSrv->msgSmartZoomCalculateResponseSimple(mProxy, px, py, l, t, r, b, spot);
}
void ProxySink::msgUrlRedirected(const char* u, const char* ud) { mSrv->msgUrlRedirected(mProxy, u, ud); }
// syncPipePath empty: the blocking accept/reject reply pipe is adapter/device work.
void ProxySink::msgSSLConfirm(const char* host, int32_t code, const char* certFile) { mSrv->msgDialogSSLConfirm(mProxy, "", host, code, certFile); }
void ProxySink::msgSSLConfirm2(const char* pipe, const char* host, int32_t code, const char* certFile) { mSrv->msgDialogSSLConfirm(mProxy, pipe, host, code, certFile); }
void ProxySink::msgDialogAlert(const char* p, const char* m) { mSrv->msgDialogAlert(mProxy, p, m); }
void ProxySink::msgDialogConfirm(const char* p, const char* m) { mSrv->msgDialogConfirm(mProxy, p, m); }
void ProxySink::msgDialogPrompt(const char* p, const char* m, const char* d) { mSrv->msgDialogPrompt(mProxy, p, m, d); }
void ProxySink::msgDialogUserPassword(const char* p, const char* m) { mSrv->msgDialogUserPassword(mProxy, p, m); }
void ProxySink::msgLinkClicked(const char* url) { mSrv->msgLinkClicked(mProxy, url); }
void ProxySink::msgNewPageRequested(const char* url) { mSrv->newPageRequested(mProxy, url); }
void ProxySink::msgPopupMenuShow(const char* id, const char* file) { mSrv->msgPopupMenuShow(mProxy, id, file); }
void ProxySink::msgMimeHandoffUrl(const char* mimeType, const char* url) { mSrv->msgMimeHandoffUrl(mProxy, mimeType, url); }
void ProxySink::msgDownloadStart(const char* url) { mSrv->msgDownloadStart(mProxy, url); }
void ProxySink::msgDownloadProgress(const char* url, int32_t soFar, int32_t total) { mSrv->msgDownloadProgress(mProxy, url, soFar, total); }
void ProxySink::msgDownloadFinished(const char* url, const char* mimeType, const char* tmpFilePath) { mSrv->msgDownloadFinished(mProxy, url, mimeType, tmpFilePath); }
void ProxySink::msgDownloadError(const char* url, const char* errorMsg) { mSrv->msgDownloadError(mProxy, url, errorMsg); }
void ProxySink::msgAddFlashRects(const char* j)    { mSrv->msgAddFlashRects(mProxy, j); }
void ProxySink::msgRemoveFlashRects(const char* j) { mSrv->msgRemoveFlashRects(mProxy, j); }
// T-680: the page's word for its own card (the offer to save a login; render/goanna/BrowserPageGoanna.h)
void ProxySink::msgActionData(const char* dataType, const char* data) { mSrv->msgActionData(mProxy, dataType, data); }
void ProxySink::msgSaveImageAtPointResponse(int32_t q, bool ok, const char* path) { mSrv->msgSaveImageAtPointResponse(mProxy, q, ok, path); }

// ---- server ----------------------------------------------------------------
// T-515, the express lane (render/goanna/JihadFrameLock.h): each card's commands are read on a
// thread of the YAP proxy's own. The card's scroll, zoom and returned buffers go to the page's
// express lane there, at once (the frame lock taken); every command still reaches the main loop
// as before, where the dispatch hook holds the frame lock around it.
static JihadBrowserServer* sExpressServer = nullptr;
static void jihadClockHoldCardMoved();   // below, with the clock hold
// each proxy's page for the reader threads, under the want lock (JihadFrameLock.h): set at the
// page's connect, dropped before its delete (reap)
static std::map<YapProxy*, jihad::BrowserPageGoanna*>* sExpressPages = nullptr;
static bool jihadExpressHook(YapProxy* proxy, const uint8_t* data, int len, uint32_t tag) {
  if (!sExpressServer || !data || len < 3) return false;
  YapPacket* pkt = YapProxy::wrapPacket(const_cast<uint8_t*>(data), len);
  int16_t cmd = 0;
  (*pkt) >> cmd;
  if (cmd == 0x1500 || cmd == 0x150e) {   // SetScrollPosition, SetZoomAndScroll: the want lock only
    double zoom = 0.0; int32_t cx = 0, cy = 0;
    if (cmd == 0x150e) (*pkt) >> zoom;
    (*pkt) >> cx; (*pkt) >> cy;
    jihadClockHoldCardMoved();   // the clock up before the frame is composed
    std::lock_guard<std::mutex> l(jihad::jihadWantLock());
    auto it = sExpressPages ? sExpressPages->find(proxy) : std::map<YapProxy*, jihad::BrowserPageGoanna*>::iterator();
    if (sExpressPages && it != sExpressPages->end()) it->second->expressWant(cx, cy, zoom, cmd == 0x150e, tag);
  } else if (cmd == 0x1017) {             // ZoomSmartCalculateRequest: a zoom is coming, the clock up (T-516)
    jihadClockHoldCardMoved();
  } else if (cmd == 0x150d) {             // ReturnBuffer: the frame lock, if it comes within 4 ms
    int32_t key = 0;
    (*pkt) >> key;
    if (jihad::jihadFrameLock().tryLockFor(4)) {
      if (jihad::BrowserPageGoanna* p = sExpressServer->pageQuiet(proxy)) p->expressReturn(key);
      jihad::jihadFrameLock().unlock();
    }
  }
  YapProxy::freePacket(pkt);
  return false;   // the main loop handles it too (returnBuffer skips the clear made here)
}
static void jihadDispatchHook(bool begin) {
  if (begin) jihad::jihadFrameLock().lock();
  else jihad::jihadFrameLock().unlock();
}

JihadBrowserServer::JihadBrowserServer(const char* name, jihad::EngineHost& host)
  : BrowserServerBase(name), mHost(host), mInTick(false) {
  jihad::SetDownloadSink(this);   // receive engine download/handoff callbacks
  if (jihad::jihadExpressOn()) {
    sExpressServer = this;
    YapProxy::s_expressHook = &jihadExpressHook;
    YapProxy::s_dispatchHook = &jihadDispatchHook;
    printf("[jihad-bs] express lane: each card's commands read on a thread of its own (T-515)\n");
  }
#ifndef JIHAD_NO_INJECT
  // Resolve the self-drive channel ONCE (see the block above processInjectFile
  // for what it is and how to turn it on). Disabled resolves to "", which makes
  // the tick-loop poll a single bool test — no getenv, no stat, no open per tick.
  mInjectPath = jihad::RuntimeResolvePath(getenv("JIHAD_INJECT"), "inject.cmd");
  if (!mInjectPath.empty())
    printf("[jihad-bs] self-drive inject channel ENABLED: %s\n", mInjectPath.c_str());
#endif
}

JihadBrowserServer::~JihadBrowserServer() {
#ifndef JIHAD_NO_INJECT
  mInjectStop = true;   // T-513 (review): the inject threads hold `this`
  for (InjectThread& t : mInjectThreads) if (t.thread.joinable()) t.thread.join();
#endif
  if (jihad::jihadExpressOn()) jihad::jihadExpressStop();   // T-515: before the lock (it waits for the thread's step)
  jihad::FrameLockGuard frameLock;   // T-515
  if (sExpressServer == this) sExpressServer = nullptr;
  if (sExpressPages) { std::lock_guard<std::mutex> l(jihad::jihadWantLock()); sExpressPages->clear(); }
  jihad::SetDownloadSink(nullptr);   // clear before we (the sink) are destroyed
  for (auto& kv : mPages) { delete kv.second.page; delete kv.second.sink; }
  for (auto& e : mReap)   { delete e.page; delete e.sink; }
}

// ── routing a process-wide download back to ONE card (F-1) ──────────────────
// The engine's download machinery has no page handle by the time it calls us, so
// these used to be routed to mLastProxy — the card that connected LAST. That is
// the wrong client as soon as two cards are open (card A's download progress
// lands on card B), and once that card closed reap() nulled mLastProxy without
// re-electing, so from then on EVERY download message was silently dropped —
// including the single terminal message the client's download list waits on,
// leaving a permanently-stuck entry even though other cards were still live.
//
// jihad::DownloadOrigin fixes the attribution at the source: the download service
// captures the originating page's docShell identity while the engine still knows
// it, and hands the same token back on every callback. Here we turn it into a
// page. The fallbacks matter as much as the match: an unknown origin must land
// somewhere live, never nowhere, because dropping a terminal message strands the
// client's UI. Order: the originating card -> the active card -> the newest card
// still connected.
jihad::BrowserPageGoanna* JihadBrowserServer::pageForDownload(jihad::DownloadOrigin origin) {
  if (origin) {
    for (auto& kv : mPages)
      if (kv.second.page && kv.second.page->docShellKey() == origin) return kv.second.page;
  }
  if (auto* p = pageFor(mLastProxy)) return p;
  for (auto it = mConnectOrder.rbegin(); it != mConnectOrder.rend(); ++it)
    if (auto* p = pageFor(*it)) return p;
  return nullptr;
}

// A download/handoff fired in the engine (helperapplauncherdialog). Runs on the
// embedding thread. The app then drives com.palm.downloadmanager.
void JihadBrowserServer::OnDownload(jihad::DownloadOrigin origin, const char* url,
                                    const char* mimeType,
                                    const char* suggestedName, int64_t contentLength) {
  (void)suggestedName; (void)contentLength;
  auto* p = pageForDownload(origin);
  // Log whether the ORIGIN matched, not just that something was routed: on the
  // device the log is the only way to tell a correct attribution from a fallback.
  printf("[jihad-bs] download handoff mime=%s url=%s origin=%p (%s)\n",
         mimeType ? mimeType : "", jihad::LogUri(url).c_str(), origin,
         (origin && p && p->docShellKey() == origin) ? "originating card" : "fallback");
  if (p)
    p->emitMimeHandoff(mimeType ? mimeType : "", url ? url : "");
  else
    printf("[jihad-bs] download: no connected page to hand off to\n");
}

// The frozen msgDownloadProgress carries int32 byte counts; the engine counts in
// int64. Saturate rather than wrap so a >2 GB transfer still reports monotonic
// progress (and keep -1 = "unknown total" intact).
static int32_t clampToI32(int64_t v) {
  if (v < 0) return -1;
  return v > 0x7fffffffLL ? 0x7fffffff : (int32_t)v;
}

// Lifecycle of the download the ENGINE performs (DownloadService drives the
// helper-app save). Every one of these carries the same origin token for a given
// download, so start/progress/terminal all land on the same client (F-1).
void JihadBrowserServer::OnDownloadStart(jihad::DownloadOrigin origin, const char* url) {
  if (auto* p = pageForDownload(origin)) p->emitDownloadStart(url ? url : "");
}
void JihadBrowserServer::OnDownloadProgress(jihad::DownloadOrigin origin, const char* url,
                                            int64_t bytesSoFar, int64_t totalBytes) {
  if (auto* p = pageForDownload(origin))
    p->emitDownloadProgress(url ? url : "", clampToI32(bytesSoFar), clampToI32(totalBytes));
}
void JihadBrowserServer::OnDownloadFinished(jihad::DownloadOrigin origin, const char* url,
                                            const char* mimeType, const char* tmpFilePath) {
  printf("[jihad-bs] download finished mime=%s path=%s\n",
         mimeType ? mimeType : "", tmpFilePath ? tmpFilePath : "");
  if (auto* p = pageForDownload(origin))
    p->emitDownloadFinished(url ? url : "", mimeType ? mimeType : "", tmpFilePath ? tmpFilePath : "");
  else
    printf("[jihad-bs] download finished with no connected page — terminal message dropped\n");
}
void JihadBrowserServer::OnDownloadError(jihad::DownloadOrigin origin, const char* url,
                                         const char* errorMsg) {
  printf("[jihad-bs] download error %s: %s\n", jihad::LogUri(url).c_str(), errorMsg ? errorMsg : "");
  if (auto* p = pageForDownload(origin))
    p->emitDownloadError(url ? url : "", errorMsg ? errorMsg : "");
  else
    printf("[jihad-bs] download error with no connected page — terminal message dropped\n");
}

jihad::BrowserPageGoanna* JihadBrowserServer::pageFor(YapProxy* proxy) {
  // Every card command resolves its page through here, so this is the one place that knows a
  // card just asked for something. That keeps the tick at the frame period (see tick()) and, if
  // the daemon had backed off to the quiet tick, brings it back NOW rather than a quiet period
  // later — a tap or a key must not wait for a timer that was slowed down because nothing was
  // happening. Cheap when already fast: one compare in the hook.
  mActivity = true;
  if (mWakeHook) mWakeHook();
  auto it = mPages.find(proxy);
  return it == mPages.end() ? nullptr : it->second.page;
}

void JihadBrowserServer::reap(YapProxy* proxy) {
  // Drop it from the connect order even if it has no page (a client that
  // connected and disconnected before asyncCmdConnect succeeded), so a dead
  // proxy can never be re-elected below.
  mConnectOrder.erase(std::remove(mConnectOrder.begin(), mConnectOrder.end(), proxy),
                      mConnectOrder.end());
  auto it = mPages.find(proxy);
  if (it == mPages.end()) return;
  Page pg = it->second;
  mPages.erase(it);
  if (sExpressPages) {   // T-515: out of the reader thread's reach before the delete
    std::lock_guard<std::mutex> l(jihad::jihadWantLock());
    sExpressPages->erase(proxy);
  }
  if (pg.page) pg.page->expressDetach();   // T-515: and the express thread's: the proxy goes now
  // F-1: RE-ELECT rather than null. mLastProxy is both the self-drive inject
  // target and the download fallback; clearing it when the newest card closed
  // meant every later download message — terminal included — was discarded even
  // with other cards still connected. The newest surviving card is the closest
  // thing to "the card the user is on".
  if (proxy == mLastProxy)
    mLastProxy = mConnectOrder.empty() ? nullptr : mConnectOrder.back();
  if (proxy == mFocusProxy) mFocusProxy = nullptr;
  if (mInTick) mReap.push_back(pg);          // defer delete out of the tick loop
  else { delete pg.page; delete pg.sink; }
}

void JihadBrowserServer::clientConnected(YapProxy* proxy) {
  (void)proxy; printf("[jihad-bs] client connected\n");
  if (getenv("JIHAD_GPU_TIMELINE")) {   // T-555: a card's connection on the timeline (to its "first painted frame")
    struct timeval tv; gettimeofday(&tv, nullptr);
    fprintf(stderr, "[jihad-tl] t=%lld card connected\n", (long long)tv.tv_sec * 1000 + tv.tv_usec / 1000);
  }
  jihad::JihadNotifyClients(true, (int)mConnectOrder.size() + 1);   // the page is created after this call
}
void JihadBrowserServer::clientDisconnected(YapProxy* proxy) {
  printf("[jihad-bs] client disconnected\n");
  reap(proxy);
  jihad::JihadNotifyClients(false, (int)mConnectOrder.size());
}

#ifndef JIHAD_NO_INJECT
// ── DEBUG self-drive channel — OFF BY DEFAULT ───────────────────────────────
// Device testing without a human on the glass: a text file of one command per
// line, consumed atomically (read then unlink) so each batch applies once.
// Content coordinates, same as the adapter sends.
//   click X Y [N]      -> clickAt
//   hold X Y           -> holdAt (long-press)
//   key CODE [CHR]     -> keyDown+keyUp (CHR defaults to CODE)
//   text STRING...     -> insertStringAtCursor (rest of line)
//   url URL            -> openUrl
//   back|forward|reload|stop
//   move X Y           -> pointer move (rollover highlight over an open menu)
//   clickid <id>       -> click an element by id at its centre (ignores zoom/scroll)
//   addon <id> on|off  -> enable/disable an installed add-on
//   cookie set H N V   -> store a persistent cookie;  cookie count -> list/count them
//   rect <id>          -> report an element's viewport rect
//   popupsel ID IDX    -> answer a card <select> list (popupMenuSelect), ID from `popupMenuShow id=`
//   imageinfo X Y      -> what getImageInfoAtPoint answers for the image there (T-687), logged
//   saveimage X Y DIR  -> saveImageAtPoint into DIR as a card's entry asks it (T-687); the answer logged
//                         (DIR "jihad:clipboard": Copy Image, T-688)
//   scroll X Y         -> setScrollPosition
//   drag X Y DX DY     -> dragStart/dragProcess/dragEnd (flick scroll path)
//   size W H           -> setWindowSize (VKB-resize / rotation simulation)
//   zoom Z X Y         -> setZoomAndScroll
//   target focus|last|first -> this batch and later ones go to the card that last said it has
//                         the focus (two cards driven in turn), back to the newest connection, or
//                         to the oldest one (the first of two cards: a card picked in the card
//                         view says nothing of focus, T-580)
//   cardhook NAME      -> the cards' notification "test-hook" with NAME ([a-z-], at most 32): a test hook of the card
//                         in front (handoff-refuse: its next mailto:/tel:/sms: open refused as the system refuses, T-720)
//
// HOW TO TURN IT ON (T-057): set $JIHAD_INJECT in the daemon's environment —
// in the variant's upstart job, or on an ad-hoc novacom run:
//     env JIHAD_INJECT=1 ./jihad-browserserver <greDir>
// "1"/"on"/"yes"/"true" -> <state>/inject.cmd, i.e. /var/palm/jihad/$V/inject.cmd
// on the device; a bare filename or an absolute path picks another file. Then:
//     novacom run file://bin/sh -- -c 'echo url http://example.com > /var/palm/jihad/enyo/inject.cmd'
// Unset (the default) disables it entirely: no polling, no syscalls, nothing to
// write to. `-DJIHAD_NO_INJECT` compiles the whole facility out for a release
// build.
//
// WHY IT IS GATED AT ALL. This is a remote control: anything that can create the
// file drives the browser (navigate, type, click). It used to live on
// /media/internal — the user's vfat volume, where every file is effectively
// world-writable and any app or a PC in USB-drive mode could plant it. Moving it
// to the root-owned 0755 /var/palm/jihad/$V/ (R8) means only root can write it,
// which is most of the risk gone; keeping it OFF by default means an installed
// package ships with no live control channel at all, which is the rest.
//
// Defence in depth on top of the gate: the file is opened once and validated
// through that same fd (no path re-lookup between check and read — no TOCTOU),
// and is refused unless it is a regular file owned by our own euid and not
// group/world-writable. A rejected file is still unlinked so a hostile one
// cannot wedge the channel by sitting there.

// T-513: an inject pan's or zoom's thread. The finished ones are joined first (Codex 2026-10-24: kept
// until shutdown, a long round's threads piled up); the rest at shutdown.
void JihadBrowserServer::startInjectThread(std::function<void()> body) {
  for (size_t i = 0; i < mInjectThreads.size();) {
    if (mInjectThreads[i].done->load()) { mInjectThreads[i].thread.join(); mInjectThreads.erase(mInjectThreads.begin() + i); }
    else ++i;
  }
  std::shared_ptr<std::atomic<bool>> done = std::make_shared<std::atomic<bool>>(false);
  InjectThread t;
  t.done = done;
  t.thread = std::thread([body, done]() { body(); done->store(true); });
  mInjectThreads.push_back(std::move(t));
}

void JihadBrowserServer::processInjectFile() {
  const char* path = mInjectPath.c_str();
  // O_NOFOLLOW: a symlink at the path is not the file we agreed on. O_NONBLOCK: a
  // FIFO left there would otherwise block open() until a writer showed up — i.e.
  // hang the whole daemon tick loop. Neither affects a plain regular file.
  int fd = open(path, O_RDONLY | O_NOFOLLOW | O_NONBLOCK);
  if (fd < 0) {
    if (errno != ENOENT) {                 // ENOENT is the normal "no commands" case
      printf("[jihad-bs] inject: %s unusable (%s) — clearing\n", path, strerror(errno));
      unlink(path);                        // e.g. ELOOP: don't let it wedge the channel
    }
    return;
  }
  struct stat st;
  if (fstat(fd, &st) != 0 || !S_ISREG(st.st_mode) ||
      st.st_uid != geteuid() || (st.st_mode & (S_IWGRP | S_IWOTH))) {
    printf("[jihad-bs] inject: refusing %s (not a private regular file of uid %lu)\n",
           path, (unsigned long)geteuid());
    close(fd);
    unlink(path);
    return;
  }
  FILE* f = fdopen(fd, "r");
  if (!f) { close(fd); return; }
  char line[2048];
  std::vector<std::string> cmds;
  while (fgets(line, sizeof line, f)) cmds.push_back(line);
  fclose(f);
  unlink(path);
  // T-513 rounds: the newest connection is the card a self-drive round opened, but a second card
  // panned after the first needs the first back: "target focus" follows the card on screen
  for (auto& c : cmds) {
    if (c.compare(0, 12, "target focus") == 0) { mInjectFocus = true; mInjectFirst = false; printf("[jihad-bs] inject: commands go to the focused card\n"); }
    else if (c.compare(0, 11, "target last") == 0) { mInjectFocus = false; mInjectFirst = false; printf("[jihad-bs] inject: commands go to the newest card\n"); }
    else if (c.compare(0, 12, "target first") == 0) { mInjectFocus = false; mInjectFirst = true; printf("[jihad-bs] inject: commands go to the oldest card\n"); }
    else if (c.compare(0, 8, "pgo-dump") == 0) {
      // T-556: a -fprofile-generate engine writes its profile now, from the main loop (libgcov is not
      // async-signal-safe), and resets it, so one daemon life covers a whole workload and no kill can cut a dump
      typedef void (*GcovFlush)(void);
      GcovFlush flush = reinterpret_cast<GcovFlush>(dlsym(RTLD_DEFAULT, "__gcov_flush"));
      if (flush) { flush(); printf("[jihad-bs] inject: pgo-dump: profile written\n"); }
      else printf("[jihad-bs] inject: pgo-dump: not an instrumented engine\n");
      fflush(stdout);
    }
  }
  jihad::BrowserPageGoanna* p = mInjectFocus ? pageFor(mFocusProxy) : nullptr;
  // the oldest card that has a page: a connection made before its page (or one that never gets one) is passed over,
  // or the verbs fell to the newest card (site-logins-two-cards, 2026-11-28: the first card's text read from the second)
  if (!p && mInjectFirst)
    for (YapProxy* c : mConnectOrder) if ((p = pageFor(c)) != nullptr) break;
  if (!p) p = pageFor(mLastProxy);
  if (!p) { printf("[jihad-bs] inject: no page\n"); return; }
  p->debugTarget();   // the readers (gettext, rect, the chrome probes) read the card chosen here, not the newest
  for (auto& c : cmds) {
    int x=0, y=0, n=1, a=0, b=0;
    char buf[1600] = {0};
    if (sscanf(c.c_str(), "click %d %d %d", &x, &y, &n) >= 2) {
      printf("[jihad-bs] inject click %d,%d n=%d\n", x, y, n); jihad::MarkInputLatency(); p->clickAt(x, y, n);
    } else if (sscanf(c.c_str(), "move %d %d", &x, &y) == 2) {
      // Pointer move without a press — how a finger rolling over an open menu is
      // delivered, and the only way to test the rollover highlight without a human.
      printf("[jihad-bs] inject move %d,%d\n", x, y);
      p->mouseEvent(2, x, y, 0);
    } else if (sscanf(c.c_str(), "pan %d %d %d", &x, &y, &n) == 3) {
      // T-502 device rounds: a scripted finger pan, y from x to y over n ms, a setScrollPosition
      // per tick (what the adapter sends for a drag)
      printf("[jihad-bs] inject pan %d -> %d over %d ms\n", x, y, n);
      YapProxy* panProxy = nullptr;
      for (auto& kv : mPages) if (kv.second.page == p) panProxy = kv.first;
      // a setScrollPosition for the adapter's drag (a write packet's buffer is kMaxMsgLen long)
      auto scrollPacket = [](std::vector<uint8_t>& buf, int py) {
        buf.assign(kMaxMsgLen, 0);
        YapPacket* w = YapProxy::wrapPacket(buf.data(), 0);
        (*w) << (int16_t)0x1500; (*w) << (int32_t)0; (*w) << (int32_t)py; (*w) << (int32_t)0; (*w) << (int32_t)0;
        const int len = w->length();
        YapProxy::freePacket(w);
        return len;
      };
      std::vector<uint8_t> probe;
      { const int plen = scrollPacket(probe, x);
        if (!(jihad::jihadExpressOn() && panProxy && panProxy->injectAsync(probe.data(), plen))) panProxy = nullptr; }
      if (panProxy) {
        // T-515: the card's own path. A thread sends the setScrollPosition the adapter sends for a
        // drag, every 16 ms, through the proxy's reader side (the express hook, then the main
        // loop's queue), so the pan goes on while the main thread is busy, as a finger's does.
        const int y0 = x, y1 = y, ms = n > 0 ? n : 1;
        // T-513 (review): the card is the proxy AND its page (a closed card's proxy address can be a
        // new card's), and the thread is joined at shutdown
        jihad::BrowserPageGoanna* panPage = p;
        startInjectThread([this, panProxy, panPage, y0, y1, ms, scrollPacket]() {
          const int64_t t0 = jihadTickNowMs();
          std::vector<uint8_t> buf;
          for (;;) {
            if (mInjectStop) return;
            const int64_t el = jihadTickNowMs() - t0;
            const int py = el >= ms ? y1 : (int)(y0 + (y1 - y0) * (double)el / ms);
            const int len = scrollPacket(buf, py);
            {
              jihad::FrameLockGuard frameLock;
              auto it = mPages.find(panProxy);
              if (it == mPages.end() || it->second.page != panPage) break;
              // the card scrolls and reports, as under a finger (JIHAD_INJECT_PAN_NOCARD=1: the daemon is sent
              // the card's scroll commands directly, the card's view still, as before 2026-10-26)
              static const bool sNoCard = getenv("JIHAD_INJECT_PAN_NOCARD") != nullptr;
              if (sNoCard) panProxy->injectAsync(buf.data(), len);
              else panPage->debugCardFollow(py);
            }
            if (el >= ms) break;
            usleep(16000);
          }
          printf("[jihad-bs] inject pan done (the card's path)\n");
        });
      } else {
        mPanPage = p; mPanY0 = x; mPanY1 = y; mPanMs = n > 0 ? n : 1; mPanT0 = jihadTickNowMs(); mPanActive = true;
      }
      jihad::GpuDumpRestart();   // the frame dumps count from the pan's start
    } else if (sscanf(c.c_str(), "hold %d %d", &x, &y) == 2) {
      printf("[jihad-bs] inject hold %d,%d\n", x, y); p->holdAt(x, y);
    } else if (sscanf(c.c_str(), "key %d %d", &x, &y) >= 1) {
      int chr = (sscanf(c.c_str(), "key %d %d", &x, &y) == 2) ? y : x;
      printf("[jihad-bs] inject key %d chr=%d\n", x, chr);
      jihad::MarkInputLatency();
      p->keyDown(x, 0, chr); p->keyUp(x, 0, chr);
    } else if (strncmp(c.c_str(), "text ", 5) == 0) {
      std::string t = c.substr(5); while (!t.empty() && (t.back()=='\n'||t.back()=='\r')) t.pop_back();
      printf("[jihad-bs] inject text (%zu chars)\n", t.size()); jihad::MarkInputLatency(); p->insertStringAtCursor(t.c_str());
    } else if (strncmp(c.c_str(), "url ", 4) == 0) {
      // rest-of-line (not %s) so data: URLs and query strings with spaces survive
      std::string u2 = c.substr(4); while (!u2.empty() && (u2.back()=='\n'||u2.back()=='\r')) u2.pop_back();
      printf("[jihad-bs] inject url %s\n", jihad::LogUri(u2).c_str()); p->openUrl(u2.c_str());
    } else if (strncmp(c.c_str(), "jsurl ", 6) == 0) {
      // DEBUG: run a javascript: URL with the SYSTEM principal (executes inside privileged
      // chrome documents such as about:addons, where a plain `url javascript:` is refused).
      // Same gating as the rest of this channel: off unless $JIHAD_INJECT is set.
      std::string u2 = c.substr(6); while (!u2.empty() && (u2.back()=='\n'||u2.back()=='\r')) u2.pop_back();
      jihad::MarkInputLatency();
      bool ok = jihad::DebugRunChromeJs(u2.c_str());
      printf("[jihad-bs] inject jsurl ok=%d (%zu chars)\n", (int)ok, u2.size());
    } else if (strncmp(c.c_str(), "title", 5) == 0) {
      // DEBUG: print the current document title (jsurl probe readback).
      printf("[jihad-bs] inject title=[%s]\n", jihad::DebugGetTitle().c_str());
    } else if (strncmp(c.c_str(), "clickid ", 8) == 0) {
      // DEBUG: click an element by id (zoom/scroll independent — see DebugClickElement).
      std::string id = c.substr(8);
      while (!id.empty() && (id.back()=='\n' || id.back()=='\r' || id.back()==' ')) id.pop_back();
      printf("[jihad-bs] inject clickid %s ok=%d\n", id.c_str(),
             (int)jihad::DebugClickElement(id.c_str()));
    } else if (strncmp(c.c_str(), "touch ", 6) == 0) {
      // DEBUG: `touch <0|1|2> x1,y1[ x2,y2 …]` — 0=start 1=move 2=end. Builds the same
      // touches JSON the adapter sends, so this exercises the REAL parse, not a shortcut.
      // Coordinates are document space, as the adapter's payload is.
      int tt = 0; char rest[1024] = {0};
      if (sscanf(c.c_str(), "touch %d %1023[^\n\r]", &tt, rest) == 2) {
        std::string json = "[";
        int x = 0, y = 0, n = 0; const char* q = rest;
        while (*q) {
          while (*q == ' ') ++q;
          if (sscanf(q, "%d,%d", &x, &y) != 2) break;
          if (n++) json += ",";
          json += "{\"x\":" + std::to_string(x) + ",\"y\":" + std::to_string(y) + ",\"state\":0}";
          while (*q && *q != ' ') ++q;
        }
        json += "]";
        printf("[jihad-bs] inject touch type=%d points=%d\n", tt, n);
        if (n > 0) p->touchEvent(tt, n, 0, json.c_str());
      }
    } else if (strncmp(c.c_str(), "spotlight ", 10) == 0) {
      // DEBUG: `spotlight <x> <y> <w> <h>` | `spotlight end` — drive the frozen
      // asyncCmdPluginSpotlightStart/End pair without the fullscreen round trip that
      // normally produces it (plugin asks -> card scrims and smart-zooms -> card confirms).
      // Same doc-space rect the adapter sends.
      int sx = 0, sy = 0, sw = 0, sh = 0;
      if (sscanf(c.c_str(), "spotlight %d %d %d %d", &sx, &sy, &sw, &sh) == 4) {
        printf("[jihad-bs] inject spotlight %d,%d %dx%d\n", sx, sy, sw, sh);
        p->pluginSpotlightStart(sx, sy, sw, sh);
      } else {
        printf("[jihad-bs] inject spotlight end\n");
        p->pluginSpotlightEnd();
      }
    } else if (strncmp(c.c_str(), "freeze", 6) == 0) {
      // DEBUG: the card-backgrounded path (device-build R5 reclaim). Real cards send this
      // over YAP; the inject form lets a test measure what backgrounding actually frees.
      printf("[jihad-bs] inject freeze\n"); p->freeze();
    } else if (strncmp(c.c_str(), "thaw", 4) == 0) {
      // thaw(0,0,0) could never un-freeze — thaw()'s guard is `ok = key1 && ...` — so this
      // re-thaws onto the buffers the page already holds, which is what a real card does.
      printf("[jihad-bs] inject thaw\n"); p->thawSelf();
    } else if (strncmp(c.c_str(), "gettext ", 8) == 0) {
      // DEBUG: read an element's text — the only way to assert on what a GENERATED chrome
      // page says (about:plugins, about:addons), where a rect proves existence but not content.
      std::string sel = c.substr(8);
      while (!sel.empty() && (sel.back()=='\n' || sel.back()=='\r' || sel.back()==' ')) sel.pop_back();
      printf("[jihad-bs] inject gettext %s = [%s]\n", sel.c_str(),
             jihad::DebugElementText(sel.c_str(), 400).c_str());
    } else if (strncmp(c.c_str(), "setpref ", 8) == 0) {
      // DEBUG: `setpref <b|i|s> <name> <value>` — write a pref, then read it straight back so
      // one line proves both. Added 2026-08-10 after a device run was wasted discovering there
      // was no way to write a pref from a test: `jsurl` runs with the system PRINCIPAL but in a
      // CONTENT scope, where `Components` is not exposed, so the probe silently did nothing and
      // the run read as a negative result about the shutdown flush rather than a broken probe.
      std::string a = c.substr(8);
      while (!a.empty() && (a.back()=='\n' || a.back()=='\r')) a.pop_back();
      char t = a.empty() ? '\0' : a[0];
      size_t s1 = a.find(' '), s2 = (s1 == std::string::npos) ? s1 : a.find(' ', s1 + 1);
      if (s1 == std::string::npos || s2 == std::string::npos) {
        printf("[jihad-bs] inject setpref: usage `setpref <b|i|s> <name> <value>`\n");
      } else {
        std::string nm = a.substr(s1 + 1, s2 - s1 - 1), val = a.substr(s2 + 1);
        bool ok = jihad::DebugSetPref(nm.c_str(), t, val.c_str());
        printf("[jihad-bs] inject setpref %c %s = %s -> ok=%d readback=[%s]\n",
               t, nm.c_str(), val.c_str(), (int)ok, jihad::DebugGetPref(nm.c_str(), t).c_str());
      }
    } else if (strncmp(c.c_str(), "getpref ", 8) == 0) {
      // DEBUG: `getpref <b|i|s> <name>` — read a pref after a restart, which is the half that
      // proves persistence rather than just that the setter ran.
      std::string a = c.substr(8);
      while (!a.empty() && (a.back()=='\n' || a.back()=='\r')) a.pop_back();
      char t = a.empty() ? '\0' : a[0];
      size_t s1 = a.find(' ');
      std::string nm = (s1 == std::string::npos) ? std::string() : a.substr(s1 + 1);
      printf("[jihad-bs] inject getpref %c %s = [%s]\n",
             t, nm.c_str(), jihad::DebugGetPref(nm.c_str(), t).c_str());
    } else if (strncmp(c.c_str(), "anon ", 5) == 0) {
      // DEBUG: `anon <selector>` — the element's native anonymous content, i.e. whether an XBL
      // binding actually ATTACHED. The only honest test for it: the `controls` attribute
      // reflects either way, and `document.getAnonymousNodes` is not exposed to page script here
      // even under the system principal (device-measured 2026-08-10 — it throws "not a
      // function"). "?" means no such element; "0" means the element exists and bound NOTHING,
      // which is the real negative.
      std::string sel = c.substr(5);
      while (!sel.empty() && (sel.back()=='\n' || sel.back()=='\r' || sel.back()==' ')) sel.pop_back();
      printf("[jihad-bs] inject anon %s = [%s]\n", sel.c_str(),
             jihad::DebugAnonNodes(sel.c_str()).c_str());
    } else if (strncmp(c.c_str(), "thumb ", 6) == 0) {
      // T-507 device rounds: a thumbnail of the page as the card shows it, written to the path at
      // the next frame (what saveThumbnail asks for, without a shell that bookmarks with pictures)
      std::string tp = c.substr(6); while (!tp.empty() && (tp.back()=='\n' || tp.back()=='\r')) tp.pop_back();
      printf("[jihad-bs] inject thumb %s\n", tp.c_str()); p->requestThumbnail(tp);
    } else if (strncmp(c.c_str(), "find ", 5) == 0) {
      // DEBUG: drive findInPage without a card's find bar. The frozen command is already
      // dispatched from the UI; this exercises the same daemon path from the inject channel.
      std::string q = c.substr(5);
      while (!q.empty() && (q.back()=='\n' || q.back()=='\r')) q.pop_back();
      printf("[jihad-bs] inject find \"%s\" -> %d\n", q.c_str(), (int)p->findString(q.c_str(), true));
    } else if (strncmp(c.c_str(), "findback ", 9) == 0) {
      // DEBUG: the same going back (the find bar's Prev)
      std::string q = c.substr(9);
      while (!q.empty() && (q.back()=='\n' || q.back()=='\r')) q.pop_back();
      printf("[jihad-bs] inject findback \"%s\" -> %d\n", q.c_str(), (int)p->findString(q.c_str(), false));
    } else if (strncmp(c.c_str(), "popupsel ", 9) == 0) {
      // DEBUG: `popupsel <identifier> <index>` — answer an open card <select> list the way the
      // card does (asyncCmdPopupMenuSelect), with the identifier popupMenuShow logged. The list
      // itself lives in the card and only a finger can pick from it, so without this no test can
      // carry a <select> change through to the page's `change` handler.
      char pid[64] = {0}; int idx = -1;
      if (sscanf(c.c_str(), "popupsel %63s %d", pid, &idx) == 2) {
        printf("[jihad-bs] inject popupsel %s %d\n", pid, idx);
        p->popupMenuSelect(pid, idx);
      }
    } else if (strncmp(c.c_str(), "imageinfo ", 10) == 0) {
      // DEBUG (T-687): the image under a point, as the card's getImageInfoAtPoint would be answered: its size, its type,
      // whether its address is a data: one, its address's length (never the address itself: the page's to name)
      int x = 0, y = 0;
      jihad::GoannaRenderPage::ImageInfo info;
      if (sscanf(c.c_str(), "imageinfo %d %d", &x, &y) == 2) {
        const bool ok = p->imageInfo(x, y, &info);
        printf("[jihad-bs] inject imageinfo %d %d -> %s %dx%d %s data=%d srclen=%u base=%d title=%d alt=%d\n", x, y, ok ? "image" : "none",
               info.width, info.height, info.mime.c_str(), (int)(info.src.compare(0, 5, "data:") == 0), (unsigned)info.src.size(),
               (int)!info.baseUri.empty(), (int)!info.title.empty(), (int)!info.alt.empty());
      }
    } else if (strncmp(c.c_str(), "saveimage ", 10) == 0) {
      // DEBUG (T-687): saveImageAtPoint as a card's entry asks it; the answer is the "saveImage q=-1" line
      int x = 0, y = 0; char dir[256] = {0};
      if (sscanf(c.c_str(), "saveimage %d %d %255s", &x, &y, dir) == 3) {
        printf("[jihad-bs] inject saveimage %d %d %s\n", x, y, dir);
        p->saveImage(x, y, dir, -1);
      }
    } else if (strncmp(c.c_str(), "popups", 6) == 0) {
      // DEBUG: how many XUL popups are open. Readback for tests that drive a menu — and the
      // only cheap way to observe a XUL-only KEY reaction (Escape rolls a menu up), since a
      // menu changes no DOM a selector can see.
      printf("[jihad-bs] inject popups=%d\n", (int)p->popupsOpen());
    } else if (strncmp(c.c_str(), "clickoff ", 9) == 0) {
      // DEBUG: `clickoff <dx> <dy> <count> <selector>` — click at an OFFSET from the
      // element's top-left. A XUL tree's rows are not DOM nodes, so no selector reaches
      // one; a centre click on a filtered (nearly empty) tree lands below every row.
      int dx = 0, dy = 0, cnt = 1; char sel[512] = {0};
      if (sscanf(c.c_str(), "clickoff %d %d %d %511[^\n\r]", &dx, &dy, &cnt, sel) == 4) {
        printf("[jihad-bs] inject clickoff %s +%d,%d n=%d ok=%d\n", sel, dx, dy, cnt,
               (int)jihad::DebugClickElementAt(sel, dx, dy, cnt));
      } else {
        printf("[jihad-bs] inject clickoff: need <dx> <dy> <count> <selector>\n");
      }
    } else if (strncmp(c.c_str(), "dblclickid ", 11) == 0) {
      // DEBUG: same lookup as `clickid`, delivered as a DOUBLE click — the only way to
      // change a value in a XUL tree (about:config toggles a boolean on dblclick).
      std::string id = c.substr(11);
      while (!id.empty() && (id.back()=='\n' || id.back()=='\r' || id.back()==' ')) id.pop_back();
      printf("[jihad-bs] inject dblclickid %s ok=%d\n", id.c_str(),
             (int)jihad::DebugClickElement(id.c_str(), 2));
    } else if (strncmp(c.c_str(), "addon ", 6) == 0) {
      // DEBUG: `addon <id> on|off` — flip an installed add-on's enabled state.
      std::string rest = c.substr(6);
      while (!rest.empty() && (rest.back()=='\n' || rest.back()=='\r' || rest.back()==' ')) rest.pop_back();
      size_t sp = rest.rfind(' ');
      std::string id = (sp == std::string::npos) ? rest : rest.substr(0, sp);
      std::string act = (sp == std::string::npos) ? "off" : rest.substr(sp + 1);
      printf("[jihad-bs] inject addon %s %s ok=%d\n", id.c_str(), act.c_str(),
             (int)jihad::DebugSetAddonEnabled(id.c_str(), act == "on"));
    } else if (strncmp(c.c_str(), "cookie ", 7) == 0) {
      // DEBUG: `cookie set <host> <name> <value>` | `cookie count`.
      std::string rest = c.substr(7);
      while (!rest.empty() && (rest.back()=='\n' || rest.back()=='\r')) rest.pop_back();
      char h[128] = {0}, n2[64] = {0}, v[128] = {0};
      if (sscanf(rest.c_str(), "set %127s %63s %127s", h, n2, v) == 3) {
        printf("[jihad-bs] inject cookie set ok=%d\n", (int)jihad::DebugCookieSet(h, n2, v));
      } else {
        printf("[jihad-bs] inject cookie count=%d\n", jihad::DebugCookieCount());
      }
    } else if (strncmp(c.c_str(), "rect ", 5) == 0) {
      // DEBUG: report an element's viewport rect, so a test can click a real control
      // instead of guessing coordinates (chrome XUL has no other way in from here — a
      // javascript: URL does not run in a chrome document; `jsurl` prints ok=1 and does
      // nothing there). Three forms, see DebugElementRect:
      //   rect <id>                     rect sel:<css>                rect anon:<css>|<anonid>
      std::string id = c.substr(5);
      while (!id.empty() && (id.back()=='\n' || id.back()=='\r' || id.back()==' ')) id.pop_back();
      int csx = 0, csy = 0;
      p->debugCardScroll(&csx, &csy);   // T-527: where the card is (a finger's tap maps through it)
      printf("[jihad-bs] inject rect %s card=%d,%d\n", jihad::DebugElementRect(id.c_str()).c_str(), csx, csy);
    } else if (strncmp(c.c_str(), "back", 4) == 0)    { p->pageBackward(); }
    else if (strncmp(c.c_str(), "forward", 7) == 0)   { p->pageForward(); }
    else if (strncmp(c.c_str(), "reload", 6) == 0)    { p->pageReload(); }
    else if (strncmp(c.c_str(), "stop", 4) == 0)      { p->pageStop(); }
    else if (sscanf(c.c_str(), "scroll %d %d", &x, &y) == 2) { p->setScrollPosition(x, y); }
    else if (sscanf(c.c_str(), "cardscroll %d %d", &x, &y) == 2) { p->debugCardScrollTo(x, y); }   // T-527: the card's own view
    else if (strncmp(c.c_str(), "cardhook ", 9) == 0) {
      // T-720: a test hook of the shells, `cardhook NAME`. The cards hear it on the notification channel they already
      // keep (category "test-hook", the hook's name as the text), which a page cannot raise: this verb is the only
      // place the category comes from. Each shell takes the names it knows (handoff-refuse: its next open of a
      // mailto:, tel: or sms: address answered as the system answers a refusal, once) and ignores any other. A name is
      // lower-case letters and hyphens, at most 32
      std::string w = c.substr(9);
      while (!w.empty() && (w.back()=='\n' || w.back()=='\r' || w.back()==' ')) w.pop_back();
      if (!w.empty() && w.size() <= 32 && w.find_first_not_of("abcdefghijklmnopqrstuvwxyz-") == std::string::npos) {
        printf("[jihad-bs] inject cardhook %s\n", w.c_str());
        jihad::PostNotification("test-hook", w.c_str());   // its own line says whether a card heard it ("pushed")
      } else {
        printf("[jihad-bs] inject cardhook: a hook's name is lower-case letters and hyphens, at most 32\n");
      }
    }
    else if (sscanf(c.c_str(), "drag %d %d %d %d", &x, &y, &a, &b) == 4) {
      p->dragStart(x, y); p->dragProcess(a, b); p->dragEnd(x + a, y + b);
    } else if (sscanf(c.c_str(), "size %d %d", &x, &y) == 2) {
      printf("[jihad-bs] inject size %dx%d\n", x, y); p->setWindowSize(x, y);
    } else if (c.find_first_not_of(" \t\r\n") != std::string::npos) {
      double z = 1.0;
      int delayMs = 0;
      if (sscanf(c.c_str(), "zoom %lf %d %d %d", &z, &x, &y, &delayMs) >= 3) {
        // T-515: with the express lane, through the card's own path (the proxy's reader side), as
        // a pinch arrives, on a thread after delayMs (so it lands while the page's script runs, as a
        // card's command does: this file is read only when the main thread is free); else straight
        // to the page as before
        YapProxy* zp = nullptr;
        for (auto& kv : mPages) if (kv.second.page == p) zp = kv.first;
        bool sent = false;
        if (jihad::jihadExpressOn() && zp) {
          printf("[jihad-bs] inject zoom %.4f at %d,%d in %d ms (the card's path)\n", z, x, y, delayMs);
          jihad::BrowserPageGoanna* zPage = p;   // T-513 (review): as the pan's thread
          startInjectThread([this, zp, zPage, z, x, y, delayMs]() {
            for (int waited = 0; waited < delayMs && !mInjectStop; waited += 20) usleep(20000);
            if (mInjectStop) return;
            std::vector<uint8_t> buf(kMaxMsgLen, 0);
            YapPacket* w = YapProxy::wrapPacket(buf.data(), 0);
            (*w) << (int16_t)0x150e; (*w) << z; (*w) << (int32_t)x; (*w) << (int32_t)y;
            const int len = w->length();
            YapProxy::freePacket(w);
            jihad::FrameLockGuard frameLock;
            auto it = mPages.find(zp);
            if (it != mPages.end() && it->second.page == zPage) zp->injectAsync(buf.data(), len);
          });
          sent = true;
        }
        if (!sent) p->setZoomAndScroll(z, x, y);
      } else if (c.compare(0, 7, "target ") != 0 && c.compare(0, 8, "pgo-dump") != 0) printf("[jihad-bs] inject: bad cmd: %s", c.c_str());
    }
  }
}
#endif  // !JIHAD_NO_INJECT

// ── The clock hold (T-500, 2026-10-16: "fix the stall") ──────────────────────────────────────
//
// The TouchPad's governor is Palm's "ondemandtcl": it ramps the clock on a TOUCH (a tickle from the
// system UI), not on load. Measured 2026-10-16 while a DuckDuckGo page loaded with the load average
// at 4: the clock sat at 192 or 384 MHz for most of the seconds, the chip doing 1188 — the engine
// ran the page's script at a third to a sixth of its speed, and every stall (one long event in the
// pump: the page's JavaScript, its compile, the collections) was that much longer. So: while the
// engine has work, hold the frequency FLOOR (scaling_min_freq, both cores) at the top; after two
// seconds of idle ticks let it go. The job runs as root, so sysfs takes the write; anywhere it
// does not, this is silent. $JIHAD_CLOCK_HOLD=0 or the pref jihad.cpu.hold=false turns it off.
extern bool gJihadClockHoldEnabled;   // EngineHost.cpp defines it and reads jihad.cpu.hold into it at start
namespace {
class JihadClockHold {
public:
  // T-515: from the tick and from the YAP reader threads (a card's scroll or zoom raises the floor
  // the moment it arrives: the express lane composes its frame at once, and the first frame after
  // two idle seconds ran at the floor's clock, a read of 393 ms where 35 is usual)
  void busy(int64_t nowMs) {
    std::lock_guard<std::mutex> l(mLock);
    if (!enabled()) return;
    mLastBusyMs = nowMs;
    if (!mHeld) set(true);
  }
  void idle(int64_t nowMs) {
    std::lock_guard<std::mutex> l(mLock);
    if (!mHeld) return;
    // JIHAD_CLOCK_HOLD_MS: how long idle before the floor goes back (2000)
    static const long sHoldMs = getenv("JIHAD_CLOCK_HOLD_MS") ? atol(getenv("JIHAD_CLOCK_HOLD_MS")) : 2000;
    if (nowMs - mLastBusyMs >= sHoldMs) set(false);
  }
  ~JihadClockHold() { if (mHeld) set(false); }
private:
  bool enabled() {
    if (mDisabled) return false;
    if (!gJihadClockHoldEnabled) return false;
    if (!mProbed) probe();
    return !mDisabled;
  }
  static bool readFile(const char* path, std::string* out) {
    FILE* f = fopen(path, "r"); if (!f) return false;
    char b[64] = {0}; size_t n = fread(b, 1, sizeof(b) - 1, f); fclose(f);
    while (n && (b[n-1] == '\n' || b[n-1] == ' ')) b[--n] = 0;
    *out = b; return n > 0;
  }
  static bool writeFile(const std::string& path, const std::string& v) {
    FILE* f = fopen(path.c_str(), "w"); if (!f) return false;
    bool ok = fputs(v.c_str(), f) >= 0; fclose(f); return ok;
  }
  void probe() {
    mProbed = true;
    const char* e = getenv("JIHAD_CLOCK_HOLD");
    if (e && !strcmp(e, "0")) { mDisabled = true; return; }
    std::string max;
    if (!readFile("/sys/devices/system/cpu/cpu0/cpufreq/scaling_max_freq", &max)) { mDisabled = true; return; }
    mTop = max;
    // T-630 (Herrie fea6d480c4b; HP's cpufreq_ondemand_tickle.c), an experiment: JIHAD_CLOCK_HOLD=tickle holds the
    // floor through the governor's own device. A floor there belongs to this open file: the governor takes the highest
    // of its clients, sets the clock in its own work item (no policy update for the caller to wait on), and drops the
    // floor when the file closes, so a daemon that dies cannot leave it up and three daemons cannot release each other's.
    if (e && !strcmp(e, "tickle")) {
      mTickleFd = open("/dev/ondemandtcl0", O_RDWR | O_CLOEXEC);
      if (mTickleFd >= 0) {
        fprintf(stderr, "[jihad-bs] clock hold on: /dev/ondemandtcl0 floor %s kHz while the engine has work\n", mTop.c_str());
        return;
      }
      fprintf(stderr, "[jihad-bs] clock hold: /dev/ondemandtcl0 not usable (%s), the sysfs floor instead\n", strerror(errno));
    }
    // cpu0's floor alone (2026-11-29): cpu1 is hot-plugged (this daemon brings it on line for a gesture, the system
    // takes it off), and a read or write of its cpufreq files while it goes off line deadlocks this kernel: the closing
    // sweep's device ended with every Luna call in get_online_cpus, a restart the only way out. cpu0 never goes off
    // line. JIHAD_CLOCK_HOLD_CPU1=1 holds cpu1's floor as before (a measurement's switch, at that risk).
    static const bool sCpu1 = getenv("JIHAD_CLOCK_HOLD_CPU1") && !strcmp(getenv("JIHAD_CLOCK_HOLD_CPU1"), "1");
    mCpu1 = sCpu1;
    for (int c = 0; c < (mCpu1 ? 2 : 1); c++) {
      char p[96]; snprintf(p, sizeof(p), "/sys/devices/system/cpu/cpu%d/cpufreq/scaling_min_freq", c);
      std::string orig;
      if (readFile(p, &orig)) { mMinPath[c] = p; mOrigMin[c] = orig; }
    }
    if (mMinPath[0].empty()) { mDisabled = true; return; }
    // A daemon that died holding the floor (a crash, a kill) leaves scaling_min_freq at the top
    // and the next daemon would take that for the floor to go back to: the battery then never
    // sees the low clocks again. Found on 2026-10-17 after the T-502 rounds (floor 1188000).
    // The hardware minimum is the floor then.
    std::string hwmin;
    if (readFile("/sys/devices/system/cpu/cpu0/cpufreq/cpuinfo_min_freq", &hwmin) &&
        mOrigMin[0] == mTop && hwmin != mTop) {
      fprintf(stderr, "[jihad-bs] clock hold: the floor was found at the top (%s kHz; a previous daemon died holding it): %s kHz is the floor\n",
              mOrigMin[0].c_str(), hwmin.c_str());
      for (int c = 0; c < 2; c++) if (!mOrigMin[c].empty()) mOrigMin[c] = hwmin;
    }
    // the write is tried once here: a daemon that may not write sysfs stays quiet about it
    if (!writeFile(mMinPath[0], mOrigMin[0])) { mDisabled = true; fprintf(stderr, "[jihad-bs] clock hold: sysfs not writable (%s), off\n", strerror(errno)); return; }
    std::string gov; readFile("/sys/devices/system/cpu/cpu0/cpufreq/scaling_governor", &gov);
    fprintf(stderr, "[jihad-bs] clock hold on: the floor goes to %s kHz while the engine has work (governor %s, floor %s kHz otherwise; %s)\n",
            mTop.c_str(), gov.c_str(), mOrigMin[0].c_str(), mCpu1 ? "both cores" : "cpu0 alone");
  }
  void set(bool hold) {
    static const bool sTimeline = getenv("JIHAD_GPU_TIMELINE") != nullptr;   // T-515 device rounds
    struct timespec t0; clock_gettime(CLOCK_MONOTONIC, &t0);
    if (mTickleFd >= 0) {
      // _IO('k', 4): TICKLE_IOCT_FLOOR_HOLD, the argument in kHz; _IO('k', 5): TICKLE_IOC_FLOOR_UNHOLD
      int r = hold ? ioctl(mTickleFd, _IO('k', 4), (unsigned long)atol(mTop.c_str())) : ioctl(mTickleFd, _IO('k', 5), 0);
      if (r < 0 && hold) { fprintf(stderr, "[jihad-bs] clock hold: the floor ioctl failed (%s), off\n", strerror(errno)); mDisabled = true; return; }
      mHeld = hold;
      if (hold) mHolds++;
      if (mHolds <= 1 || sTimeline) logSet(hold, t0);
      return;
    }
    // cpu1 is hot-plugged by this kernel (its cpufreq directory comes and goes with it), so its
    // path is tried at every change rather than once at the probe; a missing file is not an error
    for (int c = 0; c < 2; c++) {
      if (c == 1 && !mCpu1) continue;
      if (c == 1 && mMinPath[1].empty()) {
        std::string orig;
        if (readFile("/sys/devices/system/cpu/cpu1/cpufreq/scaling_min_freq", &orig)) { mMinPath[1] = "/sys/devices/system/cpu/cpu1/cpufreq/scaling_min_freq"; mOrigMin[1] = orig; }
      }
      if (mMinPath[c].empty()) continue;
      if (!writeFile(mMinPath[c], hold ? mTop : mOrigMin[c])) { if (c == 0) { mDisabled = true; return; } mMinPath[1].clear(); }
    }
    mHeld = hold;
    if (hold) mHolds++;
    if (mHolds <= 1 || sTimeline) logSet(hold, t0);
  }
  static void logSet(bool hold, const struct timespec& t0) {   // T-630: what a hold or a release costs its caller
    struct timespec t1; clock_gettime(CLOCK_MONOTONIC, &t1);
    long us = (t1.tv_sec - t0.tv_sec) * 1000000L + (t1.tv_nsec - t0.tv_nsec) / 1000;
    fprintf(stderr, "[jihad-bs] clock hold: %s in %ld us\n", hold ? "held" : "released", us);
  }
  bool mProbed = false, mDisabled = false, mHeld = false, mCpu1 = false;
  int mHolds = 0, mTickleFd = -1;
  int64_t mLastBusyMs = 0;
  std::string mTop, mMinPath[2], mOrigMin[2];
  std::mutex mLock;
};
JihadClockHold gClockHold;
}  // namespace
static void jihadClockHoldCardMoved() { gClockHold.busy(jihadTickNowMs()); }   // T-515: the reader thread

static const uint64_t kTickStatsMinPaintMs = 10;
static const uint32_t kTickStatsLongTickMs = 40;

void JihadBrowserServer::tick() {
  // Re-entrancy guard (device crash: BeginLoad this=0xa, SIGBUS). A synchronous
  // navigation started from INSIDE pump() — Enter form-submit (FireFormSubmit),
  // a tapped link/button (SendMouseEvent), or a content-nav re-drive (openUrl) —
  // dispatches DOM events that run page JS and spins the engine's nested event
  // loop. That nested loop can fire our g_timeout again, re-entering tick() while
  // the outer pump is mid-navigation; the nested pump then re-drives the same
  // page and corrupts the outer frame's mPage (observed as mPage==0xa). Bail on
  // any re-entry — the outer tick still owns this cycle. (mInTick also defers
  // reap, so a connect/disconnect during nested pumping stays safe.)
  if (mInTick) return;
  jihad::FrameLockGuard frameLock;   // T-515: let go of only around the engine's pump below
  mInTick = true;

  // Snapshot page pointers so a connect/disconnect during nested GLib pumping
  // can't invalidate our iteration or delete a page under us (Codex P0).
  std::vector<jihad::BrowserPageGoanna*> snap;
  snap.reserve(mPages.size());
  for (auto& kv : mPages) snap.push_back(kv.second.page);

  // Self-drive: poll the inject file ~5x/s (tick is ~10 ms). Commands only queue
  // work (clickAt defers to pump, keys queue edits), mirroring the adapter path.
  // Disabled is the default (T-057): mInjectPath is empty, so this whole thing
  // is one predictable branch per tick — the counter never even increments.
#ifndef JIHAD_NO_INJECT
  // With no page the tick is the 1 s idle tick (Main.cpp), so poll on every one: the channel
  // must still be able to say "no page", and 20 idle ticks would be 20 s.
  // By the clock, not by counting ticks: the tick period is no longer one number (frame period,
  // quiet, idle), and "every 20th tick" would be anything from 160 ms to 20 s.
  if (!mInjectPath.empty()) {
    const int64_t nowPoll = jihadTickNowMs();
    if (snap.empty() || nowPoll - mLastInjectPollMs >= 160) {
      mLastInjectPollMs = nowPoll; processInjectFile();
    }
  }
#endif

  // Nothing to paint or measure without a page. Returning here also keeps the cadence
  // statistics below from logging a line every 2 s for the whole life of an idle daemon, and
  // from folding a 1000 ms idle period into the first report after a card connects.
  //
  // But the engine's main-thread queue still has to be drained: it is drained only by the page
  // pumps and by this, so with no page every nsITimer the chrome side armed — the bundled
  // add-on installer's 4 s timer, pref flushes, anything time-based — waited for the first card
  // to connect (device 2026-10-06: Palefill's first-start install ran at 41 s, the moment a card
  // appeared, and took 2.6 s once it did). Ready events only, a few ms at most, once per idle
  // tick: an empty queue costs one call, so an idle daemon stays idle. When events DID run the
  // engine has work in flight — a chain that hops through worker-thread replies (an XPI install
  // is dozens of such hops) would otherwise advance one hop per second — so main() ticks at the
  // quiet period until a tick finds nothing (mIdleHadWork).
  if (snap.empty()) {
    jihad::LunaServiceCoreHold(false);   // T-584: the last card gone, the core let go (the review, F-1)
    gClockHold.idle(jihadTickNowMs());   // T-500: no page — the hold lets the clock go (this return came before its check, and the floor stayed up after the last card, 2026-10-16)
    mIdleHadWork = jihad::PumpReadyMainThread(4) > 0;
    mTickStatsReset = true;
    mTickBusy = false; mActivity = false; mTickPlugin = false;
    mInTick = false;
    for (auto& e : mReap) { delete e.page; delete e.sink; }
    mReap.clear();
    return;
  }

  // 4 ms of engine pump per tick, not 10.
  //
  // The tick is a 16 ms timer, but a 10 ms pump plus a paint made each tick take ~33 ms, so
  // the timer never actually got to run at its own rate. That matters for MOTION, not
  // throughput: a frame can only be delivered on a tick, so a 33 ms tick quantises every
  // frame gap to 33/66/99 ms and animation arrives visibly uneven no matter how fast the
  // source is. A smaller budget keeps the tick near its 16 ms period, which halves that
  // quantisation. Total pump time per second is unchanged or better — the pump simply runs
  // more often for less time each, which is also what a plugin's own timer sources want.
  //
  // TICK CADENCE, measured at the source rather than inferred. A frame can only be delivered
  // on a tick, so the tick PERIOD is a hard floor on how evenly motion can be delivered, and
  // no amount of cheap painting can get under it. Separating PERIOD from WORK is the whole
  // point: if period >> work the loop is busy with something other than us and the fix is not
  // to make the paint cheaper. Device-measured 2026-08-10 on a 30 fps plugin: the timer asks
  // for 16 ms and the observed period was 28.6 ms while the paint itself cost only 3-7 ms.
  int64_t tickT0 = jihadTickNowMs();
  int64_t pumpMs = 0, paintMs = 0;
  // A measurement's switch (T-576, 2026-11-23). JIHAD_TICK_LONG_MS=N: a line for every tick that lasted N ms or more,
  // with this thread's own CPU time over it (a tick that waited, for a lock, a socket or the scheduler, has little of
  // it), the pump's and the paint's parts, and the loop's gap before it. The tick's 2 s line says only that one such
  // tick was there.
  static const int sLongMs = getenv("JIHAD_TICK_LONG_MS") ? atoi(getenv("JIHAD_TICK_LONG_MS")) : 0;
  static int64_t sLongPrevEnd = 0;
  static bool sLongPrevBusy = false;   // the loop's gap is a delay only after a busy tick; idle, it waits its quiet period
  int64_t longCpu0 = 0;
  long longMaj0 = 0;   // this thread's major faults (pages read back from swap or a file): a wait with no CPU in it
  long longVcs0 = 0, longIcs0 = 0;   // its voluntary switches (it waited) and involuntary ones (it was put off a core)
  int64_t longRq0 = -1;              // its time on the run queue so far, us
  if (sLongMs > 0) {
    struct timespec ts; clock_gettime(CLOCK_THREAD_CPUTIME_ID, &ts); longCpu0 = (int64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
    struct rusage ru; if (getrusage(RUSAGE_THREAD, &ru) == 0) { longMaj0 = ru.ru_majflt; longVcs0 = ru.ru_nvcsw; longIcs0 = ru.ru_nivcsw; }
    static bool sSampler = false;
    if (!sSampler) {
      sSampler = true;
      gJihadMainTid.store((int)syscall(SYS_gettid));
      std::thread(jihadWaitSampler).detach();
    }
    longRq0 = jihadRunDelayUs(gJihadMainTid.load());
    { std::lock_guard<std::mutex> l(gJihadWaitMu); gJihadWaits.clear(); }
    gJihadTickT0.store(tickT0);
  }
  if (mPanActive) {
    bool alive = false;
    for (auto* pg : snap) if (pg == mPanPage) alive = true;
    const int64_t el = jihadTickNowMs() - mPanT0;
    if (!alive || el > mPanMs) {
      if (alive) mPanPage->setScrollPosition(0, mPanY1);
      mPanActive = false;
      printf("[jihad-bs] inject pan done\n");
    } else {
      mPanPage->setScrollPosition(0, (int)(mPanY0 + (mPanY1 - mPanY0) * (double)el / mPanMs));
    }
  }
  for (auto* pg : snap) {
    int64_t a = jihadTickNowMs();
    { jihad::FrameLockRelease unlocked; pg->pump(4, /*drainOnly*/true); }   // T-515: the page's script runs here
    int64_t b = jihadTickNowMs();
    pumpMs += b - a;
    jihad::jihadTimelineMain("pump", (long)(b - a));   // T-515 device rounds
    pg->maybePaint();
    paintMs += jihadTickNowMs() - b;
    // Pull the next plugin frame. HERE and not inside maybePaint, because maybePaint is also
    // called from returnBuffer() outside the tick, and the pull paces itself by counting calls
    // — an off-tick call would shift the request off the tick grid it exists to stay on.
    pg->requestNextPluginFrame();
  }
  // Busy = a card spoke since the last tick, or a page still has something to do AFTER this
  // tick's pump and paint. main() reads it to choose between the frame period and the quiet one.
  {
    // T-502 device rounds: every tick's shape while a compositor page animates (first 120 odd ones)
    static int64_t sPrevEnd = 0; static int sLogged = 0;
    bool gpu = false;
    for (auto* pg : snap) if (pg->gpuPage()) { gpu = true; break; }
    const int64_t now = jihadTickNowMs();
    if (gpu && sPrevEnd && sLogged < 120 && (pumpMs + paintMs >= 6 || now - sPrevEnd >= 14)) {
      ++sLogged;
      JIHAD_GPU_LOG("[jihad-gpu] tick: loop gap %ld ms before it, pump %ld ms, paint %ld ms\n",
              (long)(tickT0 - sPrevEnd), (long)pumpMs, (long)paintMs);
    }
    sPrevEnd = now;
  }
  mTickBusy = mActivity;
  mActivity = false;
  for (auto* pg : snap) if (pg->isBusy()) { mTickBusy = true; break; }
  // The clock hold: a busy page, or a tick that did real work (a stall is one long tick), holds
  // the clock; two seconds of quiet ticks release it. A stall's first busy tick precedes it, so
  // the hold is in place when the long event starts.
  {
    int64_t t = jihadTickNowMs();
    if (mTickBusy || (t - tickT0) >= 8) gClockHold.busy(t); else gClockHold.idle(t);
  }
  mTickPlugin = false;
  for (auto* pg : snap) if (pg->hasPlugin()) { mTickPlugin = true; break; }
  // T-584: core 1 held while a movie draws or was just touched (JihadLunaService.cpp, LunaServiceCoreHold): on a card not in the background,
  // the player's frames at 8 a second or more over the last second (the daemon's own pull asks a still movie for 5-6:
  // a banner, a paused player hold nothing; the review, F-2), in the last three seconds, with the screen known on
  {
    static uint32_t sRateSeq = 0;
    static int64_t sRateMs = 0, sMoveMs = 0;
    static int sFps = 0;
    const int64_t t = jihadTickNowMs();
    bool live = false, touched = false;
    uint32_t seq = 0;
    const void* liveKey = nullptr;                    // the first movie's page in front: whose 30 s these are (below)
    for (auto* pg : snap) if (pg->hasPlugin()) {
      seq = pg->pluginFrameSeq();
      if (!pg->isFrozen()) { live = true; if (!liveKey) liveKey = pg; if (pg->pluginTouchMs() && t - pg->pluginTouchMs() < 5000) touched = true; }
    }
    if (!sRateMs) { sRateMs = t; sRateSeq = seq; }
    else if (t - sRateMs >= 1000) { sFps = (int)((int64_t)(uint32_t)(seq - sRateSeq) * 1000 / (t - sRateMs)); sRateMs = t; sRateSeq = seq; }
    if (live && sFps >= 8) sMoveMs = t;
    // ... or touched: a pen down on a movie in the last 5 s (an app that stands still between taps never reaches 8
    // frames a second, and a tap's picture came late now and then under core 1's flapping; Codex's advice, 12-01:
    // touch-active OR playback-active, one hold)
    // ... or a movie that stands still and waits for its first touch (probe77, probe78): the keys and the piano draw
    // nothing before their first press, so no hold stood, powerd had taken core 1 away in the quiet seconds, and the
    // first pen down asked it back under the tap's own work in three processes (first taps' pictures at 157 to 713
    // ms, the sound ahead of them; with core 1 on line from the load the same taps 75 to 132 but for the piano's own
    // first press in Mochi). The touch cannot be foreseen, but its likely seconds can: held too for 30 s after a
    // movie comes to be on a card in front (a page loaded, a card brought forward) and for 20 s after anything the
    // card sends of a finger, on the movie or beside it (a page scrolled or zoomed to its movie, a tap elsewhere).
    // A movie left alone for longer has its first tap on one core, as every app on this device has.
    // JIHAD_CORE_HOLD_NEW_MS and JIHAD_CORE_HOLD_CARD_MS (0: not for that); JIHAD_CORE_HOLD_LIVE=1: while any movie is
    // in front (a measurement's switch).
    static const bool sHoldLive = getenv("JIHAD_CORE_HOLD_LIVE") && atoi(getenv("JIHAD_CORE_HOLD_LIVE")) > 0;
    static const int64_t sNewMs = getenv("JIHAD_CORE_HOLD_NEW_MS") ? atoll(getenv("JIHAD_CORE_HOLD_NEW_MS")) : 30000;
    static const int64_t sCardMs = getenv("JIHAD_CORE_HOLD_CARD_MS") ? atoll(getenv("JIHAD_CORE_HOLD_CARD_MS")) : 20000;
    // (the stamps are this tick's clock, CLOCK_MONOTONIC: BrowserPageGoanna.cpp's jihadMonoMs. The 30 s are a page's:
    // another movie's card brought forward begins them anew, though "live" never read false between the two; the
    // review of this change, F-1 and F-7)
    static int64_t sLiveSinceMs = 0;
    static const void* sLiveKey = nullptr;
    // (Tried and taken out, probe82: the page's activation made here, ahead of its first tap. A first tap's picture
    // came as late with it: Mojo 131 to 179 ms, Mochi 99, Enyo 101.)
    if (liveKey != sLiveKey) { sLiveKey = liveKey; sLiveSinceMs = liveKey ? t : 0; }
    const int64_t cardMs = jihad::jihadCardInputMs();
    const bool waiting = live && ((sNewMs > 0 && t - sLiveSinceMs < sNewMs) || (sCardMs > 0 && cardMs && t - cardMs < sCardMs));
    jihad::LunaServiceCoreHold(live && (sHoldLive || waiting || (sMoveMs && t - sMoveMs < 3000) || touched) && jihad::LunaServiceDisplayOn() == 1);
  }
  int64_t tickT1 = jihadTickNowMs();
  if (sLongMs > 0) {
    gJihadTickT0.store(0);   // the sampler looks at ticks only
    // 2026-11-28: an idle daemon's every quiet period (100 ms) was a "long" gap, and 600 lines of them hid the rest
    if (tickT1 - tickT0 >= sLongMs || (sLongPrevBusy && sLongPrevEnd && tickT0 - sLongPrevEnd >= sLongMs)) {
      struct timespec ts; clock_gettime(CLOCK_THREAD_CPUTIME_ID, &ts);
      const int64_t cpu = ((int64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000 - longCpu0) / 1000;
      struct rusage ru; const bool ruOk = getrusage(RUSAGE_THREAD, &ru) == 0;
      const long maj = ruOk ? ru.ru_majflt - longMaj0 : -1;
      const int64_t rq1 = jihadRunDelayUs(gJihadMainTid.load());
      const long rqMs = (longRq0 >= 0 && rq1 >= 0) ? (long)((rq1 - longRq0) / 1000) : -1;
      std::string seen;
      {
        std::lock_guard<std::mutex> l(gJihadWaitMu);
        std::vector<std::pair<int, std::string>> v;
        for (const auto& kv : gJihadWaits) v.push_back({kv.second, kv.first});
        std::sort(v.begin(), v.end(), [](const std::pair<int, std::string>& a, const std::pair<int, std::string>& b) { return a.first > b.first; });
        for (size_t i = 0; i < v.size() && i < 4; i++) { if (i) seen += ", "; seen += v[i].second + " x" + std::to_string(v[i].first); }
      }
      fprintf(stderr, "[jihad-bs] long tick: %ld ms, cpu %ld ms, on the run queue %ld ms, switches %ld waited %ld put off, major faults %ld, "
                      "pump %ld ms, paint %ld ms, the loop's gap before it %ld ms; seen every 10 ms: %s; ended at %lld (the wall clock, ms)\n",
              (long)(tickT1 - tickT0), (long)cpu, rqMs, ruOk ? ru.ru_nvcsw - longVcs0 : -1L, ruOk ? ru.ru_nivcsw - longIcs0 : -1L, maj,
              (long)pumpMs, (long)paintMs, (long)(sLongPrevEnd ? tickT0 - sLongPrevEnd : 0), seen.empty() ? "-" : seen.c_str(),
              ([]() { struct timeval tv; gettimeofday(&tv, nullptr); return (long long)tv.tv_sec * 1000 + tv.tv_usec / 1000; })());
    }
    sLongPrevEnd = tickT1;
    sLongPrevBusy = mTickBusy;
  }
  {
    static int64_t sPrevStart = 0, sReport = 0;
    static uint32_t sPerMin = 0, sPerMax = 0, sWorkMax = 0, sN = 0;
    static uint64_t sPerSum = 0, sWorkSum = 0, sPumpSum = 0;
    if (mTickStatsReset) {            // first tick after an idle stretch: start a clean window
      mTickStatsReset = false;
      sPrevStart = sReport = 0;
      sPerMin = sPerMax = sWorkMax = sN = 0; sPerSum = sWorkSum = sPumpSum = 0;
    }
    if (sPrevStart) {
      uint32_t per = (uint32_t)(tickT0 - sPrevStart);
      uint32_t work = (uint32_t)(tickT1 - tickT0);
      if (!sN || per < sPerMin) sPerMin = per;
      if (per > sPerMax) sPerMax = per;
      if (work > sWorkMax) sWorkMax = work;
      sPerSum += per; sWorkSum += work; sPumpSum += (uint64_t)pumpMs; sN++;
    }
    sPrevStart = tickT0;
    if (!sReport) sReport = tickT1;
    else if (tickT1 - sReport >= 2000) {
      // Only when the loop actually PAINTED in this window (>= kTickStatsMinPaintMs of paint
      // in 2 s) or one tick ran long. A connected card showing a static page still spends a
      // millisecond or two per tick pumping, and a statistics line with nothing to report,
      // every 2 s for as long as the card is open, is log growth and nothing else. Every case
      // this line exists to diagnose — a load, an animation, video, a plugin — paints.
      if (sN && ((sWorkSum - sPumpSum) >= kTickStatsMinPaintMs || sWorkMax >= kTickStatsLongTickMs)) {
        // pump vs paint, split: the tick is WORK-bound, not timer-bound, whenever work
        // approaches the 16 ms period, and then the frame grid can only land on multiples of
        // the work time. Knowing which half to attack is the difference between shrinking the
        // pump budget and making the paint cheaper.
        fprintf(stderr, "[jihad-bs]   tick period ms min=%u avg=%u max=%u | work avg=%u max=%u "
                        "(pump avg=%u paint avg=%u) | n=%u\n",
                sPerMin, (uint32_t)(sPerSum / sN), sPerMax,
                (uint32_t)(sWorkSum / sN), sWorkMax,
                (uint32_t)(sPumpSum / sN), (uint32_t)((sWorkSum - sPumpSum) / sN), sN);
        fflush(stderr);
      }
      sPerMin = sPerMax = sWorkMax = sN = 0; sPerSum = sWorkSum = sPumpSum = 0;
      sReport = tickT1;
    }
  }

  mInTick = false;

  for (auto& e : mReap) { delete e.page; delete e.sink; }
  mReap.clear();
}

// ---- core commands wired to the Goanna backend -----------------------------
void JihadBrowserServer::asyncCmdConnect(YapProxy* proxy, int32_t pageWidth, int32_t pageHeight, int32_t sharedBufferKey1, int32_t sharedBufferKey2, int32_t sharedBufferSize, int32_t identifier)
{
  printf("[jihad-bs] connect %dx%d keys=0x%x,0x%x sz=%d id=%d\n", pageWidth, pageHeight, (unsigned)sharedBufferKey1, (unsigned)sharedBufferKey2, sharedBufferSize, (int)identifier);
  reap(proxy);                                     // replace any existing page
  ProxySink* sink = new ProxySink(this, proxy);
  jihad::jihadTimelineMark("connect received");
  jihad::BrowserPageGoanna* page = new jihad::BrowserPageGoanna(mHost, *sink);
  if (!page->init(pageWidth, pageHeight, sharedBufferKey1, sharedBufferKey2, sharedBufferSize)) {
    printf("[jihad-bs] page init FAILED\n"); delete page; delete sink; return;
  }
  jihad::jihadTimelineMark("page created");
  mPages[proxy] = Page{ page, sink };
  if (jihad::jihadExpressOn()) {   // T-515: the reader thread's way to the page
    std::lock_guard<std::mutex> l(jihad::jihadWantLock());
    if (!sExpressPages) sExpressPages = new std::map<YapProxy*, jihad::BrowserPageGoanna*>();
    (*sExpressPages)[proxy] = page;
  }
  mConnectOrder.push_back(proxy);
  mLastProxy = proxy;   // newest connect = active card = self-drive inject target
  if (mWakeHook) mWakeHook();   // a page exists now: leave the idle tick at once (Main.cpp)
  // webOS's proxy setting may have changed since the last card (an app such as webOS Archive
  // Proxy sets it); components/jihadProxy.js applies it if the user chose to follow it.
  jihad::LunaServiceReadWebosProxy();
  // The card msgCreatePage asked for: it carries the identifier we sent, and the page a script
  // wanted in a new window is opened in it. (The engine page itself is created here like any
  // other — the opener was told its window.open returned null, so nothing is waiting on it.)
  for (size_t i = 0; i < mPendingNewPages.size(); ++i) {
    if (mPendingNewPages[i].id != identifier) continue;
    printf("[jihad-bs] connect: card for createPage id=%d — opening the requested address\n", identifier);
    page->openUrl(mPendingNewPages[i].url.c_str());
    mPendingNewPages.erase(mPendingNewPages.begin() + i);
    break;
  }
}

void JihadBrowserServer::newPageRequested(YapProxy* proxy, const char* url)
{
  if (!url || !*url) return;
  static int32_t sNextId = 1;   // process-wide and never 0: 0 is what an ordinary card connects with
  int32_t id = sNextId++;
  if (sNextId <= 0) sNextId = 1;
  if (mPendingNewPages.size() >= 8) mPendingNewPages.erase(mPendingNewPages.begin());
  mPendingNewPages.push_back(PendingNewPage{ id, url });
  printf("[jihad-bs] createPage -> card: id=%d\n", id);
  msgCreatePage(proxy, id);
}
void JihadBrowserServer::asyncCmdOpenUrl(YapProxy* proxy, const char* url)
{ printf("[jihad-bs] openUrl %s\n", jihad::LogUri(url).c_str()); if (auto* p = pageFor(proxy)) p->openUrl(url); }
void JihadBrowserServer::asyncCmdSetExtraBuffer(YapProxy* proxy, int32_t sharedBufferKey3, int32_t sharedBufferSize)
{
  printf("[jihad-bs] extra buffer key=0x%x sz=%d\n", (unsigned)sharedBufferKey3, sharedBufferSize);
  fflush(stdout);
  if (auto* p = pageFor(proxy)) p->setExtraBuffer(sharedBufferKey3, sharedBufferSize);
}

void JihadBrowserServer::asyncCmdSetWindowSize(YapProxy* proxy, int32_t width, int32_t height)
{ if (auto* p = pageFor(proxy)) p->setWindowSize(width, height); }
void JihadBrowserServer::asyncCmdForward(YapProxy* proxy) { if (auto* p = pageFor(proxy)) p->pageForward(); }
void JihadBrowserServer::asyncCmdBack(YapProxy* proxy)    { if (auto* p = pageFor(proxy)) p->pageBackward(); }
void JihadBrowserServer::asyncCmdReload(YapProxy* proxy)  { if (auto* p = pageFor(proxy)) p->pageReload(); }
void JihadBrowserServer::asyncCmdStop(YapProxy* proxy)    { if (auto* p = pageFor(proxy)) p->pageStop(); }
void JihadBrowserServer::asyncCmdDisconnect(YapProxy* proxy) { reap(proxy); }

// ---- remaining commands: stubs (T-016) -------------------------------------
void JihadBrowserServer::syncCmdRenderToFile(YapProxy* proxy, const char* filename, int32_t viewX, int32_t viewY, int32_t viewW, int32_t viewH, int32_t& result)
{
  (void)proxy; result = -1; // TODO(T-016)
}

void JihadBrowserServer::asyncCmdSetUserAgent(YapProxy* proxy, const char* userAgent)
{
  printf("[jihad-bs] setUserAgent [%.120s]\n", userAgent ? userAgent : "(null)");
  (void)proxy; jihad::SetUserAgentOverride(userAgent);   // process-global pref
}

void JihadBrowserServer::asyncCmdSetHtml(YapProxy* proxy, const char* url, const char* body)
{
  if (auto* p = pageFor(proxy)) p->setHTML(url, body);
}

void JihadBrowserServer::asyncCmdClickAt(YapProxy* proxy, int32_t contentX, int32_t contentY, int32_t numClicks, int32_t counter)
{
  (void)counter;
  if (auto* p = pageFor(proxy)) p->clickAt(contentX, contentY, numClicks);
}

void JihadBrowserServer::asyncCmdKeyDown(YapProxy* proxy, int32_t key, int32_t modifiers, int32_t chr)
{
  // $JIHAD_LOG_KEYS instrument (cavekit-gre-widgets.md R3): the raw triple the adapter sends for
  // a NON-PRINTING key, which is the one thing a session at the on-screen keyboard needs in
  // order to settle what the arrow/Home/End/navigation keys really are on this OS build.
  // Printable keys are never logged, gate or no gate — a control code or a private-use code
  // identifies a key, a printable one is the user's text (cavekit-input-bridging.md R2a), so
  // nothing typed into a field, password or otherwise, can reach the log through this.
  static const bool kLogKeys = getenv("JIHAD_LOG_KEYS") != nullptr;
  if (kLogKeys) {
    auto nonPrinting = [](uint32_t c) {
      return c < 0x20 || c == 0x7F || (c >= 0x80 && c < 0xA0) || (c >= 0xE000 && c <= 0xF8FF);
    };
    if (nonPrinting((uint32_t)key) && nonPrinting((uint32_t)chr))
      printf("[jihad-bs] keyDown key=0x%X chr=0x%X mod=0x%X\n",
             (unsigned)key, (unsigned)chr, (unsigned)modifiers);
  }
  if (auto* p = pageFor(proxy)) p->keyDown(key, modifiers, chr);
}

void JihadBrowserServer::asyncCmdKeyUp(YapProxy* proxy, int32_t key, int32_t modifiers, int32_t chr)
{
  if (auto* p = pageFor(proxy)) p->keyUp(key, modifiers, chr);
}

void JihadBrowserServer::asyncCmdPageFocused(YapProxy* proxy, bool focused)
{
  // Remembered as "the card the user is in": a request that arrives over Luna (a bookmark
  // thumbnail) carries no page, and a card says which page it means by sending this first.
  // One line when the answer changes: "which card do Luna requests mean" is otherwise
  // invisible, and getting it wrong shows one page's thumbnail or certificate in another.
  if (focused && pageFor(proxy)) {
    if (mFocusProxy != proxy) printf("[jihad-bs] focus: Luna requests are now answered for the card that just said it has the focus\n");
    mFocusProxy = proxy;
    // T-680: and the card is told again of an offer to save a login that stands for its page (the same word)
    pageFor(proxy)->resayLoginOffer();
  } else if (!focused && proxy == mFocusProxy && mFocusProxy) {
    // The focused card says it no longer is. Until a card claims the focus, requests go to
    // the newest connection (the fallback every such request already has).
    printf("[jihad-bs] focus: the focused card gave it up\n");
    mFocusProxy = nullptr;
  }
}

bool JihadBrowserServer::printActivePage(const std::string& requestJson) {
  jihad::BrowserPageGoanna* p = pageFor(mFocusProxy);
  if (!p) p = pageFor(mLastProxy);
  if (!p) return false;
  const bool ok = p->notifyChrome("jihad-print-job", requestJson);
  if (mWakeHook) mWakeHook();
  return ok;
}

bool JihadBrowserServer::certificateForActivePage(std::string* json) {
  jihad::BrowserPageGoanna* p = pageFor(mFocusProxy);
  if (!p) p = pageFor(mLastProxy);
  return p && p->pageCertificate(json);
}

// T-601: a media key for the page the user is in (the card sent pageFocused(true) first), else the newest
bool JihadBrowserServer::mediaKeyForActivePage(const std::string& key) {
  jihad::BrowserPageGoanna* p = pageFor(mFocusProxy);
  if (!p) p = pageFor(mLastProxy);
  return p && p->mediaKey(key);
}

void JihadBrowserServer::setDisplayOn(bool on) {
  for (auto& kv : mPages) if (kv.second.page) kv.second.page->setDisplayOn(on);
  if (on && mWakeHook) mWakeHook();
}

// A thumbnail of the page the user is in, written to `path` at that page's next paint. The
// card sends pageFocused(true) immediately before asking, so this is its own page even with
// several cards open; with no such card it falls back to the newest connection.
bool JihadBrowserServer::thumbnailForActivePage(const std::string& path) {
  jihad::BrowserPageGoanna* p = pageFor(mFocusProxy);
  if (!p) p = pageFor(mLastProxy);
  if (!p) return false;
  p->requestThumbnail(path);
  if (mWakeHook) mWakeHook();
  return true;
}

void JihadBrowserServer::asyncCmdExit(YapProxy* proxy)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

// YAP cancelDownload(url): abort the matching in-flight engine download. The
// download is process-wide (the engine's helper-app service owns it, not a
// page), so this is not routed per-proxy. An empty url cancels all of them,
// matching the adapter's "stop whatever is downloading" intent; a specific url
// cancels exactly one (F-4).
//
// Nothing goes back on the wire for a cancel that matched nothing, and that is
// deliberate: cancelDownload (0x1015) is a fire-and-forget async command with no
// reply in the FROZEN contract, and synthesising a msgDownloadError for a
// download that already sent its terminal message would corrupt the client's
// download list. So the three outcomes are separated in the log instead — the
// only diagnostic that exists on the device.
void JihadBrowserServer::asyncCmdCancelDownload(YapProxy* proxy, const char* url)
{
  (void)proxy;
  const char* what = "no such download";
  switch (jihad::CancelDownload(url)) {
    case jihad::CancelOutcome::Aborted:           what = "aborted"; break;
    case jihad::CancelOutcome::AlreadyTerminated: what = "already finished/failed"; break;
    case jihad::CancelOutcome::Unknown:           break;
  }
  printf("[jihad-bs] cancelDownload %s -> %s\n", url ? jihad::LogUri(url).c_str() : "(all)", what);
}

void JihadBrowserServer::asyncCmdInterrogateClicks(YapProxy* proxy, bool enable)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdZoomSmartCalculateRequest(YapProxy* proxy, int32_t pointX, int32_t pointY)
{
  if (auto* p = pageFor(proxy)) p->smartZoomRequest(pointX, pointY);
}

void JihadBrowserServer::asyncCmdDragStart(YapProxy* proxy, int32_t contentX, int32_t contentY)
{
  if (auto* p = pageFor(proxy)) p->dragStart(contentX, contentY);
}

void JihadBrowserServer::asyncCmdDragProcess(YapProxy* proxy, int32_t deltaX, int32_t deltaY)
{
  if (auto* p = pageFor(proxy)) p->dragProcess(deltaX, deltaY);
}

void JihadBrowserServer::asyncCmdDragEnd(YapProxy* proxy, int32_t contentX, int32_t contentY)
{
  if (auto* p = pageFor(proxy)) p->dragEnd(contentX, contentY);
}

void JihadBrowserServer::asyncCmdSetMinFontSize(YapProxy* proxy, int32_t minFontSizePt)
{
  printf("[jihad-bs] setMinFontSize %d\n", (int)minFontSizePt);
  (void)proxy; jihad::SetMinFontSize(minFontSizePt);
}

void JihadBrowserServer::asyncCmdFindString(YapProxy* proxy, const char* str, bool fwd)
{
  if (auto* p = pageFor(proxy)) p->findString(str, fwd);
}

void JihadBrowserServer::asyncCmdClearSelection(YapProxy* proxy)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdClearCache(YapProxy* proxy)
{
  (void)proxy; jihad::ClearCache();
}

void JihadBrowserServer::asyncCmdClearCookies(YapProxy* proxy)
{
  (void)proxy; jihad::ClearCookies();
}

void JihadBrowserServer::asyncCmdPopupMenuSelect(YapProxy* proxy, const char* identifier, int32_t selectedIdx)
{
  if (auto* p = pageFor(proxy)) p->popupMenuSelect(identifier, selectedIdx);
}

void JihadBrowserServer::asyncCmdSetEnableJavaScript(YapProxy* proxy, bool enable)
{
  // One line per frozen settings command with the value RECEIVED (T-215): the card sends these
  // on every connect and on a toggle, and "did the toggle reach the daemon" is otherwise only
  // answerable by its effect on the next page, which confounds the command with the pref.
  printf("[jihad-bs] setEnableJavaScript %d\n", (int)enable);
  if (auto* p = pageFor(proxy)) p->settingsJavaScriptEnabled(enable);
}

void JihadBrowserServer::asyncCmdSetBlockPopups(YapProxy* proxy, bool enable)
{
  printf("[jihad-bs] setBlockPopups %d\n", (int)enable);
  (void)proxy; jihad::SetBlockPopups(enable);
}

void JihadBrowserServer::asyncCmdSetAcceptCookies(YapProxy* proxy, bool enable)
{
  printf("[jihad-bs] setAcceptCookies %d\n", (int)enable);
  (void)proxy; jihad::SetAcceptCookies(enable);
}

void JihadBrowserServer::asyncCmdMouseEvent(YapProxy* proxy, int32_t type, int32_t contentX, int32_t contentY, int32_t detail)
{
  if (auto* p = pageFor(proxy)) p->mouseEvent(type, contentX, contentY, detail);
}

void JihadBrowserServer::asyncCmdGestureEvent(YapProxy* proxy, int32_t type, int32_t contentX, int32_t contentY, double scale, double rotate, int32_t centerX, int32_t centerY)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdInspectUrlAtPoint(YapProxy* proxy, int32_t queryNum, int32_t pointX, int32_t pointY)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdGetHistoryState(YapProxy* proxy, int32_t queryNum)
{
  bool back = false, fwd = false;
  if (auto* p = pageFor(proxy)) p->getHistoryState(&back, &fwd);
  msgGetHistoryStateResponse(proxy, queryNum, back, fwd);   // carries the queryNum
}

void JihadBrowserServer::asyncCmdClearHistory(YapProxy* proxy)
{
  if (auto* p = pageFor(proxy)) p->clearHistory();
}

void JihadBrowserServer::asyncCmdSetAppIdentifier(YapProxy* proxy, const char* identifier)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdAddUrlRedirect(YapProxy* proxy, const char* urlRe, int32_t type, bool redirect, const char* userData)
{
  if (auto* p = pageFor(proxy)) p->addUrlRedirect(urlRe, type, redirect, userData);
}

void JihadBrowserServer::asyncCmdSetShowClickedLink(YapProxy* proxy, bool enable)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdGetInteractiveNodeRects(YapProxy* proxy, int32_t pointX, int32_t pointY)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdIsEditing(YapProxy* proxy, int32_t queryNum)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdInsertStringAtCursor(YapProxy* proxy, const char* text)
{
  if (auto* p = pageFor(proxy)) p->insertStringAtCursor(text);
}

void JihadBrowserServer::asyncCmdEnableSelection(YapProxy* proxy, int32_t pointX, int32_t pointY)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdDisableSelection(YapProxy* proxy)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

// T-687 (cavekit-image-menu.md R1-R5). These two were stubs that never answered: the card's callback waited for ever, and
// Enyo's Copy To Photos, Share Image and Set Wallpaper did nothing. Always answered now, a failure with no page.
void JihadBrowserServer::asyncCmdSaveImageAtPoint(YapProxy* proxy, int32_t queryNum, int32_t pointX, int32_t pointY, const char* dstDir)
{
  auto* p = pageFor(proxy);
  if (!p) { msgSaveImageAtPointResponse(proxy, queryNum, false, ""); return; }
  p->saveImage(pointX, pointY, dstDir, queryNum);
}

void JihadBrowserServer::asyncCmdGetImageInfoAtPoint(YapProxy* proxy, int32_t queryNum, int32_t pointX, int32_t pointY)
{
  jihad::GoannaRenderPage::ImageInfo info;
  auto* p = pageFor(proxy);
  const bool ok = p && p->imageInfo(pointX, pointY, &info);
  // the address is the page's to name and goes to the card only, never to the log (F-163's rule: where a person goes)
  fprintf(stderr, "[jihad-bs] imageInfo q=%d: %s (%dx%d %s)\n", queryNum, ok ? "an image" : "none", info.width, info.height, info.mime.c_str());
  // A message holds 16 KB and a string that does not fit goes out EMPTY (YapPacket): each of these is bounded here.
  // An address past the clipboard's bound (4096 characters, cavekit-image-menu.md R3) goes cut one character past it,
  // so the card knows by its length that it is too long to copy: sent whole, a data: image's address of 20 KB arrived
  // empty and the card copied the hold's own address instead, cut at 512 characters, and said "Image address copied"
  // (the verifier, 2026-11-30).
  auto cut = [](const std::string& v, size_t max) {
    if (v.size() <= max) return v;
    size_t n = max;
    while (n > 0 && ((unsigned char)v[n] & 0xC0) == 0x80) --n;
    return v.substr(0, n);
  };
  const std::string base = cut(info.baseUri, 2048), src = cut(info.src, 4097), title = cut(info.title, 1024), alt = cut(info.alt, 1024);
  msgGetImageInfoAtPointResponse(proxy, queryNum, ok, base.c_str(), src.c_str(), title.c_str(), alt.c_str(),
                                 info.width, info.height, info.mime.c_str());
}

void JihadBrowserServer::asyncCmdIsInteractiveAtPoint(YapProxy* proxy, int32_t queryNum, int32_t pointX, int32_t pointY)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdGetElementInfoAtPoint(YapProxy* proxy, int32_t queryNum, int32_t pointX, int32_t pointY)
{
  // READ BEFORE IMPLEMENTING THIS. The stock Mojo WebView widget's hold handler
  // (widget_webview.js _handleHoldPluginSpotlight -> _pluginSpotlightCreate("partial"))
  // turns a reply naming an <object>/<embed>/<applet> into adapter.setSpotlight(), i.e.
  // YAP 0x1501. The Mojo variant uses that widget unmodified, so once this stub answers, a
  // long-press on Flash becomes a plugin-spotlight event — which kills the Flash instance.
  // This stub returning nothing is the ONLY thing breaking that chain today. It is safe to
  // implement only while GoannaRenderPage::SetPluginSpotlight suppresses delivery.
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

// The long-press menu's page actions. The card raises the menu and sends these; the bundled
// component components/jihadPageCommands.js carries them out on the page — from the pump
// tick, not from here (BrowserPageGoanna::pageCommand queues them).
void JihadBrowserServer::asyncCmdSelectAll(YapProxy* proxy)
{
  if (auto* p = pageFor(proxy)) { p->pageCommand("selectAll"); if (mWakeHook) mWakeHook(); }
}

void JihadBrowserServer::asyncCmdCopy(YapProxy* proxy, int32_t queryNum)
{
  // "Copy" here means: hand the selected text to the card, which owns the clipboard (it lives
  // in LunaSysMgr; a daemon has no way to write it). The adapter's callback for this query is
  // answered when the command has run, with whether any text was handed over.
  if (auto* p = pageFor(proxy)) { p->pageCommand("copy", queryNum); if (mWakeHook) mWakeHook(); }
  else msgCopySuccessResponse(proxy, queryNum, false);
}

void JihadBrowserServer::asyncCmdPaste(YapProxy* proxy)
{
  // Deliberately nothing. The clipboard is the card's to read, so a card pastes by reading it
  // and sending the text with insertStringAtCursor; this command carries no text.
  (void)proxy;
}

void JihadBrowserServer::asyncCmdCut(YapProxy* proxy)
{
  // The SECOND half of a cut: delete the text the last copy handed to the card. A card asks
  // for it only once that text is on the clipboard; the component refuses unless the
  // selection is still exactly what it copied.
  if (auto* p = pageFor(proxy)) { p->pageCommand("cut"); if (mWakeHook) mWakeHook(); }
}

void JihadBrowserServer::asyncCmdSetMouseMode(YapProxy* proxy, int32_t mode)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdDisableEnhancedViewport(YapProxy* proxy, bool disable)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdIgnoreMetaTags(YapProxy* proxy, bool ignore)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdSetScrollPosition(YapProxy* proxy, int32_t cx, int32_t cy, int32_t cw, int32_t ch)
{
  (void)cw; (void)ch; // cw/ch describe the content window; scroll uses cx/cy.
  if (auto* p = pageFor(proxy)) { p->setScrollPosition(cx, cy); p->expressCommandDone(YapProxy::currentTag()); }   // T-515
}

// The confirmation leg of the fullscreen-plugin round trip: the plugin asks for fullscreen, the
// card scrims and smart-zooms to it, and then tells the server the rect it actually settled on.
// The rect arrives in the adapter's DOCUMENT space, as origin + WIDTH/HEIGHT (unlike the
// interactive-rect JSON, which uses absolute edges).
//
// Queued rather than dispatched here, like every other input command: this callback runs on the
// YAP socket with no page-lifetime guard, and it ends in a synchronous call into the plugin.
void JihadBrowserServer::asyncCmdPluginSpotlightStart(YapProxy* proxy, int32_t cx, int32_t cy, int32_t cw, int32_t ch)
{
  if (auto* p = pageFor(proxy)) p->pluginSpotlightStart(cx, cy, cw, ch);
}

void JihadBrowserServer::asyncCmdPluginSpotlightEnd(YapProxy* proxy)
{
  if (auto* p = pageFor(proxy)) p->pluginSpotlightEnd();
}

void JihadBrowserServer::asyncCmdHideSpellingWidget(YapProxy* proxy)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdSetNetworkInterface(YapProxy* proxy, const char* interfaceName)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdHitTest(YapProxy* proxy, int32_t queryNum, int32_t cx, int32_t cy)
{
  // The long-press is GATED on this round-trip: the adapter queues the mousehold gesture
  // (mouseHoldTimeoutCb -> asyncCmdHitTest) and only sends asyncCmdHoldAt after
  // msgHitTestResponse arrives and the card's eventFired handler declines the hit. As a
  // stub this silently killed EVERY long-press — no holdAt was ever sent (device
  // 2026-08-02: "holding on the yellow doesn't work"; the daemon log showed nothing
  // because there was nothing to log). Always reply, even with no page: a lost reply
  // strands the adapter's gesture queue.
  std::string json;
  if (auto* p = pageFor(proxy)) p->hitTest(cx, cy, &json);
  if (json.empty()) json = "{\"isNull\":true}";
  // The answer's flags and its element's tag, never its link's or image's address or words (F-163's rule: where a
  // person goes stays out of the log; until 2026-11-30 this line printed the whole answer at every hold: the review).
  {
    auto has = [&json](const char* k) { return json.find(k) != std::string::npos; };
    std::string tag;
    const size_t e = json.find("\"element\":\"");
    if (e != std::string::npos) { const size_t q = json.find('"', e + 11); if (q != std::string::npos) tag = json.substr(e + 11, std::min<size_t>(q - e - 11, 32)); }
    fprintf(stderr, "[jihad-bs] hitTest q=%d at %d,%d -> %s%s%s%s <%s> (%zu bytes)\n", queryNum, cx, cy,
            has("\"isNull\":true") ? "nothing" : "an element", has("\"isLink\":true") ? ", a link" : "", has("\"isImage\":true") ? ", an image" : "",
            has("\"editable\":true") ? ", editable" : "", tag.c_str(), json.size());
  }
  msgHitTestResponse(proxy, queryNum, json.c_str());
}

void JihadBrowserServer::asyncCmdSetVirtualWindowSize(YapProxy* proxy, int32_t width, int32_t height)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdPrintFrame(YapProxy* proxy, const char* frameName, int32_t lpsJobId, int32_t width, int32_t height, int32_t dpi, bool landscape, bool reverseOrder)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdTouchEvent(YapProxy* proxy, int32_t type, int32_t touchCount, int32_t modifiers, const char* touchesJson)
{
  if (auto* p = pageFor(proxy)) p->touchEvent(type, touchCount, modifiers, touchesJson);
}

void JihadBrowserServer::asyncCmdHoldAt(YapProxy* proxy, int32_t contentX, int32_t contentY)
{
  if (auto* p = pageFor(proxy)) p->holdAt(contentX, contentY);
}

void JihadBrowserServer::asyncCmdGetTextCaretBounds(YapProxy* proxy, int32_t queryNum)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdFreeze(YapProxy* proxy)
{
  if (auto* p = pageFor(proxy)) p->freeze();
}

void JihadBrowserServer::asyncCmdThaw(YapProxy* proxy, int32_t sharedBufferKey1, int32_t sharedBufferKey2, int32_t sharedBufferSize)
{
  if (auto* p = pageFor(proxy)) p->thaw(sharedBufferKey1, sharedBufferKey2, sharedBufferSize);
}

void JihadBrowserServer::asyncCmdReturnBuffer(YapProxy* proxy, int32_t sharedBufferKey)
{
  if (auto* p = pageFor(proxy)) p->returnBuffer(sharedBufferKey);
}

void JihadBrowserServer::asyncCmdSetZoomAndScroll(YapProxy* proxy, double zoom, int32_t cx, int32_t cy)
{
  if (auto* p = pageFor(proxy)) { p->setZoomAndScroll(zoom, cx, cy); p->expressCommandDone(YapProxy::currentTag()); }   // T-515
}

void JihadBrowserServer::asyncCmdScrollLayer(YapProxy* proxy, int32_t id, int32_t deltaX, int32_t deltaY)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}

void JihadBrowserServer::asyncCmdSetDNSServers(YapProxy* proxy, const char* servers)
{
  (void)proxy; // TODO(T-016): route to pageFor(proxy) / GoannaRenderPage per PORT-MAP.md
}
