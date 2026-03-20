#include <stdbool.h>
#include <stdint.h>

#include "../common/printf.h"
#include "../common/syscalls.h"
#include "../common/test_report.h"
#include "../common/csr_addr.h"
#include "../common/mailbox_common.h"
#include "../common/command_handlers.h"
#include "../common/errors.h"
#include "../common/device_addr.h"
#include "../common/csr_compat.h"

// 延迟函数
void delay(uint32_t cycles) {
  for (volatile uint32_t i = 0; i < cycles; i++) {
    // 空循环
  }
}

// SU 固件主函数
void main(void) {
  printf("========================================\n");
  printf("[SU_FIRMWARE]: Scalar Unit starting...\n");
  printf("[SU_FIRMWARE]: Base address: 0x80000000\n");
  printf("========================================\n");

  // 循环等待，轮询 Mail 数据
  uint32_t a = 10;
  uint32_t b = 20;
  printf("a = %d, b = %d\n", a, b);
  printf("[SU_FIRMWARE]: Entering main loop...\n");

  test_pass();

  printf("[SU_FIRMWARE] Firmware execution complete\n");
  while (1) {
    delay(1000);
  }
}
