#ifndef _COMMAND_HANDLERS_H
#define _COMMAND_HANDLERS_H

#include <stdint.h>
#include <stdarg.h>
#include "../common/errors.h"

// ============================================================================
// 内存访问函数声明（从 main.c 导入）
// ============================================================================

extern bool is_valid_shm_addr(uintptr_t addr);

// 命令处理函数声明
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

#endif // _COMMAND_HANDLERS_H
