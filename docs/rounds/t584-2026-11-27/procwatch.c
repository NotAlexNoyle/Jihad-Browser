// Copyright 2026 NotAlexNoyle. Apache-2.0.
// procwatch.c (T-584, 2026-12-01; the DEVICE side, cross-compiled): for SECONDS, every PERIOD ms (40 by default), each
// process's CPU ticks (/proc/PID/stat utime + stime, 10 ms each), and every process that ran in that period written to
// OUT with the wall clock in ms: "T PID NAME +TICKS prio P nice N policy S rt R". A first tap's daemon thread was put off
// 30-50 times in a 60-100 ms tick on 9-17 ms of its own CPU (probe34): who held the two cores then. Reads only
// /proc/PID/stat (no cpufreq file of core 1's).
//   procwatch SECONDS OUT [PERIOD_MS]
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>

#define MAXPID 65536
static unsigned long gLast[MAXPID];
static unsigned char gSeen[MAXPID];

static long long wall(void) { struct timeval tv; gettimeofday(&tv, 0); return (long long)tv.tv_sec * 1000 + tv.tv_usec / 1000; }

int main(int argc, char** argv) {
  if (argc < 3) { fprintf(stderr, "procwatch SECONDS OUT [PERIOD_MS]\n"); return 2; }
  const long long end = wall() + atol(argv[1]) * 1000;
  const int period = argc > 3 ? atoi(argv[3]) : 40;
  FILE* out = fopen(argv[2], "w");
  if (!out) return 1;
  char path[64], buf[1024];
  for (int first = 1; wall() < end; first = 0) {
    const long long t = wall();
    DIR* d = opendir("/proc");
    if (!d) return 1;
    struct dirent* e;
    while ((e = readdir(d))) {
      const int pid = atoi(e->d_name);
      if (pid <= 0 || pid >= MAXPID) continue;
      snprintf(path, sizeof path, "/proc/%d/stat", pid);
      const int fd = open(path, O_RDONLY);
      if (fd < 0) continue;
      const int n = read(fd, buf, sizeof buf - 1);
      close(fd);
      if (n <= 0) continue;
      buf[n] = 0;
      char* l = strchr(buf, '(');
      char* r = strrchr(buf, ')');
      if (!l || !r) continue;
      *r = 0;
      // after ") ": state(3) ppid(4) ... utime(14) stime(15) cutime cstime priority(18) nice(19) ... rt_priority(40) policy(41)
      char* f[64]; int k = 0;
      for (char* s = strtok(r + 2, " "); s && k < 64; s = strtok(NULL, " ")) f[k++] = s;
      if (k < 39) continue;
      const unsigned long ticks = strtoul(f[11], 0, 10) + strtoul(f[12], 0, 10);
      if (gSeen[pid] && ticks > gLast[pid] && !first)
        fprintf(out, "%lld %d %s +%lu prio %s nice %s policy %s rt %s\n", t, pid, l + 1, ticks - gLast[pid], f[15], f[16], f[38], f[37]);
      gLast[pid] = ticks; gSeen[pid] = 1;
    }
    closedir(d);
    const long long spent = wall() - t;
    if (spent < period) usleep((period - spent) * 1000);
  }
  fclose(out);
  return 0;
}
