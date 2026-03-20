#ifndef _FIRMWARE_MAILBOX_H
#define _FIRMWARE_MAILBOX_H

#include <stdint.h>
#include "../common/mailbox_common.h"

// 函数声明
void handle_mailbox_command(void);
uint32_t read_mailbox_reg(uint32_t offset);
void write_mailbox_reg(uint32_t offset, uint32_t value);

// 命令处理函数 (新接口：使用 data0-3)
uint32_t handle_hello_command(void);
uint32_t handle_hi_command(void);
uint32_t handle_vector_load(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3);
uint32_t handle_vector_store(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3);
uint32_t handle_vector_compute(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3);
uint32_t handle_softmax_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3);
uint32_t handle_exp_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3);
uint32_t handle_quant_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3);
uint32_t handle_rms_norm_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3);
uint32_t handle_bin_bcast_add_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3);
uint32_t handle_bin_bcast_sub_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3);
uint32_t handle_bin_bcast_mul_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3);
uint32_t handle_bin_bcast_div_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3);
uint32_t handle_bin_bcast_mod_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3);
uint32_t handle_unary_abs_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3);
uint32_t handle_unary_sgn_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3);
uint32_t handle_unary_neg_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3);
uint32_t handle_unary_step_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3);
uint32_t handle_unary_relu_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3);
uint32_t handle_unary_silu_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3);

// 工具函数
void delay(uint32_t cycles);

// Mailbox 设备访问函数 (新接口)
uint32_t mailbox_read_status(void);
uint32_t mailbox_read_command(void);
uint64_t mailbox_read_data0(void);
uint64_t mailbox_read_data1(void);
uint64_t mailbox_read_data2(void);
uint64_t mailbox_read_data3(void);
void mailbox_write_response(uint32_t value);
void mailbox_clear_busy(void);
int mailbox_has_command(void);
void mailbox_send_response(uint32_t response);

#include "../common/printf.h"

#endif // _FIRMWARE_MAILBOX_H
