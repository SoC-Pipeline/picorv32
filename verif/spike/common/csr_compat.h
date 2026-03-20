/**
 * @file csr_compat.h
 * @brief CSR 访问兼容性层 - 支持 rv32 和 rv64 架构
 * 
 * 本文件提供统一的 64-bit CSR 访问接口，自动适配 rv32（分两次 32-bit 访问）
 * 和 rv64（直接 64-bit 访问）架构。
 * 
 * 使用方式：
 *   #include "csr_compat.h"
 *   uint64_t data = csr_read64(CSR_MAIL_DATA0);
 *   csr_write64(CSR_MAIL_DATA0, value);
 */

#ifndef _CSR_COMPAT_H
#define _CSR_COMPAT_H

#include <stdint.h>
#include "csr_addr.h"

// ============================================================================
// 基础 CSR 读写宏（32-bit 和 64-bit 通用）
// ============================================================================

#define csr_read(csr) ({ \
  uint32_t _val; \
  asm volatile ("csrr %0, %1" : "=r"(_val) : "i"(csr)); \
  _val; \
})

#define csr_write(csr, val) \
  asm volatile ("csrw %0, %1" :: "i"(csr), "r"((uint32_t)(val)))

// ============================================================================
// 64-bit CSR 访问宏（自动适配 rv32/rv64）
// ============================================================================

#if __riscv_xlen == 32
// rv32: 64-bit CSR 需要分两次 32-bit 访问
// 根据 SpikeCSRDevice 的地址映射：
// - low 32-bit:  原始 CSR 地址 (0xBC0)
// - high 32-bit: 原始 CSR 地址 + 0x100 (0xCC0)

#define csr_read64(csr) ({ \
  uint32_t _lo = csr_read(csr); \
  uint32_t _hi = csr_read((csr) + 0x100); \
  ((uint64_t)_hi << 32) | _lo; \
})

#define csr_write64(csr, val) do { \
  csr_write(csr, (uint32_t)((val) & 0xFFFFFFFF)); \
  csr_write((csr) + 0x100, (uint32_t)((val) >> 32)); \
} while(0)

#else
// rv64: 直接 64-bit CSR 访问

#define csr_read64(csr) ({ \
  uint64_t _val; \
  asm volatile ("csrr %0, %1" : "=r"(_val) : "i"(csr)); \
  _val; \
})

#define csr_write64(csr, val) \
  asm volatile ("csrw %0, %1" :: "i"(csr), "r"((uint64_t)(val)))

#endif

// ============================================================================
// 兼容性别名（保持与旧代码兼容）
// ============================================================================

// 在 rv32 上，原有的 csr_read/write 仍然可以用于 32-bit 寄存器
// 对于 64-bit 寄存器，使用 csr_read64/csr_write64

#endif // _CSR_COMPAT_H
