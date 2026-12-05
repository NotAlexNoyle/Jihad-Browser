/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Jihad Browser: the Flash player's hardware video decoder, timed (cavekit-flash.md R14, T-584).
 *
 * WHAT IT IS FOR. The device's libflashplayer.so decodes H.264 through OpenMAX IL: it dlopen()s "libmm-omxcore.so",
 * then "libOmxCore.so", and dlsym()s OMX_Init, OMX_Deinit, OMX_GetHandle, OMX_FreeHandle, OMX_SetupTunnel and
 * OMX_GetComponentsOfRole from that handle (docs/PICKUP.md, "The audio gate ... was the VIDEO DECODER"). The component
 * (OMX.qcom.video.decoder.avc, libOmxVdec.so on /dev/msm_vidc_dec) holds each picture a time the player does not allow
 * for, and that time is not constant: 154 to 332 ms from event to event (docs/rounds/t584-2026-11-27, probe58), wider
 * than R14's bar, so no fixed lead of the sound fits.
 *
 * HOW. The TouchPad has no libmm-omxcore.so; this library is shipped under that name in the daemon's library
 * directory, which the plugin child's loader searches first, so the player's first dlopen finds it. It opens the
 * device's /usr/lib/libOmxCore.so and hands every call on. OMX_GetHandle gives the component callbacks of this
 * library's own, which hand each on to the player's, and puts this library's functions in the component's
 * EmptyThisBuffer, FillThisBuffer, SendCommand and SetParameter slots, which hand each on to the component's.
 *
 * THE TRACE (a measurement's switch, off unless asked: JIHAD_FLASH_OMX_TRACE in the environment, else the file
 * /media/internal/.jihad-flash-omx-trace holding 1). One line per buffer event in /tmp/jihad-omx-trace.<pid>.txt:
 *   <wall ms> <monotonic us> <what> ...
 * ETB: a compressed picture handed to the decoder (its timestamp in us, length, flags); EBD: that buffer given back;
 * FBD: a decoded picture handed to the player (timestamp, length, flags, the buffer); FTB: the player gives an output
 * buffer back to the decoder (it has done with that picture); CMD, EVT, PORT: the commands, events and port
 * definitions. Each ETB and FBD line ends with the sound's clock when the ALSA shim is loaded (jihad_alsa_clock: the
 * frames the player wrote, the device's delay, the lead's line, the rate, and that reading's age in us).
 *
 * THE GATE (2026-12-05; JIHAD_FLASH_OMX_GATE in the environment, else the file /media/internal/.jihad-flash-omx-gate
 * holding 1; off unless asked while it is being proven). What the trace showed (docs/rounds/t584-2026-11-27, probe59):
 * the decoder holds a picture about 100 ms, steadily; what wanders is WHEN THE PLAYER HANDS A PICTURE IN: 125 to 320 ms
 * ahead of the sound heard, on levels one frame period apart, a level held for seconds (its frame timer gains or loses
 * a whole frame at a time), and a picture is on the screen a steady 80-130 ms after it leaves the decoder. So each
 * sync event's offset follows the hand-in's level, and no lead of the sound fits them all. The gate takes the wander
 * out: every decoded picture (and every event, to keep the component's order) goes through one queue that one thread
 * of this library hands to the player, a picture at ITS OWN MOMENT OF THE SOUND and not when the decoder happens to
 * finish it. The sound's clock is the ALSA shim's written clock (jihad_alsa_wclock: the wall clock set by the frames
 * the player has written; the device's reported delay is no clock, see there), and the sound is held a longer line
 * while the gate is on (the ALSA shim asks jihad_omx_gate_on) so that every picture leaves the decoder before its
 * moment. A picture is handed on when the written clock, less the line, is JIHAD_FLASH_OMX_GATE_MS past its timestamp
 * (else /media/internal/.jihad-flash-omx-gate-ms, else 30: the sound's own way to the ear less a picture's way from
 * here to the screen, found by measurement); at once when that moment has passed, when the sound is not being written
 * (a pause, the end), or when the wait would be over 600 ms (a timestamp this clock does not know). Never out of order.
 * A command to the component (a flush, a state, a port) and any event hand everything waiting on at once.
 *
 * WHICH STREAM TIME THE CLOCK MEANS. The written clock counts from the sound stream's open; a component's first
 * compressed buffer carries the stream time it starts at. The two go together when the stream was opened for this
 * component (a movie's start). A pause closes the sound stream and a resume opens another while the decoder goes on,
 * and a seek makes a new component while the sound stream goes on (probe61): after either the gate does not know the
 * stream time and stands aside (everything handed on at once) until it is taught those two cases.
 */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/syscall.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>
#include "OMX_Core.h"
#include "OMX_Component.h"

#define EXPORT __attribute__((visibility("default")))
#define MAXH 4

typedef struct {
  OMX_HANDLETYPE h;                 // the component, or none
  OMX_CALLBACKTYPE cb;              // the player's callbacks
  OMX_PTR app;                      // and its own pointer for them
  OMX_ERRORTYPE (*etb)(OMX_HANDLETYPE, OMX_BUFFERHEADERTYPE*);
  OMX_ERRORTYPE (*ftb)(OMX_HANDLETYPE, OMX_BUFFERHEADERTYPE*);
  OMX_ERRORTYPE (*cmd)(OMX_HANDLETYPE, OMX_COMMANDTYPE, OMX_U32, OMX_PTR);
  OMX_ERRORTYPE (*setp)(OMX_HANDLETYPE, OMX_INDEXTYPE, OMX_PTR);
  OMX_ERRORTYPE (*getp)(OMX_HANDLETYPE, OMX_INDEXTYPE, OMX_PTR);
  OMX_ERRORTYPE (*useb)(OMX_HANDLETYPE, OMX_BUFFERHEADERTYPE**, OMX_U32, OMX_PTR, OMX_U32, OMX_U8*);
  OMX_ERRORTYPE (*allocb)(OMX_HANDLETYPE, OMX_BUFFERHEADERTYPE**, OMX_U32, OMX_PTR, OMX_U32);
  OMX_ERRORTYPE (*freeb)(OMX_HANDLETYPE, OMX_U32, OMX_BUFFERHEADERTYPE*);
  // the gate
  long long firstTs;                // the first compressed buffer's timestamp: the stream time this component starts at
  int haveFirst;
  int extra;                        // output buffers asked beyond the component's own count (THE BUFFERS, below)
  OMX_U32 raiseTo;                  // the raised count still to be set into the component, at the port's enable
  long long gen;                    // the sound stream's generation this component goes with; -1 not yet, -2 none: aside
  unsigned long gated, late, far, direct, early; long maxWaitMs, maxLateMs;   // told at FreeHandle
} Ctx;

static Ctx gCtx[MAXH];
static pthread_mutex_t gLock = PTHREAD_MUTEX_INITIALIZER;
static FILE* gTrace;
static int gTraceOn = -1;

static void* core(void) {
  static void* lib;
  if (!lib) lib = dlopen("/usr/lib/libOmxCore.so", RTLD_NOW);
  if (!lib) fprintf(stderr, "[jihad-omx] the device's OMX core did not load: %s\n", dlerror());
  return lib;
}
static void* real(const char* name) { void* l = core(); return l ? dlsym(l, name) : NULL; }

static long long monoUs(void) {
  struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
  return (long long)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
}
static long long wallMs(void) {
  struct timeval tv; gettimeofday(&tv, NULL);
  return (long long)tv.tv_sec * 1000 + tv.tv_usec / 1000;
}

static int traceOn(void) {
  if (gTraceOn >= 0) return gTraceOn;
  int on = 0;
  const char* e = getenv("JIHAD_FLASH_OMX_TRACE");
  if (e && *e) on = atoi(e) != 0;
  else {
    FILE* f = fopen("/media/internal/.jihad-flash-omx-trace", "r");
    if (f) { int v; if (fscanf(f, "%d", &v) == 1) on = v != 0; fclose(f); }
  }
  if (on && !gTrace) {
    char path[64];
    snprintf(path, sizeof path, "/tmp/jihad-omx-trace.%d.txt", (int)getpid());
    gTrace = fopen(path, "a");
    if (gTrace) setvbuf(gTrace, NULL, _IOFBF, 1 << 16);
    else on = 0;
  }
  return gTraceOn = on;
}

// the sound's clock, from the ALSA shim when the player has loaded it (libasound.so in this same directory)
static void soundClock(char* out, size_t n) {
  static int (*clk)(long long*);
  static int looked;
  out[0] = 0;
  if (!clk && !(looked++ & 63)) {   // looked for again now and then: the player loads its sound library when it likes
    void* h = dlopen("libasound.so", RTLD_LAZY | RTLD_NOLOAD);
    if (h) clk = (int (*)(long long*))dlsym(h, "jihad_alsa_clock");
  }
  long long v[6];
  if (clk && clk(v) == 0)
    snprintf(out, n, " snd w=%lld dev=%lld line=%lld rate=%lld age=%lld", v[1], v[2], v[3], v[4], monoUs() - v[0]);
}

static void trace(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
#include <stdarg.h>
static void trace(const char* fmt, ...) {
  if (!gTrace) return;
  char line[320];
  va_list ap; va_start(ap, fmt); vsnprintf(line, sizeof line, fmt, ap); va_end(ap);
  fprintf(gTrace, "%lld %lld %s tid=%ld\n", wallMs(), monoUs(), line, (long)syscall(SYS_gettid));   // stdio locks the stream for the call
}

static Ctx* ctxOf(OMX_HANDLETYPE h) {
  for (int i = 0; i < MAXH; ++i) if (gCtx[i].h == h) return &gCtx[i];
  return NULL;
}

// ---- THE GATE ----
static int knob(const char* env, const char* file, int dflt) {
  int v = dflt;
  const char* e = getenv(env);
  if (e && *e) v = atoi(e);
  else {
    FILE* f = fopen(file, "r");
    if (f) { int x; if (fscanf(f, "%d", &x) == 1) v = x; fclose(f); }
  }
  return v;
}
static int gGateOn = -1, gGatePastMs;
EXPORT int jihad_omx_gate_on(void) {
  if (gGateOn < 0) {
    gGatePastMs = knob("JIHAD_FLASH_OMX_GATE_MS", "/media/internal/.jihad-flash-omx-gate-ms", 30);
    gGateOn = knob("JIHAD_FLASH_OMX_GATE", "/media/internal/.jihad-flash-omx-gate", 0) != 0;
  }
  return gGateOn;
}

// (Tried and dropped, probe62: each compressed buffer marked OMX_BUFFERFLAG_ENDOFFRAME on its way in. The decoder hands
// picture N back only once picture N+2 has been handed in, 16 ms after it and never before, with the flag as without.)
static long long gGenBound = -1;    // the last sound stream a component was put with

// when the picture of this timestamp is to be handed on (CLOCK_MONOTONIC us), 0: at once; *waitMs the wait (below 0: late)
static long long gateDue(Ctx* c, long long ts, long* waitMs) {
  static int (*wclk)(long long*);
  static int looked;
  *waitMs = 0;
  if (!wclk && !(looked++ & 15)) {
    void* h = dlopen("libasound.so", RTLD_LAZY | RTLD_NOLOAD);
    if (h) wclk = (int (*)(long long*))dlsym(h, "jihad_alsa_wclock");
  }
  long long v[6];
  if (!wclk || wclk(v) != 0 || !c->haveFirst) return 0;
  const long long now = monoUs();
  if (now - v[3] > 200000) return 0;                 // the sound is not being written: nothing to wait for
  if (c->gen == -1) {
    if (v[1] == gGenBound) c->gen = -2;              // a new component on a sound stream that went on (a seek): aside
    else { c->gen = v[1]; gGenBound = v[1]; }
  }
  if (c->gen != -2 && c->gen != v[1]) c->gen = -2;    // the sound stream opened anew under this component (a resume): aside
  if (c->gen == -2) return 0;
  const long long due = v[0] + (ts - c->firstTs) * 1000 + v[2] + (long long)gGatePastMs * 1000;
  const long long wait = due - now;
  *waitMs = (long)(wait / 1000);
  if (wait > 600000) { ++c->far; return 0; }
  ++c->gated;
  if (wait <= 0) { ++c->late; if (-*waitMs > c->maxLateMs) c->maxLateMs = -*waitMs; return 0; }
  if (*waitMs > c->maxWaitMs) c->maxWaitMs = *waitMs;
  return due;
}

// the queue: every buffer done on the output port and every event, in the component's order, handed to the player by
// one thread of this library; a picture waits for its moment, everything else goes at once behind what is before it
#define QMAX 48
typedef struct {
  int kind;                         // 0 a buffer done, 1 an event
  Ctx* c; OMX_HANDLETYPE h;
  OMX_BUFFERHEADERTYPE* b;
  OMX_EVENTTYPE e; OMX_U32 d1, d2; OMX_PTR data;
  long long dueUs;                  // CLOCK_MONOTONIC; 0: at once
  int empty;                        // handed on as an empty buffer (a flush or a port's disable took it back unshown)
} Item;
static Item gQ[QMAX];
static int gQHead, gQLen, gQBusy;   // gQBusy: the thread is inside the player's callback
// the input port's buffers done: the same thread hands them on (the player's callbacks stay on one thread at a time, as
// the component's own thread had them), ahead of any picture that waits: they are another port's and wait for nothing
#define Q2MAX 16
static struct { Ctx* c; OMX_HANDLETYPE h; OMX_BUFFERHEADERTYPE* b; } gQ2[Q2MAX];
static int gQ2Head, gQ2Len;
static int gMaxHeld = 2;            // pictures that may wait at once (THE BUFFERS, below)
static pthread_mutex_t gQLock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t gQCond;       // on CLOCK_MONOTONIC
static int gQStarted;

static void* gateThread(void* arg) {
  (void)arg;
  pthread_mutex_lock(&gQLock);
  for (;;) {
    while (!gQLen && !gQ2Len) pthread_cond_wait(&gQCond, &gQLock);
    if (gQ2Len) {
      Ctx* c = gQ2[gQ2Head].c; const OMX_HANDLETYPE h = gQ2[gQ2Head].h; OMX_BUFFERHEADERTYPE* b = gQ2[gQ2Head].b;
      gQ2Head = (gQ2Head + 1) % Q2MAX; --gQ2Len; gQBusy = 1;
      pthread_mutex_unlock(&gQLock);
      if (c->cb.EmptyBufferDone) c->cb.EmptyBufferDone(h, c->app, b);
      pthread_mutex_lock(&gQLock);
      gQBusy = 0;
      pthread_cond_broadcast(&gQCond);
      continue;
    }
    const Item it = gQ[gQHead];
    if (it.dueUs > monoUs()) {
      struct timespec ts; ts.tv_sec = it.dueUs / 1000000; ts.tv_nsec = (it.dueUs % 1000000) * 1000;
      pthread_cond_timedwait(&gQCond, &gQLock, &ts);   // woken sooner by a rush: looked at again
      continue;
    }
    gQHead = (gQHead + 1) % QMAX; --gQLen; gQBusy = 1;
    pthread_mutex_unlock(&gQLock);
    if (it.kind == 0) {
      if (it.b) {   // none: the player freed it while it waited (myFreeb)
        if (it.empty) it.b->nFilledLen = 0;
        if (gTrace && it.b->nFilledLen) trace("DLV ts=%lld buf=%p", (long long)it.b->nTimeStamp, (void*)it.b);
        if (it.c->cb.FillBufferDone) it.c->cb.FillBufferDone(it.h, it.c->app, it.b);
      }
    } else if (it.c->cb.EventHandler) it.c->cb.EventHandler(it.h, it.c->app, it.e, it.d1, it.d2, it.data);
    pthread_mutex_lock(&gQLock);
    gQBusy = 0;
    pthread_cond_broadcast(&gQCond);
  }
  return NULL;
}

static int gateStart(void) {
  pthread_mutex_lock(&gQLock);
  if (!gQStarted) {
    pthread_condattr_t ca; pthread_condattr_init(&ca); pthread_condattr_setclock(&ca, CLOCK_MONOTONIC);
    pthread_cond_init(&gQCond, &ca); pthread_condattr_destroy(&ca);
    pthread_t th;
    if (pthread_create(&th, NULL, gateThread, NULL) == 0) { pthread_detach(th); gQStarted = 1; }
  }
  const int ok = gQStarted;
  pthread_mutex_unlock(&gQLock);
  return ok;
}

// everything waiting goes at once (a command, an event, a full queue, the component's end)
static void gateRushLocked(int empty) {
  for (int i = 0; i < gQLen; ++i) {
    Item* it = &gQ[(gQHead + i) % QMAX];
    if (empty && it->kind == 0 && it->dueUs) it->empty = 1;   // a picture that waited: taken back unshown
    it->dueUs = 0;
  }
  pthread_cond_broadcast(&gQCond);
}
static void gateRush(int empty) {
  if (!gQStarted) return;
  pthread_mutex_lock(&gQLock); gateRushLocked(empty); pthread_mutex_unlock(&gQLock);
}
// and is waited for (the component's end): nothing of this component's is handed to the player after
static void gateDrain(void) {
  if (!gQStarted) return;
  struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); ts.tv_sec += 2;
  pthread_mutex_lock(&gQLock);
  gateRushLocked(1);
  while (gQLen || gQ2Len || gQBusy) if (pthread_cond_timedwait(&gQCond, &gQLock, &ts)) break;
  pthread_mutex_unlock(&gQLock);
}

static void gatePut(const Item* it) {
  pthread_mutex_lock(&gQLock);
  while (gQLen == QMAX) { gateRushLocked(0); pthread_cond_wait(&gQCond, &gQLock); }   // full: the component waits a moment
  if (it->kind == 1 || !it->dueUs) gateRushLocked(0);   // nothing waits in front of an event or of a buffer that goes at once
  gQ[(gQHead + gQLen) % QMAX] = *it; ++gQLen;
  // no more pictures waiting than the port has buffers to spare: the oldest goes now (early: its sound comes after it)
  int held = 0;
  for (int i = 0; i < gQLen; ++i) if (gQ[(gQHead + i) % QMAX].dueUs) ++held;
  for (int i = 0; held > gMaxHeld && i < gQLen; ++i) {
    Item* q = &gQ[(gQHead + i) % QMAX];
    if (q->dueUs) { q->dueUs = 0; --held; ++it->c->early; }
  }
  pthread_cond_broadcast(&gQCond);
  pthread_mutex_unlock(&gQLock);
}

// ---- the component's callbacks, handed on to the player's ----
static OMX_ERRORTYPE onEvent(OMX_HANDLETYPE h, OMX_PTR app, OMX_EVENTTYPE e, OMX_U32 d1, OMX_U32 d2, OMX_PTR data) {
  Ctx* c = (Ctx*)app;
  if (gTrace) { trace("EVT e=%d d1=%lu d2=%lu", (int)e, (unsigned long)d1, (unsigned long)d2); if (e != OMX_EventCmdComplete) fflush(gTrace); }
  if (jihad_omx_gate_on() && gQStarted) {
    Item it; memset(&it, 0, sizeof it); it.kind = 1; it.c = c; it.h = h; it.e = e; it.d1 = d1; it.d2 = d2; it.data = data;
    gatePut(&it);
    return OMX_ErrorNone;
  }
  return c->cb.EventHandler ? c->cb.EventHandler(h, c->app, e, d1, d2, data) : OMX_ErrorNone;
}
static OMX_ERRORTYPE onEmptyDone(OMX_HANDLETYPE h, OMX_PTR app, OMX_BUFFERHEADERTYPE* b) {
  Ctx* c = (Ctx*)app;
  if (gTrace) trace("EBD buf=%p", (void*)b);
  if (jihad_omx_gate_on() && gQStarted) {
    pthread_mutex_lock(&gQLock);
    while (gQ2Len == Q2MAX) pthread_cond_wait(&gQCond, &gQLock);
    const int at = (gQ2Head + gQ2Len) % Q2MAX;
    gQ2[at].c = c; gQ2[at].h = h; gQ2[at].b = b; ++gQ2Len;
    pthread_cond_broadcast(&gQCond);
    pthread_mutex_unlock(&gQLock);
    return OMX_ErrorNone;
  }
  return c->cb.EmptyBufferDone ? c->cb.EmptyBufferDone(h, c->app, b) : OMX_ErrorNone;
}
static OMX_ERRORTYPE onFillDone(OMX_HANDLETYPE h, OMX_PTR app, OMX_BUFFERHEADERTYPE* b) {
  Ctx* c = (Ctx*)app;
  const int gate = jihad_omx_gate_on() && gQStarted;
  long waitMs = 0; long long due = 0;
  if (gate && b && b->nFilledLen && !(b->nFlags & OMX_BUFFERFLAG_EOS)) due = gateDue(c, (long long)b->nTimeStamp, &waitMs);
  if (gTrace && b) {
    char snd[160]; soundClock(snd, sizeof snd);
    trace("FBD ts=%lld len=%lu flags=%lx buf=%p wait=%ld%s", (long long)b->nTimeStamp, (unsigned long)b->nFilledLen,
          (unsigned long)b->nFlags, (void*)b, waitMs, snd);
  }
  if (gate) {
    Item it; memset(&it, 0, sizeof it); it.kind = 0; it.c = c; it.h = h; it.b = b; it.dueUs = due;
    gatePut(&it);
    return OMX_ErrorNone;
  }
  ++c->direct;
  return c->cb.FillBufferDone ? c->cb.FillBufferDone(h, c->app, b) : OMX_ErrorNone;
}
static OMX_CALLBACKTYPE gCallbacks = { onEvent, onEmptyDone, onFillDone };

// ---- the player's calls on the component, handed on to the component's ----
static OMX_ERRORTYPE myEtb(OMX_HANDLETYPE h, OMX_BUFFERHEADERTYPE* b) {
  Ctx* c = ctxOf(h);
  if (!c || !c->etb) return OMX_ErrorInvalidComponent;
  if (b && !c->haveFirst && b->nFilledLen) { c->firstTs = (long long)b->nTimeStamp; c->haveFirst = 1; }
  if (gTrace && b) {
    char snd[160]; soundClock(snd, sizeof snd);
    trace("ETB ts=%lld len=%lu flags=%lx buf=%p%s", (long long)b->nTimeStamp, (unsigned long)b->nFilledLen,
          (unsigned long)b->nFlags, (void*)b, snd);
  }
  return c->etb(h, b);
}
static OMX_ERRORTYPE myFtb(OMX_HANDLETYPE h, OMX_BUFFERHEADERTYPE* b) {
  Ctx* c = ctxOf(h);
  if (!c || !c->ftb) return OMX_ErrorInvalidComponent;
  if (gTrace) trace("FTB buf=%p", (void*)b);
  return c->ftb(h, b);
}
static OMX_ERRORTYPE myCmd(OMX_HANDLETYPE h, OMX_COMMANDTYPE cmd, OMX_U32 p, OMX_PTR data) {
  Ctx* c = ctxOf(h);
  if (!c || !c->cmd) return OMX_ErrorInvalidComponent;
  if (gTrace) { trace("CMD c=%d p=%lu", (int)cmd, (unsigned long)p); fflush(gTrace); }
  // what waits is the player's before the component answers this; a flush, a port's disable and the way down to idle or
  // loaded take the pictures back unshown, as the component's own come back then (probe59: nFilledLen 0)
  gateRush(cmd == OMX_CommandFlush || cmd == OMX_CommandPortDisable ||
           (cmd == OMX_CommandStateSet && (p == OMX_StateIdle || p == OMX_StateLoaded)));
  if (cmd == OMX_CommandPortEnable && (p == 1 || p == OMX_ALL) && c->raiseTo && c->getp && c->setp) {
    // the output port is down: the raised count the player was told (THE BUFFERS) goes into the component now
    OMX_PARAM_PORTDEFINITIONTYPE d; memset(&d, 0, sizeof d);
    d.nSize = sizeof d; d.nVersion.s.nVersionMajor = 1; d.nVersion.s.nVersionMinor = 1; d.nVersion.s.nRevision = 2; d.nPortIndex = 1;
    OMX_ERRORTYPE r2 = c->getp(h, OMX_IndexParamPortDefinition, &d);
    const OMX_U32 own = d.nBufferCountActual;
    if (r2 == OMX_ErrorNone) { d.nBufferCountActual = c->raiseTo; r2 = c->setp(h, OMX_IndexParamPortDefinition, &d); }
    if (r2 != OMX_ErrorNone)
      fprintf(stderr, "[jihad-omx] the output port's count could not be raised from %lu to %lu at its enable (%x): the player was told the raised count\n",
              (unsigned long)own, (unsigned long)c->raiseTo, (unsigned)r2);
    if (gTrace) { trace("PORT raise at the enable own=%lu to=%lu result=%x", (unsigned long)own, (unsigned long)c->raiseTo, (unsigned)r2); fflush(gTrace); }
    c->raiseTo = 0;
  }
  return c->cmd(h, cmd, p, data);
}
static OMX_ERRORTYPE mySetp(OMX_HANDLETYPE h, OMX_INDEXTYPE idx, OMX_PTR data) {
  Ctx* c = ctxOf(h);
  if (!c || !c->setp) return OMX_ErrorInvalidComponent;
  const OMX_ERRORTYPE r = c->setp(h, idx, data);
  if (gTrace && idx == OMX_IndexParamPortDefinition && data) {
    const OMX_PARAM_PORTDEFINITIONTYPE* d = (const OMX_PARAM_PORTDEFINITIONTYPE*)data;
    trace("PORT set port=%lu actual=%lu min=%lu size=%lu %lux%lu result=%x", (unsigned long)d->nPortIndex,
          (unsigned long)d->nBufferCountActual, (unsigned long)d->nBufferCountMin, (unsigned long)d->nBufferSize,
          (unsigned long)d->format.video.nFrameWidth, (unsigned long)d->format.video.nFrameHeight, (unsigned)r);
  }
  return r;
}

static OMX_ERRORTYPE myGetp(OMX_HANDLETYPE h, OMX_INDEXTYPE idx, OMX_PTR data) {
  Ctx* c = ctxOf(h);
  if (!c || !c->getp) return OMX_ErrorInvalidComponent;
  OMX_ERRORTYPE r = c->getp(h, idx, data);
  // THE BUFFERS. A picture that waits at the gate keeps its output buffer, and the port has few: after the stream's
  // sizes are known the component asks 9 (its least 5; the player keeps 3 for itself), and the player allocates the
  // count it reads here. With the gate on the output port's count is raised by JIHAD_FLASH_OMX_GATE_EXTRA (else the
  // file /media/internal/.jihad-flash-omx-gate-extra, else 6; no more than 12 MB of them, 24 buffers in all): set into
  // the component first, and the player reads the raised count. After the stream's sizes are known the component
  // refuses the set (the port is still enabled: OMX_ErrorIncorrectStateOperation, probe63) though the player reads the
  // count just then, before it disables the port: the player is told the raised count all the same and the component is
  // set at the port's enable, when the port is down (myCmd). Refused otherwise: the count stays, two pictures may wait.
  if (r == OMX_ErrorNone && idx == OMX_IndexParamPortDefinition && data && jihad_omx_gate_on()) {
    OMX_PARAM_PORTDEFINITIONTYPE* d = (OMX_PARAM_PORTDEFINITIONTYPE*)data;
    if (d->nPortIndex == 1 && d->eDir == OMX_DirOutput && d->nBufferSize) {
      static int want = -1;
      if (want < 0) want = knob("JIHAD_FLASH_OMX_GATE_EXTRA", "/media/internal/.jihad-flash-omx-gate-extra", 6);
      const OMX_U32 own = d->nBufferCountActual;
      int extra = want;
      while (extra > 0 && ((unsigned long long)extra * d->nBufferSize > 12u * 1024 * 1024 || own + (OMX_U32)extra > 24)) --extra;
      if (extra > 0) {
        d->nBufferCountActual = own + (OMX_U32)extra;
        const OMX_ERRORTYPE r2 = c->setp(h, idx, d);
        if (r2 == OMX_ErrorIncorrectStateOperation) c->raiseTo = own + (OMX_U32)extra;
        else if (r2 != OMX_ErrorNone) { extra = 0; r = c->getp(h, idx, data); }
        if (gTrace) trace("PORT raise port=1 own=%lu extra=%d result=%x", (unsigned long)own, extra, (unsigned)r2);
      }
      c->extra = extra;
      pthread_mutex_lock(&gQLock); gMaxHeld = extra > 0 ? extra + 1 : 2; pthread_mutex_unlock(&gQLock);
    }
  }
  if (gTrace && idx == OMX_IndexParamPortDefinition && data) {
    const OMX_PARAM_PORTDEFINITIONTYPE* d = (const OMX_PARAM_PORTDEFINITIONTYPE*)data;
    trace("PORT get port=%lu actual=%lu min=%lu size=%lu %lux%lu result=%x", (unsigned long)d->nPortIndex,
          (unsigned long)d->nBufferCountActual, (unsigned long)d->nBufferCountMin, (unsigned long)d->nBufferSize,
          (unsigned long)d->format.video.nFrameWidth, (unsigned long)d->format.video.nFrameHeight, (unsigned)r);
  } else if (gTrace) trace("GETP idx=%lx result=%x", (unsigned long)idx, (unsigned)r);
  return r;
}
static OMX_ERRORTYPE myUseb(OMX_HANDLETYPE h, OMX_BUFFERHEADERTYPE** hdr, OMX_U32 port, OMX_PTR app, OMX_U32 size, OMX_U8* buf) {
  Ctx* c = ctxOf(h);
  if (!c || !c->useb) return OMX_ErrorInvalidComponent;
  const OMX_ERRORTYPE r = c->useb(h, hdr, port, app, size, buf);
  if (gTrace) trace("USEB port=%lu size=%lu buf=%p result=%x", (unsigned long)port, (unsigned long)size, hdr ? (void*)*hdr : NULL, (unsigned)r);
  return r;
}
static OMX_ERRORTYPE myAllocb(OMX_HANDLETYPE h, OMX_BUFFERHEADERTYPE** hdr, OMX_U32 port, OMX_PTR app, OMX_U32 size) {
  Ctx* c = ctxOf(h);
  if (!c || !c->allocb) return OMX_ErrorInvalidComponent;
  const OMX_ERRORTYPE r = c->allocb(h, hdr, port, app, size);
  if (gTrace) trace("ALLOCB port=%lu size=%lu buf=%p result=%x", (unsigned long)port, (unsigned long)size, hdr ? (void*)*hdr : NULL, (unsigned)r);
  return r;
}
static OMX_ERRORTYPE myFreeb(OMX_HANDLETYPE h, OMX_U32 port, OMX_BUFFERHEADERTYPE* b) {
  Ctx* c = ctxOf(h);
  if (!c || !c->freeb) return OMX_ErrorInvalidComponent;
  if (gTrace) trace("FREEB port=%lu buf=%p", (unsigned long)port, (void*)b);
  if (gQStarted) {   // a header that still waits here is not handed on after it is freed
    pthread_mutex_lock(&gQLock);
    for (int i = 0; i < gQLen; ++i) { Item* it = &gQ[(gQHead + i) % QMAX]; if (it->kind == 0 && it->b == b) { it->b = NULL; it->dueUs = 0; } }
    pthread_mutex_unlock(&gQLock);
  }
  return c->freeb(h, port, b);
}

// ---- the core's entry points the player resolves ----
EXPORT OMX_ERRORTYPE OMX_Init(void) {
  OMX_ERRORTYPE (*f)(void) = (OMX_ERRORTYPE (*)(void))real("OMX_Init");
  return f ? f() : OMX_ErrorUndefined;
}
EXPORT OMX_ERRORTYPE OMX_Deinit(void) {
  OMX_ERRORTYPE (*f)(void) = (OMX_ERRORTYPE (*)(void))real("OMX_Deinit");
  if (gTrace) fflush(gTrace);
  return f ? f() : OMX_ErrorUndefined;
}
EXPORT OMX_ERRORTYPE OMX_SetupTunnel(OMX_HANDLETYPE o, OMX_U32 po, OMX_HANDLETYPE i, OMX_U32 pi) {
  OMX_ERRORTYPE (*f)(OMX_HANDLETYPE, OMX_U32, OMX_HANDLETYPE, OMX_U32) =
      (OMX_ERRORTYPE (*)(OMX_HANDLETYPE, OMX_U32, OMX_HANDLETYPE, OMX_U32))real("OMX_SetupTunnel");
  return f ? f(o, po, i, pi) : OMX_ErrorNotImplemented;
}
EXPORT OMX_ERRORTYPE OMX_GetComponentsOfRole(OMX_STRING role, OMX_U32* n, OMX_U8** names) {
  OMX_ERRORTYPE (*f)(OMX_STRING, OMX_U32*, OMX_U8**) = (OMX_ERRORTYPE (*)(OMX_STRING, OMX_U32*, OMX_U8**))real("OMX_GetComponentsOfRole");
  return f ? f(role, n, names) : OMX_ErrorUndefined;
}
EXPORT OMX_ERRORTYPE OMX_ComponentNameEnum(OMX_STRING name, OMX_U32 len, OMX_U32 idx) {
  OMX_ERRORTYPE (*f)(OMX_STRING, OMX_U32, OMX_U32) = (OMX_ERRORTYPE (*)(OMX_STRING, OMX_U32, OMX_U32))real("OMX_ComponentNameEnum");
  return f ? f(name, len, idx) : OMX_ErrorNoMore;
}
EXPORT OMX_ERRORTYPE OMX_GetRolesOfComponent(OMX_STRING name, OMX_U32* n, OMX_U8** roles) {
  OMX_ERRORTYPE (*f)(OMX_STRING, OMX_U32*, OMX_U8**) = (OMX_ERRORTYPE (*)(OMX_STRING, OMX_U32*, OMX_U8**))real("OMX_GetRolesOfComponent");
  return f ? f(name, n, roles) : OMX_ErrorUndefined;
}

EXPORT OMX_ERRORTYPE OMX_GetHandle(OMX_HANDLETYPE* out, OMX_STRING name, OMX_PTR app, OMX_CALLBACKTYPE* cb) {
  OMX_ERRORTYPE (*f)(OMX_HANDLETYPE*, OMX_STRING, OMX_PTR, OMX_CALLBACKTYPE*) =
      (OMX_ERRORTYPE (*)(OMX_HANDLETYPE*, OMX_STRING, OMX_PTR, OMX_CALLBACKTYPE*))real("OMX_GetHandle");
  if (!f) return OMX_ErrorUndefined;
  Ctx* c = NULL;
  pthread_mutex_lock(&gLock);
  for (int i = 0; i < MAXH && !c; ++i) if (!gCtx[i].h) { c = &gCtx[i]; c->h = (OMX_HANDLETYPE)c; }   // taken; the handle below
  pthread_mutex_unlock(&gLock);
  if (!c || !cb || !out) return f(out, name, app, cb);   // no room, or nothing to stand between: the plain call
  c->cb = *cb; c->app = app; c->gen = -1;
  if (jihad_omx_gate_on()) gateStart();
  const OMX_ERRORTYPE r = f(out, name, c, &gCallbacks);
  if (r != OMX_ErrorNone || !*out) { pthread_mutex_lock(&gLock); memset(c, 0, sizeof *c); pthread_mutex_unlock(&gLock); return r; }
  OMX_COMPONENTTYPE* comp = (OMX_COMPONENTTYPE*)*out;
  pthread_mutex_lock(&gLock);
  c->etb = comp->EmptyThisBuffer; c->ftb = comp->FillThisBuffer; c->cmd = comp->SendCommand; c->setp = comp->SetParameter;
  c->getp = comp->GetParameter; c->useb = comp->UseBuffer; c->allocb = comp->AllocateBuffer; c->freeb = comp->FreeBuffer;
  c->h = *out;
  comp->EmptyThisBuffer = myEtb; comp->FillThisBuffer = myFtb; comp->SendCommand = myCmd; comp->SetParameter = mySetp;
  comp->GetParameter = myGetp; comp->UseBuffer = myUseb; comp->AllocateBuffer = myAllocb; comp->FreeBuffer = myFreeb;
  pthread_mutex_unlock(&gLock);
  fprintf(stderr, "[jihad-omx] the player took %s (the trace %s, the gate %s%s)\n", name ? name : "(null)", traceOn() ? "on" : "off",
          jihad_omx_gate_on() ? "on" : "off", jihad_omx_gate_on() && !gQStarted ? " but its thread did not start: aside" : "");
  if (gTrace) { trace("GET %s", name ? name : "(null)"); fflush(gTrace); }
  return r;
}

EXPORT OMX_ERRORTYPE OMX_FreeHandle(OMX_HANDLETYPE h) {
  OMX_ERRORTYPE (*f)(OMX_HANDLETYPE) = (OMX_ERRORTYPE (*)(OMX_HANDLETYPE))real("OMX_FreeHandle");
  Ctx* c = ctxOf(h);
  gateDrain();
  if (c && jihad_omx_gate_on())
    fprintf(stderr, "[jihad-omx] the gate: %lu pictures at their moment (longest wait %ld ms), %lu of them past it (by up to %ld ms), %lu sent early for want of buffers (%d extra), %lu too far ahead, %s\n",
            c->gated, c->maxWaitMs, c->late, c->maxLateMs, c->early, c->extra, c->far,
            c->gen == -2 ? "stood aside (the sound stream was not this component's)" : c->gen == -1 ? "never met a sound stream" : "with its sound stream to the end");
  if (c) {   // the component's own functions back in their slots: its teardown may call through them
    OMX_COMPONENTTYPE* comp = (OMX_COMPONENTTYPE*)h;
    comp->EmptyThisBuffer = c->etb; comp->FillThisBuffer = c->ftb; comp->SendCommand = c->cmd; comp->SetParameter = c->setp;
    comp->GetParameter = c->getp; comp->UseBuffer = c->useb; comp->AllocateBuffer = c->allocb; comp->FreeBuffer = c->freeb;
  }
  const OMX_ERRORTYPE r = f ? f(h) : OMX_ErrorUndefined;
  gateDrain();   // what its teardown still handed over
  if (c) { pthread_mutex_lock(&gLock); memset(c, 0, sizeof *c); pthread_mutex_unlock(&gLock); }
  if (gTrace) { trace("FREE result=%x", (unsigned)r); fflush(gTrace); }
  return r;
}
