// Copyright 2026 NotAlexNoyle. Apache-2.0.
//
// omx-probe.c -- T-594 (cavekit-device-headroom.md R4): can a process like the daemon decode H.264 on the TouchPad's
// hardware decoder through OpenMAX IL, and at what cost? Loads the device's OMX core, lists its components, opens the
// AVC decoder, feeds it an Annex-B stream one access unit a buffer (SPS/PPS as codec config) and counts the decoded
// pictures it hands back; prints the wall time, the pictures a second, and this process's CPU time over the decode
// (the component's own threads run in this process, so their time counts; a separate media server's would not).
//
//   omx-probe [--list] CORE.so COMPONENT WIDTH HEIGHT FILE.h264
//     e.g. omx-probe /usr/lib/libOmxCore.so OMX.qcom.video.decoder.avc 640 360 /media/internal/clip30h264-360.h264
//   Run as the daemon runs: ./ld-2.23.so --library-path <hl>:/usr/lib:/lib ./omx-probe ...   (build.sh beside it)
//
// One line per event of note, then "RESULT frames=N wall_ms=W fps=F cpu_ms=C cpu_pct=P" (cpu_pct of one core).
//
// T-695 (2026-12-05), each by its environment variable:
//   OMX_PROBE_FORMAT=0x15       the output's colour format asked (0x15: linear NV12)
//   OMX_PROBE_PTS=FILE          each access unit's presentation time in us, one a line in the stream's (decode) order
//                               (a stream with B pictures: are the pictures out in display order, each with its own time?)
//   OMX_PROBE_DUMP=PREFIX and OMX_PROBE_DUMP_AT=N1,N2,..   those pictures out (counted from 1) written as they come,
//                               PREFIX-N.raw, with a line of their time, offset and length
//   OMX_PROBE_COPY=1            every picture copied out of the decoder's buffer, timed (is the mapping cached?)
//   OMX_PROBE_FLUSH_AT=N        after N access units both ports flushed, timed, then on from the next key picture
//                               (the headers sent again before it): a seek without a new component
#include <dlfcn.h>
#include <errno.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/time.h>
#include "OMX_Core.h"
#include "OMX_Component.h"
#include "OMX_Video.h"

#define INIT(x) do { memset(&(x), 0, sizeof(x)); (x).nSize = sizeof(x); (x).nVersion.s.nVersionMajor = 1; \
                     (x).nVersion.s.nVersionMinor = 1; (x).nVersion.s.nRevision = 2; (x).nVersion.s.nStep = 0; } while (0)
#define MAXBUF 64

typedef OMX_ERRORTYPE (*InitFn)(void);
typedef OMX_ERRORTYPE (*DeinitFn)(void);
typedef OMX_ERRORTYPE (*EnumFn)(OMX_STRING, OMX_U32, OMX_U32);
typedef OMX_ERRORTYPE (*GetHandleFn)(OMX_HANDLETYPE*, OMX_STRING, OMX_PTR, OMX_CALLBACKTYPE*);
typedef OMX_ERRORTYPE (*FreeHandleFn)(OMX_HANDLETYPE);

static pthread_mutex_t mu = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cv = PTHREAD_COND_INITIALIZER;
static OMX_BUFFERHEADERTYPE* inFree[MAXBUF]; static int nInFree;      // input buffers the component gave back
static OMX_BUFFERHEADERTYPE* outDone[MAXBUF]; static int nOutDone;    // output buffers filled
static int cmdDone[8];             // OMX_CommandStateSet completions by state, port disable/enable counts
static int portChanged, sawEos, errors, pictures;
static int disabling;              // the output port is being disabled for its reconfiguration: its buffers are freed, not queued
static OMX_U32 outPort = 1, inPort = 0;
static int flushDone;              // OMX_CommandFlush completions (one a port)
#define MAXTS 8192
static long long outTs[MAXTS]; static int nOutTs, outOfOrder;   // the pictures' times as they came out
static const char* dumpPrefix; static int dumpAt[16], nDumpAt;
static int copyOn; static uint8_t* copyBuf; static size_t copyCap; static double copyMs, copyBytes;
static double firstPictureMs;

static double now_ms(void) { struct timeval tv; gettimeofday(&tv, NULL); return tv.tv_sec * 1e3 + tv.tv_usec / 1e3; }
static double cpu_ms(void) {
  struct rusage ru; getrusage(RUSAGE_SELF, &ru);
  return (ru.ru_utime.tv_sec + ru.ru_stime.tv_sec) * 1e3 + (ru.ru_utime.tv_usec + ru.ru_stime.tv_usec) / 1e3;
}

static OMX_ERRORTYPE onEvent(OMX_HANDLETYPE h, OMX_PTR app, OMX_EVENTTYPE e, OMX_U32 d1, OMX_U32 d2, OMX_PTR data) {
  (void)h; (void)app; (void)data;
  pthread_mutex_lock(&mu);
  if (e == OMX_EventCmdComplete && d1 == OMX_CommandStateSet && d2 < 8) cmdDone[d2]++;
  else if (e == OMX_EventCmdComplete && d1 == OMX_CommandPortDisable) cmdDone[6]++;
  else if (e == OMX_EventCmdComplete && d1 == OMX_CommandPortEnable) cmdDone[7]++;
  else if (e == OMX_EventCmdComplete && d1 == OMX_CommandFlush) flushDone++;
  else if (e == OMX_EventPortSettingsChanged) { if (d1 == outPort && (d2 == 0 || d2 == OMX_IndexParamPortDefinition)) portChanged = 1; printf("event: port settings changed (port %lu, %lx)\n", (unsigned long)d1, (unsigned long)d2); }
  else if (e == OMX_EventBufferFlag && (d2 & OMX_BUFFERFLAG_EOS)) sawEos = 1;
  else if (e == OMX_EventError) { errors++; printf("event: error 0x%lx (%lu)\n", (unsigned long)d1, (unsigned long)d2); }
  pthread_cond_broadcast(&cv);
  pthread_mutex_unlock(&mu);
  return OMX_ErrorNone;
}
static OMX_ERRORTYPE onEmptyDone(OMX_HANDLETYPE h, OMX_PTR app, OMX_BUFFERHEADERTYPE* b) {
  (void)h; (void)app;
  pthread_mutex_lock(&mu); if (nInFree < MAXBUF) inFree[nInFree++] = b; pthread_cond_broadcast(&cv); pthread_mutex_unlock(&mu);
  return OMX_ErrorNone;
}
static OMX_ERRORTYPE onFillDone(OMX_HANDLETYPE h, OMX_PTR app, OMX_BUFFERHEADERTYPE* b) {
  (void)h; (void)app;
  int nth = 0;
  pthread_mutex_lock(&mu);
  if (b->nFilledLen > 0) {
    nth = ++pictures;
    if (pictures == 1) firstPictureMs = now_ms();
    if (nOutTs && (long long)b->nTimeStamp < outTs[nOutTs - 1]) outOfOrder++;
    if (nOutTs < MAXTS) outTs[nOutTs++] = (long long)b->nTimeStamp;
  }
  pthread_mutex_unlock(&mu);
  // (the callbacks come one at a time: what follows runs outside the lock, on the component's thread)
  if (nth && copyOn) {
    if (copyCap < b->nFilledLen) { free(copyBuf); copyBuf = (uint8_t*)malloc(b->nFilledLen); copyCap = copyBuf ? b->nFilledLen : 0; }
    if (copyBuf) { const double t = now_ms(); memcpy(copyBuf, b->pBuffer + b->nOffset, b->nFilledLen); copyMs += now_ms() - t; copyBytes += b->nFilledLen; }
  }
  if (nth && dumpPrefix) for (int i = 0; i < nDumpAt; i++) if (dumpAt[i] == nth) {
    char path[512]; snprintf(path, sizeof path, "%s-%d.raw", dumpPrefix, nth);
    FILE* o = fopen(path, "wb");
    if (o) { fwrite(b->pBuffer + b->nOffset, 1, b->nFilledLen, o); fclose(o); }
    printf("picture %d: time %lld us, offset %lu, %lu B of %lu, flags 0x%lx%s\n", nth, (long long)b->nTimeStamp, (unsigned long)b->nOffset,
           (unsigned long)b->nFilledLen, (unsigned long)b->nAllocLen, (unsigned long)b->nFlags, o ? ", written" : ", NOT written");
  }
  pthread_mutex_lock(&mu);
  if (b->nFlags & OMX_BUFFERFLAG_EOS) sawEos = 1;
  if (nOutDone < MAXBUF) outDone[nOutDone++] = b;
  pthread_cond_broadcast(&cv); pthread_mutex_unlock(&mu);
  return OMX_ErrorNone;
}

// under mu: the filled pictures handed back to the decoder, never once its output port has changed (Atlas's gst-omx
// patch, 2026-07: the component goes on filling buffers given back after the event, and they leak its pmem: above 320
// rows the reallocation then fails with OMX_ErrorInsufficientResources)
static void giveBackLocked(OMX_HANDLETYPE h) {
  while (nOutDone && !portChanged && !disabling) {
    OMX_BUFFERHEADERTYPE* o = outDone[--nOutDone];
    pthread_mutex_unlock(&mu); o->nFilledLen = 0; o->nFlags = 0; OMX_FillThisBuffer(h, o); pthread_mutex_lock(&mu);
  }
}

static int waitFor(int* counter, int want, int ms) {   // under no lock; returns 1 when *counter reached want
  struct timespec ts; struct timeval tv; gettimeofday(&tv, NULL);
  ts.tv_sec = tv.tv_sec + ms / 1000; ts.tv_nsec = tv.tv_usec * 1000 + (ms % 1000) * 1000000L;
  if (ts.tv_nsec >= 1000000000L) { ts.tv_sec++; ts.tv_nsec -= 1000000000L; }
  pthread_mutex_lock(&mu);
  while (*counter < want) if (pthread_cond_timedwait(&cv, &mu, &ts) == ETIMEDOUT) break;
  int ok = *counter >= want; pthread_mutex_unlock(&mu); return ok;
}

// the next NAL unit at or after *pos: its payload start (after the start code) and the next start code's position
static int nextNal(const uint8_t* d, size_t n, size_t* pos, size_t* start, size_t* end) {
  size_t i = *pos;
  while (i + 3 <= n && !(d[i] == 0 && d[i + 1] == 0 && (d[i + 2] == 1 || (i + 3 < n && d[i + 2] == 0 && d[i + 3] == 1)))) i++;
  if (i + 3 > n) return 0;
  size_t s = i + (d[i + 2] == 1 ? 3 : 4);
  size_t j = s;
  while (j + 3 <= n && !(d[j] == 0 && d[j + 1] == 0 && (d[j + 2] == 1 || (j + 3 < n && d[j + 2] == 0 && d[j + 3] == 1)))) j++;
  if (j + 3 > n) j = n;
  *start = i; *end = j; *pos = j; (void)s;
  return 1;
}

// The decoder's output port changed (its real size, its buffer count and size, read from the stream's headers): the
// port disabled, its buffers freed as the component gives them back, its new definition read, the port enabled with
// buffers of the new size, and those given to the decoder (OpenMAX IL 1.1.2, 3.4.4.1). Returns the new count, or -1.
static int reconfigure(OMX_HANDLETYPE h, OMX_BUFFERHEADERTYPE** ob, int nob) {
  pthread_mutex_lock(&mu); disabling = 1; const int enabledBefore = cmdDone[7], disabledBefore = cmdDone[6]; pthread_mutex_unlock(&mu);
  OMX_SendCommand(h, OMX_CommandPortDisable, outPort, NULL);
  // every output buffer is freed: those the probe holds now and those the component gives back while the port goes
  int freed = 0; const double until = now_ms() + 10000;
  int held[MAXBUF]; memset(held, 0, sizeof held);
  while (freed < nob && now_ms() < until) {
    pthread_mutex_lock(&mu);
    while (nOutDone) { OMX_BUFFERHEADERTYPE* o = outDone[--nOutDone];
      for (int i = 0; i < nob; i++) if (ob[i] == o && !held[i]) { held[i] = 1; pthread_mutex_unlock(&mu); OMX_FreeBuffer(h, outPort, o); freed++; pthread_mutex_lock(&mu); } }
    struct timespec ts; struct timeval tv; gettimeofday(&tv, NULL); ts.tv_sec = tv.tv_sec; ts.tv_nsec = tv.tv_usec * 1000 + 200000000L;
    if (ts.tv_nsec >= 1000000000L) { ts.tv_sec++; ts.tv_nsec -= 1000000000L; }
    if (freed < nob) pthread_cond_timedwait(&cv, &mu, &ts);
    pthread_mutex_unlock(&mu);
  }
  // a buffer the component still holds is not freed under it: the probe stops there and says so
  if (freed < nob) { printf("FAIL the output port's disable: %d of %d buffers given back in 10 s\n", freed, nob); return -1; }
  if (!waitFor(&cmdDone[6], disabledBefore + 1, 5000)) { printf("FAIL the output port did not disable (%d of %d buffers given back)\n", freed, nob); return -1; }
  OMX_PARAM_PORTDEFINITIONTYPE out; INIT(out); out.nPortIndex = outPort;
  OMX_GetParameter(h, OMX_IndexParamPortDefinition, &out);
  printf("output port reconfigured: %lux%lu stride %ld slice %lu, %lu buffers of %lu B, colour format 0x%x (%d given back of %d)\n",
         (unsigned long)out.format.video.nFrameWidth, (unsigned long)out.format.video.nFrameHeight, (long)out.format.video.nStride,
         (unsigned long)out.format.video.nSliceHeight, (unsigned long)out.nBufferCountActual, (unsigned long)out.nBufferSize,
         (unsigned)out.format.video.eColorFormat, freed, nob);
  const int n = (int)out.nBufferCountActual;
  if (n > MAXBUF) { printf("FAIL too many output buffers after the change\n"); return -1; }
  OMX_ERRORTYPE sr = OMX_SetParameter(h, OMX_IndexParamPortDefinition, &out);   // ensure-buffer-count-actual (Atlas's gstomx.conf)
  if (sr != OMX_ErrorNone) printf("set the output port's definition back: 0x%x\n", (unsigned)sr);
  OMX_SendCommand(h, OMX_CommandPortEnable, outPort, NULL);
  for (int i = 0; i < n; i++) if (OMX_AllocateBuffer(h, &ob[i], outPort, NULL, out.nBufferSize) != OMX_ErrorNone) { printf("FAIL AllocateBuffer out %d after the change\n", i); return -1; }
  if (!waitFor(&cmdDone[7], enabledBefore + 1, 5000)) { printf("FAIL the output port did not enable\n"); return -1; }
  pthread_mutex_lock(&mu); disabling = 0; portChanged = 0; nOutDone = 0; pthread_mutex_unlock(&mu);
  for (int i = 0; i < n; i++) OMX_FillThisBuffer(h, ob[i]);
  return n;
}

int main(int argc, char** argv) {
  setvbuf(stdout, NULL, _IOLBF, 0);   // every line reaches a file at once (2026-11-11's runs were killed with nothing written)
  int list = 0, a = 1;
  if (argc > 1 && !strcmp(argv[1], "--list")) { list = 1; a = 2; }
  if (argc - a < (list ? 1 : 5)) { fprintf(stderr, "usage: omx-probe [--list] CORE.so COMPONENT WIDTH HEIGHT FILE.h264\n"); return 2; }
  const char* corePath = argv[a];
  void* core = dlopen(corePath, RTLD_NOW | RTLD_GLOBAL);
  if (!core) { printf("FAIL dlopen %s: %s\n", corePath, dlerror()); return 1; }
  InitFn init = (InitFn)dlsym(core, "OMX_Init"); DeinitFn deinit = (DeinitFn)dlsym(core, "OMX_Deinit");
  EnumFn enumc = (EnumFn)dlsym(core, "OMX_ComponentNameEnum");
  GetHandleFn geth = (GetHandleFn)dlsym(core, "OMX_GetHandle"); FreeHandleFn freeh = (FreeHandleFn)dlsym(core, "OMX_FreeHandle");
  if (!init || !geth || !freeh) { printf("FAIL the core lacks OMX_Init/OMX_GetHandle/OMX_FreeHandle\n"); return 1; }
  OMX_ERRORTYPE r = init();
  printf("OMX_Init: 0x%x\n", (unsigned)r);
  if (enumc) for (OMX_U32 i = 0; i < 64; i++) {
    char name[OMX_MAX_STRINGNAME_SIZE];
    if (enumc(name, sizeof name, i) != OMX_ErrorNone) break;
    printf("component %lu: %s\n", (unsigned long)i, name);
  }
  if (list) { if (deinit) deinit(); return 0; }
  const char* comp = argv[a + 1]; const int W = atoi(argv[a + 2]), H = atoi(argv[a + 3]); const char* path = argv[a + 4];
  FILE* f = fopen(path, "rb"); if (!f) { printf("FAIL open %s\n", path); return 1; }
  fseek(f, 0, SEEK_END); size_t n = (size_t)ftell(f); fseek(f, 0, SEEK_SET);
  uint8_t* d = (uint8_t*)malloc(n); if (!d || fread(d, 1, n, f) != n) { printf("FAIL read\n"); return 1; } fclose(f);

  OMX_CALLBACKTYPE cb = { onEvent, onEmptyDone, onFillDone };
  OMX_HANDLETYPE h = NULL;
  r = geth(&h, (OMX_STRING)comp, NULL, &cb);
  if (r != OMX_ErrorNone || !h) { printf("FAIL OMX_GetHandle %s: 0x%x\n", comp, (unsigned)r); return 1; }
  printf("handle: %s\n", comp);
  OMX_PORT_PARAM_TYPE pp; INIT(pp);
  if (OMX_GetParameter(h, OMX_IndexParamVideoInit, &pp) == OMX_ErrorNone) { inPort = pp.nStartPortNumber; outPort = inPort + 1; }
  OMX_PARAM_PORTDEFINITIONTYPE in, out; INIT(in); INIT(out); in.nPortIndex = inPort; out.nPortIndex = outPort;
  OMX_GetParameter(h, OMX_IndexParamPortDefinition, &in);
  in.format.video.nFrameWidth = W; in.format.video.nFrameHeight = (H + 15) & ~15; in.format.video.eCompressionFormat = OMX_VIDEO_CodingAVC;
  r = OMX_SetParameter(h, OMX_IndexParamPortDefinition, &in);
  printf("input port %lu: set %dx%d AVC: 0x%x\n", (unsigned long)inPort, W, H, (unsigned)r);
  OMX_GetParameter(h, OMX_IndexParamPortDefinition, &in);
  OMX_GetParameter(h, OMX_IndexParamPortDefinition, &out);
  out.format.video.nFrameWidth = W; out.format.video.nFrameHeight = H;
  OMX_SetParameter(h, OMX_IndexParamPortDefinition, &out);
  OMX_GetParameter(h, OMX_IndexParamPortDefinition, &out);
  for (OMX_U32 k = 0; k < 16; k++) {
    OMX_VIDEO_PARAM_PORTFORMATTYPE pf; INIT(pf); pf.nPortIndex = outPort; pf.nIndex = k;
    if (OMX_GetParameter(h, OMX_IndexParamVideoPortFormat, &pf) != OMX_ErrorNone) break;
    printf("output format %lu: colour 0x%x\n", (unsigned long)k, (unsigned)pf.eColorFormat);
  }
  long long* pts = NULL; int nPts = 0;
  if (getenv("OMX_PROBE_PTS")) {
    FILE* pf = fopen(getenv("OMX_PROBE_PTS"), "r"); long long v;
    if (pf) { pts = (long long*)malloc(sizeof(long long) * 65536); while (pts && nPts < 65536 && fscanf(pf, "%lld", &v) == 1) pts[nPts++] = v; fclose(pf); }
    printf("presentation times read: %d\n", nPts);
  }
  dumpPrefix = getenv("OMX_PROBE_DUMP");
  if (dumpPrefix && getenv("OMX_PROBE_DUMP_AT")) { char* e = strdup(getenv("OMX_PROBE_DUMP_AT")); for (char* t = strtok(e, ","); t && nDumpAt < 16; t = strtok(NULL, ",")) dumpAt[nDumpAt++] = atoi(t); }
  copyOn = getenv("OMX_PROBE_COPY") != NULL;
  const int flushAt = getenv("OMX_PROBE_FLUSH_AT") ? atoi(getenv("OMX_PROBE_FLUSH_AT")) : 0;
  const char* want = getenv("OMX_PROBE_FORMAT");
  if (want) {
    OMX_VIDEO_PARAM_PORTFORMATTYPE pf; INIT(pf); pf.nPortIndex = outPort; pf.eColorFormat = (OMX_COLOR_FORMATTYPE)strtoul(want, NULL, 0);
    printf("output format asked 0x%x: 0x%x\n", (unsigned)pf.eColorFormat, (unsigned)OMX_SetParameter(h, OMX_IndexParamVideoPortFormat, &pf));
    OMX_GetParameter(h, OMX_IndexParamPortDefinition, &out);
  }
  printf("input: %lu buffers of %lu B; output: %lu buffers of %lu B, colour format 0x%x, stride %ld\n",
         (unsigned long)in.nBufferCountActual, (unsigned long)in.nBufferSize, (unsigned long)out.nBufferCountActual,
         (unsigned long)out.nBufferSize, (unsigned)out.format.video.eColorFormat, (long)out.format.video.nStride);
  OMX_BUFFERHEADERTYPE* ib[MAXBUF]; OMX_BUFFERHEADERTYPE* ob[MAXBUF];
  int nib = (int)in.nBufferCountActual, nob = (int)out.nBufferCountActual;
  if (nib > MAXBUF || nob > MAXBUF) { printf("FAIL too many buffers\n"); return 1; }
  OMX_SendCommand(h, OMX_CommandStateSet, OMX_StateIdle, NULL);
  for (int i = 0; i < nib; i++) if ((r = OMX_AllocateBuffer(h, &ib[i], inPort, NULL, in.nBufferSize)) != OMX_ErrorNone) { printf("FAIL AllocateBuffer in %d: 0x%x\n", i, (unsigned)r); return 1; }
  for (int i = 0; i < nob; i++) if ((r = OMX_AllocateBuffer(h, &ob[i], outPort, NULL, out.nBufferSize)) != OMX_ErrorNone) { printf("FAIL AllocateBuffer out %d: 0x%x\n", i, (unsigned)r); return 1; }
  if (!waitFor(&cmdDone[OMX_StateIdle], 1, 5000)) { printf("FAIL no Idle\n"); return 1; }
  OMX_SendCommand(h, OMX_CommandStateSet, OMX_StateExecuting, NULL);
  if (!waitFor(&cmdDone[OMX_StateExecuting], 1, 5000)) { printf("FAIL no Executing\n"); return 1; }
  printf("executing\n");
  pthread_mutex_lock(&mu); for (int i = 0; i < nib; i++) inFree[nInFree++] = ib[i]; pthread_mutex_unlock(&mu);
  for (int i = 0; i < nob; i++) OMX_FillThisBuffer(h, ob[i]);

  const double t0 = now_ms(), c0 = cpu_ms();
  size_t pos = 0, ns, ne; int fed = 0, configSent = 0; int eosSent = 0;
  uint8_t cfg[1024]; size_t cfgLen = 0; int cfgDone = 0;
  int au = 0, skipped = 0, skipToKey = 0, flushed = 0, picturesAtFlush = 0;   // au: the access units read so far, fed or skipped
  double flushMs = 0, firstAfterFlushMs = 0, flushSentAt = 0;
  while (!eosSent) {
    // the next access unit: non-VCL NALs up to and including one slice (one slice a picture in the probe's clips)
    // (T-695: a picture of several slices is one unit: it ends before the next slice that starts a picture, its
    // first_mb_in_slice 0, or before whatever is not a slice after its slices)
    size_t auStart = (size_t)-1, auEnd = 0; int vcl = 0, idr = 0;
    while (nextNal(d, n, &pos, &ns, &ne)) {
      const size_t hdr = ns + ((d[ns + 2] == 1) ? 3 : 4); const int type = d[hdr] & 0x1f;
      const int slice = type == 1 || type == 5;
      if (vcl && (!slice || (hdr + 1 < n && (d[hdr + 1] & 0x80)))) { pos = ns; break; }
      if (type == 7 || type == 8) { if (!cfgDone && cfgLen + (ne - ns) <= sizeof cfg) { memcpy(cfg + cfgLen, d + ns, ne - ns); cfgLen += ne - ns; } continue; }
      if (auStart == (size_t)-1) auStart = ns;
      auEnd = ne;
      if (slice) { vcl = 1; if (type == 5) idr = 1; }
    }
    if (vcl && cfgLen) cfgDone = 1;
    if (vcl && skipToKey) {
      if (!idr) { au++; skipped++; continue; }
      skipToKey = 0; printf("on from the key picture at unit %d (%d skipped)\n", au, skipped);
    }
    // a free input buffer
    // (an output port change is followed first: the decoder holds its input until its pictures have somewhere to go)
    if (portChanged) { int k = reconfigure(h, ob, nob); if (k < 0) break; nob = k; }
    pthread_mutex_lock(&mu);
    const double waitUntil = now_ms() + 5000;
    while (nInFree == 0 && !errors && !portChanged && now_ms() < waitUntil) {
      struct timespec ts; struct timeval tv; gettimeofday(&tv, NULL); ts.tv_sec = tv.tv_sec; ts.tv_nsec = tv.tv_usec * 1000 + 200000000L;
      if (ts.tv_nsec >= 1000000000L) { ts.tv_sec++; ts.tv_nsec -= 1000000000L; }
      pthread_cond_timedwait(&cv, &mu, &ts);
      giveBackLocked(h);
    }
    if (portChanged && nInFree == 0) { pthread_mutex_unlock(&mu); pos = auStart != (size_t)-1 ? auStart : pos; continue; }
    OMX_BUFFERHEADERTYPE* b = nInFree ? inFree[--nInFree] : NULL;
    pthread_mutex_unlock(&mu);
    if (!b) { printf("STALL no input buffer back in 5 s: fed %d, pictures %d, errors %d\n", fed, pictures, errors); break; }
    b->nOffset = 0; b->nFlags = 0; b->nTimeStamp = (OMX_TICKS)(au < nPts ? pts[au] : (long long)au * 33333);
    if (!configSent && cfgLen) {
      memcpy(b->pBuffer, cfg, cfgLen); b->nFilledLen = cfgLen; b->nFlags = OMX_BUFFERFLAG_CODECCONFIG | OMX_BUFFERFLAG_ENDOFFRAME;
      configSent = 1;
      if (auStart != (size_t)-1) pos = auStart;   // the access unit read ahead goes in the next buffer
    } else if (vcl && auEnd - auStart <= b->nAllocLen) {
      memcpy(b->pBuffer, d + auStart, auEnd - auStart); b->nFilledLen = auEnd - auStart; b->nFlags = OMX_BUFFERFLAG_ENDOFFRAME; fed++; au++;
    } else {
      if (vcl) printf("FAIL an access unit of %lu bytes is larger than the input buffer (%lu): the stream is ended there\n",
                      (unsigned long)(auEnd - auStart), (unsigned long)b->nAllocLen);
      b->nFilledLen = 0; b->nFlags = OMX_BUFFERFLAG_EOS; eosSent = 1;
    }
    if ((r = OMX_EmptyThisBuffer(h, b)) != OMX_ErrorNone) { printf("FAIL EmptyThisBuffer: 0x%x\n", (unsigned)r); break; }
    // give the filled pictures back to the decoder; a port change is reported, not followed (the probe's clip is
    // the size given, as YouTube's formats are)
    pthread_mutex_lock(&mu);
    giveBackLocked(h);
    pthread_mutex_unlock(&mu);
    if (fed && fed % 100 == 0) printf("fed %d, pictures %d\n", fed, pictures);
    if (flushed && !firstAfterFlushMs) { pthread_mutex_lock(&mu); if (pictures > picturesAtFlush) firstAfterFlushMs = now_ms(); pthread_mutex_unlock(&mu); }
    // a seek without a new component: both ports flushed (every buffer comes back, the output's empty), then on from
    // the next key picture with the headers before it
    if (flushAt && !flushed && fed == flushAt && !eosSent) {
      flushed = 1;
      pthread_mutex_lock(&mu); const int before = flushDone, picsBefore = pictures; pthread_mutex_unlock(&mu);
      const double t = flushSentAt = now_ms();
      r = OMX_SendCommand(h, OMX_CommandFlush, OMX_ALL, NULL);
      const int ok = waitFor(&flushDone, before + 2, 5000);
      flushMs = now_ms() - t;
      pthread_mutex_lock(&mu); picturesAtFlush = pictures;
      printf("flush after %d units: sent 0x%x, %s in %.0f ms (%d port(s) done); pictures %d before, %d through it; input buffers back %d, output back %d; last time out %lld us\n",
             fed, (unsigned)r, ok ? "done" : "NOT done", flushMs, flushDone - before, picsBefore, pictures - picsBefore, nInFree, nOutDone,
             nOutTs ? outTs[nOutTs - 1] : -1LL);
      giveBackLocked(h);
      pthread_mutex_unlock(&mu);
      skipToKey = 1; configSent = 0;
      if (!ok) break;
    }
  }
  // drain: until EOS comes out or 5 s pass
  const double tEnd = now_ms() + 5000;
  while (!sawEos && now_ms() < tEnd) {
    if (portChanged) { int k = reconfigure(h, ob, nob); if (k < 0) break; nob = k; }
    pthread_mutex_lock(&mu);
    giveBackLocked(h);
    struct timespec ts = { 0, 0 }; struct timeval tv; gettimeofday(&tv, NULL); ts.tv_sec = tv.tv_sec + 1; ts.tv_nsec = tv.tv_usec * 1000;
    pthread_cond_timedwait(&cv, &mu, &ts);
    pthread_mutex_unlock(&mu);
  }
  const double wall = now_ms() - t0, cpu = cpu_ms() - c0;
  printf("RESULT frames=%d fed=%d wall_ms=%.0f fps=%.1f cpu_ms=%.0f cpu_pct=%.0f eos=%d errors=%d\n", pictures, fed, wall,
         wall > 0 ? pictures * 1000.0 / wall : 0.0, cpu, wall > 0 ? 100.0 * cpu / wall : 0.0, sawEos, errors);
  printf("the first picture %.0f ms after the first unit went in; units read %d, skipped %d\n", firstPictureMs ? firstPictureMs - t0 : -1.0, au, skipped);
  printf("the pictures' times out: %d, %d before the one ahead of it (0: display order, each its own time); the first:", nOutTs, outOfOrder);
  for (int i = 0; i < nOutTs && i < 16; i++) printf(" %lld", outTs[i] / 1000);
  printf(" ms\n");
  if (copyOn && copyMs > 0) printf("copied out: %.1f MB in %.0f ms, %.0f MB/s, %.2f ms a picture\n", copyBytes / 1e6, copyMs, copyBytes / 1e3 / copyMs, copyMs / (pictures ? pictures : 1));
  if (flushed) printf("the flush: %.0f ms; the first picture after it %.0f ms after the flush was sent; pictures after it %d\n", flushMs,
                      firstAfterFlushMs ? firstAfterFlushMs - flushSentAt : -1.0, pictures - picturesAtFlush);
  OMX_SendCommand(h, OMX_CommandStateSet, OMX_StateIdle, NULL);
  waitFor(&cmdDone[OMX_StateIdle], 2, 5000);
  OMX_SendCommand(h, OMX_CommandStateSet, OMX_StateLoaded, NULL);
  for (int i = 0; i < nib; i++) OMX_FreeBuffer(h, inPort, ib[i]);
  for (int i = 0; i < nob; i++) OMX_FreeBuffer(h, outPort, ob[i]);
  waitFor(&cmdDone[OMX_StateLoaded], 1, 5000);
  freeh(h);
  if (deinit) deinit();
  return pictures > 0 ? 0 : 1;
}
