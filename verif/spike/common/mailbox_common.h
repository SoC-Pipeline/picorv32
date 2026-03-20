#ifndef _MAILBOX_COMMON_H

#define _MAILBOX_COMMON_H

#include <stdint.h>
#include "errors.h"

// Mailbox 基础地址
#define MAILBOX_BASE          0x60000000

// 寄存器偏移 (按 rvv_mailbox_dev.md 设计)
// 地址 0x0000: STATUS (32位)
// 地址 0x0008: COMMAND (32位)
// 地址 0x000C: RESPONSE (32位)
// 地址 0x0020-0x0038: DATA0-3 (64位)
#define MAILBOX_STATUS_OFFSET     0x0000
#define MAILBOX_COMMAND_OFFSET    0x0008
#define MAILBOX_RESPONSE_OFFSET   0x000C
#define MAILBOX_DATA0_OFFSET      0x0020  // 64位数据寄存器
#define MAILBOX_DATA1_OFFSET      0x0028
#define MAILBOX_DATA2_OFFSET      0x0030
#define MAILBOX_DATA3_OFFSET      0x0038

// 状态寄存器位定义
#define MAILBOX_READY      0x00000001
#define MAILBOX_BUSY       0x00000002
#define MAILBOX_ERROR      0x00000004
#define MAILBOX_VECTOR_MODE 0x00000008

// 命令编码
#define MAILBOX_CMD_HELLO          0x00000001
#define MAILBOX_CMD_HI             0x00000002
#define MAILBOX_CMD_VECTOR_LOAD    0x00000010
#define MAILBOX_CMD_VECTOR_STORE   0x00000011
#define MAILBOX_CMD_VECTOR_COMPUTE 0x00000012
#define MAILBOX_CMD_SOFTMAX        0x00000020
#define MAILBOX_CMD_EXP            0x00000021
#define MAILBOX_CMD_QUANT          0x00000022
#define MAILBOX_CMD_RMS_NORM       0x00000023
#define MAILBOX_CMD_ROPE           0x00000024
#define MAILBOX_CMD_BIN_BCAST_ADD  0x00000030
#define MAILBOX_CMD_BIN_BCAST_SUB  0x00000031
#define MAILBOX_CMD_BIN_BCAST_MUL  0x00000032
#define MAILBOX_CMD_BIN_BCAST_DIV  0x00000033
#define MAILBOX_CMD_BIN_BCAST_MOD  0x00000034
#define MAILBOX_CMD_UNARY_ABS      0x00000040
#define MAILBOX_CMD_UNARY_SGN      0x00000041
#define MAILBOX_CMD_UNARY_NEG      0x00000042
#define MAILBOX_CMD_UNARY_STEP     0x00000043
#define MAILBOX_CMD_UNARY_RELU     0x00000044
#define MAILBOX_CMD_UNARY_SILU     0x00000045

// C++ 特定的定义
#ifdef __cplusplus

// 命名空间，用于 C++
namespace mailbox_common {
    // 寄存器偏移
    constexpr uint64_t STATUS_OFFSET      = MAILBOX_STATUS_OFFSET;
    constexpr uint64_t COMMAND_OFFSET     = MAILBOX_COMMAND_OFFSET;
    constexpr uint64_t RESPONSE_OFFSET    = MAILBOX_RESPONSE_OFFSET;
    constexpr uint64_t DATA0_OFFSET       = MAILBOX_DATA0_OFFSET;
    constexpr uint64_t DATA1_OFFSET       = MAILBOX_DATA1_OFFSET;
    constexpr uint64_t DATA2_OFFSET       = MAILBOX_DATA2_OFFSET;
    constexpr uint64_t DATA3_OFFSET       = MAILBOX_DATA3_OFFSET;
    
    // 状态寄存器位
    constexpr uint32_t READY      = MAILBOX_READY;
    constexpr uint32_t BUSY       = MAILBOX_BUSY;
    constexpr uint32_t ERROR      = MAILBOX_ERROR;
    constexpr uint32_t VECTOR_MODE = MAILBOX_VECTOR_MODE;
    
    // 命令编码
    constexpr uint32_t CMD_HELLO          = MAILBOX_CMD_HELLO;
    constexpr uint32_t CMD_HI             = MAILBOX_CMD_HI;
    constexpr uint32_t CMD_VECTOR_LOAD    = MAILBOX_CMD_VECTOR_LOAD;
    constexpr uint32_t CMD_VECTOR_STORE   = MAILBOX_CMD_VECTOR_STORE;
    constexpr uint32_t CMD_VECTOR_COMPUTE = MAILBOX_CMD_VECTOR_COMPUTE;
    constexpr uint32_t CMD_SOFTMAX        = MAILBOX_CMD_SOFTMAX;
    constexpr uint32_t CMD_EXP            = MAILBOX_CMD_EXP;
    constexpr uint32_t CMD_QUANT          = MAILBOX_CMD_QUANT;
    constexpr uint32_t CMD_RMS_NORM       = MAILBOX_CMD_RMS_NORM;
    constexpr uint32_t CMD_BIN_BCAST_ADD  = MAILBOX_CMD_BIN_BCAST_ADD;
    constexpr uint32_t CMD_BIN_BCAST_SUB  = MAILBOX_CMD_BIN_BCAST_SUB;
    constexpr uint32_t CMD_BIN_BCAST_MUL  = MAILBOX_CMD_BIN_BCAST_MUL;
    constexpr uint32_t CMD_BIN_BCAST_DIV  = MAILBOX_CMD_BIN_BCAST_DIV;
    constexpr uint32_t CMD_BIN_BCAST_MOD  = MAILBOX_CMD_BIN_BCAST_MOD;
    constexpr uint32_t CMD_UNARY_ABS      = MAILBOX_CMD_UNARY_ABS;
    constexpr uint32_t CMD_UNARY_SGN      = MAILBOX_CMD_UNARY_SGN;
    constexpr uint32_t CMD_UNARY_NEG      = MAILBOX_CMD_UNARY_NEG;
    constexpr uint32_t CMD_UNARY_STEP     = MAILBOX_CMD_UNARY_STEP;
    constexpr uint32_t CMD_UNARY_RELU     = MAILBOX_CMD_UNARY_RELU;
    constexpr uint32_t CMD_UNARY_SILU     = MAILBOX_CMD_UNARY_SILU;
}

#endif // __cplusplus

#endif // _MAILBOX_COMMON_H
