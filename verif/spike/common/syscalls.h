/* Syscalls header for R100 firmware
 * Based on riscv-tests/benchmarks/common/syscalls.c
 */

#ifndef SYSCALLS_H
#define SYSCALLS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* HTIF tohost/fromhost memory-mapped registers */
extern volatile uint32_t tohost;
extern volatile uint32_t fromhost;

/* Exit to host using HTIF encoding: (code << 1) | 1
 * code = 0: PASS (tohost = 0x1)
 * code > 0: FAIL with error code
 */
void __attribute__((noreturn)) tohost_exit(uintptr_t code);

/* Standard exit function */
void exit(int code);

/* Trap handler - can be overridden by test code */
uintptr_t __attribute__((weak)) handle_trap(uintptr_t cause, uintptr_t epc, uintptr_t regs[32]);

#ifdef __cplusplus
}
#endif

#endif /* SYSCALLS_H */
