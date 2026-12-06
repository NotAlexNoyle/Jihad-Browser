// Copyright 2026 NotAlexNoyle. Apache-2.0.
// replay.c (T-584): build from this directory: gcc -O1 -w -I../../../third_party/uxp/media/openmax_il/il112 -o /tmp/replay replay.c -ldl -lpthread
//   /tmp/replay probeNN-K-SHELL-omx.txt [x]    (x: the trace lines too)
// host replay of a device trace through the gate's stream-time code (the phase reader): the hand-ins of a real run,
// the written clock rebuilt as the ALSA shim keeps it (the least of reading - written over the last 64 readings)
#define _GNU_SOURCE
#include <time.h>
static long long gFakeUs = 1000000000LL;
int clock_gettime(clockid_t id, struct timespec* ts) { (void)id; ts->tv_sec = gFakeUs / 1000000; ts->tv_nsec = (gFakeUs % 1000000) * 1000; return 0; }
#include "../../../render/goanna/JihadOmxShim.c"
static long long fZero, fRate = 44100, fLastWrite;
static int fakeW(long long* v) { v[0] = fZero; v[1] = 1; v[2] = 440000; v[3] = fLastWrite; v[4] = 100; v[5] = fRate; v[6] = 0; v[7] = -1; return 0; }
int main(int argc, char** argv) {
  gateKnob(); gWclk = fakeW; if (argc > 2) gTrace = stdout;
  FILE* f = fopen(argv[1], "r"); if (!f) return 2;
  static Ctx c; memset(&c, 0, sizeof c); c.gen = -1; c.queued = 1; c.maxHeld = 9; c.h = (OMX_HANDLETYPE)&c; c.phLast = -1;
  char line[1024]; double ring[64]; int rn = 0; long long lastw = -1; int haveClock = 0;
  while (fgets(line, sizeof line, f)) {
    long long wall, mono, ts, len, w = 0, dev, ln, rate = 0, age = 0; char what[16];
    if (sscanf(line, "%lld %lld %15s ts=%lld len=%lld", &wall, &mono, what, &ts, &len) != 5 || strcmp(what, "ETB") || len <= 0) continue;
    const char* s = strstr(line, "snd w=");
    const int snd = s && sscanf(s, "snd w=%lld dev=%lld line=%lld rate=%lld age=%lld", &w, &dev, &ln, &rate, &age) == 5 && rate > 0 && w > 0;
    gFakeUs = mono;
    if (snd) {
      if (w != lastw) { if (rn < 64) ring[rn++] = (double)(mono - age) - w * 1e6 / rate; else { memmove(ring, ring + 1, sizeof(double) * 63); ring[63] = (double)(mono - age) - w * 1e6 / rate; } lastw = w; fLastWrite = mono - age; }
      double m = ring[0]; for (int i = 1; i < rn; ++i) if (ring[i] < m) m = ring[i];
      fZero = (long long)m; fRate = rate; haveClock = 1;
    }
    ++c.etbN;
    if (c.etbN == 2) c.startTs = ts;
    if (c.etbN >= 3) phasePeriod(&c, ts);
    if (c.etbN >= 3 && haveClock) floorNote(&c, ts);
  }
  printf("%s: frame %.3f ms, theta %lld ms, moved %d, phase %s after %d windows\n", argv[1], c.phSkk > 0 ? c.phSkt / c.phSkk : 0, c.thetaUs / 1000, c.moved, c.phDone ? "decided" : "undecided", c.phReads);
  return 0;
}
