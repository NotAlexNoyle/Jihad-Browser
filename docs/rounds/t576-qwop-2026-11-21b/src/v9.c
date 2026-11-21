// mmap and munmap as glibc 2.8 has them IN THE PLAYER ONLY (WHO 1) or IN EVERY OTHER PROCESS ONLY (WHO 2: the
// daemon); where they are not wanted the call is handed on to glibc 2.23's own by a jump that writes nothing and
// keeps every register but ip (as a PLT stub does): which process the cure of v7 acts in.
#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <unistd.h>
#ifndef WHO
#define WHO 1
#endif
__attribute__((visibility("hidden"))) long jihad_sys_err(long r) { errno = (int)-r; return -1; }
__attribute__((visibility("hidden"))) void* jihad_mmap28(void*, size_t, int, int, int, off_t);
__attribute__((visibility("hidden"))) int jihad_munmap28(void*, size_t);
__asm__(
"	.text\n	.arm\n	.align 2\n"
"	.type jihad_mmap28, %function\n"
"jihad_mmap28:\n"
"	push	{r5}\n	ldr	r5, [sp, #8]\n	push	{r4}\n	ldr	r4, [sp, #8]\n	lsls	ip, r5, #20\n	bne	2f\n"
"	lsr	r5, r5, #12\n	mov	ip, r7\n	mov	r7, #192\n	svc	0\n	mov	r7, ip\n"
"1:	pop	{r4}\n	pop	{r5}\n	cmn	r0, #4096\n	bxcc	lr\n	b	jihad_sys_err\n"
"2:	mvn	r0, #21\n	b	1b\n"
"	.type jihad_munmap28, %function\n"
"jihad_munmap28:\n"
"	mov	ip, r7\n	mov	r7, #91\n	svc	0\n	mov	r7, ip\n	cmn	r0, #4096\n	bxcc	lr\n	b	jihad_sys_err\n"
);
typedef void* (*mmap_fn)(void*, size_t, int, int, int, off_t);
typedef int (*munmap_fn)(void*, size_t);
__attribute__((visibility("hidden"))) mmap_fn jihad_mmap_to = jihad_mmap28;
__attribute__((visibility("hidden"))) munmap_fn jihad_munmap_to = jihad_munmap28;
__attribute__((constructor)) static void pick(void)
{
  char c[512]; int n = 0, fd = open("/proc/self/cmdline", O_RDONLY);
  if (fd >= 0) { n = read(fd, c, sizeof c - 1); close(fd); }
  for (int i = 0; i < n; i++) if (!c[i]) c[i] = ' ';
  c[n > 0 ? n : 0] = 0;
  int player = strstr(c, "plugin-container") != 0;
  int want28 = (WHO == 1) ? player : !player;
  if (!want28) {
    mmap_fn m = (mmap_fn)dlsym(RTLD_NEXT, "mmap"); munmap_fn u = (munmap_fn)dlsym(RTLD_NEXT, "munmap");
    if (m && u) { jihad_mmap_to = m; jihad_munmap_to = u; }
  }
}
void* mmap(void* a, size_t len, int prot, int flags, int fd, off_t off) { return jihad_mmap_to(a, len, prot, flags, fd, off); }
int munmap(void* a, size_t len) { return jihad_munmap_to(a, len); }
