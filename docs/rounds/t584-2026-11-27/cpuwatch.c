// Copyright 2026 NotAlexNoyle. Apache-2.0.
// cpuwatch.c (T-584, 2026-12-01; the DEVICE side, cross-compiled): for SECONDS, every 5 ms, whether core 1 is on line
// and core 0's clock, each CHANGE written to OUT with the wall clock in ms: "cpu1 online 0|1 at T" and "cpu0 khz K at
// T". Only files that are safe to read while core 1 hot-plugs: cpu1/online (no cpufreq of core 1's: reading those as
// it goes off line deadlocks the kernel) and cpu0's scaling_cur_freq (core 0 never goes off line).
//   cpuwatch SECONDS OUT
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>
static long long wall(void) { struct timeval tv; gettimeofday(&tv, 0); return (long long)tv.tv_sec * 1000 + tv.tv_usec / 1000; }
static int readint(const char* p, long* v) {
  FILE* f = fopen(p, "r"); if (!f) return 0;
  int ok = fscanf(f, "%ld", v) == 1; fclose(f); return ok;
}
int main(int argc, char** argv) {
  if (argc < 3) return 2;
  const long long end = wall() + atol(argv[1]) * 1000LL;
  FILE* o = fopen(argv[2], "w"); if (!o) return 1;
  long on = -1, khz = -1, v;
  while (wall() < end) {
    if (readint("/sys/devices/system/cpu/cpu1/online", &v) && v != on) { on = v; fprintf(o, "cpu1 online %ld at %lld\n", v, wall()); fflush(o); }
    if (readint("/sys/devices/system/cpu/cpu0/cpufreq/scaling_cur_freq", &v) && v != khz) { khz = v; fprintf(o, "cpu0 khz %ld at %lld\n", v, wall()); fflush(o); }
    usleep(5000);
  }
  fprintf(o, "END\n"); fclose(o);
  return 0;
}
