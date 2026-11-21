// mmap, mmap64, munmap, mremap handed straight to the kernel: no lock, no bookkeeping
#define _GNU_SOURCE
#include <stdarg.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include <unistd.h>
void* mmap(void* a, size_t len, int prot, int flags, int fd, off_t off) { return (void*)syscall(SYS_mmap2, a, len, prot, flags, fd, (unsigned long)off >> 12); }
void* mmap64(void* a, size_t len, int prot, int flags, int fd, off64_t off) { return (void*)syscall(SYS_mmap2, a, len, prot, flags, fd, (unsigned long)(off >> 12)); }
int munmap(void* a, size_t len) { return (int)syscall(SYS_munmap, a, len); }
void* mremap(void* a, size_t old, size_t len, int flags, ...) { void* na = 0; if (flags & MREMAP_FIXED) { va_list ap; va_start(ap, flags); na = va_arg(ap, void*); va_end(ap); } return (void*)syscall(SYS_mremap, a, old, len, flags, na); }
