/* Syscalls for R100 firmware - based on riscv-tests/benchmarks/common/syscalls.c
 * Provides HTIF protocol support for test reporting
 */

#include <stdint.h>
#include <stddef.h>
#include "syscalls.h"

/* HTIF tohost/fromhost memory-mapped registers
 * Note: Must be non-weak and used for Spike to detect them */
__attribute__((section(".tohost"), used))
volatile uint32_t tohost;

__attribute__((section(".fromhost"), used))
volatile uint32_t fromhost;

/* Exit to host using HTIF encoding: (code << 1) | 1
 * code = 0: PASS (tohost = 0x1)
 * code > 0: FAIL with error code
 */
void __attribute__((noreturn)) tohost_exit(uintptr_t code)
{
    tohost = (code << 1) | 1;
    while (1);
}

/* Standard exit function */
void exit(int code)
{
    tohost_exit(code);
}

/* Default trap handler - exits with code 1337 */
uintptr_t __attribute__((weak)) handle_trap(uintptr_t cause, uintptr_t epc, uintptr_t regs[32])
{
    (void)cause;
    (void)epc;
    (void)regs;
    tohost_exit(1337);
    return 0;
}

/* Memory copy function */
void* memcpy(void* dest, const void* src, size_t len)
{
    if ((((uintptr_t)dest | (uintptr_t)src | len) & (sizeof(uintptr_t)-1)) == 0) {
        const uintptr_t* s = src;
        uintptr_t *d = dest;
        uintptr_t *end = dest + len;
        while (d + 8 < end) {
            uintptr_t reg[8] = {s[0], s[1], s[2], s[3], s[4], s[5], s[6], s[7]};
            d[0] = reg[0];
            d[1] = reg[1];
            d[2] = reg[2];
            d[3] = reg[3];
            d[4] = reg[4];
            d[5] = reg[5];
            d[6] = reg[6];
            d[7] = reg[7];
            d += 8;
            s += 8;
        }
        while (d < end)
            *d++ = *s++;
    } else {
        const char* s = src;
        char *d = dest;
        while (d < (char*)(dest + len))
            *d++ = *s++;
    }
    return dest;
}

/* Memory set function */
void* memset(void* dest, int byte, size_t len)
{
    if ((((uintptr_t)dest | len) & (sizeof(uintptr_t)-1)) == 0) {
        uintptr_t word = byte & 0xFF;
        word |= word << 8;
        word |= word << 16;
        word |= word << 16 << 16;

        uintptr_t *d = dest;
        while (d < (uintptr_t*)(dest + len))
            *d++ = word;
    } else {
        char *d = dest;
        while (d < (char*)(dest + len))
            *d++ = byte;
    }
    return dest;
}
