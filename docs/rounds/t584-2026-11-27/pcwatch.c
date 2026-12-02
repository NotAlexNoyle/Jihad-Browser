// Copyright 2026 NotAlexNoyle. Apache-2.0.
// pcwatch.c (T-584, 2026-12-01; the DEVICE side, cross-compiled): a sampling profile of one thread from outside it. For
// SECONDS, every PERIOD_US, the thread's state and its user program counter (/proc/PID/task/TID/stat, fields 3 and 30:
// the kernel's saved user registers, filled on this 2.6.35 kernel), written to OUT as "T_MS STATE PC_HEX"; at the end
// the process's maps written at once to OUT.maps (and again after a line "maps:" at the end, if it still lives), so a host can name each PC (library + offset, addr2line). A first
// tap's daemon thread spent 16-17 ms of CPU of its own and 40-90 ms of wall time on work later taps do not do (probe34).
//   pcwatch PID TID SECONDS OUT [PERIOD_US]
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>

static long long wallus(void) { struct timeval tv; gettimeofday(&tv, 0); return (long long)tv.tv_sec * 1000000 + tv.tv_usec; }

int main(int argc, char** argv) {
  if (argc < 5) { fprintf(stderr, "pcwatch PID TID SECONDS OUT [PERIOD_US]\n"); return 2; }
  const int pid = atoi(argv[1]), tid = atoi(argv[2]);
  const long long end = wallus() + atoll(argv[3]) * 1000000;
  const int period = argc > 5 ? atoi(argv[5]) : 2000;
  FILE* out = fopen(argv[4], "w");
  if (!out) return 1;
  char path[64], buf[1024];
  // the maps at once, to OUT.maps (the daemon is often gone by the end: a run stops it)
  {
    char mp[256]; snprintf(mp, sizeof mp, "%s.maps", argv[4]);
    snprintf(path, sizeof path, "/proc/%d/maps", pid);
    FILE* m = fopen(path, "r"); FILE* mo = fopen(mp, "w");
    if (m && mo) while (fgets(buf, sizeof buf, m)) fputs(buf, mo);
    if (m) fclose(m);
    if (mo) fclose(mo);
  }
  snprintf(path, sizeof path, "/proc/%d/task/%d/stat", pid, tid);
  while (wallus() < end) {
    const long long t = wallus();
    const int fd = open(path, O_RDONLY);
    if (fd < 0) break;   // the thread is gone
    const int n = read(fd, buf, sizeof buf - 1);
    close(fd);
    if (n > 0) {
      buf[n] = 0;
      char* r = strrchr(buf, ')');
      if (r) {
        // after ") ": field 3 is token 0; field 30 (kstkeip) is token 27
        char* f[32]; int k = 0;
        for (char* s = strtok(r + 2, " "); s && k < 32; s = strtok(NULL, " ")) f[k++] = s;
        if (k > 27) fprintf(out, "%lld %s %lx\n", t / 1000, f[0], strtoul(f[27], 0, 10));
      }
    }
    const long long spent = wallus() - t;
    if (spent < period) usleep(period - spent);
  }
  fprintf(out, "maps:\n");
  snprintf(path, sizeof path, "/proc/%d/maps", pid);
  FILE* m = fopen(path, "r");
  if (m) { while (fgets(buf, sizeof buf, m)) fputs(buf, out); fclose(m); }
  fclose(out);
  return 0;
}
