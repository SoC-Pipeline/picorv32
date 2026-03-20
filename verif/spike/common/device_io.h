#ifndef FIRMWARE_DEVICE_IO_H
#define FIRMWARE_DEVICE_IO_H

#include <stdint.h>

// ============================================================================
// 设备寄存器访问函数
// ============================================================================
// 使用 static inline 函数确保性能，同时保持类型安全
// volatile 关键字防止编译器优化掉内存访问
// ============================================================================

/**
 * @brief 从设备寄存器读取 32 位值
 * @param addr 设备寄存器地址
 * @return 32 位值
 */
static inline uint32_t dev_read32(uintptr_t addr) {
  return *((volatile uint32_t*)(addr));
}

/**
 * @brief 向设备寄存器写入 32 位值
 * @param addr 设备寄存器地址
 * @param value 要写入的 32 位值
 */
static inline void dev_write32(uintptr_t addr, uint32_t value) {
  *((volatile uint32_t*)(addr)) = value;
}

/**
 * @brief 从设备寄存器读取 64 位值
 * @param addr 设备寄存器地址
 * @return 64 位值
 * 
 * 注意：在 RV32 下，使用两个 32-bit 读取组合成 64-bit 值
 */
static inline uint64_t dev_read64(uintptr_t addr) {
#if __riscv_xlen == 32
  // RV32：使用两个 32-bit 读取
  uint32_t low = *((volatile uint32_t*)(addr));
  uint32_t high = *((volatile uint32_t*)(addr + 4));
  return ((uint64_t)high << 32) | low;
#else
  // RV64：直接 64-bit 读取
  return *((volatile uint64_t*)(addr));
#endif
}

/**
 * @brief 向设备寄存器写入 64 位值
 * @param addr 设备寄存器地址
 * @param value 要写入的 64 位值
 * 
 * 注意：在 RV32 下，拆分为两个 32-bit 写入
 */
static inline void dev_write64(uintptr_t addr, uint64_t value) {
#if __riscv_xlen == 32
  // RV32：拆分为两个 32-bit 写入
  uint32_t low = (uint32_t)(value & 0xFFFFFFFFULL);
  uint32_t high = (uint32_t)(value >> 32);
  *((volatile uint32_t*)(addr)) = low;
  *((volatile uint32_t*)(addr + 4)) = high;
#else
  // RV64：直接 64-bit 写入
  *((volatile uint64_t*)(addr)) = value;
#endif
}

#endif // FIRMWARE_DEVICE_IO_H