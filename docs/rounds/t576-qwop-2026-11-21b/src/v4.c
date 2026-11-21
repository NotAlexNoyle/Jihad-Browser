// mremap alone handed straight to the kernel
#define _GNU_SOURCE
#include <stdarg.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>
void* mremap(void* a, size_t old, size_t len, int flags, ...) { void* na = 0; if (flags & MREMAP_FIXED) { va_list ap; va_start(ap, flags); na = va_arg(ap, void*); va_end(ap); } return (void*)syscall(SYS_mremap, a, old, len, flags, na); }
