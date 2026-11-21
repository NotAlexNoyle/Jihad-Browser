// mmap and mmap64 alone handed straight to the kernel
#define _GNU_SOURCE
#include <sys/mman.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include <unistd.h>
void* mmap(void* a, size_t len, int prot, int flags, int fd, off_t off) { return (void*)syscall(SYS_mmap2, a, len, prot, flags, fd, (unsigned long)off >> 12); }
void* mmap64(void* a, size_t len, int prot, int flags, int fd, off64_t off) { return (void*)syscall(SYS_mmap2, a, len, prot, flags, fd, (unsigned long)(off >> 12)); }
