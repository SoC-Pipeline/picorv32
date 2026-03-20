#ifndef _ERRORS_H
#define _ERRORS_H

#include <stdint.h>

// ============================================================
// 通用错误码 (0x00-0x0F)
// ============================================================
#define ERR_SUCCESS          0x00000000
#define ERR_INVALID_CMD      0x00000001
#define ERR_INVALID_PARAM    0x00000002
#define ERR_MEM_ACCESS       0x00000003
#define ERR_VECTOR_CONFIG    0x00000004
#define ERR_NOT_IMPLEMENTED  0x00000005

// C++ specific enum for better type safety
#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ERR_SUCCESS_ENUM = ERR_SUCCESS,
    ERR_INVALID_CMD_ENUM = ERR_INVALID_CMD,
    ERR_INVALID_PARAM_ENUM = ERR_INVALID_PARAM,
    ERR_MEM_ACCESS_ENUM = ERR_MEM_ACCESS,
    ERR_VECTOR_CONFIG_ENUM = ERR_VECTOR_CONFIG,
    ERR_NOT_IMPLEMENTED_ENUM = ERR_NOT_IMPLEMENTED
} error_code_t;

#ifdef __cplusplus
}
#endif

// Mailbox 错误码（兼容性定义）
#define MAILBOX_ERR_SUCCESS       ERR_SUCCESS
#define MAILBOX_ERR_INVALID_CMD   ERR_INVALID_CMD
#define MAILBOX_ERR_INVALID_PARAM ERR_INVALID_PARAM
#define MAILBOX_ERR_MEM_ACCESS    ERR_MEM_ACCESS
#define MAILBOX_ERR_VECTOR_CONFIG ERR_VECTOR_CONFIG
#define MAILBOX_ERR_NOT_IMPLEMENTED ERR_NOT_IMPLEMENTED

// ============================================================
// 指令测试错误码 (0x10-0x7F)
// ============================================================
#define ERR_XPERIA_ADD      0x10  // 标量加法测试
#define ERR_XPERIV_ADD      0x30  // 向量加法测试
#define ERR_XPERIV_MUL      0x40  // 向量乘法测试
#define ERR_EXP             0x50  // 指数运算测试
#define ERR_SOFTMAX         0x60  // Softmax 测试
#define ERR_QUANT           0x70  // 量化测试

// ============================================================
// CSR 测试错误码 (0xE0-0xEF)
// ============================================================
#define ERR_CSR_READ        0xE0
#define ERR_CSR_WRITE       0xE1
#define ERR_CSR_MAIL_DATA   0xE2
#define ERR_CSR_VALID       0xE3
#define ERR_CSR_BO_DONE     0xE4
#define ERR_CSR_SE_UP       0xE5
#define ERR_CSR_SE_LOCK     0xE6
#define ERR_CSR_SE_COUNT    0xE7

#endif // _ERRORS_H