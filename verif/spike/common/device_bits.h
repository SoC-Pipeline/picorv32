#ifndef FIRMWARE_DEVICE_BITS_H
#define FIRMWARE_DEVICE_BITS_H

// ============================================================================
// 设备寄存器位定义
// ============================================================================

// ============================================================================
// Semaphore 设备寄存器位定义
// ============================================================================
#define SEMAPHORE_BAR_NUM_WID      9   // Barrier 索引位宽
#define SEMAPHORE_QUERY_NUM_WID    3   // Query 索引位宽
#define SEMAPHORE_COUNT_WID        16  // Count 值位宽
#define SEMAPHORE_WDATA_WID        23  // 写数据位宽 (QUERY_NUM_WID + COUNT_WID + 2 + 2)
#define SEMAPHORE_BIT_CLR          22  // Clear 位位置 (WDATA_WID - 1)
#define SEMAPHORE_BIT_INC          21  // Increment 位位置 (WDATA_WID - 2)

// ============================================================================
// Barrier 设备寄存器位定义
// ============================================================================
#define BARRIER_WG_INDEX_WID       5   // Workgroup 索引位宽
#define BARRIER_BAR_INDEX_WID      6   // Barrier 索引位宽
#define BARRIER_EVENT_ENCODED_SIZE 11  // 编码事件大小 (5 + 6)

// ============================================================================
// DMA 设备寄存器位定义（M2S 和 S2M 通用）
// ============================================================================
// 通用 DMA 配置位定义
#define DMA_STATUS_READY          0   // DMA 就绪状态
#define DMA_STATUS_BUSY           1   // DMA 忙碌状态

// M2S DMA 特定位定义
#define M2S_COPY_STREAM_MODE      1   // Copy 模式（地址递增）
#define M2S_STREAM_MODE           0   // Stream 模式（地址不变）

// S2M DMA 特定位定义
#define S2M_WDMA_ENABLE           1   // 使能 DMA 写入
#define S2M_WDMA_DISABLE          0   // 禁用 DMA 写入

// ============================================================================
// RingBuffer 设备寄存器位定义
// ============================================================================
#define RINGBUFFER_FIFO_ADDR_WIDTH 16  // FIFO 地址宽度
#define RINGBUFFER_FIFO_DATA_WIDTH 32  // FIFO 数据宽度
#define RINGBUFFER_BATCH_END       0xFFFF  // 批次结束标记

// ============================================================================
// RingBuffer 通道定义 - 对应下游设备绑定
// ============================================================================
// Channel 0-1: M2S DMA (4字节写入)
#define RB_CH_M2S0          0   // M2S0 DMA 配置通道
#define RB_CH_M2S1          1   // M2S1 DMA 配置通道

// Channel 2-3: S2M DMA (4字节写入)
#define RB_CH_S2M0          2   // S2M0 DMA 配置通道
#define RB_CH_S2M1          3   // S2M1 DMA 配置通道

// Channel 4: VE CSR (8字节写入)
#define RB_CH_VE_CSR        4   // VE CSR 配置通道

// Channel 5: CE (4字节写入)
#define RB_CH_CE            5   // Copy Engine 配置通道

// Channel 6: GEMM (4字节写入)
#define RB_CH_GEMM          6   // GEMM 配置通道

// Channel 7: S2M2 (4字节写入)
#define RB_CH_S2M2          7   // S2M2 DMA 配置通道

#endif // FIRMWARE_DEVICE_BITS_H