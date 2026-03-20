# Hello Test Makefile for PicoRV32
# 支持 Firmware 编译和 Testbench 仿真

# =============================================================================
# 工具链配置
# =============================================================================
TOOLCHAIN_PREFIX ?= riscv64-unknown-elf-
CC = $(TOOLCHAIN_PREFIX)gcc
OBJCOPY = $(TOOLCHAIN_PREFIX)objcopy
OBJDUMP = $(TOOLCHAIN_PREFIX)objdump
SIZE = $(TOOLCHAIN_PREFIX)size

# Verilog 仿真工具
IVERILOG = iverilog
VVP = vvp

# =============================================================================
# 路径配置
# =============================================================================
# 当前测试目录
TEST_DIR = $(CURDIR)
BUILD_DIR = build
# 公共代码目录
COMMON_DIR = ../common
# PicoRV32 根目录
PICORV32_ROOT = ../../..
# Testbench 目录
TB_DIR = ../../tb

# =============================================================================
# 架构配置
# =============================================================================
ABI = ilp32
ARCH_C = rv32imc
ARCH_S = rv32imc

# 编译选项
CFLAGS_COMMON = -mabi=$(ABI) -Os --std=c99 -ffreestanding -nostdlib -I$(COMMON_DIR)
GCC_WARNS = -Wall -Wno-implicit-function-declaration
CFLAGS = $(CFLAGS_COMMON) -march=$(ARCH_C) $(GCC_WARNS)
ASFLAGS = -mabi=$(ABI) -march=$(ARCH_S)
LDFLAGS = -mabi=$(ABI) -march=$(ARCH_C) -ffreestanding -nostdlib \
          -Wl,--build-id=none,-Bstatic,-T,$(LINKER_SCRIPT),-Map,$(BUILD_DIR)/$(TARGET).map,--strip-debug

# =============================================================================
# Firmware 目标文件
# =============================================================================
TARGET = hello
TARGET_ELF = $(BUILD_DIR)/$(TARGET).elf
TARGET_BIN = $(BUILD_DIR)/$(TARGET).bin
TARGET_HEX = $(BUILD_DIR)/$(TARGET).hex
TARGET_DUMP = $(BUILD_DIR)/$(TARGET).dump
TARGET_VMEM = $(BUILD_DIR)/$(TARGET).vmem

STARTUP_SRC = $(COMMON_DIR)/start.S
STARTUP_OBJ = $(BUILD_DIR)/start.o
LINKER_SCRIPT = $(COMMON_DIR)/sections.lds

SRCS = main.c $(COMMON_DIR)/printf.c $(COMMON_DIR)/mini_libc.c
OBJS = $(patsubst %.c,$(BUILD_DIR)/%.o,$(notdir $(SRCS)))

# =============================================================================
# Testbench 目标文件
# =============================================================================
TB_VVP = $(BUILD_DIR)/testbench.vvp
TB_VCD = $(BUILD_DIR)/testbench.vcd
TB_TRACE = $(BUILD_DIR)/testbench.trace

# Testbench 源文件
TB_VERILOG_SRCS = $(TB_DIR)/testbench.v $(PICORV32_ROOT)/picorv32.v

# =============================================================================
# 默认目标
# =============================================================================
.PHONY: all firmware tb run run-vcd clean check help

# 构建所有目标
all: firmware tb

# =============================================================================
# Firmware 构建规则
# =============================================================================
firmware: $(TARGET_ELF) $(TARGET_BIN) $(TARGET_HEX) $(TARGET_DUMP) $(TARGET_VMEM)

# 创建 build 目录
$(shell mkdir -p $(BUILD_DIR))

# 编译启动代码 (汇编)
$(STARTUP_OBJ): $(STARTUP_SRC)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(ASFLAGS) -c $< -o $@

# 编译 C 文件模式规则
$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: $(COMMON_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# 链接 ELF 文件
$(TARGET_ELF): $(OBJS) $(STARTUP_OBJ) $(LINKER_SCRIPT)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(LDFLAGS) $(STARTUP_OBJ) $(OBJS) -lgcc -o $@
	@echo "[FW] 生成 ELF: $@"
	$(SIZE) $@

# 生成二进制文件
$(TARGET_BIN): $(TARGET_ELF)
	$(OBJCOPY) -O binary $< $@
	@echo "[FW] 生成 BIN: $@"

# 生成 Intel HEX 文件
$(TARGET_HEX): $(TARGET_ELF)
	$(OBJCOPY) -O ihex $< $@
	@echo "[FW] 生成 HEX: $@"

# 生成 Verilog $readmemh 可用的 hex 文件
$(TARGET_VMEM): $(TARGET_BIN)
	@python3 -c "import sys; f=open('$<','rb'); data=f.read(); f.close(); padding=b'\x00'*0x10000; full_data=padding+data; full_data=full_data+b'\x00'*(262144-len(full_data)) if len(full_data)<262144 else full_data; f=open('$@','w'); [f.write(f'{b:02x}\n') for b in full_data]; f.close(); print(f'[FW] 生成 VMEM: $@')"

# 生成反汇编文件
$(TARGET_DUMP): $(TARGET_ELF)
	$(OBJDUMP) -d -S $< > $@
	@echo "[FW] 生成 DUMP: $@"

# =============================================================================
# Testbench 构建规则
# =============================================================================
tb: $(TB_VVP)

# 构建 testbench.vvp (使用 verif/tests/hello/build/hello.vmem)
$(TB_VVP): $(TB_VERILOG_SRCS) $(TARGET_VMEM)
	@mkdir -p $(BUILD_DIR)
	$(IVERILOG) -o $@ $(TB_VERILOG_SRCS)
	@echo "[TB] 生成 VVP: $@"

# =============================================================================
# 仿真运行规则
# =============================================================================
# 运行仿真 (基本) - 在 tb 目录运行，然后清理临时文件
run: $(TB_VVP)
	@cp $(TB_VVP) $(TB_DIR)/testbench.vvp
	@cd $(TB_DIR) && $(VVP) testbench.vvp
	@rm -f $(TB_DIR)/testbench.vvp $(TB_DIR)/testbench.vcd $(TB_DIR)/testbench.trace
	@echo "[TB] 仿真完成"

# 运行仿真并生成 VCD 波形 (输出到 build 目录)
run-vcd: $(TB_VVP)
	@cp $(TB_VVP) $(TB_DIR)/testbench.vvp
	@cd $(TB_DIR) && $(VVP) testbench.vvp +vcd +vcdpath="$(TEST_DIR)/$(BUILD_DIR)"
	@rm -f $(TB_DIR)/testbench.vvp $(TB_DIR)/testbench.vcd $(TB_DIR)/testbench.trace
	@echo "[TB] 仿真完成 (含 VCD: $(BUILD_DIR)/testbench.vcd)"

# 运行仿真并生成 trace (输出到 build 目录)
run-trace: $(TB_VVP)
	@cp $(TB_VVP) $(TB_DIR)/testbench.vvp
	@cd $(TB_DIR) && $(VVP) testbench.vvp +trace +vcdpath="$(TEST_DIR)/$(BUILD_DIR)"
	@rm -f $(TB_DIR)/testbench.vvp $(TB_DIR)/testbench.vcd $(TB_DIR)/testbench.trace
	@echo "[TB] 仿真完成 (含 trace: $(BUILD_DIR)/testbench.trace)"

# 运行仿真 (所有调试信息，输出到 build 目录)
run-all: $(TB_VVP)
	@cp $(TB_VVP) $(TB_DIR)/testbench.vvp
	@cd $(TB_DIR) && $(VVP) testbench.vvp +vcd +trace +vcdpath="$(TEST_DIR)/$(BUILD_DIR)"
	@rm -f $(TB_DIR)/testbench.vvp $(TB_DIR)/testbench.vcd $(TB_DIR)/testbench.trace
	@echo "[TB] 仿真完成 (VCD + trace 在 $(BUILD_DIR)/ 目录)"

# =============================================================================
# 实用工具
# =============================================================================
# 检查工具链
check:
	@echo "==================================================================="
	@echo "工具链检查"
	@echo "==================================================================="
	@echo "RISC-V GCC: $(CC)"
	@$(CC) --version | head -1
	@echo ""
	@echo "Icarus Verilog: $(IVERILOG)"
	@$(IVERILOG) -V 2>&1 | head -1
	@echo ""
	@echo "VVP: $(VVP)"
	@$(VVP) -v 2>&1 | head -1
	@echo ""
	@echo "配置:"
	@echo "  ARCH (C):   $(ARCH_C)"
	@echo "  ARCH (ASM): $(ARCH_S)"
	@echo "  ABI:        $(ABI)"
	@echo "  BUILD_DIR:  $(BUILD_DIR)"
	@echo "==================================================================="

# 查看生成的文件列表
list:
	@echo "生成的文件:"
	@ls -lh $(BUILD_DIR)/ 2>/dev/null || echo "  (目录为空)"

# 清理
clean:
	rm -rf $(BUILD_DIR)
	@echo "清理完成"

# 清理只保留源代码
clean-all: clean

# =============================================================================
# 帮助信息
# =============================================================================
help:
	@echo "==================================================================="
	@echo "Hello Test Makefile for PicoRV32"
	@echo "==================================================================="
	@echo ""
	@echo "构建目标:"
	@echo "  make firmware    - 仅编译固件 (ELF/BIN/HEX/VMEM)"
	@echo "  make tb          - 仅编译 testbench (VVP)"
	@echo "  make all         - 编译固件和 testbench"
	@echo ""
	@echo "仿真运行:"
	@echo "  make run         - 运行仿真 (基本)"
	@echo "  make run-vcd     - 运行仿真并生成 VCD 波形"
	@echo "  make run-trace   - 运行仿真并生成指令 trace"
	@echo "  make run-all     - 运行仿真 (VCD + trace)"
	@echo ""
	@echo "其他:"
	@echo "  make check       - 检查工具链配置"
	@echo "  make list        - 列出生成的文件"
	@echo "  make clean       - 清理生成的文件"
	@echo "  make help        - 显示此帮助信息"
	@echo ""
	@echo "目录结构:"
	@echo "  固件输出: $(BUILD_DIR)/$(TARGET).{elf,bin,hex,vmem}"
	@echo "  Testbench: $(TB_VVP)"
	@echo "  波形文件: $(TB_VCD)"
	@echo "  Trace文件: $(TB_TRACE)"
	@echo ""
	@echo "注意: 编译前请确保已加载工具链:"
	@echo "  module load riscv-toolchain/master-v20251230"
	@echo "==================================================================="