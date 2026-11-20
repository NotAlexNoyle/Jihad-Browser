// Copyright 2026 NotAlexNoyle. Apache-2.0.
// cputop.c -- every thread's CPU over a window, the busiest first, and the device's idle: where a frame's time goes
// (cavekit-flash.md R3). One small process reading /proc twice: the shell version (thread-top.sh) took three seconds
// and most of a core for each reading on a busy device, and so measured itself.
//   cputop SECONDS [N]    lines "CPU% (system S%) switches V+I/s core C tid TID pid PID nice NICE NAME", then the device's busy
//                         share and the window. V is the thread's own sleeps a second, I the times it was put off a core while it
//                         could still run (preempted), C the core it was on at the second reading. Then the window sampled every
//                         20 ms: how long core 1 was online and the cores' clock (T-576: the player is runnable and not running)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <unistd.h>
#include <time.h>

typedef struct { int tid, pid, nice, core; unsigned long t, st, vcs, ivcs; char name[24]; } T;
static T a[8192], b[8192];

static int snap(T* v) {
  int n = 0; DIR* d = opendir("/proc"); struct dirent* e;
  while (d && (e = readdir(d))) {
    if (e->d_name[0] < '0' || e->d_name[0] > '9') continue;
    char p[96]; snprintf(p, sizeof p, "/proc/%s/task", e->d_name);
    DIR* k = opendir(p); struct dirent* f;
    while (k && (f = readdir(k))) {
      if (f->d_name[0] < '0' || f->d_name[0] > '9' || n >= 8192) continue;
      snprintf(p, sizeof p, "/proc/%s/task/%s/stat", e->d_name, f->d_name);
      FILE* s = fopen(p, "r"); if (!s) continue;
      char l[1024]; size_t m = fread(l, 1, sizeof l - 1, s); fclose(s); l[m] = 0;
      char* o = strchr(l, '('); char* c = strrchr(l, ')'); if (!o || !c) continue;
      unsigned long ut = 0, st = 0; long ni = 0; int core = -1;
      sscanf(c + 2, "%*c %*d %*d %*d %*d %*d %*u %*u %*u %*u %*u %lu %lu %*d %*d %*d %ld", &ut, &st, &ni);
      // field 39, the core it last ran on: 36 fields after the state
      { char* q = c + 2; for (int fld = 3; fld < 39 && q; fld++) { q = strchr(q, ' '); if (q) q++; } if (q) core = atoi(q); }
      v[n].tid = atoi(f->d_name); v[n].pid = atoi(e->d_name); v[n].t = ut + st; v[n].st = st; v[n].nice = (int)ni; v[n].core = core;
      v[n].vcs = v[n].ivcs = 0;
      // the name before the status file is read into the same buffer
      { size_t w = (size_t)(c - o - 1); if (w > 23) w = 23; memcpy(v[n].name, o + 1, w); v[n].name[w] = 0; }
      snprintf(p, sizeof p, "/proc/%s/task/%s/status", e->d_name, f->d_name);
      if ((s = fopen(p, "r"))) {
        while (fgets(l, sizeof l, s)) { if (!strncmp(l, "voluntary_ctxt_switches:", 24)) v[n].vcs = strtoul(l + 24, 0, 10); else if (!strncmp(l, "nonvoluntary_ctxt_switches:", 27)) v[n].ivcs = strtoul(l + 27, 0, 10); }
        fclose(s);
      }
      n++;
    }
    if (k) closedir(k);
  }
  if (d) closedir(d);
  return n;
}
static unsigned long kind[2][7];     // user nice system idle iowait irq softirq, at the two readings
static void cpu(unsigned long* idle, unsigned long* all) {
  static int k = 0; unsigned long* v = kind[k++ & 1];
  FILE* s = fopen("/proc/stat", "r");
  if (s) { if (fscanf(s, "cpu %lu %lu %lu %lu %lu %lu %lu", v, v + 1, v + 2, v + 3, v + 4, v + 5, v + 6) < 4) v[3] = 0; fclose(s); }
  *idle = v[3] + v[4]; *all = v[0] + v[1] + v[2] + v[3] + v[4] + v[5] + v[6];
}
// forks and clones, and context switches, since boot: a process or a thread that lived and died inside the window is in no reading
static void counts(unsigned long* forks, unsigned long* ctxt) {
  FILE* s = fopen("/proc/stat", "r"); char l[512]; *forks = *ctxt = 0;
  while (s && fgets(l, sizeof l, s)) { sscanf(l, "processes %lu", forks); sscanf(l, "ctxt %lu", ctxt); }
  if (s) fclose(s);
}
// each core's idle and total, and how long it was online: a core the governor takes away is not a core
// (a core that is offline has no line: its total reads 0 and the report says so, never a share since boot)
static void cores(unsigned long idle[2], unsigned long all[2]) {
  FILE* s = fopen("/proc/stat", "r"); char l[512]; idle[0] = idle[1] = all[0] = all[1] = 0;
  while (s && fgets(l, sizeof l, s)) {
    int c; unsigned long v[7] = {0};
    if (sscanf(l, "cpu%d %lu %lu %lu %lu %lu %lu %lu", &c, v, v + 1, v + 2, v + 3, v + 4, v + 5, v + 6) >= 5 && c >= 0 && c < 2) { idle[c] = v[3] + v[4]; all[c] = v[0] + v[1] + v[2] + v[3] + v[4] + v[5] + v[6]; }
  }
  if (s) fclose(s);
}
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec / 1e9; }
static int by(const void* x, const void* y) { long d = (long)((const T*)y)->t - (long)((const T*)x)->t; return d > 0 ? 1 : d < 0 ? -1 : 0; }

int main(int argc, char** argv) {
  double w = argc > 1 ? atof(argv[1]) : 5; int top = argc > 2 ? atoi(argv[2]) : 16;
  unsigned long i0, t0, i1, t1, f0, c0, f1, c1; unsigned long ci0[2], ca0[2], ci1[2], ca1[2]; cores(ci0, ca0); counts(&f0, &c0); cpu(&i0, &t0); double s0 = now(); int na = snap(a); double s1 = now();
  // the window itself, sampled: core 1 online or not, and core 0's clock (a reading costs two small sysfs reads)
  // fsum 64 bits: kHz summed every 20 ms passes 2^32 in a minute (the review of 2026-11-20); a failed read is not a 0 MHz sample
  unsigned samples = 0, online1 = 0, fread_ = 0; unsigned long long fsum = 0; unsigned fq[8] = {0}; static const unsigned long fb[8] = { 384000, 648000, 864000, 1026000, 1188000, 1512000, 1728000, ~0ul };
  while (now() - s1 < w) {
    char l[64] = ""; FILE* o = fopen("/sys/devices/system/cpu/online", "r"); if (o) { if (!fgets(l, sizeof l, o)) l[0] = 0; fclose(o); }
    if (strchr(l, '1')) online1++;
    unsigned long f = 0; FILE* q = fopen("/sys/devices/system/cpu/cpu0/cpufreq/scaling_cur_freq", "r"); if (q) { if (fscanf(q, "%lu", &f) != 1) f = 0; fclose(q); }
    if (f) { fsum += f; fread_++; for (int i = 0; i < 8; i++) if (f <= fb[i]) { fq[i]++; break; } }
    samples++; usleep(20000);
  }
  double e0 = now(); int nb = snap(b); double e1 = now(); cpu(&i1, &t1);
  double win = (e0 + e1) / 2 - (s0 + s1) / 2; long hz = sysconf(_SC_CLK_TCK);
  for (int j = 0; j < nb; j++) {
    unsigned long before = 0, sbefore = 0, vbefore = 0, ibefore = 0; int found = 0;
    for (int i = 0; i < na; i++) if (a[i].tid == b[j].tid) { before = a[i].t; sbefore = a[i].st; vbefore = a[i].vcs; ibefore = a[i].ivcs; found = 1; break; }
    b[j].t = found && b[j].t >= before ? b[j].t - before : (found ? 0 : b[j].t);
    b[j].st = found && b[j].st >= sbefore ? b[j].st - sbefore : (found ? 0 : b[j].st);
    b[j].vcs = found && b[j].vcs >= vbefore ? b[j].vcs - vbefore : (found ? 0 : b[j].vcs);
    b[j].ivcs = found && b[j].ivcs >= ibefore ? b[j].ivcs - ibefore : (found ? 0 : b[j].ivcs);
  }
  qsort(b, nb, sizeof b[0], by);
  for (int j = 0; j < nb && j < top && b[j].t; j++) printf("%6.1f%% (system %.1f%%) switches %.0f+%.0f/s core %d tid %d pid %d nice %d %s\n", 100.0 * b[j].t / hz / win, 100.0 * b[j].st / hz / win, b[j].vcs / win, b[j].ivcs / win, b[j].core, b[j].tid, b[j].pid, b[j].nice, b[j].name);
  // the switches of every thread, not only the busiest: a thread that wakes often and runs little preempts the ones that run long
  { unsigned long tv = 0, ti = 0; for (int j = 0; j < nb; j++) { tv += b[j].vcs; ti += b[j].ivcs; }
    printf("threads: %d, switches %.0f voluntary + %.0f preempted a second\n", nb, tv / win, ti / win);
    int ord[64], no = 0;   // the ten that wake most
    for (int k = 0; k < 10; k++) { int best = -1; for (int j = 0; j < nb; j++) { int used = 0; for (int q = 0; q < no; q++) used |= ord[q] == j; if (!used && (best < 0 || b[j].vcs > b[best].vcs)) best = j; } if (best < 0 || !b[best].vcs) break; ord[no++] = best; }
    for (int q = 0; q < no; q++) printf("wakes %.0f/s preempted %.0f/s cpu %.1f%% tid %d pid %d %s\n", b[ord[q]].vcs / win, b[ord[q]].ivcs / win, 100.0 * b[ord[q]].t / hz / win, b[ord[q]].tid, b[ord[q]].pid, b[ord[q]].name); }
  printf("window: core 1 online in %u of %u samples (%.0f%%), core 0's clock %.0f MHz on average; MHz <=384 %u, <=648 %u, <=864 %u, <=1026 %u, <=1188 %u, <=1512 %u, <=1728 %u, more %u\n",
         online1, samples, samples ? 100.0 * online1 / samples : 0, fread_ ? fsum / 1000.0 / fread_ : 0, fq[0], fq[1], fq[2], fq[3], fq[4], fq[5], fq[6], fq[7]);
  printf("device: busy %.0f%% of 200%%, the window %.2f s, the readings %.0f and %.0f ms\n", t1 > t0 ? 200.0 * ((t1 - t0) - (i1 - i0)) / (t1 - t0) : 0, win, (s1 - s0) * 1e3, (e1 - e0) * 1e3);
  static const char* names[7] = { "user", "nice", "system", "idle", "iowait", "irq", "softirq" };
  printf("device:");
  for (int i = 0; i < 7; i++) printf(" %s %.0f%%", names[i], t1 > t0 ? 200.0 * (kind[1][i] - kind[0][i]) / (t1 - t0) : 0);
  counts(&f1, &c1); cores(ci1, ca1);
  for (int c = 0; c < 2; c++) {
    if (!ca0[c] || !ca1[c]) { printf(", core %d offline at a reading", c); continue; }
    printf(", core %d online %.0f%% of the window and busy %.0f%% of that", c, 100.0 * (ca1[c] - ca0[c]) / hz / win, ca1[c] > ca0[c] ? 100.0 * ((ca1[c] - ca0[c]) - (ci1[c] - ci0[c])) / (ca1[c] - ca0[c]) : 0);
  }
  printf(", new processes and threads %.0f/s, context switches %.0f/s\n", (f1 - f0) / win, (c1 - c0) / win);
  return 0;
}
