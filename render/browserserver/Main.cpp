/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Jihad Browser — jihad-browserserver daemon entry point.
 * Brings up the Goanna engine, creates the JihadBrowserServer (real YAP socket
 * server), and pumps the engine + paint on the server's GLib main loop. A
 * BrowserAdapter connects over YAP exactly as it did to the QtWebKit daemon.
 */
#ifndef JIHAD_OFFSCREEN_ONLY
#include <gtk/gtk.h>
#endif
#include <glib.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <csignal>
#include <cerrno>
#include <unistd.h>              // write/_exit/alarm in the teardown bailout
#include <sys/resource.h>        // setpriority/getpriority: the browser below the system's services (headroom R1)
#include <sys/stat.h>            // fstat for the runtime log cap
#include <sys/time.h>            // gettimeofday: the timeline's "daemon main" stamp (T-555)
#include <fcntl.h>
#include <sys/ioctl.h>          // FIONREAD: the log pipe drained at exit
#include <string>

#include "JihadBrowserServer.h"
#include "../goanna/EngineHost.h"
#include "../goanna/JihadRuntimePaths.h"   // the ONE runtime-state dir (T-057 / R8)
#include "../goanna/JihadCrashReport.h"    // self-reporting fatal-signal dump
#include "JihadLunaService.h"              // this variant's own palm:// service (IPC R4)
#include "../goanna/DialogService.h"       // SetWebosProxyReader (webOS's proxy setting)
#include "../goanna/JihadCrashGuard.h"     // a clean exit clears the crash guard's note
#include "../goanna/GoannaRenderPage.h"   // T-619: the warm-up page
#include <vector>
#include <atomic>                // the main thread's heartbeat (the hang watchdog)
#include <pthread.h>
#include <sys/syscall.h>         // SYS_gettid: the main thread's /proc entry
#include <time.h>
#include <dirent.h>               // the hang watchdog: this daemon's players, from /proc

static JihadBrowserServer* g_server = nullptr;

// ── clean termination ───────────────────────────────────────────────────────
// SIGTERM must NOT be left on its default action. Engine state is written by
// DEFERRED savers — the add-on database (XPIDatabase/DeferredSave), prefs.js
// (savePrefFile), permissions — which only flush when XPCOM shuts down. Default
// SIGTERM kills the process outright, so XRE_TermEmbedding never runs, nothing
// flushes, and the last changes are silently lost.
//
// That is not theoretical: measured 2026-08-04. Disabling an extension from
// about:addons ran its shutdown() (the UI half worked), the daemon was then
// killed and restarted, and the add-on came back ENABLED — userDisabled had
// never reached extensions.json. On device this is the NORMAL path, not an edge
// case: `stop jihad-browserserver-<variant>` is how upstart stops the job, and
// it sends SIGTERM.
//
// The handler only sets a flag. g_main_loop_quit is not async-signal-safe, so
// the 16 ms tick — already running — observes the flag and quits the loop; run()
// returns and the ordinary shutdown path (EngineHost dtor -> XRE_TermEmbedding)
// flushes everything.
static volatile sig_atomic_t g_termSignal = 0;
static int gJihadLogFd = 2;   // the log file itself; 2 until jihadLogThroughPipe (below, T-584)
static void jihadLogDrain();   // the log pipe into the file before an _exit
static void term_handler(int sig) { g_termSignal = sig; }

// Seconds the engine teardown gets before we stop waiting for it. Generous enough for a
// real flush (the add-on database and prefs are small), short enough that a wedged one
// never holds up an OS shutdown.
static const unsigned kTeardownDeadlineSec = 8;

// Installed ONLY around the teardown — see the long comment at the call site. Async-signal
// safe: one write, then _exit. Not exit(): no atexit handlers, no further I/O against a
// filesystem that is in the middle of going away.
static void teardown_bailout(int sig) {
  const char* m = (sig == SIGALRM)
    ? "[jihad-bs] teardown exceeded its deadline — leaving the rest to the on-disk journals\n"
    : "[jihad-bs] storage went away mid-teardown (expected at system shutdown) — exiting\n";
  ssize_t n = write(gJihadLogFd, m, strlen(m)); (void)n;   // the file itself: _exit drains no pipe
  _exit(0);
}

// ── AN IDLE DAEMON IS IDLE (cavekit-device-build.md R8, 2026-10-01) ─────────────────────────
// The tick exists to pump and paint PAGES. With no card connected there is no page, yet the
// timer kept firing at the frame period: device-measured, ~120 wakeups a second and ~2.4% of a
// core per variant, for as long as the device was awake — three installed variants cost the
// battery ~7% of a core whether or not a browser had been opened since boot.
//
// So the period follows the state: the frame period while any card has a page, kJihadIdleTickMs
// while none does. The idle tick is not zero because two things still ride it — the SIGTERM
// check below (so `stop` is honoured within a second) and the development inject channel, which
// has to be able to answer "no page". Going idle is decided here, after the tick that saw the
// last page go; waking is NOT left to the next idle tick — the server calls jihadWakeTick() from
// the card's connect, so the first frame is not held up to a second behind the old timer.
static const int kJihadIdleTickMs = 1000;
// No card, but the engine's main thread ran events on the last tick — chrome-side work in flight
// (an add-on install, a pref flush: chains that hop through worker-thread replies). The tick runs
// at this period until a tick finds nothing, then drops back to the idle period. Measured on the
// device 2026-10-06, Palefill's first-start install with no card: never (no drain at all) → 13 s
// at the 100 ms quiet period → 9.6 s at 20 ms WITHOUT hysteresis (a worker-thread reply that
// missed the 20 ms window waited a full idle second: hops of 0.2 s and 1.3 s, nothing between) →
// about 2 s with it. The work period is kept for kJihadIdleWorkKeepTicks empty ticks (one
// second) after the last event, then the tick idles. A chrome timer that fires once a second
// therefore keeps the tick at 20 ms while it is active — that is the cost of the fix, and it is
// bounded by the page-pump tick a card costs anyway.
static const int kJihadIdleWorkTickMs = 20;
static const int kJihadIdleWorkKeepTicks = 50;
static int g_idleWorkEmpty = 0;

// ── AND A CONNECTED CARD WITH NOTHING TO DO IS QUIET (cavekit-engine-embedding.md R3) ─────────
// Measured 2026-10-01 with a card open on a static page and no input: 12.3% of a core, all of it
// this tick — ~125 pump-and-bookkeeping passes a second at ~1 ms each on a CPU sitting at its
// idle clock. A browser left open on a page was costing an eighth of a core for as long as the
// card existed.
//
// So there is a third period between "frame" and "idle": after kJihadQuietAfterTicks consecutive
// ticks in which no page was busy and no card sent a command, the tick drops to the quiet
// period. It goes back to the frame period the moment either changes — a command wakes it
// directly from the server (the same hook a connect uses), page-side activity (a timer that
// touches the DOM, a load, media, a plugin) is seen by the next quiet tick, i.e. at most one
// quiet period late, and from then on it is fast again. Neither transition is logged: a page
// with a one-second clock would flip twice a second for ever.
//
// 100 ms, not 50: measured on the device, 50 ms left a static page at 3.5% of a core (each pass
// costs ~1.75 ms at the idle clock) and 100 ms brings it under 2%. The price is that a page-side
// event with no command behind it — a timer firing — is noticed up to 100 ms late, once, before
// the tick is fast again; a command is never late.
// $JIHAD_QUIET_TICK_MS overrides the quiet period (20-500); 0 disables the quiet tick.
static int jihadQuietTickMs() {
  static const int v = [] {
    int q = 100;
    if (const char* e = getenv("JIHAD_QUIET_TICK_MS")) {
      int n = atoi(e);
      if (n == 0) q = 0; else if (n >= 20 && n <= 500) q = n;
    }
    return q;
  }();
  return v;
}
static const int kJihadQuietAfterTicks = 25;   // ~0.2 s of the frame tick with nothing to do
static int g_quietTicks = 0;
static GMainContext* g_tickCtx = nullptr;
static GSource*      g_tickSrc = nullptr;
static int           g_tickFastMs = 8;
static int           g_tickArmedMs = 0;
static gboolean tick_cb(gpointer);

// The hang watchdog (Atlas issue #3's class, 2026-11-12). A synchronous call from the main thread
// into a thread that never answers (a GPU driver call that never returns, under the compositor)
// leaves the daemon alive and deaf: every card of this shell dead, no restart, SIGTERM ignored.
// The tick stamps a heartbeat; a watchdog thread exits the daemon (status 70, upstart respawns it,
// the cards reconnect) once the tick has been silent for JIHAD_HANG_EXIT_S (60 s by default; 0 = off)
// AND the main thread has sat in a futex wait for three checks 5 s apart. A modal dialog's nested
// loop waits in poll and a long script runs: neither is a futex wait, neither trips it.
// Nor does a wait on a player at work (T-703, 2026-11-28): duck-life-4's speed test computes for 70-80 s inside the
// tap's event, the main thread waiting on the player's answer in a futex while the player's main thread runs at
// 70-80 % of a core; the engine now waits on such a player (PluginModuleParent: 180 s past its 45 s timeout at most).
// While this daemon's children (its players) used 30 % of a core or more over the last 5 s, the futex wait is not
// counted, up to JIHAD_HANG_EXIT_S + 300 s of silence: a player spinning forever cannot hold a hung daemon up.
static std::atomic<long> g_mainBeatMs(0);
static std::atomic<bool> g_hangWatchOff(false);
static pid_t g_mainTid = 0;
static long hangNowMs() { struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); return ts.tv_sec * 1000L + ts.tv_nsec / 1000000; }
// the CPU ticks (user and system) of this daemon's living children since they began, or -1
static long long hangChildTicks() {
  const pid_t me = getpid();
  DIR* d = opendir("/proc");
  if (!d) return -1;
  long long t = 0;
  struct dirent* e;
  while ((e = readdir(d))) {
    if (e->d_name[0] < '0' || e->d_name[0] > '9') continue;
    char p[300], b[512];
    snprintf(p, sizeof p, "/proc/%s/stat", e->d_name);
    FILE* f = fopen(p, "r");
    if (!f) continue;
    const size_t n = fread(b, 1, sizeof b - 1, f);
    fclose(f);
    b[n] = 0;
    const char* q = strrchr(b, ')');   // after "pid (comm) ": state, ppid, ...; utime and stime the 12th and 13th
    int ppid = 0; unsigned long long ut = 0, st = 0;
    if (!q || sscanf(q + 2, "%*c %d %*d %*d %*d %*d %*u %*u %*u %*u %*u %llu %llu", &ppid, &ut, &st) != 3) continue;
    if (ppid == me) t += (long long)(ut + st);
  }
  closedir(d);
  return t;
}
static void* hangWatch(void* aLimitS) {
  const long limitMs = (long)(intptr_t)aLimitS * 1000L;
  char path[64]; snprintf(path, sizeof path, "/proc/self/task/%d/wchan", (int)g_mainTid);
  int futexChecks = 0;
  long long kidsBefore = -1;
  bool saidBusy = false;
  const long hz = sysconf(_SC_CLK_TCK);
  for (;;) {
    sleep(5);
    if (g_hangWatchOff.load()) return nullptr;
    const long silent = hangNowMs() - g_mainBeatMs.load();
    // the players' work over these 5 s, read once the tick has been silent 10 s (a baseline before the limit)
    const long long kids = silent >= 10000 ? hangChildTicks() : -1;
    const long kidsPct = (kids >= 0 && kidsBefore >= 0 && kids >= kidsBefore && hz > 0) ? (long)((kids - kidsBefore) * 100 / (5 * hz)) : -1;
    kidsBefore = kids;
    if (silent < limitMs) { futexChecks = 0; saidBusy = false; continue; }
    char w[64] = "";
    FILE* f = fopen(path, "r");
    if (f) { if (!fgets(w, sizeof w, f)) w[0] = 0; fclose(f); }
    if (strncmp(w, "futex", 5) == 0) ++futexChecks; else futexChecks = 0;
    if (futexChecks && kidsPct >= 30 && silent < limitMs + 300000L) {
      if (!saidBusy) fprintf(stderr, "[jihad-bs] hang watchdog: no tick for %ld s, the main thread waiting while this daemon's players work (%ld %% of a core): not a hang\n", silent / 1000, kidsPct);
      saidBusy = true;
      futexChecks = 0;
      continue;
    }
    if (futexChecks >= 3) {
      fprintf(stderr, "[jihad-bs] hang watchdog: the main thread has been in a futex wait with no tick for %ld s: exiting so the job restarts the daemon\n", silent / 1000);
      fflush(stderr);
      jihadLogDrain();   // the line above is in the log pipe: into the file before the exit
      _exit(70);
    }
  }
}
static void hangWatchStart() {
  const char* e = getenv("JIHAD_HANG_EXIT_S");
  const long limitS = e ? atol(e) : 60;
  if (limitS <= 0) return;
  g_mainTid = (pid_t)syscall(SYS_gettid);
  g_mainBeatMs.store(hangNowMs());
  pthread_t t;
  if (pthread_create(&t, nullptr, hangWatch, (void*)(intptr_t)limitS) == 0) pthread_detach(t);
}

static void arm_tick(int ms) {
  if (g_tickSrc) { g_source_destroy(g_tickSrc); g_source_unref(g_tickSrc); }
  g_tickSrc = g_timeout_source_new(ms);
  g_source_set_callback(g_tickSrc, (GSourceFunc)tick_cb, nullptr, nullptr);
  g_source_attach(g_tickSrc, g_tickCtx);
  g_tickArmedMs = ms;
}

// T-502 round 108: the compositor writes a byte to a pipe when a GPU compose job finishes; the
// loop runs a tick at once, so the frame is published and the next job started without waiting
// for the timer (the finished job used to sit 10-20 ms until the next tick found it).
extern "C" void jihad_offscreen_set_done_fd(int aFd) __attribute__((weak));
static gboolean gpu_done_cb(GIOChannel* ch, GIOCondition, gpointer) {
  char buf[64];
  const int fd = g_io_channel_unix_get_fd(ch);
  while (read(fd, buf, sizeof buf) > 0) {}
  if (g_server) g_server->tick();
  return TRUE;
}

// The engine's components are told the tick's pace (JihadNotifyPace): quiet is no card at all or the quiet period
// armed, plugin a tick that had a plugin on a page, work the rest. Said on a change only, after the tick has settled
// its period.
static void jihadTellQuiet() {
  static int told = -1;
  if (!g_server) return;
  const int q = jihadQuietTickMs();
  const bool quiet = !g_server->hasPages() ||
                     (q > 0 && g_tickArmedMs == q && q != g_tickFastMs && q != jihad::jihadPluginTickPeriodMs());
  const int pace = quiet ? 1 : (g_server->tickHadPlugin() ? 2 : 0);
  if (pace == told) return;
  told = pace;
  jihad::JihadNotifyPace(pace == 1 ? "quiet" : pace == 2 ? "plugin" : "work");
}

static gboolean tick_body();
static void jihadWakeTick() {
  g_quietTicks = 0;
  // Already on a frame-class period (the page tick or the plugin tick): nothing to wake from.
  // Without the second half every card command would re-arm the page tick over the plugin tick
  // and the next tick would put it back — twice per frame, for every frame of a Flash page.
  if (g_tickArmedMs == g_tickFastMs || g_tickArmedMs == jihad::jihadPluginTickPeriodMs()) return;
  if (g_tickArmedMs == kJihadIdleTickMs)
    printf("[jihad-bs] tick: card connected — %d ms\n", g_tickFastMs);
  arm_tick(g_tickFastMs);
  jihadTellQuiet();
}

static gboolean tick_cb(gpointer) {
  const gboolean keep = tick_body();
  jihadTellQuiet();
  return keep;
}

static gboolean tick_body() {
  g_mainBeatMs.store(hangNowMs());   // the hang watchdog's heartbeat
  if (g_termSignal) {
    if (g_server && g_server->mainLoop()) g_main_loop_quit(g_server->mainLoop());
    return FALSE;
  }
  if (g_server) g_server->tick();
  if (!g_server) return TRUE;
  if (!g_server->hasPages()) {
    // No card, but the engine's main thread had events to run on this tick: something is in
    // flight on the chrome side. Tick at the work period until a second's worth of ticks found
    // nothing, then idle. Not logged: it would flip for every timer a chrome script arms.
    if (g_server->idleHadWork()) g_idleWorkEmpty = 0;
    else if (g_tickArmedMs == kJihadIdleWorkTickMs) ++g_idleWorkEmpty;
    const bool working = g_server->idleHadWork() ||
                         (g_tickArmedMs == kJihadIdleWorkTickMs && g_idleWorkEmpty < kJihadIdleWorkKeepTicks);
    const int want = working ? kJihadIdleWorkTickMs : kJihadIdleTickMs;
    if (g_tickArmedMs != want) {
      if (want == kJihadIdleTickMs && g_tickArmedMs != kJihadIdleWorkTickMs)
        printf("[jihad-bs] tick: no card — idling at %d ms\n", kJihadIdleTickMs);
      arm_tick(want);   // destroys the source this callback is running in
      return FALSE;
    }
    return TRUE;
  }
  // The frame-class period for THIS state: the plugin tick while a plugin is on a page (see
  // jihadPluginTickPeriodMs — a plugin is paced on a grid of whole ticks and 8 ms is the wrong
  // grid), the page tick otherwise. A plugin page is always busy, so it never goes quiet.
  const int frameMs = g_server->tickHadPlugin() ? jihad::jihadPluginTickPeriodMs() : g_tickFastMs;
  if (g_server->tickWasBusy()) {
    g_quietTicks = 0;
    if (g_tickArmedMs != frameMs) { arm_tick(frameMs); return FALSE; }
  } else if ((g_tickArmedMs == g_tickFastMs || g_tickArmedMs == jihad::jihadPluginTickPeriodMs()) &&
             jihadQuietTickMs() > 0 &&
             ++g_quietTicks >= kJihadQuietAfterTicks) {
    arm_tick(jihadQuietTickMs());
    return FALSE;
  }
  return TRUE;
}

// ── THE LOG IS BOUNDED WHILE THE DAEMON RUNS (cavekit-device-build.md R8, 2026-10-01) ───────
// The upstart job caps daemon.log at 2 MB — but only at job START, and a daemon stays up for
// days. Device-measured: two idle daemons had written 10 MB each in 3.6 days on a 62 MB /var
// shared with db8 and the Luna prefs. A full /var makes every write fail with ENOSPC silently,
// the log freezes, and a frozen log reads exactly like a live one.
//
// Copy-then-truncate, not rename-and-reopen: stdout/stderr were opened by the job's shell with
// `>>` (O_APPEND) and are INHERITED by plugin-container, so a renamed file would keep growing
// under its new name through every descriptor we do not own. Truncating the one file every
// writer shares moves them all back to offset 0. One kept generation, so the worst case is
// 2 x cap per variant — 12 MB across three with the default cap, as the job's comment promises.
// $JIHAD_LOG_MAX (bytes, 64 KB-16 MB) lowers the cap so the rotation can be exercised on a device
// in a minute instead of a day.
// ── THE LOG NEVER HOLDS A FRAME (T-584, 2026-11-28) ─────────────────────────────────────────
// stdout and stderr were the log file itself, opened by the job's shell: every line any thread printed was a write to
// ext3 on the eMMC, and a write waits for the journal now and then. beat4.sh caught the main thread in such waits
// for 703 ms (generic_file_aio_write) and 971 ms (do_get_write_access) with JIHAD_TICK_LONG_MS on: a frame and a
// sound's picture held by a log line. So stdout and stderr go into a pipe (1 MB where the kernel allows it) and one
// thread of this daemon's own writes the pipe to the file; a printing thread only copies into the pipe, and waits
// only if the file has fallen a whole megabyte behind. The players (plugin-container) inherit the pipe as their
// stdout and stderr, as they inherited the file. The file is gJihadLogFd: the log's cap reads and truncates it, the
// fatal-signal report writes to it directly (a dying process cannot wait on a thread), and at exit the pipe is
// drained into it first. JIHAD_LOG_DIRECT=1 keeps the old way, for an A/B.
static int gJihadLogPipeR = -1;  // the pipe's read end, the log thread's
static void* jihadLogThread(void*) {
  char buf[16384];
  for (;;) {
    ssize_t n = read(gJihadLogPipeR, buf, sizeof buf);
    if (n < 0 && errno == EINTR) continue;
    if (n <= 0) return nullptr;
    for (ssize_t off = 0; off < n;) {
      ssize_t w = write(gJihadLogFd, buf + off, (size_t)(n - off));
      if (w < 0 && errno == EINTR) continue;
      if (w <= 0) break;   // ENOSPC: the line is lost, as it was before
      off += w;
    }
  }
}
static void jihadLogDrain() {   // at exit: what is still in the pipe reaches the file (half a second at most)
  if (gJihadLogPipeR < 0) return;
  for (int i = 0; i < 50; i++) {
    int left = 0;
    if (ioctl(gJihadLogPipeR, FIONREAD, &left) != 0 || left <= 0) break;
    usleep(10000);
  }
  usleep(10000);   // the thread's last write
}
static void jihadLogThroughPipe() {
  if (getenv("JIHAD_LOG_DIRECT") && atoi(getenv("JIHAD_LOG_DIRECT")) != 0) return;
  struct stat st;
  if (fstat(2, &st) != 0 || !S_ISREG(st.st_mode)) return;   // a terminal or a pipe already: nothing to wait on
  const int file = fcntl(2, F_DUPFD_CLOEXEC, 3);
  if (file < 0) return;
  int p[2];
  if (pipe(p) != 0) { close(file); return; }
#ifndef F_SETPIPE_SZ
#define F_SETPIPE_SZ 1031   // Linux 2.6.35 and later
#endif
  const int got = fcntl(p[1], F_SETPIPE_SZ, 1 << 20);
  fcntl(p[0], F_SETFD, FD_CLOEXEC);
  gJihadLogFd = file;
  gJihadLogPipeR = p[0];
  jihad::CrashFd() = file;
  pthread_t t;
  if (pthread_create(&t, nullptr, jihadLogThread, nullptr) != 0) {   // no thread: the file as before
    close(p[0]); close(p[1]); gJihadLogFd = 2; gJihadLogPipeR = -1; jihad::CrashFd() = 2; close(file);
    return;
  }
  pthread_detach(t);
  fflush(stdout); fflush(stderr);
  dup2(p[1], 1); dup2(p[1], 2); close(p[1]);
  atexit(jihadLogDrain);
  fprintf(stderr, "[jihad-bs] the log is written by its own thread (a pipe of %d bytes): no thread waits on the disk for a line\n", got > 0 ? got : 65536);
}

static off_t jihadLogCap() {
  long v = 2 * 1024 * 1024;
  if (const char* e = getenv("JIHAD_LOG_MAX")) {
    long n = atol(e);
    if (n >= 64 * 1024 && n <= 16 * 1024 * 1024) v = n;
  }
  return (off_t)v;
}

static gboolean log_cap_cb(gpointer) {
  static const off_t cap = jihadLogCap();
  struct stat st;
  if (fstat(gJihadLogFd, &st) != 0 || !S_ISREG(st.st_mode) || st.st_size < cap) return TRUE;

  char path[512], fdPath[64];
  snprintf(fdPath, sizeof fdPath, "/proc/self/fd/%d", gJihadLogFd);
  ssize_t n = readlink(fdPath, path, sizeof path - 1);
  bool kept = false;
  if (n > 0) {
    path[n] = 0;
    const std::string old = std::string(path) + ".old";
    unlink(old.c_str());                       // free the previous generation before copying
    int in = open(path, O_RDONLY);
    int out = open(old.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (in >= 0 && out >= 0) {
      char buf[65536];
      off_t left = st.st_size;
      kept = true;
      while (left > 0) {
        ssize_t r = read(in, buf, left < (off_t)sizeof buf ? (size_t)left : sizeof buf);
        if (r <= 0) break;
        if (write(out, buf, (size_t)r) != r) { kept = false; break; }   // ENOSPC: drop the copy
        left -= r;
      }
    }
    if (in >= 0) close(in);
    if (out >= 0) close(out);
    if (!kept) unlink(old.c_str());            // never leave a partial generation eating /var
  }
  // Bounded matters more than kept: truncate even if the copy failed.
  if (ftruncate(gJihadLogFd, 0) == 0 && !(fcntl(gJihadLogFd, F_GETFL) & O_APPEND)) lseek(gJihadLogFd, 0, SEEK_SET);
  fprintf(stderr, "[jihad-bs] log reached %ld bytes (cap %ld) — rotated in place%s\n",
          (long)st.st_size, (long)cap, kept ? ", previous kept as .old" : ", previous NOT kept");
  return TRUE;
}

// T-619 (cavekit-lowpower-uxp.md R5; after Lunacy's FontWarmer): JIHAD_WARMUP=1 lays out and paints one small page
// of the kinds of text and boxes most pages carry (sans, serif and mono faces, bold and italic, a table, a list,
// rounded and shadowed boxes, a few lines of script) before the YAP server starts, so the first real page does not pay
// for the font lists, the glyph caches, the style system's first rules and the JIT's first code. The page is gone
// before a card can connect. Off unless measured faster (the first page's time to its first frame, with and without).
static void jihadWarmup(jihad::EngineHost& host) {
  static const char kWarm[] =
    "data:text/html;charset=utf-8,<!doctype html><meta name=viewport content='width=device-width'>"
    "<style>body{font:16px sans-serif;margin:8px}h1{font:bold 28px serif}h2{font:italic 20px serif}"
    "code,pre{font:13px monospace}.b{display:flex;gap:8px}.b div{flex:1;border:1px solid %23ccc;border-radius:6px;"
    "box-shadow:0 1px 3px rgba(0,0,0,.3);padding:6px;background:linear-gradient(%23fff,%23eee)}"
    "table{border-collapse:collapse}td,th{border:1px solid %23aaa;padding:2px 6px}a{color:%2306c}</style>"
    "<h1>Jihad Browser</h1><h2>Warm-up</h2><p>The quick brown fox jumps over the lazy dog. <b>Bold</b> "
    "<i>italic</i> <b><i>both</i></b> <a href=%23>a link</a> <small>small</small> <sup>1</sup> &copy; &mdash; "
    "&ldquo;quotes&rdquo; 0123456789</p><div class=b><div>One</div><div>Two</div><div>Three</div></div>"
    "<ul><li>first</li><li>second</li></ul><table><tr><th>a</th><th>b</th></tr><tr><td>1</td><td>2</td></tr></table>"
    "<pre>for (var i = 0; i &lt; 10; i++) {}</pre><input type=text value=field><button>Button</button>"
    "<script>var s=0;for(var i=0;i<20000;i++){s+=i*7&255;}document.title='w'+s;"
    "document.body.appendChild(document.createElement('p')).textContent=JSON.stringify({a:[1,2,3]});</script>";
  struct timeval t0, t1; gettimeofday(&t0, nullptr);
  bool loaded = false, painted = false;
  {
    jihad::GoannaRenderPage page(host);
    if (page.Create(1024, 768)) {
      loaded = page.LoadUrlAndWait(kWarm, 10);
      std::vector<unsigned char> px((size_t)1024 * 768 * 4);
      painted = page.RenderRegion(px.data(), 1024 * 4, 1024, 768, 0, 0, 1.0);
    }
  }
  gettimeofday(&t1, nullptr);
  printf("[jihad-bs] T-619 warm-up page: loaded %d, painted %d, %ld ms\n", (int)loaded, (int)painted,
         (long)((t1.tv_sec - t0.tv_sec) * 1000 + (t1.tv_usec - t0.tv_usec) / 1000));
}

int main(int argc, char** argv) {
  setvbuf(stdout, nullptr, _IONBF, 0);
  jihadLogThroughPipe();   // T-584: no thread waits on the disk for a log line
  // T-555 (cavekit-lowpower-uxp.md R1): with the device rounds' timeline on, the first line is the process's own
  // start on the timeline's clock (BrowserPageGoanna.cpp jihadNowMs: wall-clock ms), so "daemon start to first
  // frame" is read from the log alone — this line to the "first painted frame" line.
  if (getenv("JIHAD_GPU_TIMELINE")) {
    struct timeval tv; gettimeofday(&tv, nullptr);
    fprintf(stderr, "[jihad-tl] t=%lld daemon main\n", (long long)tv.tv_sec * 1000 + tv.tv_usec / 1000);
  }
  // Before anything else: a daemon that dies during bring-up must say where.
  // Re-armed after engine init (EngineHost::Init) because SpiderMonkey replaces
  // SIGSEGV during startup — see JihadCrashReport.h.
  jihad::JihadInstallCrashHandler();
  // cavekit-device-headroom.md R1: the browser below the system's own services for the CPU, and the kernel's
  // first choice when memory runs out, before the system's. Set HERE, before the first thread, so every thread
  // and every Flash player (plugin-container, forked from this process) inherits both. Measured 2026-11-07
  // (T-591): the daemons ran at nice 0 and outranked LunaSysMgr and the web app manager (nice 5), and the
  // stress froze the screen at load 14 with memory to spare; oom_adj was written at a daemon's first page, so
  // an idle daemon read 0. JIHAD_NICE (default 5, the system UI's own; 0 leaves what was inherited),
  // JIHAD_OOM_ADJ (default 5 on the kernel's -17..15 scale; LunaSysMgr is -17). The three frame threads keep
  // their own boost (BrowserPageGoanna.cpp, JIHAD_GPU_FRAME_NICE): a frame is a few milliseconds of work, a
  // page's script is what starves the system.
  {
    long niceTo = 5, oom = 5;
    if (const char* e = getenv("JIHAD_NICE"))    { long v = atol(e); if (v >= -20 && v <= 19) niceTo = v; }
    if (const char* e = getenv("JIHAD_OOM_ADJ")) { long v = atol(e); if (v >= -17 && v <= 15) oom = v; }
    const bool niceOk = niceTo == 0 || setpriority(PRIO_PROCESS, 0, (int)niceTo) == 0;
    bool oomOk = false;
    if (FILE* oa = fopen("/proc/self/oom_adj", "w")) { oomOk = fprintf(oa, "%ld", oom) > 0; fclose(oa); }
    errno = 0;
    const int niceNow = getpriority(PRIO_PROCESS, 0);
    printf("[jihad-bs] priority: nice %d%s, oom_adj %ld%s (the players inherit both)\n",
           niceNow, niceOk ? "" : " (setpriority refused)", oom, oomOk ? "" : " (not written)");
  }
  const char* greDir = (argc > 1) ? argv[1] : ".";
  const char* name = getenv("JIHAD_BS_NAME");
  if (!name || !*name) name = "jihad-browserserver";

  // Resolve (and create) the variant's runtime state dir BEFORE the engine comes
  // up — EngineHost::Init puts the profile inside it. One line of provenance in
  // the log so a device session can see which variant this process believes it is
  // and where its state actually landed; the upstart job's `exec >> …` log belongs
  // in that same directory (plan-variant-identity.md: /var/palm/jihad/$V/daemon.log)
  // and NEVER on /media/internal (R8). Empty = no writable state (degraded, not fatal).
  const std::string& state = jihad::RuntimeStateDir();
  printf("[jihad-bs] variant=%s (JIHAD_BS_NAME=%s) state=%s\n",
         jihad::RuntimeVariant(), name, state.empty() ? "(none)" : state.c_str());

  // ── $HOME MUST BE SET BEFORE THE ENGINE STARTS ──────────────────────────────
  // This is not hygiene, it is a hard crash fix. UXP reads $HOME through
  // `nsDependentCString(PR_GetEnv("HOME"))` in at least two places with NO null
  // check — xpcom/io/SpecialSystemDirectory.cpp:189 (GetUnixHomeDir) and
  // xpcom/io/nsAppFileLocationProvider.cpp:318 — so an unset HOME is
  // `strlen(NULL)` and an instant SIGSEGV at address 0.
  //
  // An upstart job inherits init's environment, which on webOS 3 has no HOME. The
  // container harness always runs with `-e HOME=/out`, which is exactly why this
  // reproduced 100% on device and never once on the desktop. Diagnosed 2026-08-01
  // from the daemon's own fault report: faultaddr=0x0, lr in
  // nsDependentCString(char const*), pc outside every libxul segment (i.e. inside
  // libc's strlen).
  //
  // Point it at the variant's runtime state dir: root-owned 0755, variant-scoped,
  // and removed by that variant's prerm — so anything Gecko puts under $HOME
  // (~/.cache and friends) stays inside our own R8 footprint instead of landing
  // somewhere nobody cleans up. `setenv(..., 0)` never overwrites a HOME that was
  // deliberately provided (the desktop harness, an ad-hoc novacom run).
  // T-576: iconv's modules from the bundle, not the device's for its older glibc (make-device-bundle.sh).
  // The player inherits it.
  setenv("GCONV_PATH", (std::string(greDir) + "/gconv").c_str(), 0);
  if (!getenv("HOME")) {
    const char* home = state.empty() ? "/tmp" : state.c_str();
    setenv("HOME", home, 0);
    printf("[jihad-bs] HOME was unset — set to %s (UXP dereferences it unguarded)\n", home);
  }

  // JIHAD_OFFSCREEN (on-device / headless): there is no X server. gtk_init() calls
  // exit(1) if it cannot open a display; gtk_init_check() returns FALSE instead.
  // The daemon drives the engine on a GLib main loop (not GTK), and rendering goes
  // through the PuppetWidget offscreen path — no GTK widgets/X needed.
#ifndef JIHAD_OFFSCREEN_ONLY
  if (getenv("JIHAD_OFFSCREEN")) {
    gtk_init_check(&argc, &argv);
  } else {
    gtk_init(&argc, &argv);
  }
#endif

  // T-510: the rendering path, settled before the engine starts (it tests JIHAD_GPU_COMPOSITOR's
  // presence in many places). The upstart jobs set it with JIHAD_GPU_EXPRESS; JIHAD_GPU_COMPOSITOR=0
  // or the pref jihad.gpu.enabled=false in the profile's prefs.js take both away: the software path.
  // The pref service is not up yet, so prefs.js is read as text (the engine writes it, one pref a line).
  {
    const char* g = getenv("JIHAD_GPU_COMPOSITOR");
    bool gpu = g && strcmp(g, "0") != 0;
    const char* why = gpu ? "the job's JIHAD_GPU_COMPOSITOR" : (g ? "JIHAD_GPU_COMPOSITOR=0" : "no JIHAD_GPU_COMPOSITOR");
    if (gpu && !jihad::RuntimeProfileDir().empty()) {
      FILE* f = fopen((jihad::RuntimeProfileDir() + "/prefs.js").c_str(), "r");
      if (f) {
        char line[512];
        while (fgets(line, sizeof line, f)) {
          const char* k = strstr(line, "\"jihad.gpu.enabled\"");
          if (k && strstr(line, "user_pref") && strstr(k, "false")) { gpu = false; why = "the pref jihad.gpu.enabled=false"; }
        }
        fclose(f);
      }
    }
    if (!gpu) { unsetenv("JIHAD_GPU_COMPOSITOR"); unsetenv("JIHAD_GPU_EXPRESS"); }
    printf("[jihad-bs] rendering: %s (%s)\n",
           !gpu ? "the software path" : getenv("JIHAD_GPU_EXPRESS") ? "the GPU path, frames off the main thread (the express lane)" : "the GPU path",
           why);
  }
  static jihad::EngineHost host;
  if (!host.Init(greDir)) { fprintf(stderr, "[jihad-bs] engine init FAILED\n"); return 1; }
  if (const char* w = getenv("JIHAD_WARMUP")) { if (w[0] == '1') jihadWarmup(host); }   // T-619

  // Scoped: the server owns every BrowserPage (and therefore every nsIWebBrowser), and
  // XRE_TermEmbedding tears down the process-wide runtime — running it while a page is
  // still live is the hazard EngineHost::Shutdown warns about. Letting `server` go out of
  // scope here destroys the pages FIRST. Not hypothetical: with a card still connected,
  // shutting down in the other order SIGSEGV'd inside the engine teardown (device,
  // 2026-08-04, faultaddr=0x150) — and a stop with the browser open is the ordinary case,
  // not an edge one.
  {
  JihadBrowserServer server(name, host);
  g_server = &server;

  // Pump Goanna's event queue + paint on the server's GLib context (~60 Hz).
  GMainContext* ctx = server.mainLoop() ? g_main_loop_get_context(server.mainLoop()) : nullptr;
  // TICK PERIOD. A frame can only be published on a tick, so this is the quantiser on every
  // frame gap: a plugin frame that arrives just after maybePaint() waits a whole period, which
  // is why an evenly-produced 26 ms stream still reached the card uneven. 16 ms was chosen when
  // the tick cost 12 ms of pump per iteration; PumpReady removed that (device-measured: work
  // avg 12 ms -> 1 ms idle), so the budget for a shorter period now exists. 8 ms halves the
  // worst-case wait. Env-tunable because the right value depends on what else the device is
  // doing, and clamped so a typo cannot spin the daemon or stall it.
  // One definition, in BrowserPageGoanna.cpp: the plugin pull expresses its request period in
  // whole ticks, so a second env read here could drift from the one the pacer uses.
  int tickMs = jihad::jihadTickPeriodMs();
  printf("[jihad-bs] tick period %d ms with a card, %d ms idle\n", tickMs, kJihadIdleTickMs);
  g_tickCtx = ctx; g_tickFastMs = tickMs;
  server.setWakeHook(jihadWakeTick);
  arm_tick(tickMs);       // starts fast; the first tick drops to idle if no card has connected
  if (getenv("JIHAD_GPU_COMPOSITOR") && jihad_offscreen_set_done_fd && !getenv("JIHAD_GPU_NO_DONE_FD")) {
    int p[2];
    if (pipe(p) == 0) {
      fcntl(p[0], F_SETFL, fcntl(p[0], F_GETFL) | O_NONBLOCK);
      fcntl(p[1], F_SETFL, fcntl(p[1], F_GETFL) | O_NONBLOCK);
      fcntl(p[0], F_SETFD, FD_CLOEXEC); fcntl(p[1], F_SETFD, FD_CLOEXEC);
      jihad_offscreen_set_done_fd(p[1]);
      GIOChannel* ch = g_io_channel_unix_new(p[0]);
      GSource* src = g_io_create_watch(ch, G_IO_IN);
      g_source_set_callback(src, (GSourceFunc)gpu_done_cb, nullptr, nullptr);
      g_source_attach(src, ctx);
      printf("[jihad-bs] GPU compose jobs wake the loop when done (pipe %d)\n", p[0]);
    }
  }

  // Log cap: checked every 30 s, on the same loop. At the worst rate ever measured (2.4 KB/s)
  // that is an overshoot of ~70 KB past the cap.
  GSource* capSrc = g_timeout_source_new_seconds(30);
  g_source_set_callback(capSrc, log_cap_cb, nullptr, nullptr);
  g_source_attach(capSrc, ctx);
  g_source_unref(capSrc);

  // Installed AFTER engine init: EngineHost::Init re-arms the fatal-signal
  // handlers, and this must sit on top of whatever it leaves behind. SA_RESTART
  // so a signal never turns a socket read into a spurious EINTR failure.
  struct sigaction sa;
  memset(&sa, 0, sizeof sa);
  sa.sa_handler = term_handler;
  sa.sa_flags = SA_RESTART;
  sigaction(SIGTERM, &sa, nullptr);
  sigaction(SIGINT, &sa, nullptr);
  sigaction(SIGHUP, &sa, nullptr);

  // This variant's OWN Luna service. Started AFTER the server exists (it needs the same
  // GLib loop) and treated as optional: no bus, no library, or no role file means no service
  // and a daemon that still runs. See JihadLunaService.h for why the name is not
  // com.palm.browserServer.
  // The YAP name is the app id's last component in every variant (jihad-browser,
  // jihad-browser-mochi, jihad-browser-mojo), so the card's app id follows from it.
  jihad::LunaServiceSetOwnAppId(std::string("net.riverstonerelay.") + name);
  static JihadBrowserServer* sThumbServer = nullptr;
  sThumbServer = &server;
  jihad::LunaServiceSetThumbnailFn([](const std::string& path) -> bool {
    return sThumbServer && sThumbServer->thumbnailForActivePage(path);
  });
  jihad::LunaServiceSetPrintFn([](const std::string& requestJson) -> bool {
    return sThumbServer && sThumbServer->printActivePage(requestJson);
  });
  jihad::LunaServiceSetCertificateFn([](std::string* json) -> bool {
    return sThumbServer && sThumbServer->certificateForActivePage(json);
  });
  jihad::LunaServiceSetMediaKeyFn([](const std::string& key) -> bool {   // T-601
    return sThumbServer && sThumbServer->mediaKeyForActivePage(key);
  });
  jihad::LunaServiceSetDisplayFn([](bool on) {   // T-632
    if (sThumbServer) sThumbServer->setDisplayOn(on);
  });
  // webOS's proxy setting is read on this connection; a component asks for it again through
  // DialogService (cavekit-proxies-certs.md R1).
  jihad::SetWebosProxyReader(&jihad::LunaServiceReadWebosProxy);
  jihad::LunaServiceStart(jihad::LunaServiceNameFor(name), server.mainLoop());

  printf("[jihad-bs] engine up; serving YAP '%s' (waiting for BrowserAdapter)\n", name);
  if (getenv("JIHAD_GPU_TIMELINE")) {   // T-555: the daemon's own start-up on the timeline ("daemon main" to here)
    struct timeval tv; gettimeofday(&tv, nullptr);
    fprintf(stderr, "[jihad-tl] t=%lld engine up\n", (long long)tv.tv_sec * 1000 + tv.tv_usec / 1000);
  }
  hangWatchStart();
  server.run();   // GLib main loop (patched YapServer::run)
  g_hangWatchOff.store(true);   // the teardown below has its own bailout (SIGALRM)
  if (g_termSignal)
    printf("[jihad-bs] signal %d — shutting the engine down cleanly\n", (int)g_termSignal);
  // Leaving on purpose: whatever was loading is not to blame for this exit.
  jihad::CrashGuardCleanExit();
  jihad::LunaServiceStop();
  g_server = nullptr;
  }   // every page destroyed here, before the runtime goes away
  // Explicit, not left to static destruction order: this is what flushes the
  // add-on database and prefs. `host` is function-static, so its dtor would run
  // eventually, but Shutdown() is idempotent (mInited) and doing it here keeps
  // the flush inside the part of the program that can still report a problem.
  //
  // ── BOUNDED, AND SURVIVABLE. This is the shutdown that bricked the device. ──
  // Our SIGTERM handling is right for `stop jihad`, where flushing is the whole
  // point. It is DANGEROUS at system shutdown, and the job cannot tell the two
  // apart: `stop on started start_update` is what every cryptofs-dependent job
  // on this platform uses, the stock browserserver included — so at reboot we
  // are killed by the late generic sweep, at the same moment cryptofs is being
  // torn down. The engine profile LIVES on cryptofs, so XRE_TermEmbedding is
  // writing and mmap-reading files whose backing store is disappearing under it.
  //
  // Measured 2026-08-05, from the device's own log, as the system went down:
  //     minicore_launch: CRASH! ld-2.23.so(1947) received 7
  //     minicore_launch: CRASH! ld-2.23.so(1950) received 7
  // Signal 7 is SIGBUS — the classic result of touching an mmap'd region whose
  // file went away. Two of the three daemons took it, each then writing a
  // minicore dump to /var while /var was being unmounted. The next boot found
  // /var with an unrecovered journal and never came up: no syslog, no
  // LunaSysMgr, novacom silent. Recovery needed bootie plus a doctor image.
  // The stock BrowserServer never had this exposure because it simply dies.
  //
  // So: keep the flush, bound it, and never let it turn into a fatal signal.
  // SIGBUS/SIGSEGV during teardown means the storage went away mid-flush, which
  // at this point is EXPECTED rather than exceptional — the profile's own stores
  // (sqlite, prefs.js via an atomic rename) are crash-safe by design, so the
  // right answer is to stop touching them and leave quietly. _exit avoids
  // atexit handlers and any further I/O.
  {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = teardown_bailout;
    sigaction(SIGBUS,  &sa, nullptr);
    sigaction(SIGSEGV, &sa, nullptr);
    signal(SIGALRM, teardown_bailout);
    // JIHAD_TEARDOWN_SEC (1..600): a longer deadline for a hand-started run only. The PGO profiling
    // engine (T-556) is several times slower and writes its counters after this teardown returns;
    // the 8 s bailout's _exit would throw them away. The jobs never set it.
    unsigned deadline = kTeardownDeadlineSec;
    if (const char* e = getenv("JIHAD_TEARDOWN_SEC")) { long v = atol(e); if (v >= 1 && v <= 600) deadline = (unsigned)v; }
    alarm(deadline);   // a flush that cannot finish must not hold up the OS
  }
  host.Shutdown();
  alarm(0);
  printf("[jihad-bs] exited\n");
  return 0;
}
