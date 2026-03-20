// TB Test Report Implementation
// Writes control codes to 0x10000000 for testbench to detect

#include <stdint.h>
#include <stddef.h>
#include "test_report.h"

// Output address for tb (matches testbench.v monitor)
#define TB_OUTPUT_ADDR 0x10000000

// Control codes (from verif/tests/common/sim_show.h)
#define RISCV_QUIT   0x00
#define RISCV_START  0x80
#define RISCV_FINISH 0x81
#define RISCV_FAIL   0x82
#define RISCV_PASS   0x83

static inline void tb_putchar(char c) {
    *(volatile char *)TB_OUTPUT_ADDR = c;
}

void test_report(test_result_t result) {
    if (result == 0) {
        tb_putchar(RISCV_PASS);
    } else {
        tb_putchar(RISCV_FAIL);
    }
    tb_putchar(RISCV_QUIT);
    while (1);
}

void test_pass(void) {
    tb_putchar(RISCV_PASS);
    tb_putchar(RISCV_QUIT);
    while (1);
}

void test_fail(test_result_t reason) {
    (void)reason;
    tb_putchar(RISCV_FAIL);
    tb_putchar(RISCV_QUIT);
    while (1);
}

void test_fail_with_count(uint32_t error_count) {
    (void)error_count;
    tb_putchar(RISCV_FAIL);
    tb_putchar(RISCV_QUIT);
    while (1);
}
