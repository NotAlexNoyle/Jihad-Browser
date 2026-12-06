/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Jihad Browser: the Flash player's ALSA buffer, bounded (cavekit-flash.md R14, T-584).
 *
 * WHAT IT IS FOR. The device's libflashplayer.so reaches ALSA by dlopen("libasound.so"), then "libasound.so.2", and
 * dlsym()s about fifty functions from that handle (memory jihad-flash-audio-path: its PCM open at 0x2f71e0 asks for a
 * 500 ms buffer and a 20 ms period). Through the pulse plugin a buffer that long is the sound's delay: a tap's note
 * reached the sink's mix 680 to 730 ms after its key was drawn pressed (docs/rounds/t584-2026-11-27, the piano, three
 * shells alike), where R14's bar is 125 ms. The stock browser hosts the same player the same way; by the owner's rule
 * of 2026-11-27 a cause outside our code that the browser can fix is fixed.
 *
 * HOW. This library is shipped as "libasound.so" in the daemon's library directory, which the plugin child's loader
 * searches first, so the player's first dlopen finds it. It has the device's libasound.so.2 as its DT_NEEDED: a
 * dlsym() on its handle finds the functions below here and every other one in the real library. It defines the calls
 * that size the buffer and the start threshold (capped, below), the delay the player reads (its pictures' clock: THE
 * DELAY THE PLAYER READS), and the write, drop and close of a stream (the sound held back while a hardware video plays:
 * THE HARDWARE VIDEO'S LEAD), and hands each on. Nothing else of ALSA is touched.
 *
 * THE CAP: JIHAD_FLASH_ALSA_MS in the environment (the daemon's job sets nothing, so the default stands), else the
 * file /media/internal/.jihad-flash-alsa-ms (one number: a measurement's switch without a daemon restart), else 80.
 * (120 until 2026-12-01: a tap's sound came 129-138 ms after its picture on the piano, past R14's 125; at 80 the two
 * sync apps passed in the three shells, with no dropout or click in any sound script: docs/rounds/t584-2026-11-27,
 * probe16 and cap80v. The two video clips failed there on single pictures as they do at 120. 60 gave nothing more.
 * The delay offset below (60 ms, tuned at 120) leaves the player 12-16 ms of delay at 80: not retuned yet.)
 * 0 is no cap. Each capped call says so once on stderr (the daemon's log): what the player asked, what it was given.
 */
#define _GNU_SOURCE
#include <dirent.h>
#include <dlfcn.h>
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

typedef struct _snd_pcm snd_pcm_t;
typedef struct _snd_pcm_hw_params snd_pcm_hw_params_t;
typedef struct _snd_pcm_sw_params snd_pcm_sw_params_t;
typedef unsigned long snd_pcm_uframes_t;

static long gCapUs = -1;
static unsigned gRate = 44100;       // the last rate the player asked for (set_rate_near): to turn the cap into frames
static int gSaid[4];
static snd_pcm_uframes_t gBufFrames;  // the buffer the device gave the last capped open (set_buffer_size_near's answer)
typedef long snd_pcm_sframes_t;
static long gDelayOffUs = -1;       // the delay knob, in us (delayOffUs below); -1: not read for this stream yet
static int gDelayNeg = -1;          // the answer may go below 0 (delayNeg below); -1: not read for this stream yet

static long capUs(void) {
  if (gCapUs >= 0) return gCapUs;
  long ms = 80;
  const char* e = getenv("JIHAD_FLASH_ALSA_MS");
  if (e && *e) ms = atol(e);
  else {
    FILE* f = fopen("/media/internal/.jihad-flash-alsa-ms", "r");
    if (f) { long v; if (fscanf(f, "%ld", &v) == 1 && v >= 0) ms = v; fclose(f); }
  }
  gCapUs = ms * 1000;
  return gCapUs;
}

// the real function, from the device's libasound.so.2 (already loaded: it is this library's DT_NEEDED)
static void* real(const char* name) {
  static void* lib;
  if (!lib) lib = dlopen("libasound.so.2", RTLD_LAZY | RTLD_NOLOAD);
  if (!lib) lib = dlopen("libasound.so.2", RTLD_LAZY);
  return lib ? dlsym(lib, name) : NULL;
}

static void say(int k, const char* what, unsigned long asked, unsigned long given) {
  if (k < 0 || k > 3 || gSaid[k]++) return;
  fprintf(stderr, "[jihad-alsa] the player asked %s %lu, given %lu (cap %ld ms)\n", what, asked, given, gCapUs / 1000);
}

int snd_pcm_hw_params_set_rate_near(snd_pcm_t* pcm, snd_pcm_hw_params_t* p, unsigned int* val, int* dir) {
  int (*f)(snd_pcm_t*, snd_pcm_hw_params_t*, unsigned int*, int*) = real("snd_pcm_hw_params_set_rate_near");
  if (!f) return -1;
  int r = f(pcm, p, val, dir);
  if (r >= 0 && val && *val) gRate = *val;
  gDelayOffUs = -1; gDelayNeg = -1;   // a new stream: the delay knobs read again (an A/B needs no new player)
  return r;
}

int snd_pcm_hw_params_set_buffer_time_near(snd_pcm_t* pcm, snd_pcm_hw_params_t* p, unsigned int* val, int* dir) {
  int (*f)(snd_pcm_t*, snd_pcm_hw_params_t*, unsigned int*, int*) = real("snd_pcm_hw_params_set_buffer_time_near");
  if (!f) return -1;
  long cap = capUs();
  if (val && cap > 0 && *val > (unsigned)cap) { unsigned asked = *val; *val = (unsigned)cap; say(0, "a buffer of us", asked, *val); }
  return f(pcm, p, val, dir);
}

int snd_pcm_hw_params_set_buffer_size_near(snd_pcm_t* pcm, snd_pcm_hw_params_t* p, snd_pcm_uframes_t* val) {
  int (*f)(snd_pcm_t*, snd_pcm_hw_params_t*, snd_pcm_uframes_t*) = real("snd_pcm_hw_params_set_buffer_size_near");
  if (!f) return -1;
  long cap = capUs();
  snd_pcm_uframes_t capFrames = (snd_pcm_uframes_t)((unsigned long long)cap * gRate / 1000000ULL);
  if (val && cap > 0 && *val > capFrames) { snd_pcm_uframes_t asked = *val; *val = capFrames; say(1, "a buffer of frames", asked, *val); }
  int r = f(pcm, p, val);
  if (r >= 0 && val) gBufFrames = *val;
  return r;
}

// THE DELAY THE PLAYER READS. A video's sound comes before its pictures in the three shells (round 2 of
// docs/rounds/t584-2026-11-27: 60 ms with the spark clip, 240-255 with the H.264 one), as if the pictures took longer
// to reach the screen than the player allows for. The player times its pictures by the sound's clock (the frames
// written less snd_pcm_delay's answer): an answer smaller by D brings every picture D earlier against its sound
// (delay-ab.sh, 2026-11-28: 0, 60 and 200 ms off moved the spark clip from 64 ms early to 3 early and 99 late, the
// H.264 clip alike, by 0.8 ms a ms until the answer reached 0). 60 ms since then: the spark clip at 3 ms, R14's bar 45
// early and 125 late. A game's sounds are written as they come and do not read it. JIHAD_FLASH_ALSA_DELAY_MS, else the
// file /media/internal/.jihad-flash-alsa-delay-ms, else 60: the milliseconds taken off each answer (never below 0),
// read again at each stream's setup (set_rate_near). The first answer and the thousandth are said.
static long delayOffUs(void) {
  if (gDelayOffUs >= 0) return gDelayOffUs;
  long ms = 60;
  const char* e = getenv("JIHAD_FLASH_ALSA_DELAY_MS");
  if (e && *e) ms = atol(e);
  else {
    FILE* f = fopen("/media/internal/.jihad-flash-alsa-delay-ms", "r");
    if (f) { long v; if (fscanf(f, "%ld", &v) == 1 && v >= 0) ms = v; fclose(f); }
  }
  gDelayOffUs = ms > 0 ? ms * 1000 : 0;
  return gDelayOffUs;
}

// BELOW ZERO (T-584, 2026-12-05, a measurement's switch: JIHAD_FLASH_ALSA_DELAY_NEG, else the file
// /media/internal/.jihad-flash-alsa-delay-neg holding 1; off by default). The answer above stops at 0, which is why a
// hardware video's sound is held in a line: with this on the answer goes below 0 by what is left, to learn whether the
// player takes a negative delay (its pictures earlier still, no line needed). Read with the knob above, once a stream.
static int delayNeg(void) {
  if (gDelayNeg >= 0) return gDelayNeg;
  int on = 0;
  const char* e = getenv("JIHAD_FLASH_ALSA_DELAY_NEG");
  if (e && *e) on = atoi(e) != 0;
  else {
    FILE* f = fopen("/media/internal/.jihad-flash-alsa-delay-neg", "r");
    if (f) { int v; if (fscanf(f, "%d", &v) == 1) on = v != 0; fclose(f); }
  }
  return gDelayNeg = on;
}

// THE HARDWARE VIDEO'S LEAD (T-584, 2026-11-28). An H.264 movie's pictures come 170 ms later still than a spark
// movie's (delay-ab.sh: 267 against 64 ms early with nothing off, 199 against 3 with 60 off), the clip with no
// reordering: the time the player's hardware decoder (OMX, /dev/msm_vidc_dec) holds a picture, which the player does
// not allow for. The answer above cannot take it: it reaches 0 at the buffer's 80 ms. So while the player's process
// has the decoder open, its sound itself is held back: a line of LEAD silence goes first, and from then on each write
// passes through a queue of that same length, the oldest frames to the device, the player told only of the device's
// delay. Its pictures keep their times and its sound comes LEAD later. The line starts at the first write after the
// decoder is seen open (looked for twice a second in /proc/self/fd: a stream begun before shows LEAD of silence once)
// and ends with its stream (snd_pcm_drop, snd_pcm_close). One stream at a time (the player has one). The player's calls
// on its stream come one at a time (ALSA's stream calls are not thread-safe: the player locks them itself), so the line
// takes no lock. JIHAD_FLASH_VIDEO_LEAD_MS, else /media/internal/.jihad-flash-video-lead-ms, else 220; 0 is off.
static long gLeadUs = -1;
static snd_pcm_t* gLinePcm;              // the stream the line is on, or none
static unsigned char* gLine;             // its queue: LEAD of frames, then a write's frames while it is passed on
static size_t gLineLen, gLineCap;        // bytes
static long long gVidcLookMs;
static int gVidcOpen;

// WITH THE PICTURES' GATE (T-584, 2026-12-05; JihadOmxShim.c). The gate hands each decoded picture to the player at
// its own moment of the sound, which it can only do for a picture that has left the decoder before that moment: the
// player hands its pictures in 125 to 320 ms ahead of the sound heard (on levels a frame apart, for seconds at a time)
// and the decoder holds one 100 ms and now and then 170, so at the low levels a picture comes out some 30 ms before to
// 40 ms after its moment with the 220 ms line. With the gate on the line is longer: JIHAD_FLASH_VIDEO_GATE_LEAD_MS,
// else /media/internal/.jihad-flash-video-gate-lead-ms, else 440 (probe69: a median wait of some 200 ms at the gate). The gate's library says whether it is on
// (jihad_omx_gate_on, libmm-omxcore.so in this process); asked at each stream's first line.
static int gateOn(void) {
  int (*f)(void) = NULL;
  void* h = dlopen("libmm-omxcore.so", RTLD_LAZY | RTLD_NOLOAD);
  if (h) f = (int (*)(void))dlsym(h, "jihad_omx_gate_on");
  return f ? f() : 0;
}

static long leadUs(void) {
  if (gLeadUs >= 0) return gLeadUs;
  long ms = 220;
  if (gateOn()) {
    ms = 440;
    const char* g = getenv("JIHAD_FLASH_VIDEO_GATE_LEAD_MS");
    if (g && *g) ms = atol(g);
    else {
      FILE* f = fopen("/media/internal/.jihad-flash-video-gate-lead-ms", "r");
      if (f) { long v; if (fscanf(f, "%ld", &v) == 1 && v >= 0) ms = v; fclose(f); }
    }
    gLeadUs = ms > 1000 ? 1000000 : ms > 0 ? ms * 1000 : 0;
    return gLeadUs;
  }

  const char* e = getenv("JIHAD_FLASH_VIDEO_LEAD_MS");
  if (e && *e) ms = atol(e);
  else {
    FILE* f = fopen("/media/internal/.jihad-flash-video-lead-ms", "r");
    if (f) { long v; if (fscanf(f, "%ld", &v) == 1 && v >= 0) ms = v; fclose(f); }
  }
  gLeadUs = ms > 0 ? ms * 1000 : 0;
  return gLeadUs;
}

static int vidcOpen(void) {
  struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
  const long long now = (long long)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
  if (gVidcLookMs && now - gVidcLookMs < 500) return gVidcOpen;
  gVidcLookMs = now; gVidcOpen = 0;
  DIR* d = opendir("/proc/self/fd");
  if (!d) return 0;
  struct dirent* e; char path[288], to[256];
  while (!gVidcOpen && (e = readdir(d))) {
    if (e->d_name[0] == '.') continue;
    snprintf(path, sizeof path, "/proc/self/fd/%s", e->d_name);
    ssize_t n = readlink(path, to, sizeof to - 1);
    if (n > 0) { to[n] = 0; if (strstr(to, "msm_vidc_dec")) gVidcOpen = 1; }
  }
  closedir(d);
  return gVidcOpen;
}

static void lineEnd(snd_pcm_t* pcm, const char* why) {
  if (!gLinePcm || (pcm && pcm != gLinePcm)) return;
  fprintf(stderr, "[jihad-alsa] the video's lead ended (%s)\n", why);
  gLinePcm = NULL; gLineLen = 0;
}

static int lineRoom(size_t need) {
  if (need <= gLineCap) return 1;
  size_t cap = need + need / 2;
  unsigned char* p = realloc(gLine, cap);
  if (!p) return 0;
  gLine = p; gLineCap = cap;
  return 1;
}

static snd_pcm_sframes_t writeiInner(snd_pcm_t* pcm, const void* buf, snd_pcm_uframes_t n) {
  static snd_pcm_sframes_t (*f)(snd_pcm_t*, const void*, snd_pcm_uframes_t);
  static ssize_t (*toBytes)(snd_pcm_t*, snd_pcm_sframes_t);
  if (!f) f = (snd_pcm_sframes_t (*)(snd_pcm_t*, const void*, snd_pcm_uframes_t))real("snd_pcm_writei");
  if (!toBytes) toBytes = (ssize_t (*)(snd_pcm_t*, snd_pcm_sframes_t))real("snd_pcm_frames_to_bytes");
  if (!f) return -EIO;
  if (!gLinePcm) {
    // the decoder first: the lead asks the gate's library, which the player loads with its decoder, and what it
    // answers is kept for the stream (asked at a stream's first write it found no library and kept the plain lead)
    if (!toBytes || !n || !vidcOpen() || leadUs() <= 0) return f(pcm, buf, n);
    const snd_pcm_sframes_t lead = (snd_pcm_sframes_t)((unsigned long long)gLeadUs * gRate / 1000000ULL);
    const ssize_t lb = toBytes(pcm, lead);
    if (lb <= 0 || !lineRoom((size_t)lb)) return f(pcm, buf, n);
    memset(gLine, 0, (size_t)lb);   // silence in every format the player uses (signed 16-bit)
    gLineLen = (size_t)lb; gLinePcm = pcm;
    fprintf(stderr, "[jihad-alsa] the hardware video decoder is open: the sound led by %ld ms (%ld frames at %u Hz)\n",
            gLeadUs / 1000, (long)lead, gRate);
  }
  if (pcm != gLinePcm) return f(pcm, buf, n);
  const ssize_t nb = toBytes(pcm, (snd_pcm_sframes_t)n);
  if (nb <= 0 || !lineRoom(gLineLen + (size_t)nb)) return f(pcm, buf, n);
  memcpy(gLine + gLineLen, buf, (size_t)nb);
  gLineLen += (size_t)nb;
  const snd_pcm_sframes_t k = f(pcm, gLine, n);   // the queue's oldest n frames
  if (k < 0) { gLineLen -= (size_t)nb; return k; } // nothing taken: the player sends these again
  const ssize_t kb = toBytes(pcm, k);
  memmove(gLine, gLine + kb, gLineLen - (size_t)kb);
  gLineLen -= (size_t)kb;
  // the player's frames the device did not take (n - k) are sent again by the player: the queue keeps LEAD
  gLineLen -= (size_t)(nb - kb);
  return k;
}

// THE FIRST SOUND'S COST (T-584, 2026-11-29): a new player's first sound came 230-470 ms after its key, the later ones
// 90-150 (beat8: its stream appears in the sound server only at that first sound). Timed here (first.sh): the player
// opens its PCM ("flash", playback, non-blocking) at its first sound, and that open takes 160 ms (the pulse plugin
// connecting to the sound server); the setup and the first write 2-14 ms. So the PCM is OPENED AHEAD: when this library
// is loaded (the player loads it as it starts), and again after the player closes its "flash" stream, a thread opens
// the same PCM the same way, and the player's open is handed that handle (ahead.sh: its first key 121 and 144 ms). An
// open of another name, stream or mode, one while none is ready, and one whose handle has waited over PRE_MAX_AGE_MS
// (a sound server restarted meanwhile would leave it dead, and a dead handle handed over is a silent stream where the
// real open would have failed and let the player fall back: the review, 2026-11-29) is the real open. A pending open
// ahead is waited for, and the open ahead waits for any real open in flight: two of libasound's PCM opens never overlap
// (the player's other ALSA calls, a control or card query, are not ordered against it: they read the same config tree,
// which alsa rebuilds only when its files change). The open makes no stream in the sound server (the pulse plugin
// makes it at the setup): only a connection waits. JIHAD_FLASH_ALSA_PREOPEN, else /media/internal/.jihad-flash-alsa-
// preopen, else 1; 0 is off. Said once a "flash" stream: the open, the setup (hw_params; alsa prepares inside it, so
// the prepare's own line seldom comes) and the first write (when, and how long it held the player).
static long long nowMs(void) {
  struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
  return (long long)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}
static long long gOpenMs, gLoadMs;
static int gFirstWrite, gSaidSetup = 1, gSaidPrepare = 1;   // nothing said before a "flash" stream is opened

#define PRE_NAME "flash"
#define PRE_MODE 1                       // SND_PCM_NONBLOCK, as the player opens it
#define PRE_MAX_AGE_MS 120000
static pthread_mutex_t gPreLock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t gPreCond = PTHREAD_COND_INITIALIZER;
static int gPreOpening;                  // a thread is opening one now
static int gRealOpening;                 // real opens in flight (the player's)
static snd_pcm_t* gPrePcm;               // one opened ahead, not yet handed over
static snd_pcm_t* gFlashPcm;             // the player's "flash" playback stream (handed over or really opened)
static long long gPreReadyMs;
static void traceCall(snd_pcm_t* pcm, const char* what, int r);   // THE TRACE, below
static int gTraceNth;   // the writes of this stream said one by one so far (traceWrite)
// THE SOUND'S CLOCK FOR THE PICTURES' SIDE, below
static pthread_mutex_t gClkLock = PTHREAD_MUTEX_INITIALIZER;
static long long gClkUs, gClkWritten, gClkDev = -1, gClkLine;
static long long gWritten;
static int gClkAsked;
// the written clock (THE WRITTEN CLOCK, below)
#define WC_N 64
static long long gWcRing[WC_N], gWcMinUs, gWcLastUs, gWcGen;
static int gWcCount;
static long long gPrevWritten, gPrevGen = -1;   // the frames a stream had taken when it was dropped or closed, and which stream


static int preOn(void) {
  static int on = -1;
  if (on >= 0) return on;
  on = 1;
  const char* e = getenv("JIHAD_FLASH_ALSA_PREOPEN");
  if (e && *e) on = atoi(e) != 0;
  else {
    FILE* f = fopen("/media/internal/.jihad-flash-alsa-preopen", "r");
    if (f) { int v; if (fscanf(f, "%d", &v) == 1) on = v != 0; fclose(f); }
  }
  return on;
}

// ONLY WHILE A MOVIE LIVES (2026-12-01). The open ahead makes a stream in the sound server (the pulse plugin's open
// does, whatever the note above says: a "flash" sink input of the plugin's process, open), so the stream opened ahead
// after the player's close outlived the movie: a navigation away or a closed card left this process holding a stream
// (flash-sound-close, the three shells; it passed with the open ahead off). The plugin child tells this library how
// many movies its process holds (jihad_alsa_movies, PluginInstanceChild.cpp): at none the handle opened ahead is closed
// and no other opened until a movie comes. -1: never told (an engine without the call): as before.
static int gMovies = -1;
static void preStart(void);   // below

static void* preOpen(void* arg) {
  (void)arg;
  int (*f)(snd_pcm_t**, const char*, int, int) = (int (*)(snd_pcm_t**, const char*, int, int))real("snd_pcm_open");
  pthread_mutex_lock(&gPreLock);
  while (gRealOpening) pthread_cond_wait(&gPreCond, &gPreLock);
  pthread_mutex_unlock(&gPreLock);
  snd_pcm_t* p = NULL;
  const long long t = nowMs();
  const int r = f ? f(&p, PRE_NAME, 0, PRE_MODE) : -1;
  long long ready;
  snd_pcm_t* late = NULL;
  pthread_mutex_lock(&gPreLock);
  if (r >= 0 && gMovies == 0) { late = p; p = NULL; }   // the last movie went while it opened
  gPrePcm = r >= 0 ? p : NULL; gPreOpening = 0; gPreReadyMs = ready = nowMs();
  pthread_cond_broadcast(&gPreCond);
  pthread_mutex_unlock(&gPreLock);
  fprintf(stderr, "[jihad-alsa] %s opened ahead in %lld ms (result %d)%s\n", PRE_NAME, ready - t, r, late ? "; no movie left: closed" : "");
  if (late) { int (*closeF)(snd_pcm_t*) = (int (*)(snd_pcm_t*))real("snd_pcm_close"); if (closeF) closeF(late); }
  return NULL;
}

__attribute__((visibility("default"))) void jihad_alsa_movies(int n) {
  snd_pcm_t* drop = NULL;
  pthread_mutex_lock(&gPreLock);
  const int was = gMovies;
  gMovies = n < 0 ? 0 : n;
  if (gMovies == 0 && gPrePcm) { drop = gPrePcm; gPrePcm = NULL; }
  pthread_mutex_unlock(&gPreLock);
  if (drop) {
    int (*closeF)(snd_pcm_t*) = (int (*)(snd_pcm_t*))real("snd_pcm_close");
    if (closeF) closeF(drop);
  }
  if (was != gMovies && (gMovies == 0 || was <= 0))
    fprintf(stderr, "[jihad-alsa] movies in this process: %d%s\n", gMovies, drop ? "; the stream opened ahead closed" : "");
  // only when the first movie comes: a stream opened ahead while the player's own plays, or at each movie that comes
  // and goes beside it, was a second "flash" stream for nothing (the review, the second one, finding 2)
  if (gMovies > 0 && was <= 0) preStart();
}


static void preStart(void) {
  if (!preOn()) return;
  pthread_mutex_lock(&gPreLock);
  if (gMovies == 0 || gFlashPcm) { pthread_mutex_unlock(&gPreLock); return; }   // no movie, or the player's stream plays
  if (!gPreOpening && !gPrePcm) {
    pthread_t th;
    gPreOpening = 1;
    if (pthread_create(&th, NULL, preOpen, NULL) == 0) pthread_detach(th);
    else gPreOpening = 0;
  }
  pthread_mutex_unlock(&gPreLock);
}

__attribute__((constructor)) static void shimLoaded(void) { gLoadMs = nowMs(); preStart(); }

int snd_pcm_open(snd_pcm_t** pcm, const char* name, int stream, int mode) {
  int (*f)(snd_pcm_t**, const char*, int, int) = real("snd_pcm_open");
  int (*closeF)(snd_pcm_t*) = real("snd_pcm_close");
  if (!f) return -1;
  const int flash = stream == 0 && name && !strcmp(name, PRE_NAME);   // SND_PCM_STREAM_PLAYBACK
  const long long t = nowMs();
  snd_pcm_t* take = NULL; snd_pcm_t* stale = NULL;
  long long readyMs = 0;
  pthread_mutex_lock(&gPreLock);
  while (gPreOpening) pthread_cond_wait(&gPreCond, &gPreLock);
  // not while the player's hardware video decoder is open: a video's sound begun 160 ms sooner than the player's own
  // open allows unsettled its pictures' timing against the decoder (h264ab.sh, Enyo, 2026-11-29: the H.264 clip with the
  // handle handed over swung -257 to +205 ms in five runs of five; with the real open 1-95 and one first-event -115).
  // The handle opened ahead stays for the next open.
  const int video = flash && gPrePcm && vidcOpen();
  if (gPrePcm && flash && mode == PRE_MODE && !video) {
    readyMs = gPreReadyMs;
    if (t - readyMs <= PRE_MAX_AGE_MS) take = gPrePcm; else stale = gPrePcm;
    gPrePcm = NULL;
  }
  if (!take) ++gRealOpening;
  pthread_mutex_unlock(&gPreLock);
  if (stale && closeF) closeF(stale);
  int r;
  if (take) { *pcm = take; r = 0; }
  else {
    r = f(pcm, name, stream, mode);
    pthread_mutex_lock(&gPreLock);
    --gRealOpening;
    pthread_cond_broadcast(&gPreCond);
    pthread_mutex_unlock(&gPreLock);
  }
  if (flash && r >= 0) {
    gFlashPcm = *pcm;
    pthread_mutex_lock(&gClkLock); gWritten = 0; gClkDev = -1; gWcCount = 0; ++gWcGen; pthread_mutex_unlock(&gClkLock);
    gTraceNth = 0;
    gOpenMs = nowMs(); gFirstWrite = 1; gSaidSetup = gSaidPrepare = 0;
    if (take) fprintf(stderr, "[jihad-alsa] the player opened %s for playback in %lld ms: the one opened ahead (%lld ms after this library loaded, ready %lld ms before)\n",
                      name, gOpenMs - t, t - gLoadMs, t - readyMs);
    else fprintf(stderr, "[jihad-alsa] the player opened %s for playback in %lld ms (mode %d%s)\n", name, gOpenMs - t, mode,
                 stale ? "; the one opened ahead had waited too long and was closed"
                       : video ? "; the hardware video decoder is open: the real open, the one opened ahead kept" : "");
    traceCall(*pcm, "open", r);
  } else if (stream == 0) {
    fprintf(stderr, "[jihad-alsa] the player opened %s for playback: result %d in %lld ms\n", name ? name : "(null)", r, nowMs() - t);
  }
  return r;
}

int snd_pcm_hw_params(snd_pcm_t* pcm, snd_pcm_hw_params_t* p) {
  int (*f)(snd_pcm_t*, snd_pcm_hw_params_t*) = real("snd_pcm_hw_params");
  if (!f) return -1;
  const long long t = nowMs();
  const int r = f(pcm, p);
  if (!gSaidSetup++) fprintf(stderr, "[jihad-alsa] its setup took %lld ms, %lld ms after the open (result %d)\n", nowMs() - t, t - gOpenMs, r);
  return r;
}

int snd_pcm_prepare(snd_pcm_t* pcm) {
  int (*f)(snd_pcm_t*) = real("snd_pcm_prepare");
  if (!f) return -1;
  const long long t = nowMs();
  const int r = f(pcm);
  if (!gSaidPrepare++) fprintf(stderr, "[jihad-alsa] its prepare took %lld ms, %lld ms after the open (result %d)\n", nowMs() - t, t - gOpenMs, r);
  traceCall(pcm, "prepare", r);
  return r;
}

// THE TRACE (a measurement's switch, off unless asked: JIHAD_FLASH_ALSA_TRACE in the environment, else the file
// /media/internal/.jihad-flash-alsa-trace holding 1). What the player hands the "flash" stream, each half second it
// writes in: the writes, their frames, the loudest sample (signed 16-bit) and the last write's result; and each
// prepare, drop and close with its time. It answers "did the player make the sound" apart from "was the sound heard"
// (T-584: the piano's first note). Times are ms after this library loaded.
static int traceOn(void) {
  static int on = -1;
  if (on >= 0) return on;
  on = 0;
  const char* e = getenv("JIHAD_FLASH_ALSA_TRACE");
  if (e && *e) on = atoi(e) != 0;
  else {
    FILE* f = fopen("/media/internal/.jihad-flash-alsa-trace", "r");
    if (f) { int v; if (fscanf(f, "%d", &v) == 1) on = v != 0; fclose(f); }
  }
  return on;
}
static long long gTraceWinMs; static unsigned long gTraceWrites, gTraceFrames; static int gTracePeak; static long gTraceLast;
// the window so far, said: when the next one begins, and before a drop or a close (a short sound's only window)
// T-584 (2026-12-02): and the device's own delay (the real snd_pcm_delay, before this shim's answer) and the video lead's
// line, in ms, with the wall clock: an H.264 clip's first event comes 47-206 ms late against the clip's steady +30
// (probe54-56), the stream's start; Codex: measure the sound's clock first. In the player's own stream call (this is
// only called from its writes, prepares, drops and closes), so the stream is not touched from another thread.
static void traceFlush(void) {
  if (!gTraceWrites) return;
  long devMs = -1, lineMs = -1;
  if (gFlashPcm) {
    static int (*dl)(snd_pcm_t*, snd_pcm_sframes_t*);
    if (!dl) dl = (int (*)(snd_pcm_t*, snd_pcm_sframes_t*))real("snd_pcm_delay");
    snd_pcm_sframes_t d = 0;
    if (dl && dl(gFlashPcm, &d) == 0 && gRate) devMs = (long)((long long)d * 1000 / gRate);
  }
  if (gLinePcm) {
    static ssize_t (*tb)(snd_pcm_t*, snd_pcm_sframes_t);
    if (!tb) tb = (ssize_t (*)(snd_pcm_t*, snd_pcm_sframes_t))real("snd_pcm_frames_to_bytes");
    const ssize_t fb = tb ? tb(gLinePcm, 1) : 0;
    if (fb > 0 && gRate) lineMs = (long)((long long)(gLineLen / (size_t)fb) * 1000 / gRate);
  }
  struct timeval tv; gettimeofday(&tv, NULL);
  fprintf(stderr, "[jihad-alsa] trace +%lld ms: %lu writes, %lu frames taken, loudest %d, last result %ld; the device's delay %ld ms, the lead's line %ld ms, at %lld\n",
          gTraceWinMs - gLoadMs, gTraceWrites, gTraceFrames, gTracePeak, gTraceLast, devMs, lineMs,
          (long long)tv.tv_sec * 1000 + tv.tv_usec / 1000);
  gTraceWrites = gTraceFrames = 0; gTracePeak = 0;
}
static long gLastAnswer;   // the last delay told to the player, in frames (snd_pcm_delay)
static void traceCall(snd_pcm_t* pcm, const char* what, int r) {
  if (traceOn() && pcm && pcm == gFlashPcm) {
    traceFlush();
    struct timeval tv; gettimeofday(&tv, NULL);
    fprintf(stderr, "[jihad-alsa] trace +%lld ms: %s (result %d); %lld frames written, the last delay told %ld frames, at %lld\n",
            nowMs() - gLoadMs, what, r, gWritten, gLastAnswer, (long long)tv.tv_sec * 1000 + tv.tv_usec / 1000);
  }
}
static void traceWrite(snd_pcm_t* pcm, const void* buf, snd_pcm_uframes_t n, snd_pcm_sframes_t r) {
  static ssize_t (*toBytes)(snd_pcm_t*, snd_pcm_sframes_t);
  if (pcm != gFlashPcm) return;
  if (!toBytes) toBytes = (ssize_t (*)(snd_pcm_t*, snd_pcm_sframes_t))real("snd_pcm_frames_to_bytes");
  const long long t = nowMs();
  if (gTraceWrites && t - gTraceWinMs >= 250) traceFlush();   // a quarter second (T-584: the stream's start)
  if (!gTraceWrites) gTraceWinMs = t;
  const ssize_t bytes = toBytes && buf ? toBytes(pcm, (snd_pcm_sframes_t)n) : 0;
  const short* sm = (const short*)buf;
  for (ssize_t i = 0; i < bytes / 2; ++i) { const int v = sm[i] < 0 ? -(int)sm[i] : sm[i]; if (v > gTracePeak) gTracePeak = v; }
  // a stream's first 240 writes, each: its frames, the result, its loudest sample (T-584, 2026-12-05: whether the
  // player's silence before its sound, written while it has none ready, shows in the sizes of its writes)
  if (gTraceNth < 240) {
    int pk = 0;
    for (ssize_t i = 0; i < bytes / 2; ++i) { const int v = sm[i] < 0 ? -(int)sm[i] : sm[i]; if (v > pk) pk = v; }
    fprintf(stderr, "[jihad-alsa] trace write %d: %lu frames, result %ld, loudest %d, +%lld ms\n", gTraceNth, (unsigned long)n, (long)r, pk, t - gLoadMs);
    ++gTraceNth;
  }
  // a sound's onset in what the player writes (T-584, 2026-12-05: where in the frames written a clip's beep begins, to
  // tell silence the player wrote before its sound from time the sound spent after the write): the first sample over
  // 2000 after 100 ms with none over 2000 (an MP3's echo before a beep is over 200: probe64 said no onset), said with
  // the frames written before this write and the wall clock
  static long long quietFrames = 1 << 20;
  const ssize_t fb = toBytes ? toBytes(pcm, 1) : 0;
  if (fb > 0 && bytes > 0) {
    const int ch = (int)(fb / 2);
    for (ssize_t i = 0; i < bytes / 2; ++i) {
      const int v = sm[i] < 0 ? -(int)sm[i] : sm[i];
      if (v > 2000 && quietFrames > (long long)gRate / 10) {
        struct timeval tv; gettimeofday(&tv, NULL);
        fprintf(stderr, "[jihad-alsa] trace onset at frame %lld (%lld written before this write of %lu), at %lld\n",
                gWritten - (r > 0 ? (long long)r : 0) + (long long)(i / (ch ? ch : 1)), gWritten - (r > 0 ? (long long)r : 0), (unsigned long)n,
                (long long)tv.tv_sec * 1000 + tv.tv_usec / 1000);
      }
      if (v > 2000) quietFrames = 0; else if (ch && i % ch == 0) ++quietFrames;
    }
  }
  ++gTraceWrites; gTraceFrames += r > 0 ? (unsigned long)r : 0; gTraceLast = (long)r;
}

// THE SOUND'S CLOCK FOR THE PICTURES' SIDE (T-584, 2026-12-05). The hardware video decoder's shim (JihadOmxShim.c, in
// this process, on other threads) lays each picture against the sound: jihad_alsa_clock gives the last reading taken
// in the player's own stream calls (ALSA's stream calls are not thread-safe, so no other thread asks the device):
// when (CLOCK_MONOTONIC, us), the frames the player's "flash" stream has taken since its open, the device's own delay
// in frames (the real snd_pcm_delay, before this shim's answer), the lead's line in frames, the rate. A reading is
// taken at each delay the player reads, and at each write once somebody has asked (not before: a game's sounds pay
// nothing for it). Returns -1 while there is no stream or no reading.

static void clockNote(snd_pcm_t* pcm, long long dev) {
  static ssize_t (*tb)(snd_pcm_t*, snd_pcm_sframes_t);
  if (!tb) tb = (ssize_t (*)(snd_pcm_t*, snd_pcm_sframes_t))real("snd_pcm_frames_to_bytes");
  long long line = 0;
  if (gLinePcm == pcm && tb) { const ssize_t fb = tb(pcm, 1); if (fb > 0) line = (long long)(gLineLen / (size_t)fb); }
  struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
  pthread_mutex_lock(&gClkLock);
  gClkUs = (long long)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
  gClkWritten = gWritten; gClkDev = dev; gClkLine = line;
  pthread_mutex_unlock(&gClkLock);
}

__attribute__((visibility("default"))) int jihad_alsa_clock(long long* out) {
  if (!out) return -1;
  pthread_mutex_lock(&gClkLock);
  gClkAsked = 1;
  const int have = gFlashPcm && gClkDev >= 0;
  out[0] = gClkUs; out[1] = gClkWritten; out[2] = gClkDev; out[3] = gClkLine; out[4] = gRate; out[5] = 0;
  pthread_mutex_unlock(&gClkLock);
  return have ? 0 : -1;
}

// THE WRITTEN CLOCK (T-584, 2026-12-05). The device's reported delay is no clock for a picture: through the pulse
// plugin it reads 210 ms in a stream's first second, 40-64 at two seconds and climbs to 125 by six, while the sync
// events of those seconds show the sound heard 100 and 50 ms later than it says (probe59, drift.py); the frames the
// player has written run steadily against the wall clock from the start (written less wall: 92 +- 8 ms a whole clip),
// because the player keeps the capped buffer full and the device plays at its own even rate. So the sound's clock for
// the pictures' gate (JihadOmxShim.c) is the wall clock, set by the frames written: each write gives one reading,
// "now less the time the frames written so far take to play", which is lowest when the buffer has just been filled and
// higher by the time the player was late with a write; the lowest of the last WC_N readings (some 1.7 s) is the
// clock's zero: the monotonic time at which the stream's first frame was written into a full buffer, as it were. A
// stall shorter than the buffer leaves it alone (the device plays on); a real gap moves it within those 1.7 s. A
// stream's open starts it anew (the generation counts those: a pause closes the stream and a resume opens another).
// jihad_alsa_wclock (eight numbers): [0] the zero (CLOCK_MONOTONIC us), [1] the generation, [2] the lead's line in us,
// [3] when the last write came (us), [4] the readings so far, [5] the rate, [6] the frames a stream had taken when it
// was dropped or closed and [7] that stream's generation (a pause closes the stream, a resume opens another, and the
// player's mixer goes on from the 1024-frame chunk it had written up to: probe68, six runs of six). Returns -1 while
// there is no stream or no reading. THE CALLER'S ARRAY HOLDS EIGHT.
static void wclockWrite(snd_pcm_t* pcm) {
  if (!gRate) return;
  struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
  const long long now = (long long)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
  const long long e = now - gWritten * 1000000LL / (long long)gRate;
  pthread_mutex_lock(&gClkLock);
  // no write for longer than the device holds sound: it ran dry (the player waited for data: probe69's fifth run, 0.7
  // and 1.6 s without a write in a clip's first seconds), the sound goes on that much later, and the readings before
  // the gap are another clock's: begun anew (left to the lowest of 64 it stayed wrong for 1.7 s after each gap). The
  // gap that tells: the buffer's cap and 40 ms (what the device holds beyond it), 150 ms with no cap
  if (gWcCount && now - gWcLastUs > (capUs() > 0 ? capUs() + 40000 : 150000)) gWcCount = 0;
  gWcRing[gWcCount % WC_N] = e; ++gWcCount;
  const int n = gWcCount < WC_N ? gWcCount : WC_N;
  long long m = gWcRing[0];
  for (int i = 1; i < n; ++i) if (gWcRing[i] < m) m = gWcRing[i];
  gWcMinUs = m; gWcLastUs = now;
  pthread_mutex_unlock(&gClkLock);
  (void)pcm;
}

__attribute__((visibility("default"))) int jihad_alsa_wclock(long long* out) {
  if (!out) return -1;
  pthread_mutex_lock(&gClkLock);
  gClkAsked = 1;
  const int have = gFlashPcm && gWcCount > 0;
  out[0] = gWcMinUs; out[1] = gWcGen; out[2] = gClkLine * 1000000LL / (long long)(gRate ? gRate : 44100);
  out[3] = gWcLastUs; out[4] = gWcCount; out[5] = gRate; out[6] = gPrevWritten; out[7] = gPrevGen;
  pthread_mutex_unlock(&gClkLock);
  return have ? 0 : -1;
}

static void clockWrite(snd_pcm_t* pcm, snd_pcm_sframes_t r) {
  if (pcm != gFlashPcm) return;
  if (r > 0) gWritten += r;
  if (!gClkAsked) return;
  if (r > 0) wclockWrite(pcm);
  static int (*dl)(snd_pcm_t*, snd_pcm_sframes_t*);
  if (!dl) dl = (int (*)(snd_pcm_t*, snd_pcm_sframes_t*))real("snd_pcm_delay");
  snd_pcm_sframes_t d = 0;
  if (dl && dl(pcm, &d) == 0) clockNote(pcm, d < 0 ? 0 : d);
}

// A STREAM'S FIRST WRITES PACED (T-584, 2026-12-06, probe87, probe89; a measurement's switch, OFF by default): The player's sound thread writes
// its first three or four periods in one burst (15 to 30 ms) and then waits 55 to 70 ms for room; its stream's sound
// joins the mix at the third 1024-frame chunk when it is decoded inside the burst and at the sixth or seventh when
// it is not: 70 or 93 ms of silence more, in about one start of three in Mochi and Mojo, which the gate reads only 12
// to 14 s in. With the first writes let through no faster than they play, each chunk is mixed as the one before it
// goes, and the sound should join at the first chunk after it is decoded: a start's spread one chunk, not three or
// four. probe87: paced 25 ms apart, eight starts of eight in Mochi and Mojo had the usual onset (48278) and every
// event in the bar; the same daemon without it, one start of four had three chunks more and stayed 71 to 149 ms late
// (its player's own clock did not know of it either, so neither of the gate's readers could tell it). But probe89,
// the pace on by default: four starts of twenty with 8 to 10 chunks more (190 to 280 ms late for their first seconds)
// where no start of some 130 traced without it ever had more than 4: rarer silences, much larger. Off again. The file
// /media/internal/.jihad-flash-alsa-pace-ms (else JIHAD_FLASH_ALSA_PACE_MS; else 0: off): the ms between the
// starts of a stream's first writes, under the gate only; .jihad-flash-alsa-pace-n (else 8): how many writes.
static int gPaceMs = -1, gPaceMax = 8, gPaceN = 0;
static long long gPaceNextMs = 0;
static void paceWrite(snd_pcm_t* pcm, int first) {
  if (pcm != gFlashPcm) return;
  if (first) {
    gPaceMs = 0; gPaceN = 0; gPaceMax = 8;   // off by default again since probe89 (below); the knobs turn it on
    const char* e = getenv("JIHAD_FLASH_ALSA_PACE_MS");
    if (e && *e) gPaceMs = atoi(e);
    else { FILE* f = fopen("/media/internal/.jihad-flash-alsa-pace-ms", "r"); if (f) { int v; if (fscanf(f, "%d", &v) == 1 && v >= 0 && v <= 200) gPaceMs = v; fclose(f); } }
    FILE* g = fopen("/media/internal/.jihad-flash-alsa-pace-n", "r");
    if (g) { int v; if (fscanf(g, "%d", &v) == 1 && v >= 1 && v <= 64) gPaceMax = v; fclose(g); }
    if (gPaceMs > 0 && !gateOn()) gPaceMs = 0;
    gPaceNextMs = nowMs() + gPaceMs;
    if (gPaceMs > 0) fprintf(stderr, "[jihad-alsa] this stream's first %d writes are paced %d ms apart\n", gPaceMax, gPaceMs);
    return;
  }
  if (gPaceMs <= 0 || gPaceN >= gPaceMax) return;
  const long long now = nowMs();
  if (now < gPaceNextMs) usleep((useconds_t)(gPaceNextMs - now) * 1000);
  gPaceNextMs = (now > gPaceNextMs ? now : gPaceNextMs) + gPaceMs;
  ++gPaceN;
}

snd_pcm_sframes_t snd_pcm_writei(snd_pcm_t* pcm, const void* buf, snd_pcm_uframes_t n) {
  if (!gFirstWrite) {
    paceWrite(pcm, 0);
    const snd_pcm_sframes_t w = writeiInner(pcm, buf, n);
    clockWrite(pcm, w);
    if (traceOn()) traceWrite(pcm, buf, n, w);
    return w;
  }
  gFirstWrite = 0;
  paceWrite(pcm, 1);
  const long long t = nowMs();
  const snd_pcm_sframes_t r = writeiInner(pcm, buf, n);
  clockWrite(pcm, r);
  fprintf(stderr, "[jihad-alsa] its first write came %lld ms after the open and held the player %lld ms (%lu frames, result %ld)\n",
          t - gOpenMs, nowMs() - t, (unsigned long)n, (long)r);
  if (traceOn()) traceWrite(pcm, buf, n, r);
  return r;
}

int snd_pcm_drop(snd_pcm_t* pcm) {
  int (*f)(snd_pcm_t*) = real("snd_pcm_drop");
  if (pcm && pcm == gFlashPcm && gWritten) { pthread_mutex_lock(&gClkLock); gPrevWritten = gWritten; gPrevGen = gWcGen; pthread_mutex_unlock(&gClkLock); }
  lineEnd(pcm, "the stream dropped");
  const int r = f ? f(pcm) : -1;
  traceCall(pcm, "drop", r);
  return r;
}

int snd_pcm_close(snd_pcm_t* pcm) {
  int (*f)(snd_pcm_t*) = real("snd_pcm_close");
  if (pcm && pcm == gFlashPcm) {
    pthread_mutex_lock(&gClkLock);
    if (gWritten && gPrevGen != gWcGen) { gPrevWritten = gWritten; gPrevGen = gWcGen; }   // closed without a drop
    gClkAsked = 0;   // the next stream pays for its readings only when somebody asks again (a game's sounds: nothing)
    pthread_mutex_unlock(&gClkLock);
  }
  lineEnd(pcm, "the stream closed");
  gLeadUs = -1;   // the knob read again for the next stream
  const int r = f ? f(pcm) : -1;
  traceCall(pcm, "close", r);   // the handle only compared, never used
  if (pcm && pcm == gFlashPcm) { gFlashPcm = NULL; preStart(); }   // its next "flash" stream finds one opened ahead too
  return r;
}

// (Tried and dropped, T-584 probe79: under the gate the player told one steady delay, 65 ms, from the stream's start,
// so that its own clock would stand still from the first second. It hands its pictures in 90 to 200 ms earlier then,
// the gate runs out of buffers (207 and 540 pictures of 716 sent early in two runs of six) and the sync is worse.)
// Tried again and dropped again (probe85, 125 ms, where the player's own reading settles, the gate holding 16
// pictures): the phase's edge wandered from 4 to 32 ms and decided nothing, the floor read 54 to 170 ms low in usual
// starts and took chunks off that were not there; three runs of four failed. The switch is out.)
int snd_pcm_delay(snd_pcm_t* pcm, snd_pcm_sframes_t* d) {
  // looked up once: the player may ask at every write (the others are asked once a stream)
  static int (*f)(snd_pcm_t*, snd_pcm_sframes_t*);
  if (!f) f = (int (*)(snd_pcm_t*, snd_pcm_sframes_t*))real("snd_pcm_delay");
  if (!f) return -1;
  static unsigned long calls;
  int r = f(pcm, d);
  ++calls;
  if (r >= 0 && d) {
    const long asked = *d, off = (long)((unsigned long long)delayOffUs() * gRate / 1000000ULL);
    if (pcm == gFlashPcm) clockNote(pcm, asked < 0 ? 0 : asked);
    if (off) *d = (*d > off || delayNeg()) ? *d - off : 0;
    if (pcm == gFlashPcm) gLastAnswer = (long)*d;
    if (calls == 1 || calls == 1000)
      fprintf(stderr, "[jihad-alsa] the player's delay read (%lu calls): %ld frames, given %ld (%ld ms off)\n", calls, asked, *d, gDelayOffUs / 1000);
  }
  return r;
}

// a start threshold above the buffer would never start the stream; one at the old buffer's size starts it only full
int snd_pcm_sw_params_set_start_threshold(snd_pcm_t* pcm, snd_pcm_sw_params_t* p, snd_pcm_uframes_t val) {
  int (*f)(snd_pcm_t*, snd_pcm_sw_params_t*, snd_pcm_uframes_t) = real("snd_pcm_sw_params_set_start_threshold");
  if (!f) return -1;
  long cap = capUs();
  snd_pcm_uframes_t capFrames = (snd_pcm_uframes_t)((unsigned long long)cap * gRate / 1000000ULL);
  // and never above the buffer the device gave: "near" may give less than the cap, and a threshold over the buffer
  // never starts the stream by itself
  if (gBufFrames && capFrames > gBufFrames) capFrames = gBufFrames;
  if (cap > 0 && val > capFrames) { say(2, "a start threshold of frames", val, capFrames); val = capFrames; }
  return f(pcm, p, val);
}
