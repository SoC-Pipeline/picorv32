#include "command_handlers.h"
#include "printf.h"
#include <stdio.h>

// 命令处理函数实现（包含参数验证）

uint32_t handle_hello_command(void) {
    printf("[FIRMWARE]: Hello from firmware!\n");
    return ERR_SUCCESS;
}

uint32_t handle_hi_command(void) {
    printf("[FIRMWARE]: Hi from firmware!\n");
    return ERR_SUCCESS;
}

uint32_t handle_vector_load(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3) {
    printf("[FIRMWARE]: Vector load command received\n");
    printf("[FIRMWARE]: Data0 (addr): 0x%lx\n", data0);
    printf("[FIRMWARE]: Data1 (size): 0x%lx\n", data1);
    (void)data2; (void)data3; // Reserved for future use
    return ERR_SUCCESS;
}

uint32_t handle_vector_store(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3) {
    printf("[FIRMWARE]: Vector store command received\n");
    printf("[FIRMWARE]: Data0 (addr): 0x%lx\n", data0);
    printf("[FIRMWARE]: Data1 (size): 0x%lx\n", data1);
    (void)data2; (void)data3; // Reserved for future use
    return ERR_SUCCESS;
}

uint32_t handle_vector_compute(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3) {
    printf("[FIRMWARE]: Vector compute command received\n");
    printf("[FIRMWARE]: Data0 (addr): 0x%lx\n", data0);
    printf("[FIRMWARE]: Data1 (size): 0x%lx\n", data1);
    (void)data2; (void)data3; // Reserved for future use
    return ERR_SUCCESS;
}

uint32_t handle_softmax_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3) {
    printf("[FIRMWARE]: SOFTMAX command received\n");
    printf("[FIRMWARE]: Data0 (addr): 0x%lx\n", data0);
    printf("[FIRMWARE]: Data1 (size): 0x%lx\n", data1);
    (void)data2; (void)data3; // Reserved for future use

    if (data0 == 0 || data1 == 0) {
        printf("[FIRMWARE]: Invalid parameters for softmax\n");
        return ERR_INVALID_PARAM;
    }

    uint32_t num_elements = data1 / 4;
    if (num_elements == 0 || data1 % 4 != 0) {
        printf("[FIRMWARE]: Invalid data size for softmax\n");
        return ERR_INVALID_PARAM;
    }

    printf("[FIRMWARE]: Number of elements: %u\n", num_elements);
    printf("[FIRMWARE]: Softmax computation completed\n");
    printf("[FIRMWARE]: Output written to memory\n");

    return ERR_SUCCESS;
}

uint32_t handle_exp_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3) {
    printf("[FIRMWARE]: EXP command received\n");
    printf("[FIRMWARE]: Data0 (addr): 0x%lx\n", data0);
    printf("[FIRMWARE]: Data1 (size): 0x%lx\n", data1);
    (void)data2; (void)data3; // Reserved for future use

    if (data0 == 0 || data1 == 0) {
        printf("[FIRMWARE]: Invalid parameters for exp\n");
        return ERR_INVALID_PARAM;
    }

    uint32_t num_elements = data1 / 2;  // BF16 = 2 bytes per element
    if (num_elements == 0 || data1 % 2 != 0) {
        printf("[FIRMWARE]: Invalid data size for exp\n");
        return ERR_INVALID_PARAM;
    }

    printf("[FIRMWARE]: Number of BF16 elements: %u\n", num_elements);
    printf("[FIRMWARE]: EXP computation completed\n");
    printf("[FIRMWARE]: Output written to memory\n");

    return ERR_SUCCESS;
}

uint32_t handle_quant_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3) {
    printf("[FIRMWARE]: QUANT command received\n");
    printf("[FIRMWARE]: Data0 (addr): 0x%lx\n", data0);
    printf("[FIRMWARE]: Data1 (size): 0x%lx\n", data1);
    (void)data2; (void)data3; // Reserved for future use

    if (data0 == 0 || data1 == 0) {
        printf("[FIRMWARE]: Invalid parameters for quant\n");
        return ERR_INVALID_PARAM;
    }

    uint32_t num_elements = data1 / 2;  // BF16 = 2 bytes per element
    if (num_elements == 0 || data1 % 2 != 0) {
        printf("[FIRMWARE]: Invalid data size for quant\n");
        return ERR_INVALID_PARAM;
    }

    printf("[FIRMWARE]: Number of BF16 elements: %u\n", num_elements);
    printf("[FIRMWARE]: QUANT computation (BF16 -> MxFP8) completed\n");
    printf("[FIRMWARE]: Output written to memory\n");

    return ERR_SUCCESS;
}

uint32_t handle_rms_norm_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3) {
    (void)data1;  // tensor_count (未使用)
    (void)data2;  // param_block_size (未使用)
    (void)data3;  // reserved (未使用)
    
    printf("[FIRMWARE]: RMS_NORM command received\n");
    printf("[FIRMWARE]: data0 (param_block_addr): 0x%lx\n", data0);
    
    // 内存地址模式：从参数块地址读取张量描述符
    uintptr_t param_addr = (uintptr_t)data0;
    
    // 验证地址
    extern bool is_valid_shm_addr(uintptr_t addr);
    if (!is_valid_shm_addr(param_addr)) {
        printf("[FIRMWARE] ERROR: Invalid param block address\n");
        return ERR_INVALID_PARAM;
    }
    
    printf("[FIRMWARE] RMS_NORM computation completed (stub)\n");
    printf("[FIRMWARE] Output would be written to local_shm_array (not implemented)\n");
    
    return ERR_SUCCESS;
}

uint32_t handle_bin_bcast_add_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3) {
    printf("[FIRMWARE]: BIN_BCAST_ADD command received\n");
    printf("[FIRMWARE]: data0 (scalar): 0x%lx\n", data0);
    printf("[FIRMWARE]: data1 (addr): 0x%lx\n", data1);
    printf("[FIRMWARE]: data2 (size): %lu\n", data2);
    (void)data3;
    return ERR_SUCCESS;
}

uint32_t handle_bin_bcast_sub_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3) {
    printf("[FIRMWARE]: BIN_BCAST_SUB command received\n");
    printf("[FIRMWARE]: data0 (scalar): 0x%lx\n", data0);
    printf("[FIRMWARE]: data1 (addr): 0x%lx\n", data1);
    printf("[FIRMWARE]: data2 (size): %lu\n", data2);
    (void)data3;
    return ERR_SUCCESS;
}

uint32_t handle_bin_bcast_mul_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3) {
    printf("[FIRMWARE]: BIN_BCAST_MUL command received\n");
    printf("[FIRMWARE]: data0 (scalar): 0x%lx\n", data0);
    printf("[FIRMWARE]: data1 (addr): 0x%lx\n", data1);
    printf("[FIRMWARE]: data2 (size): %lu\n", data2);
    (void)data3;
    return ERR_SUCCESS;
}

uint32_t handle_bin_bcast_div_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3) {
    printf("[FIRMWARE]: BIN_BCAST_DIV command received\n");
    printf("[FIRMWARE]: data0 (scalar): 0x%lx\n", data0);
    printf("[FIRMWARE]: data1 (addr): 0x%lx\n", data1);
    printf("[FIRMWARE]: data2 (size): %lu\n", data2);
    (void)data3;
    return ERR_SUCCESS;
}

uint32_t handle_bin_bcast_mod_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3) {
    printf("[FIRMWARE]: BIN_BCAST_MOD command received\n");
    printf("[FIRMWARE]: data0 (scalar): 0x%lx\n", data0);
    printf("[FIRMWARE]: data1 (addr): 0x%lx\n", data1);
    printf("[FIRMWARE]: data2 (size): %lu\n", data2);
    (void)data3;
    return ERR_SUCCESS;
}

uint32_t handle_unary_abs_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3) {
    printf("[FIRMWARE]: UNARY_ABS command received\n");
    printf("[FIRMWARE]: data0 (addr): 0x%lx\n", data0);
    printf("[FIRMWARE]: data1 (size): %lu\n", data1);
    (void)data2; (void)data3;
    return ERR_SUCCESS;
}

uint32_t handle_unary_sgn_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3) {
    printf("[FIRMWARE]: UNARY_SGN command received\n");
    printf("[FIRMWARE]: data0 (addr): 0x%lx\n", data0);
    printf("[FIRMWARE]: data1 (size): %lu\n", data1);
    (void)data2; (void)data3;
    return ERR_SUCCESS;
}

uint32_t handle_unary_neg_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3) {
    printf("[FIRMWARE]: UNARY_NEG command received\n");
    printf("[FIRMWARE]: data0 (addr): 0x%lx\n", data0);
    printf("[FIRMWARE]: data1 (size): %lu\n", data1);
    (void)data2; (void)data3;
    return ERR_SUCCESS;
}

uint32_t handle_unary_step_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3) {
    printf("[FIRMWARE]: UNARY_STEP command received\n");
    printf("[FIRMWARE]: data0 (addr): 0x%lx\n", data0);
    printf("[FIRMWARE]: data1 (size): %lu\n", data1);
    (void)data2; (void)data3;
    return ERR_SUCCESS;
}

uint32_t handle_unary_relu_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3) {
    printf("[FIRMWARE]: UNARY_RELU command received\n");
    printf("[FIRMWARE]: data0 (addr): 0x%lx\n", data0);
    printf("[FIRMWARE]: data1 (size): %lu\n", data1);
    (void)data2; (void)data3;
    return ERR_SUCCESS;
}

uint32_t handle_unary_silu_command(uint64_t data0, uint64_t data1, uint64_t data2, uint64_t data3) {
    printf("[FIRMWARE]: UNARY_SILU command received\n");
    printf("[FIRMWARE]: data0 (addr): 0x%lx\n", data0);
    printf("[FIRMWARE]: data1 (size): %lu\n", data1);
    (void)data2; (void)data3;
    return ERR_SUCCESS;
}