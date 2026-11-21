// v11: the mmap tracer of render/goanna/test/mmaptrace_shim.c, ACTIVE IN THE PLAYER ONLY. In every other process (the
// daemon) the four calls are handed on to glibc 2.23's own by a jump that leaves what glibc leaves (v9 and v10 showed
// that it is the daemon's own mmap and munmap wrappers that the player's growth turns on: with them interposed in the
// daemon the growth stops). So this run grows, and the summary says which of the player's callers hold the memory.
// Copyright 2026 NotAlexNoyle. Apache-2.0.
//
// mmaptrace_shim.c -- where a process's mappings come from (T-576, QWOP's player memory): mmap, mmap64, munmap and
// mremap counted by the address that called them, bytes in and bytes out, and every 30 s a summary of the callers
// holding the most, each placed in its library (/proc/self/maps) for a symbol table on the host. Written to
// /media/internal/jihad-stream/mmaptrace.<pid>.txt (rewritten each time; the last one stands).
//
// DIAGNOSTIC ONLY, never shipped. LD_PRELOAD into a hand-started daemon (daemon-start.sh VARIANT URL
// LD_PRELOAD=$HL/jihad-mmaptrace.so): every child inherits it, so it does nothing at all outside a process whose
// command line names plugin-container (the daemon, a shell it spawns: untouched, as far as a preloaded library can be).
// It goes in for a measurement and comes straight back out (daemon-stop.sh, which deletes /media/internal/jihad-stream:
// pull the summary BEFORE it). Its one line on stderr ("[mmaptrace] active pid N") says it took the process.
// Blind spot: mozjemalloc maps with the raw system call, so the player's malloc is not seen here, only its own direct
// mmap calls and its threads' stacks (the inspector's review, 2026-11-21, F-006).
#define _GNU_SOURCE
#include <fcntl.h>
#include <pthread.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

// the real calls are the system calls themselves, not dlsym(RTLD_NEXT): the player's allocator maps memory while it is
// still starting, and a dlsym that allocated would come back into it half made
static void* real_mmap(void* a, size_t len, int prot, int flags, int fd, off64_t off)
{
  if (off & 4095) return MAP_FAILED;
  return (void*)syscall(SYS_mmap2, a, len, prot, flags, fd, (unsigned long)(off >> 12));
}
static int real_munmap(void* a, size_t len) { return (int)syscall(SYS_munmap, a, len); }
static void* real_mremap(void* a, size_t old, size_t len, int flags, void* na) { return (void*)syscall(SYS_mremap, a, old, len, flags, na); }
static int active = -1;          // -1 unknown, 0 off (not the player), 1 on
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static __thread int inside;      // this thread is in the shim's own bookkeeping: its maps (the summary's file, a
                                 // buffer the summary's stdio takes) are not counted, and the lock is not taken twice

// callers: address -> calls, bytes mapped, bytes unmapped (by the address that mapped them)
enum { NC = 1024, NM = 65536 };
typedef struct { void* ra; unsigned calls; unsigned long long in, out; } Caller;
static Caller callers[NC];
static int ncallers;
// live mappings: start -> length, caller index
typedef struct { uintptr_t a; size_t len; int c; } Map;
static Map maps[NM];
static time_t last;

static void resolve(void)
{
  if (active < 0) {
    char buf[512];
    int fd = open("/proc/self/cmdline", O_RDONLY), n = fd >= 0 ? (int)read(fd, buf, sizeof buf - 1) : 0;
    if (fd >= 0) close(fd);
    for (int i = 0; i < n; i++) if (!buf[i]) buf[i] = ' ';
    buf[n > 0 ? n : 0] = 0;
    active = strstr(buf, "plugin-container") ? 1 : 0;
    if (active) {
      char line[64];
      int len = snprintf(line, sizeof line, "[mmaptrace] active pid %d\n", (int)getpid());
      if (len > 0) { ssize_t w = write(2, line, (size_t)len); (void)w; }
    }
  }
}

static int caller_of(void* ra)
{
  for (int i = 0; i < ncallers; i++) if (callers[i].ra == ra) return i;
  if (ncallers < NC) { callers[ncallers].ra = ra; return ncallers++; }
  return NC - 1;
}

static unsigned hash(uintptr_t a) { return (unsigned)((a >> 12) * 2654435761u) & (NM - 1); }

static void remember(uintptr_t a, size_t len, int c)
{
  unsigned h = hash(a);
  for (unsigned t = 0; t < NM; t++, h = (h + 1) & (NM - 1)) if (!maps[h].a || maps[h].a == a) { maps[h].a = a; maps[h].len = len; maps[h].c = c; return; }
}

// a munmap of [a, a+len): the mapping that starts at a (the common case: whole) or nothing known
static void forget(uintptr_t a, size_t len)
{
  unsigned h = hash(a);
  for (unsigned t = 0; t < NM && maps[h].a; t++, h = (h + 1) & (NM - 1)) {
    if (maps[h].a != a) continue;
    size_t gone = len < maps[h].len ? len : maps[h].len;
    callers[maps[h].c].out += gone;
    if (gone == maps[h].len) {
      // remove and re-seat the cluster after it (linear probing)
      maps[h].a = 0;
      for (unsigned j = (h + 1) & (NM - 1); maps[j].a; j = (j + 1) & (NM - 1)) { Map m = maps[j]; maps[j].a = 0; remember(m.a, m.len, m.c); }
    } else { Map m = maps[h]; maps[h].a = 0; remember(m.a + gone, m.len - gone, m.c); }
    return;
  }
}

static void summary(void)
{
  char path[96];
  mkdir("/media/internal/jihad-stream", 0755);
  snprintf(path, sizeof path, "/media/internal/jihad-stream/mmaptrace.%d.txt", (int)getpid());
  FILE* f = fopen(path, "w");
  FILE* m = fopen("/proc/self/maps", "r");
  if (!f) { if (m) fclose(m); return; }
  // the library of each caller
  static char lines[2048][160];
  int nl = 0;
  if (m) { while (nl < 2048 && fgets(lines[nl], sizeof lines[0], m)) if (strstr(lines[nl], " r-xp ") || strstr(lines[nl], " r-xs ")) nl++; fclose(m); }
  fprintf(f, "pid %d time %ld callers %d\n", (int)getpid(), (long)time(NULL), ncallers);
  long long tin = 0, tout = 0;
  for (int i = 0; i < ncallers; i++) { tin += callers[i].in; tout += callers[i].out; }
  fprintf(f, "total mapped %lld kB unmapped %lld kB held %lld kB\n", tin >> 10, tout >> 10, (tin - tout) >> 10);
  for (int i = 0; i < ncallers; i++) {
    Caller* c = &callers[i];
    uintptr_t ra = (uintptr_t)c->ra;
    const char* lib = "?";
    uintptr_t off = ra;
    for (int k = 0; k < nl; k++) {
      unsigned long lo, hi, fo; char perm[8], name[128] = "";
      if (sscanf(lines[k], "%lx-%lx %7s %lx %*s %*s %127s", &lo, &hi, perm, &fo, name) >= 4 && ra >= lo && ra < hi) {
        const char* b = strrchr(name, '/'); lib = b ? b + 1 : name; off = ra - lo + fo; break;
      }
    }
    fprintf(f, "CALLER %p %s+0x%lx calls %u in %llu kB out %llu kB held %lld kB\n", c->ra, lib, (unsigned long)off, c->calls,
            c->in >> 10, c->out >> 10, (long long)(c->in - c->out) >> 10);
  }
  fclose(f);
}

static void note_map(void* p, size_t len, void* ra)
{
  if (p == MAP_FAILED || inside) return;
  inside = 1;
  pthread_mutex_lock(&lock);
  int c = caller_of(ra);
  callers[c].calls++; callers[c].in += len;
  remember((uintptr_t)p, len, c);
  time_t now = time(NULL);
  if (now - last >= 30) { last = now; summary(); }
  pthread_mutex_unlock(&lock);
  inside = 0;
}

static void* trace_mmap(void* a, size_t len, int prot, int flags, int fd, off_t off)
{
  resolve();
  void* p = real_mmap(a, len, prot, flags, fd, (off64_t)(unsigned long)off);
  if (active == 1 && (flags & MAP_ANONYMOUS)) note_map(p, len, __builtin_return_address(0));
  return p;
}

static void* trace_mmap64(void* a, size_t len, int prot, int flags, int fd, off64_t off)
{
  resolve();
  void* p = real_mmap(a, len, prot, flags, fd, off);
  if (active == 1 && (flags & MAP_ANONYMOUS)) note_map(p, len, __builtin_return_address(0));
  return p;
}

static int trace_munmap(void* a, size_t len)
{
  resolve();
  int r = real_munmap(a, len);
  if (active == 1 && r == 0 && !inside) { inside = 1; pthread_mutex_lock(&lock); forget((uintptr_t)a, len); pthread_mutex_unlock(&lock); inside = 0; }
  return r;
}

static void* trace_mremap(void* a, size_t old, size_t len, int flags, void* na)
{
  resolve();
  void* p = real_mremap(a, old, len, flags, na);
  if (active == 1 && p != MAP_FAILED && !inside) {
    inside = 1;
    pthread_mutex_lock(&lock);
    forget((uintptr_t)a, old);
    int c = caller_of(__builtin_return_address(0));
    callers[c].calls++; callers[c].in += len;
    remember((uintptr_t)p, len, c);
    pthread_mutex_unlock(&lock);
    inside = 0;
  }
  return p;
}

// the dispatch: in the player the tracer, elsewhere glibc's own
#include <dlfcn.h>
typedef void* (*mmap_fn)(void*, size_t, int, int, int, off_t);
typedef void* (*mmap64_fn)(void*, size_t, int, int, int, off64_t);
typedef int (*munmap_fn)(void*, size_t);
typedef void* (*mremap_fn)(void*, size_t, size_t, int, void*);
__attribute__((visibility("hidden"))) mmap_fn to_mmap = trace_mmap;
__attribute__((visibility("hidden"))) mmap64_fn to_mmap64 = trace_mmap64;
__attribute__((visibility("hidden"))) munmap_fn to_munmap = trace_munmap;
__attribute__((visibility("hidden"))) mremap_fn to_mremap = trace_mremap;
__attribute__((constructor)) static void pick(void)
{
  resolve();
  if (active == 1) return;
  mmap_fn m = (mmap_fn)dlsym(RTLD_NEXT, "mmap"); mmap64_fn m6 = (mmap64_fn)dlsym(RTLD_NEXT, "mmap64");
  munmap_fn u = (munmap_fn)dlsym(RTLD_NEXT, "munmap"); mremap_fn r = (mremap_fn)dlsym(RTLD_NEXT, "mremap");
  if (m && m6 && u && r) { to_mmap = m; to_mmap64 = m6; to_munmap = u; to_mremap = r; }
}
void* mmap(void* a, size_t len, int prot, int flags, int fd, off_t off) { return to_mmap(a, len, prot, flags, fd, off); }
void* mmap64(void* a, size_t len, int prot, int flags, int fd, off64_t off) { return to_mmap64(a, len, prot, flags, fd, off); }
int munmap(void* a, size_t len) { return to_munmap(a, len); }
void* mremap(void* a, size_t old, size_t len, int flags, ...) { void* na = NULL; if (flags & MREMAP_FIXED) { va_list ap; va_start(ap, flags); na = va_arg(ap, void*); va_end(ap); } return to_mremap(a, old, len, flags, na); }
