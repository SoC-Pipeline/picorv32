/* Utility functions for R100 firmware testing
 * Based on riscv-tests/benchmarks/common/util.h
 */

#ifndef UTIL_H
#define UTIL_H

#include <stdint.h>
#include <stddef.h>
#include "syscalls.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Verify that two arrays are equal
 * Returns 0 if equal, 1 if different
 */
static inline int verify(const void* a, const void* b, size_t n)
{
    const uint8_t* pa = (const uint8_t*)a;
    const uint8_t* pb = (const uint8_t*)b;
    for (size_t i = 0; i < n; i++) {
        if (pa[i] != pb[i]) {
            return 1;
        }
    }
    return 0;
}

/* Linear Feedback Shift Register for pseudo-random numbers
 * Returns next value in sequence
 */
static inline uint32_t lfsr(uint32_t x)
{
    /* Galois LFSR with polynomial x^32 + x^31 + x^29 + x + 1 */
    return (x >> 1) ^ (0x80000000 & -(x & 1));
}

/* Memory barrier */
#define barrier() asm volatile("" ::: "memory")

/* Test result macros */
#define TEST_PASS()  tohost_exit(0)
#define TEST_FAIL()  tohost_exit(1)

/* Static assertion */
#define static_assert(cond) _Static_assert(cond, #cond)

#ifdef __cplusplus
}
#endif

#endif /* UTIL_H */
