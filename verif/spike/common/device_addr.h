#ifndef FIRMWARE_DEVICE_ADDR_H
#define FIRMWARE_DEVICE_ADDR_H

#include <stdint.h>

// ============================================================================
// 设备基地址定义
// ============================================================================
// 注意：这些地址必须与 Simulator 中的总线映射一致
// 参见：src/top/simulator.h 中的 DeviceAddress 命名空间
// ============================================================================

// UART 设备
#define UART_BASE             0x11000000
#define VE_UART_BASE          0x11001000  // VE 专用 UART 地址（避免与 SU 冲突）

// Barrier 设备 (1MB)
#define BARRIER_DEV_BASE      0x20100000

// Semaphore 设备 (1MB)
#define SEMAPHORE_DEV_BASE    0x20200000

// RingBuffer 设备 (1MB) - 移到 DMA 前面
#define RING_BUFFER_DEV_BASE  0x20300000

// 双 M2S DMA 设备 (各 1MB)
#define M2S0_DMA_DEV_BASE     0x20400000
#define M2S1_DMA_DEV_BASE     0x20500000

// 双 S2M DMA 设备 (各 1MB)
#define S2M0_DMA_DEV_BASE     0x20600000
#define S2M1_DMA_DEV_BASE     0x20700000

// VE CSR 寄存器 (通过 SimpleBus 访问)
#define VE_CSR_DEV_BASE       0x20800000

// DMA Out 设备 (1MB)
#define DMA_OUT_DEV_BASE      0x20900000

// Copy Engine 设备 (1MB)
#define CE_DEV_BASE           0x20A00000

// GEMM 设备 (1MB)
#define GEMM_DEV_BASE         0x20B00000

// S2M2 DMA 设备 (1MB) - 第三个 S2M 通道
#define S2M2_DMA_DEV_BASE     0x20C00000

// 注意：M2S_DMA_DEV_BASE 和 S2M_DMA_DEV_BASE 已被移除
// 请明确使用 M2S0_DMA_DEV_BASE / M2S1_DMA_DEV_BASE
// 或 S2M0_DMA_DEV_BASE / S2M1_DMA_DEV_BASE

// 统一内存设备（与 Simulator 中的 UnifiedMemoryDevice 对应）
// 注意：固件通过 Spike 的内存系统访问这些区域，与 DMA 通过 SimpleBus 访问的是同一物理内存
#define GLOBAL_MEM_BASE       0x80000000  // 全局共享内存 (1GB) - global_shm_array
#define GLOBAL_MEM_SIZE       0x40000000  // 1GB

#define LOCAL_MEM_BASE        0xD0000000  // 本地内存 (16MB) - local_shm_array
#define LOCAL_MEM_SIZE        0x01000000  // 16MB

#define CONST_MEM_BASE        0xD4000000  // 只读内存 (128MB) - const_shm_array
#define CONST_MEM_SIZE        0x08000000  // 128MB

// 兼容旧代码的别名（已弃用，请使用新的命名）
#define SRAM_BASE             CONST_MEM_BASE  // 兼容旧代码
#define DRAM_BASE             GLOBAL_MEM_BASE  // 兼容旧代码

// 固件中使用的共享内存别名（与内存区域名称一致）
#define GLOBAL_SHM_BASE       GLOBAL_MEM_BASE
#define LOCAL_SHM_BASE        LOCAL_MEM_BASE
#define CONST_SHM_BASE        CONST_MEM_BASE

#endif // FIRMWARE_DEVICE_ADDR_H
