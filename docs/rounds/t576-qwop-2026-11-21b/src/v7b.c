// mmap and munmap as the device's own glibc 2.8 has them, instruction for instruction (disassembled from the device's
// /lib/libc.so.6): what the player was built against and what it runs on in the stock browser. Their effects beside
// the system call differ from glibc 2.23's: what they leave in ip, and what they write under the stack pointer
// (2.8's munmap writes nothing there, 2.23's saves r7; 2.8's mmap saves r5 and r4, 2.23's r4, r5 and r7).
#include <errno.h>
__attribute__((visibility("hidden"))) long jihad_sys_err(long r) { errno = (int)-r; return -1; }
__asm__(
"	.text\n	.arm\n	.align 2\n"
"	.global mmap\n	.type mmap, %function\n"
"mmap:\n"
"	push	{r5}\n"
"	ldr	r5, [sp, #8]\n"
"	push	{r4}\n"
"	ldr	r4, [sp, #8]\n"
"	lsls	ip, r5, #20\n"
"	bne	2f\n"
"	lsr	r5, r5, #12\n"
"	mov	ip, r7\n"
"	mov	r7, #192\n"
"	svc	0\n"
"	mov	r7, ip\n"
"1:	pop	{r4}\n"
"	pop	{r5}\n"
"	cmn	r0, #4096\n"
"	bxcc	lr\n"
"	b	jihad_sys_err\n"
"2:	mvn	r0, #21\n"
"	b	1b\n"
"	.size mmap, .-mmap\n"
"	.global munmap\n	.type munmap, %function\n"
"munmap:\n"
"	mov	ip, r7\n"
"	mov	r7, #91\n"
"	svc	0\n"
"	mov	r7, ip\n"
"	cmn	r0, #4096\n"
"	bxcc	lr\n"
"	b	jihad_sys_err\n"
"	.size munmap, .-munmap\n"
);
