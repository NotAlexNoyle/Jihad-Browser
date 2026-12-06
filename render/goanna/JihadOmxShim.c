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
 * THE GATE (2026-12-05; on; JIHAD_FLASH_OMX_GATE in the environment, else the file /media/internal/.jihad-flash-omx-gate,
 * holding 0 turns it off). What the trace showed (docs/rounds/t584-2026-11-27, probe59): the decoder is a pipeline of two
 * pictures with no time of its own (picture N comes back 16 ms after picture N+2 is handed in); what wanders is WHEN
 * THE PLAYER HANDS A PICTURE IN: 125 to 320 ms ahead of the sound heard, on levels one frame period apart, a level held
 * for seconds (its frame timer gains or loses a whole frame at a time), and a picture is on the screen 80-130 ms after
 * it leaves the decoder. So each sync event's offset followed the hand-in's level, 150 to 200 ms apart in one clip,
 * and no lead of the sound fitted them all. The gate takes the wander out: every decoded picture (and every event and
 * every input buffer done, to keep the component's order and one thread in the player's callbacks) goes through a
 * queue that one thread of this library hands to the player, a picture at ITS OWN MOMENT OF THE SOUND and not when the
 * decoder happens to finish it. The sound's clock is the ALSA shim's written clock (jihad_alsa_wclock: the wall clock
 * set by the frames the player has written; the device's reported delay is no clock, see there), and the sound is held
 * a longer line while the gate is on (the ALSA shim asks jihad_omx_gate_on) so that every picture leaves the decoder
 * before its moment. A picture is handed on when the written clock, less the line, is JIHAD_FLASH_OMX_GATE_MS past its
 * stream time (else /media/internal/.jihad-flash-omx-gate-ms, else 55: the sound's own way to the ear less a picture's
 * way from here to the screen, found by measurement: the events of a usual run sit around 40 ms after their pictures,
 * R14's bar being 45 before to 125 after); at once when that moment has passed, when the sound is not being written
 * (a pause, the end), or when the wait would be over 600 ms. Never out of order. A command to the component (a flush,
 * a state, a port) and any event hand everything waiting on at once, a flush's and a port's as empty buffers.
 * With it (probe72, twelve runs in the three shells): the events of a run within some 70 ms of each other, ten runs
 * with every event in the bar, where two to five of six had failed.
 *
 * WHICH STREAM TIME THE CLOCK MEANS is THE STREAM TIME's matter, below: a stream's start (the player's silence before
 * its sound), a resume (the sound stream opened anew, the decoder going on) and a seek (a new component under a sound
 * stream that goes on), each with what the shims can see of it and what the player's own hand-ins tell.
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

#define QMAX 48
#define Q2MAX 16
typedef struct {
  int kind;                         // 0 a buffer done on the output port, 1 an event
  OMX_BUFFERHEADERTYPE* b;
  OMX_EVENTTYPE e; OMX_U32 d1, d2; OMX_PTR data;
  long long dueUs;                  // CLOCK_MONOTONIC; 0: at once
  int empty;                        // handed on as an empty buffer (a flush or a port's disable took it back unshown)
} Item;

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
  int queued;                       // its callbacks go through the queue (a video decoder taken with the gate on): for its whole life
  Item q[QMAX]; int qHead, qLen;    // the output port's buffers done and the events, in the component's order
  OMX_BUFFERHEADERTYPE* q2[Q2MAX]; int q2Head, q2Len;   // the input port's buffers done: they wait for nothing
  int busy; OMX_BUFFERHEADERTYPE* flying;   // the gate's thread is inside one of its callbacks; with this buffer
  int maxHeld;                      // pictures that may wait at once (THE BUFFERS)
  int extra;                        // output buffers asked beyond the component's own count
  int cramped;                      // too few buffers to gate with (the raise refused, or cut by its limits): held as without the gate
  OMX_U32 raiseTo;                  // the raised count still to be set into the component, at the port's enable
  OMX_U32 toldCount;                // the output port's count as last told to the player (its own and the extra)
  // the stream time
  int etbN; long long startTs, lastTs; int tsDiv;   // hand-ins so far, the second one's timestamp, the last; 1000 when they are in us
  long long gen;                    // the sound stream's generation this component goes with; -1 not yet
  int state;                        // 0 no sound stream met; 1 gating; 2 the stream time being read from the hand-ins
  int soft;                         // the stream time came from the hand-ins alone: moved freely
  long long thetaUs;                // the stream time less the written clock (0: a stream's usual start)
  long long hxFromUs; int hx[144], hxN, hxReads, hxLast, hxRun;   // THE HAND-INS' FLOOR: its window, the last reading, readings in a row on one side
  // THE HAND-INS' PHASE: the frame's period by regression (sums over the hand-ins' frame numbers), the window of
  // phases (us in the cycle), the last window's edge, windows read, whether it has decided this start
  double phSkk, phSkt, phFrame; int phSeen; int ph[36], phN, phLast, phFirst, phRun, phReads, phDone, phSaid, phBig; long long phFromUs;
  int rows;                         // the pictures' height by the output port (0 not known): the phase is read to 480 rows
  int lateRun, farRun, resumes, seeks, moved, lost;   // pictures past or far before their moment in a row; what it followed
  unsigned long gated, late, far, early, plain; long maxWaitMs, maxLateMs;   // told at FreeHandle
} Ctx;

static Ctx gCtx[MAXH];
static pthread_mutex_t gLock = PTHREAD_MUTEX_INITIALIZER;
static FILE* gTrace;
static int gTraceOn = -1;

static void* core(void) {
  static void* lib;
  static int said;
  if (!lib) lib = dlopen("/usr/lib/libOmxCore.so", RTLD_NOW);
  if (!lib) lib = dlopen("libOmxCore.so", RTLD_NOW);   // the name the player itself would have tried next
  if (!lib && !said++) fprintf(stderr, "[jihad-omx] the device's OMX core did not load: %s\n", dlerror());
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
static int knob(const char* env, const char* file, int dflt, int lo, int hi) {
  int v = dflt;
  const char* e = getenv(env);
  if (e && *e) v = atoi(e);
  else {
    FILE* f = fopen(file, "r");
    if (f) { int x; if (fscanf(f, "%d", &x) == 1) v = x; fclose(f); }
  }
  return v < lo ? lo : v > hi ? hi : v;
}
static int gGateOn = -1, gGatePastMs, gGateFloorMs, gPlainLeadMs, gGateExtra, gGateStartMs, gGatePhaseMs, gGatePhaseFromMs;
static int gateKnob(void) {
  if (gGateOn < 0) {
    gGatePastMs = knob("JIHAD_FLASH_OMX_GATE_MS", "/media/internal/.jihad-flash-omx-gate-ms", 55, -200, 500);
    gGateFloorMs = knob("JIHAD_FLASH_OMX_GATE_FLOOR_MS", "/media/internal/.jihad-flash-omx-gate-floor-ms", -194, -1000, 1000);
    gPlainLeadMs = knob("JIHAD_FLASH_VIDEO_LEAD_MS", "/media/internal/.jihad-flash-video-lead-ms", 220, 0, 1000);
    gGateExtra = knob("JIHAD_FLASH_OMX_GATE_EXTRA", "/media/internal/.jihad-flash-omx-gate-extra", 15, 0, 15);
    gGateStartMs = knob("JIHAD_FLASH_OMX_GATE_START_MS", "/media/internal/.jihad-flash-omx-gate-start-ms", 25, -1, 250);
    gGatePhaseMs = knob("JIHAD_FLASH_OMX_GATE_PHASE_MS", "/media/internal/.jihad-flash-omx-gate-phase-ms", 15, -1, 100);
    gGatePhaseFromMs = knob("JIHAD_FLASH_OMX_GATE_PHASE_FROM_MS", "/media/internal/.jihad-flash-omx-gate-phase-from-ms", 7000, 0, 60000);
    gGateOn = knob("JIHAD_FLASH_OMX_GATE", "/media/internal/.jihad-flash-omx-gate", 1, 0, 1);
  }
  return gGateOn;
}
// what the ALSA shim asks before it makes a stream's line: the gate on, and no component the player holds too short of
// buffers to gate with (then the plain line: the browser as it was without the gate)
EXPORT int jihad_omx_gate_on(void) {
  if (!gateKnob()) return 0;
  for (int i = 0; i < MAXH; ++i) if (gCtx[i].h && gCtx[i].queued && gCtx[i].cramped) return 0;
  return 1;
}

// (Tried and dropped, probe62: each compressed buffer marked OMX_BUFFERFLAG_ENDOFFRAME on its way in. The decoder hands
// picture N back only once picture N+2 has been handed in, 16 ms after it and never before, with the flag as without.)
static long long gGenBound = -1;    // the last sound stream a component was put with

// THE STREAM TIME. The written clock counts the frames the player has written since its sound stream's open; a
// picture's timestamp is stream time. The two differ by theta, and what the shims can see fixes it only in part:
//  - a stream's start: the player's mixer writes silence in chunks of 1024 frames until its stream's sound is decoded,
//    three chunks in most runs (theta 0 is that start) and one, three or four more in about one run of eight
//    (probe65: the beeps' onsets in the frames written), whatever the stream's first write or its open is made to
//    wait (probe66, probe69, probe72);
//  - a resume (the sound stream opened anew under the same component): the mixer goes on from the 1024-frame chunk it
//    had written up to (probe68, six runs of six), so theta grows by those frames;
//  - a seek (a new component under a sound stream that went on): the player writes silence until the new place's sound
//    comes, 20 to 770 ms after the flush: nothing says when.
// THE HAND-INS' FLOOR tells what is left, slowly. The player's own clock knows its sound, and it hands its pictures
// in late by its own measure, down to a floor: over a whole clip the quarter of the hand-ins that come latest come
// when the stream's sound written is 194 ms past their timestamps, within 8 ms in each of 24 runs of probe69 to
// probe72 once the start's silence, known there from the beeps, was taken off (the median wanders by 40 ms and the
// waits at the gate by 100: probe71). Over a few seconds it is a rough reading: the level walks up for seconds at a
// time, so of windows of six seconds a tenth read 30 ms and more high, and seldom low (2 % by 14 ms and more; a run's
// first seconds can read anything). So every hand-in's timestamp less the written clock is kept from 2.5 s after a
// stream's start, a resume or a seek, and the 25th percentile of each window less the floor is a reading:
//  - a start, a resume (the stream time known but for the silence): windows of 144 hand-ins (six seconds). Two
//    readings in a row 35 ms and more low move the stream time down by the whole chunks nearest the higher of the
//    two; nothing moves it up. A run with three or four chunks more is put right after some 15 s (one chunk more is
//    left: 23 ms); until then its sound comes 70 or 93 ms later than a usual run's.
//  - a seek, a start whose timestamps do not begin near 0, a clock lost (a second of pictures all past their moment,
//    or all more than 600 ms before it: a stall in which the player wrote silence, a stream time that never was
//    right): the pictures are held as without the gate (below) and windows of 36 are read until two in a row agree
//    within 25 ms: the higher is the stream time. From then on windows of 144: two in a row 20 ms and more low move
//    it down to the higher of them, three in a row 35 ms and more high move it up to the lower of the last two.
// WITHOUT A STREAM TIME (no reading yet, or a component with too few buffers to gate): the sound's line is still the
// gate's long one, so a picture handed on at once would lead its sound by the line's extra length (the review: 220 ms
// for 5.5 s and more after every seek). Each picture is held by that extra length, the line less the plain 220 ms
// (JIHAD_FLASH_VIDEO_LEAD_MS as the ALSA shim reads it): the sync of the browser without the gate.
// JIHAD_FLASH_OMX_GATE_FLOOR_MS, else /media/internal/.jihad-flash-omx-gate-floor-ms, else -194.
static pthread_mutex_t gAnchorLock = PTHREAD_MUTEX_INITIALIZER;
static int (*gWclk)(long long*);
static int wclock(long long* v) {
  static int looked;
  if (!gWclk && !(looked++ & 15)) {
    void* h = dlopen("libasound.so", RTLD_LAZY | RTLD_NOLOAD);
    if (h) gWclk = (int (*)(long long*))dlsym(h, "jihad_alsa_wclock");
  }
  return gWclk ? gWclk(v) : -1;
}

// the hand-ins are read anew from 2.5 s on (a start, a resume, a seek, a clock lost)
static void floorAnew(Ctx* c) { c->hxFromUs = monoUs() + 2500000; c->hxN = 0; c->hxReads = 0; c->hxLast = 0; c->hxRun = 0; }
// no stream time: read from the hand-ins. Under the lock.
static void floorOnly(Ctx* c) { c->state = 2; c->soft = 1; floorAnew(c); }

// this component and the sound stream as it is now: bound at their first meeting, followed across a resume. Under the lock.
static void gateFollow(Ctx* c, const long long* v) {
  if (c->gen == -1) {
    c->gen = v[1];
    if (v[1] == gGenBound) { floorOnly(c); ++c->seeks; }           // a seek: the sound stream went on under a new component
    else {
      gGenBound = v[1];
      // a start: frame 0 is the stream's beginning when the component's timestamps began there (the first buffer is
      // the stream's parameters at 0 whatever follows: the second tells). A component taken while the sound was
      // closed (a seek made in a pause) or a stream that begins elsewhere is read from the hand-ins.
      // Where the stream's sound begins is not 0 in every file: one with reordered pictures has its first picture at
      // 83 ms and its sound from 60 (the pictures' decode times cannot go below 0, so the whole stream is moved), and
      // the player writes that sound from the stream's first frame: taken as 0, every picture came 60 ms late
      // (probe76). The first picture's timestamp tells it: 25 ms after the sound's first in the plain clip and 23 in
      // the reordered one (the sound's priming), so up to a quarter second the stream time at a start is the first
      // picture's timestamp less 25 ms (JIHAD_FLASH_OMX_GATE_START_MS, else
      // /media/internal/.jihad-flash-omx-gate-start-ms; -1: taken as 0 as before).
      // Up to 130 ms, not the quarter second written above (the review of 2026-12-06, F-4): what the rule reads is a
      // reordered stream's delay of two or three pictures (83 ms at 24 a second, 100 at 30, 133 at 15), and a file
      // whose pictures truly begin later than its sound from 0 would be shown that much early by it.
      if (c->etbN >= 2 && c->startTs < 1000) {
        c->state = 1; c->soft = 0;
        c->thetaUs = gGateStartMs >= 0 && c->startTs > gGateStartMs && c->startTs <= 130 ? (c->startTs - gGateStartMs) * 1000 : 0;
        if (gTrace) trace("START ts=%lld theta=%lld", c->startTs, c->thetaUs / 1000);
        c->phFromUs = monoUs() + (long long)gGatePhaseFromMs * 1000; c->phN = 0; c->phReads = 0; c->phDone = 0; c->phSaid = 0; c->phBig = 0; c->phLast = -1; c->phRun = 0;
        floorAnew(c);
      } else floorOnly(c);
    }
  } else if (c->gen != v[1]) {
    // the sound stream opened anew under this component: a resume, when the stream before this one was the one this
    // component went with and left its count (a click's stream opened and closed in the pause is another's count)
    const int resume = c->state == 1 && v[6] > 0 && v[5] > 0 && v[7] == c->gen && v[1] == c->gen + 1;
    c->gen = v[1]; gGenBound = v[1];
    c->phDone = 1;                                     // the phase reads a start only: its window does not span a pause (what it has SAID stands: phSaid; if it had said nothing the floor goes on, the review's F-2)
    if (resume) { c->thetaUs += (v[6] / 1024) * 1024 * 1000000LL / v[5]; ++c->resumes; floorAnew(c); }
    else floorOnly(c);
  }
}

// THE HAND-INS' PHASE (probe78's traces, phase.py). The player hands a compressed picture in as its own stream clock
// crosses a frame's boundary, then up to some 25 ms late: so a hand-in's timestamp less the written clock, taken in
// the frame's cycle, sits in one arc with a sharp upper edge whatever whole number of frames the hand-in's level
// wanders by (the floor's trouble). With the stream time right the edge stands 15 ms into the cycle (24 and 30
// pictures a second, 240 to 720 rows, plain and reordered streams: 10 to 20 over two seconds of hand-ins); a start's
// extra silence of n chunks moves it by n chunks in the cycle, and it was read where the silence was known from the
// beeps: 28 ms with three chunks more (13.7 on: 3 * 23.22 less two frames), 6 ms with four (9.5 back). So at a start
// three windows of 36 hand-ins in a row whose edges agree within 4 ms say which of 0, 3 or 4 chunks more this start
// had, when the reading is within 3.5 ms of one of them: the stream time is moved down by those chunks at once and
// the floor's slow reading is not asked for this start. Where the cycle cannot tell them apart (30 pictures a
// second: three chunks are two frames and 3 ms) it decides nothing and the floor goes on. The frame's period is the regression of the timestamps on their frame numbers from the first
// picture. Read from JIHAD_FLASH_OMX_GATE_PHASE_FROM_MS after the start (7000: until then the player's own clock
// swings with the delay it is told), the edge's place JIHAD_FLASH_OMX_GATE_PHASE_MS (15; -1: no phase reading), each
// else /media/internal/.jihad-flash-omx-gate-phase-from-ms and -phase-ms. Under the lock.
static int phaseEdge(const int* p, int n, int frameUs, int* inGap) {
  int bestN = n + 1, bestS = 0;
  for (int s0 = 0; s0 < frameUs; s0 += 500) {         // the emptiest third of the cycle
    int cnt = 0;
    for (int i = 0; i < n; ++i) { int d = p[i] - s0; if (d < 0) d += frameUs; if (d < frameUs / 3) ++cnt; }
    if (cnt < bestN) { bestN = cnt; bestS = s0; }
  }
  const int cut = (bestS + frameUs / 6) % frameUs;    // the cycle cut in its middle
  int un[36];
  for (int i = 0; i < n; ++i) { int d = p[i] - cut; if (d < 0) d += frameUs; int j = i; while (j > 0 && un[j - 1] > d) { un[j] = un[j - 1]; --j; } un[j] = d; }
  *inGap = bestN;
  return (un[n * 9 / 10] + cut) % frameUs;            // the arc's upper edge: nine tenths of the way round from the cut
}
static int wrapUs(long long x, int frameUs) { x %= frameUs; if (x > frameUs / 2) x -= frameUs; if (x <= -frameUs / 2) x += frameUs; return (int)x; }
// the frame's period, from every hand-in after the first picture (on the player's thread, sound or none)
static void phasePeriod(Ctx* c, long long ts) {
  const double t = (double)(ts - c->startTs);         // ms from the first picture
  if (t <= 0) return;
  // the first hand-ins: the least step from the first picture is one frame (in a reordered stream too: the picture
  // after the first in display order is among the first few handed in); then the regression through the start
  if (c->phSeen < 8) { if (c->phFrame <= 0 || t < c->phFrame) c->phFrame = t; }
  ++c->phSeen;
  if (c->phSeen >= 8 && c->phFrame >= 10) {
    const double f = c->phSkk > 0 ? c->phSkt / c->phSkk : c->phFrame;
    const double k = (double)(long long)(t / f + 0.5);
    if (k >= 1) { c->phSkk += k * k; c->phSkt += k * t; }
  }
}
static void phaseNote(Ctx* c, long long ts, long long now, const long long* v) {
  if (gGatePhaseMs < 0 || c->state != 1 || c->soft) return;
  if (c->phDone || c->phSkk <= 0 || now < c->phFromUs || c->phReads >= 40) return;
  // to 480 rows: at 720 the decoder is slow, the hand-ins rougher and a usual start's edge was read at 6 to 17 ms in
  // the two runs kept, across where four chunks more are read (3 to 8): not replayed there, so not read there (F-3)
  if (c->rows > 480) return;
  const int frameUs = (int)(c->phSkt / c->phSkk * 1000.0 + 0.5);
  if (frameUs < 10000 || frameUs > 100000) return;
  long long x = (ts * 1000 - c->thetaUs) - (now - v[0]);
  x %= frameUs; if (x < 0) x += frameUs;
  c->ph[c->phN++] = (int)x;
  if (c->phN < 36) return;
  int inGap = 0; const int edge = phaseEdge(c->ph, 36, frameUs, &inGap);
  c->phN = 0; ++c->phReads;
  const int good = inGap <= 4;
  int n = -1, err = 0;
  // three windows in a row, each within 4 ms of the one before: the middle of the first and the last is the reading
  if (good && c->phLast >= 0 && abs(wrapUs((long long)edge - c->phLast, frameUs)) <= 4000) ++c->phRun; else { c->phRun = good ? 1 : 0; c->phFirst = edge; }
  if (c->phRun >= 3 && abs(wrapUs((long long)edge - c->phFirst, frameUs)) <= 6000) {
    const int mid = ((c->phFirst + wrapUs((long long)edge - c->phFirst, frameUs) / 2) % frameUs + frameUs) % frameUs;
    err = wrapUs((long long)mid - (long long)gGatePhaseMs * 1000, frameUs);
    const long chunk = v[5] > 0 ? 1024L * 1000000L / (long)v[5] : 23220;   // us
    // which count of chunks: 0, 3 or 4 (one chunk more was seen once in some sixty starts and sits 4.8 ms from three
    // in a cycle of 41.67: not told apart, left to the floor), and only where the cycle sets the one read at least
    // 8 ms from each other (at 30 pictures a second three chunks are 3 ms from none: nothing is decided there)
    static const int kTry[3] = { 0, 3, 4 };
    int best = 1 << 30, bestN = -1, apart = 1 << 30;
    for (int i = 0; i < 3; ++i) {
      const int d = abs(wrapUs((long long)err + (long long)kTry[i] * chunk, frameUs));   // the edge moves back by n chunks
      if (d < best) { best = d; bestN = kTry[i]; }
    }
    for (int i = 0; i < 3; ++i) if (kTry[i] != bestN) {
      const int d = abs(wrapUs((long long)(kTry[i] - bestN) * chunk, frameUs));
      if (d < apart) apart = d;
    }
    // four chunks more put the edge 9.5 ms back, where a usual start's own edge passes in its first twelve seconds
    // (it climbs from 6 to 15 as the delay the player is told settles) and near where a 720-row clip's sits (11):
    // read only from twelve seconds on and within 2.5 ms
    const int four = bestN == 4;
    if (best <= (four ? 2500 : 3500) && apart >= 8000 && (!four || now - c->phFromUs >= 12000000LL - (long long)gGatePhaseFromMs * 1000)) {
      n = bestN; c->phDone = 1; c->phSaid = 1;
      if (n > 0) { c->thetaUs -= (long long)n * chunk; ++c->moved; }
      if (n > 0 || gTrace)
        fprintf(stderr, "[jihad-omx] the gate: the hand-ins' phase reads %d chunk(s) of silence more at this start (the edge %d.%d ms into a cycle of %d.%d): the stream time %s\n",
                n, mid / 1000, abs(mid % 1000) / 100, frameUs / 1000, frameUs % 1000 / 100, n > 0 ? "moved down by them" : "kept");
    }
  }
  if (gTrace) trace("PHASE edge=%d gap=%d frame=%d err=%d n=%d theta=%lld read=%d", edge, inGap, frameUs, err, n, c->thetaUs / 1000, c->phReads);
  c->phLast = good ? edge : -1;
}

// a compressed picture handed in: its timestamp (ms) less the written clock kept, and every window read
static void floorNote(Ctx* c, long long ts) {
  long long v[8];
  if (wclock(v) != 0) return;
  const long long now = monoUs();
  if (now - v[3] > 200000) return;                   // the sound is not being written
  pthread_mutex_lock(&gAnchorLock);
  gateFollow(c, v);
  phaseNote(c, ts, now, v);
  if (now >= c->hxFromUs && c->hxN < 144) c->hx[c->hxN++] = (int)((ts * 1000 - (now - v[0])) / 1000);
  const int want = c->state == 2 ? 36 : 144;
  if (c->hxN >= want) {
    int a[144]; const int n = c->hxN; memcpy(a, c->hx, sizeof(int) * (size_t)n);
    for (int i = 1; i < n; ++i) { const int x = a[i]; int j = i; while (j > 0 && a[j - 1] > x) { a[j] = a[j - 1]; --j; } a[j] = x; }
    const long est = (long)a[n / 4] - gGateFloorMs, was = (long)(c->thetaUs / 1000), dev = est - was;
    const long chunk = v[5] > 0 ? 1024L * 1000000L / (long)v[5] : 23220;   // us
    long long to = c->thetaUs; const char* how = "kept";
    if (c->state == 2) {                             // no stream time yet: two readings in a row that agree
      if (c->hxReads && labs(est - (long)c->hxLast) <= 25) { to = (est > c->hxLast ? est : (long)c->hxLast) * 1000LL; c->state = 1; c->soft = 1; c->hxRun = 0; how = "taken from the hand-ins"; }
      else how = "waited for (no stream time yet)";
    } else if (!c->soft) {                           // known but for the silence: down by whole chunks, on two readings
      // after the phase has read a start the floor still moves the stream time once, by a large silence the phase cannot
      // tell (it reads the stream time modulo a frame: ten chunks more, 232 ms, sit where three do; probe89, Mojo, the
      // floor reading -241, -247, -199 then -160 ms where the phase had taken 70 off): two readings in a row 130 ms or
      // more below the stream time as it stands, where a usual start's floor has read at most 80 low
      const long thr = c->phSaid ? -130 : -35;
      if (c->phSaid && c->phBig) how = "kept (the phase has read this start)";
      else if (c->phSaid && (dev > thr || dev < -500)) { how = "kept (the phase has read this start)"; c->hxRun = 0; }   // and never past half a second: a start's silence is not that long
      else if (dev <= thr) {
        if (c->hxRun < 0) {
          const long hi = est > c->hxLast ? est : (long)c->hxLast, k = ((hi - was) * 1000 - chunk / 2) / chunk;
          if (k < 0) { to = c->thetaUs + k * chunk; how = c->phSaid ? "moved down by whole chunks of silence the phase could not tell" : "moved down by whole chunks of silence"; c->phDone = 1; if (c->phSaid) c->phBig = 1; }
          c->hxRun = 0;
        } else c->hxRun = -1;
      } else c->hxRun = 0;
    } else {                                         // read from the hand-ins: down on two, up on three
      if (dev <= -20) {
        if (c->hxRun < 0) { to = (est > c->hxLast ? est : (long)c->hxLast) * 1000LL; c->hxRun = 0; how = "moved down"; } else c->hxRun = -1;
      } else if (dev >= 35) {
        if (c->hxRun >= 2) { to = (est < c->hxLast ? est : (long)c->hxLast) * 1000LL; c->hxRun = 0; how = "moved up"; }
        else c->hxRun = c->hxRun > 0 ? c->hxRun + 1 : 1;
      } else c->hxRun = 0;
    }
    const int changed = to != c->thetaUs;
    if (changed) { c->thetaUs = to; ++c->moved; }
    if ((changed && c->moved <= 4) || gTrace)
      fprintf(stderr, "[jihad-omx] the gate: the hand-ins' floor reads the stream time %ld ms off the written clock (it was %ld): %s\n", est, was, how);
    if (gTrace) trace("FLOOR p25=%d est=%ld was=%ld now=%lld state=%d soft=%d n=%d", a[n / 4], est, was, c->thetaUs / 1000, c->state, c->soft, n);
    c->hxLast = (int)est; ++c->hxReads; c->hxN = 0;
  }
  pthread_mutex_unlock(&gAnchorLock);
}

// the stream time lost (a second of pictures all past their moment, or all far before it): read from the hand-ins
static void gateLost(Ctx* c, const char* why) {
  pthread_mutex_lock(&gAnchorLock); floorOnly(c); c->hxFromUs = monoUs() + 1000000; pthread_mutex_unlock(&gAnchorLock);
  c->lateRun = c->farRun = 0;
  if (++c->lost <= 3) fprintf(stderr, "[jihad-omx] the gate: %s: the stream time read again from the hand-ins\n", why);
}

// when the picture of this timestamp (ms) is to be handed on (CLOCK_MONOTONIC us), 0: at once; *waitMs the wait at
// the gate (below 0: late), 0 where it is not gated
static long long gateDue(Ctx* c, long long ts, long* waitMs) {
  *waitMs = 0;
  long long v[8];
  if (wclock(v) != 0) return 0;                      // no sound stream: at once
  const long long now = monoUs();
  if (now - v[3] > 200000) return 0;                 // the sound is not being written: nothing to wait for
  // WITHOUT A STREAM TIME: held by what the sound's line is longer than the plain one
  const long long plainHold = v[2] > (long long)gPlainLeadMs * 1000 ? v[2] - (long long)gPlainLeadMs * 1000 : 0;
  const long long plain = plainHold ? now + plainHold : 0;
  if (c->cramped) { ++c->plain; return plain; }
  pthread_mutex_lock(&gAnchorLock);
  gateFollow(c, v);
  const int state = c->state; const long long theta = c->thetaUs;
  pthread_mutex_unlock(&gAnchorLock);
  if (state != 1) { ++c->plain; return plain; }
  const long long due = v[0] + ts * 1000 - theta + v[2] + (long long)gGatePastMs * 1000;
  const long long wait = due - now;
  *waitMs = (long)(wait > 2000000000LL ? 2000000 : wait < -2000000000LL ? -2000000 : wait / 1000);
  // a second of pictures all past their moment: this clock is ahead of the stream (the player wrote silence while it
  // waited for data); a second of them all more than 600 ms before it: the stream time never was right
  if (wait < -30000) { if (++c->lateRun >= 24) { gateLost(c, "a second of pictures past their moment"); ++c->plain; return plain; } }
  else c->lateRun = 0;
  if (wait > 600000) {
    ++c->far;
    if (++c->farRun >= 24) { gateLost(c, "a second of pictures more than 600 ms before their moment"); ++c->plain; return plain; }
    return now + 600000;                             // no longer than this, and in its place among the others
  }
  c->farRun = 0;
  ++c->gated;
  if (wait <= 0) { ++c->late; if (-*waitMs > c->maxLateMs) c->maxLateMs = -*waitMs; return 0; }
  if (*waitMs > c->maxWaitMs) c->maxWaitMs = *waitMs;
  return due;
}

// THE QUEUES. Every buffer done and every event of a gated component goes through its queue, handed to the player by
// the one thread of this library: in the component's own order, a picture at its moment, an event and an empty
// buffer at once with whatever of that component waits before them, the input port's buffers done ahead of all (they
// are another port's and wait for nothing). One thread serves every component, each by its own queue: a flush, a
// freed handle or a full queue of one touches no other's pictures (the review, 2026-12-05).
static pthread_mutex_t gQLock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t gQCond;       // on CLOCK_MONOTONIC
static int gQStarted;
static pthread_t gQThread;

// everything of this component that waits goes at once (a command, an event, a full queue, its end). Under the lock.
static void gateRushLocked(Ctx* c, int empty) {
  for (int i = 0; i < c->qLen; ++i) {
    Item* it = &c->q[(c->qHead + i) % QMAX];
    if (empty && it->kind == 0 && it->dueUs) it->empty = 1;   // a picture that waited: taken back unshown
    it->dueUs = 0;
  }
  pthread_cond_broadcast(&gQCond);
}

static void* gateThread(void* arg) {
  (void)arg;
  pthread_mutex_lock(&gQLock);
  for (;;) {
    Ctx* pick = NULL; int input = 0; long long best = 0; int waiting = 0;
    for (int i = 0; i < MAXH && !input; ++i) {
      Ctx* c = &gCtx[i];
      if (c->q2Len) { pick = c; input = 1; }
      else if (c->qLen) { const long long d = c->q[c->qHead].dueUs; if (!pick || d < best) { pick = c; best = d; } if (d) waiting = 1; }
    }
    if (!pick) { pthread_cond_wait(&gQCond, &gQLock); continue; }
    const OMX_HANDLETYPE h = pick->h; const OMX_CALLBACKTYPE cb = pick->cb; const OMX_PTR app = pick->app;
    if (input) {
      OMX_BUFFERHEADERTYPE* b = pick->q2[pick->q2Head];
      pick->q2Head = (pick->q2Head + 1) % Q2MAX; --pick->q2Len; pick->busy = 1;
      pthread_mutex_unlock(&gQLock);
      if (cb.EmptyBufferDone && b) cb.EmptyBufferDone(h, app, b);   // none: the player freed it while it waited
      pthread_mutex_lock(&gQLock);
      pick->busy = 0;
      pthread_cond_broadcast(&gQCond);
      continue;
    }
    const long long now = monoUs();
    if (best > now) {
      // till the first moment, and looked at again every 100 ms: when the sound has stopped (a pause closes its
      // stream) what waits has no moment any more and goes at once, the picture still from then (R8)
      long long till = best;
      if (waiting && till > now + 100000) till = now + 100000;
      struct timespec ts; ts.tv_sec = till / 1000000; ts.tv_nsec = (till % 1000000) * 1000;
      pthread_cond_timedwait(&gQCond, &gQLock, &ts);
      long long v[8];
      if (wclock(v) != 0 || monoUs() - v[3] > 200000)
        for (int i = 0; i < MAXH; ++i) if (gCtx[i].qLen) gateRushLocked(&gCtx[i], 0);
      continue;
    }
    const Item it = pick->q[pick->qHead];
    pick->qHead = (pick->qHead + 1) % QMAX; --pick->qLen; pick->busy = 1; pick->flying = it.kind == 0 ? it.b : NULL;
    pthread_mutex_unlock(&gQLock);
    if (it.kind == 0) {
      if (it.b) {   // none: the player freed it while it waited (myFreeb)
        if (it.empty) it.b->nFilledLen = 0;
        if (gTrace && it.b->nFilledLen) trace("DLV ts=%lld buf=%p", (long long)it.b->nTimeStamp, (void*)it.b);
        if (cb.FillBufferDone) cb.FillBufferDone(h, app, it.b);
      }
    } else if (cb.EventHandler) cb.EventHandler(h, app, it.e, it.d1, it.d2, it.data);
    pthread_mutex_lock(&gQLock);
    pick->busy = 0; pick->flying = NULL;
    pthread_cond_broadcast(&gQCond);
  }
  return NULL;
}

static int gateStart(void) {
  pthread_mutex_lock(&gQLock);
  if (!gQStarted) {
    pthread_condattr_t ca; pthread_condattr_init(&ca); pthread_condattr_setclock(&ca, CLOCK_MONOTONIC);
    pthread_cond_init(&gQCond, &ca); pthread_condattr_destroy(&ca);
    if (pthread_create(&gQThread, NULL, gateThread, NULL) == 0) { pthread_detach(gQThread); gQStarted = 1; }
  }
  const int ok = gQStarted;
  pthread_mutex_unlock(&gQLock);
  return ok;
}
static int onGateThread(void) { return gQStarted && pthread_equal(pthread_self(), gQThread); }

static void gateRush(Ctx* c, int empty) {
  if (!c->queued) return;
  pthread_mutex_lock(&gQLock); gateRushLocked(c, empty); pthread_mutex_unlock(&gQLock);
}
// and is waited for (the component's end): nothing of this component's is handed to the player after. Two seconds at
// most (the player's own callback may hold the thread), and not at all from inside one of its callbacks; what still
// waits then is dropped here, never handed on to whoever takes this slot next.
static void gateDrain(Ctx* c) {
  if (!c->queued) return;
  struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); ts.tv_sec += 2;
  pthread_mutex_lock(&gQLock);
  gateRushLocked(c, 1);
  if (!onGateThread())
    while (c->qLen || c->q2Len || c->busy) if (pthread_cond_timedwait(&gQCond, &gQLock, &ts)) break;
  pthread_mutex_unlock(&gQLock);
}

static void gatePut(Ctx* c, Item* it) {
  pthread_mutex_lock(&gQLock);
  while (c->qLen == QMAX) { gateRushLocked(c, 0); pthread_cond_wait(&gQCond, &gQLock); }   // full: the component waits a moment
  long long last = 0;                                // the latest moment of what waits: nothing behind it goes sooner
  for (int i = 0; i < c->qLen; ++i) { const long long d = c->q[(c->qHead + i) % QMAX].dueUs; if (d > last) last = d; }
  const int eos = it->kind == 0 && it->b && (it->b->nFlags & OMX_BUFFERFLAG_EOS);
  if (it->kind == 1 || (it->kind == 0 && it->b && !it->b->nFilledLen && !eos)) gateRushLocked(c, 0);   // an event, an empty buffer: with all before it, now
  else if (it->dueUs < last) it->dueUs = last;       // a picture, the stream's last buffer: in its place, each before it at its own moment
  c->q[(c->qHead + c->qLen) % QMAX] = *it; ++c->qLen;
  // no more pictures waiting than the port has buffers to spare: the oldest goes now (early: its sound comes after it)
  int held = 0;
  for (int i = 0; i < c->qLen; ++i) if (c->q[(c->qHead + i) % QMAX].dueUs) ++held;
  for (int i = 0; held > c->maxHeld && i < c->qLen; ++i) {
    Item* q = &c->q[(c->qHead + i) % QMAX];
    if (q->dueUs) { q->dueUs = 0; --held; ++c->early; }
  }
  pthread_cond_broadcast(&gQCond);
  pthread_mutex_unlock(&gQLock);
}

// ---- the component's callbacks, handed on to the player's ----
static OMX_ERRORTYPE onEvent(OMX_HANDLETYPE h, OMX_PTR app, OMX_EVENTTYPE e, OMX_U32 d1, OMX_U32 d2, OMX_PTR data) {
  Ctx* c = (Ctx*)app;
  if (gTrace) { trace("EVT e=%d d1=%lu d2=%lu", (int)e, (unsigned long)d1, (unsigned long)d2); if (e != OMX_EventCmdComplete) fflush(gTrace); }
  if (c->queued) {
    Item it; memset(&it, 0, sizeof it); it.kind = 1; it.e = e; it.d1 = d1; it.d2 = d2; it.data = data;
    gatePut(c, &it);
    return OMX_ErrorNone;
  }
  return c->cb.EventHandler ? c->cb.EventHandler(h, c->app, e, d1, d2, data) : OMX_ErrorNone;
}
static OMX_ERRORTYPE onEmptyDone(OMX_HANDLETYPE h, OMX_PTR app, OMX_BUFFERHEADERTYPE* b) {
  Ctx* c = (Ctx*)app;
  if (gTrace) trace("EBD buf=%p", (void*)b);
  if (c->queued) {
    pthread_mutex_lock(&gQLock);
    while (c->q2Len == Q2MAX) pthread_cond_wait(&gQCond, &gQLock);
    c->q2[(c->q2Head + c->q2Len) % Q2MAX] = b; ++c->q2Len;
    pthread_cond_broadcast(&gQCond);
    pthread_mutex_unlock(&gQLock);
    return OMX_ErrorNone;
  }
  return c->cb.EmptyBufferDone ? c->cb.EmptyBufferDone(h, c->app, b) : OMX_ErrorNone;
}
static OMX_ERRORTYPE onFillDone(OMX_HANDLETYPE h, OMX_PTR app, OMX_BUFFERHEADERTYPE* b) {
  Ctx* c = (Ctx*)app;
  long waitMs = 0; long long due = 0;
  if (c->queued && b && b->nFilledLen && !(b->nFlags & OMX_BUFFERFLAG_EOS)) due = gateDue(c, (long long)b->nTimeStamp / (c->tsDiv ? c->tsDiv : 1), &waitMs);
  if (gTrace && b) {
    char snd[160]; soundClock(snd, sizeof snd);
    trace("FBD ts=%lld len=%lu flags=%lx buf=%p wait=%ld%s", (long long)b->nTimeStamp, (unsigned long)b->nFilledLen,
          (unsigned long)b->nFlags, (void*)b, waitMs, snd);
  }
  if (c->queued) {
    Item it; memset(&it, 0, sizeof it); it.kind = 0; it.b = b; it.dueUs = due;
    gatePut(c, &it);
    return OMX_ErrorNone;
  }
  return c->cb.FillBufferDone ? c->cb.FillBufferDone(h, c->app, b) : OMX_ErrorNone;
}
static OMX_CALLBACKTYPE gCallbacks = { onEvent, onEmptyDone, onFillDone };

// ---- the player's calls on the component, handed on to the component's ----
static OMX_ERRORTYPE myEtb(OMX_HANDLETYPE h, OMX_BUFFERHEADERTYPE* b) {
  Ctx* c = ctxOf(h);
  if (!c || !c->etb) return OMX_ErrorInvalidComponent;
  if (c->queued && b && b->nFilledLen > 0 && !(b->nFlags & (OMX_BUFFERFLAG_CODECCONFIG | OMX_BUFFERFLAG_EOS))) {
    // the hand-ins counted: the second one's timestamp says where the stream begins (the first is its parameters, at 0),
    // and the step from the second to the third their unit (the standard's us step by thousands; this player's are ms)
    const long long raw = (long long)b->nTimeStamp;
    ++c->etbN;
    if (c->etbN == 3 && raw - c->lastTs >= 5000) { c->tsDiv = 1000; c->startTs /= 1000; }
    const long long ts = raw / (c->tsDiv ? c->tsDiv : 1);
    if (c->etbN == 2) c->startTs = raw;
    c->lastTs = raw;
    if (c->etbN >= 3) phasePeriod(c, ts);
    if (c->etbN >= 3 && !c->cramped) floorNote(c, ts);
  }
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
  if (gTrace) { char snd[160]; soundClock(snd, sizeof snd); trace("CMD c=%d p=%lu%s", (int)cmd, (unsigned long)p, snd); fflush(gTrace); }
  // what waits is the player's before the component answers this; a flush or a disable of the output port and the way
  // down to idle or loaded take the pictures back unshown, as the component's own come back then (probe59: nFilledLen 0)
  gateRush(c, ((cmd == OMX_CommandFlush || cmd == OMX_CommandPortDisable) && (p == 1 || p == OMX_ALL)) ||
              (cmd == OMX_CommandStateSet && (p == OMX_StateIdle || p == OMX_StateLoaded)));
  if (cmd == OMX_CommandPortEnable && (p == 1 || p == OMX_ALL) && c->raiseTo && c->getp && c->setp) {
    // the output port is down: the raised count the player was told (THE BUFFERS) goes into the component now
    OMX_PARAM_PORTDEFINITIONTYPE d; memset(&d, 0, sizeof d);
    d.nSize = sizeof d; d.nVersion.s.nVersionMajor = 1; d.nVersion.s.nVersionMinor = 1; d.nVersion.s.nRevision = 2; d.nPortIndex = 1;
    OMX_ERRORTYPE r2 = c->getp(h, OMX_IndexParamPortDefinition, &d);
    const OMX_U32 own = d.nBufferCountActual;
    if (r2 == OMX_ErrorNone) { d.nBufferCountActual = c->raiseTo; r2 = c->setp(h, OMX_IndexParamPortDefinition, &d); }
    if (r2 != OMX_ErrorNone) {
      // the player was told the raised count and will allocate it: nothing here can take that back; this component is
      // not gated, and the next sound stream takes the plain line
      c->cramped = 1;
      fprintf(stderr, "[jihad-omx] the output port's count could not be raised from %lu to %lu at its enable (%x): the player was told the raised count; not gated\n",
              (unsigned long)own, (unsigned long)c->raiseTo, (unsigned)r2);
    }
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
  // count it reads here. For a gated component the output port's count is raised by JIHAD_FLASH_OMX_GATE_EXTRA (else
  // the file /media/internal/.jihad-flash-omx-gate-extra, else 15; no more than 12 MB of them, 24 buffers in all: 15 at
  // 240 and 480 rows, 8 at 720. It was 8 until 2026-12-06: the player hands its pictures in up to 200 ms ahead of its
  // usual level for seconds at a time, a picture then waits 460 to 590 ms where nine pictures at 24 a second are 375,
  // and 20 to 534 of a run's 716 went "early for want of buffers", their events 60 to 90 ms further after their
  // pictures (probe80: 118, 134 and 144 ms where 125 is the bar)): set
  // into the component first, and the player reads the raised count. After the stream's sizes are known the component
  // refuses the set (the port is still enabled: OMX_ErrorIncorrectStateOperation, probe63) though the player reads the
  // count just then, before it disables the port: the player is told the raised count all the same and the component is
  // set at the port's enable, when the port is down (myCmd). One more picture than buffers were added may wait. With
  // fewer than 6 added (refused, or the 12 MB reached: pictures of 1080 rows) the component is NOT GATED: with two
  // pictures allowed to wait nearly every one went early (probe63), so its pictures are held as without the gate and
  // the next sound stream takes the plain line (jihad_omx_gate_on).
  if (r == OMX_ErrorNone && idx == OMX_IndexParamPortDefinition && data && c->queued) {
    OMX_PARAM_PORTDEFINITIONTYPE* d = (OMX_PARAM_PORTDEFINITIONTYPE*)data;
    if (d->nPortIndex == 1 && d->eDir == OMX_DirOutput && d->nBufferSize) {
      OMX_U32 own = d->nBufferCountActual;
      if (d->format.video.nFrameHeight) c->rows = (int)d->format.video.nFrameHeight;
      // read again after the raise was set: the component's own count is what it was, not the raised one (with 15
      // more a second read took 24 for the component's own, added none and called the port too cramped to gate; with
      // 8 it added seven more to seventeen: the review, F-8)
      if (c->extra > 0 && own > (OMX_U32)c->extra && own == c->toldCount) own -= (OMX_U32)c->extra;
      int extra = gGateExtra;
      while (extra > 0 && ((unsigned long long)extra * d->nBufferSize > 12u * 1024 * 1024 || own + (OMX_U32)extra > 24)) --extra;
      if (extra > 0) {
        d->nBufferCountActual = own + (OMX_U32)extra;
        const OMX_ERRORTYPE r2 = c->setp(h, idx, d);
        if (r2 == OMX_ErrorIncorrectStateOperation) c->raiseTo = own + (OMX_U32)extra;
        else if (r2 != OMX_ErrorNone) { extra = 0; r = c->getp(h, idx, data); }
        if (gTrace) trace("PORT raise port=1 own=%lu extra=%d result=%x", (unsigned long)own, extra, (unsigned)r2);
      }
      pthread_mutex_lock(&gQLock);
      c->extra = extra; c->maxHeld = extra + 1; c->cramped = extra < 6; c->toldCount = own + (OMX_U32)extra;
      pthread_mutex_unlock(&gQLock);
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
  if (c->queued) {
    // a header that still waits here is not handed on after it is freed, and one the thread is handing on just now is
    // waited for (half a second at most; not from inside the player's own callback)
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); ts.tv_nsec += 500000000; if (ts.tv_nsec >= 1000000000) { ts.tv_nsec -= 1000000000; ++ts.tv_sec; }
    pthread_mutex_lock(&gQLock);
    for (int i = 0; i < c->qLen; ++i) { Item* it = &c->q[(c->qHead + i) % QMAX]; if (it->kind == 0 && it->b == b) { it->b = NULL; it->dueUs = 0; } }
    for (int i = 0; i < c->q2Len; ++i) if (c->q2[(c->q2Head + i) % Q2MAX] == b) c->q2[(c->q2Head + i) % Q2MAX] = NULL;
    pthread_cond_broadcast(&gQCond);
    if (!onGateThread()) while (c->flying == b) if (pthread_cond_timedwait(&gQCond, &gQLock, &ts)) break;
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
  if (!cb || !out) return f(out, name, app, cb);     // nothing to stand between: the plain call
  Ctx* c = NULL;
  pthread_mutex_lock(&gLock);
  for (int i = 0; i < MAXH && !c; ++i) if (!gCtx[i].h) { c = &gCtx[i]; c->h = (OMX_HANDLETYPE)c; }   // taken; the handle below
  pthread_mutex_unlock(&gLock);
  if (!c) return f(out, name, app, cb);              // no room: the plain call
  c->cb = *cb; c->app = app; c->gen = -1; c->maxHeld = 2;
  // gated: a video decoder, the gate on, its thread running; settled here for the component's life (its callbacks all
  // through the queue or none)
  c->queued = gateKnob() && name && strstr(name, "video.decoder") && gateStart();
  const OMX_ERRORTYPE r = f(out, name, c, &gCallbacks);
  if (r != OMX_ErrorNone || !*out) {
    pthread_mutex_lock(&gQLock); pthread_mutex_lock(&gLock); memset(c, 0, sizeof *c); pthread_mutex_unlock(&gLock); pthread_mutex_unlock(&gQLock);
    return r;
  }
  OMX_COMPONENTTYPE* comp = (OMX_COMPONENTTYPE*)*out;
  pthread_mutex_lock(&gLock);
  c->etb = comp->EmptyThisBuffer; c->ftb = comp->FillThisBuffer; c->cmd = comp->SendCommand; c->setp = comp->SetParameter;
  c->getp = comp->GetParameter; c->useb = comp->UseBuffer; c->allocb = comp->AllocateBuffer; c->freeb = comp->FreeBuffer;
  c->h = *out;
  comp->EmptyThisBuffer = myEtb; comp->FillThisBuffer = myFtb; comp->SendCommand = myCmd; comp->SetParameter = mySetp;
  comp->GetParameter = myGetp; comp->UseBuffer = myUseb; comp->AllocateBuffer = myAllocb; comp->FreeBuffer = myFreeb;
  pthread_mutex_unlock(&gLock);
  fprintf(stderr, "[jihad-omx] the player took %s (the trace %s, %s)\n", name ? name : "(null)", traceOn() ? "on" : "off",
          c->queued ? "gated" : gateKnob() ? "not gated: no video decoder, or the gate's thread did not start" : "the gate off");
  if (gTrace) { trace("GET %s", name ? name : "(null)"); fflush(gTrace); }
  return r;
}

EXPORT OMX_ERRORTYPE OMX_FreeHandle(OMX_HANDLETYPE h) {
  OMX_ERRORTYPE (*f)(OMX_HANDLETYPE) = (OMX_ERRORTYPE (*)(OMX_HANDLETYPE))real("OMX_FreeHandle");
  Ctx* c = ctxOf(h);
  if (c) gateDrain(c);
  if (c && c->queued)
    fprintf(stderr, "[jihad-omx] the gate: %lu pictures at their moment (longest wait %ld ms), %lu of them past it (by up to %ld ms), %lu sent early for want of buffers (%d extra), %lu more than 600 ms ahead, %lu held as without the gate%s; %d resumes and %d seeks followed, the stream time lost %d times and moved %d, %ld ms off the written clock at the end%s\n",
            c->gated, c->maxWaitMs, c->late, c->maxLateMs, c->early, c->extra, c->far, c->plain, c->cramped ? " (too few buffers to gate)" : "",
            c->resumes, c->seeks, c->lost, c->moved, (long)(c->thetaUs / 1000),
            c->gen == -1 ? "; it never met a sound stream" : c->state == 2 ? "; no stream time at the end" : "");
  if (c) {   // the component's own functions back in their slots: its teardown may call through them
    OMX_COMPONENTTYPE* comp = (OMX_COMPONENTTYPE*)h;
    comp->EmptyThisBuffer = c->etb; comp->FillThisBuffer = c->ftb; comp->SendCommand = c->cmd; comp->SetParameter = c->setp;
    comp->GetParameter = c->getp; comp->UseBuffer = c->useb; comp->AllocateBuffer = c->allocb; comp->FreeBuffer = c->freeb;
  }
  const OMX_ERRORTYPE r = f ? f(h) : OMX_ErrorUndefined;
  if (c) {
    gateDrain(c);   // what its teardown still handed over
    // the slot given back with nothing of it left in the queues: what a timed-out drain left is dropped, not handed
    // to the next component's callbacks
    pthread_mutex_lock(&gQLock); pthread_mutex_lock(&gLock); memset(c, 0, sizeof *c); pthread_mutex_unlock(&gLock); pthread_mutex_unlock(&gQLock);
  }
  if (gTrace) { trace("FREE result=%x", (unsigned)r); fflush(gTrace); }
  return r;
}
