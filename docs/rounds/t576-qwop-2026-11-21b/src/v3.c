// munmap alone handed straight to the kernel
#define _GNU_SOURCE
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>
int munmap(void* a, size_t len) { return (int)syscall(SYS_munmap, a, len); }
