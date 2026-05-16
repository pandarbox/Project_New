#include <stdio.h>
#include <string.h>
#include <riscv.h>
#include <sbi.h>
int kern_init(void) __attribute__((noreturn));

static inline unsigned long read_mhartid(void) {
    unsigned long x;
    asm volatile("csrr %0, %1" : "=r"(x) : "i"(CSR_MHARTID));
    return x;
}

int kern_init(void) {
    extern char edata[], end[];
    unsigned long bss_size = (unsigned long)(end - edata);
    memset(edata, 0, bss_size);

    cprintf("[kern] bss: edata=%p end=%p size=%lu bytes\n", edata, end, bss_size);
    cprintf("[kern] bss head (first %lu bytes):\n", (unsigned long)(bss_size < 64 ? bss_size : 64));
    hexdump(edata, (size_t)(bss_size < 64 ? bss_size : 64));
    cprintf("[kern] hartid=%lu\n", read_mhartid());
    cprintf("[kern] time=%lx cycle=%lx instret=%lx\n",
            (unsigned long)rdtime(), (unsigned long)rdcycle(), (unsigned long)rdinstret());

    const char *message = "(THU.CST) os is loading ...\n";
    cprintf("[kern] banner: len=%lu last_dot=%p\n",
        (unsigned long)strlen(message), strrchr(message, '.'));
    cprintf("%s\n\n", message);

    while (1) {
        asm volatile("wfi");
    }
}
