# SU Firmware Makefile
# 使用 generic.mk 进行构建
# 支持 Spike 模拟器和 Testbench 两种构建模式

# 工具链路径
RISCV_PREFIX ?= /home/korben/tools/riscv/master-v20251230/bin/riscv64-unknown-elf-

# Icarus Verilog 工具
IVERILOG = iverilog
VVP = vvp

# 架构配置（必须在包含 generic.mk 前定义）
ARCH = rv32imc_zicsr
ABI = ilp32

# 编译选项
CFLAGS = -march=$(ARCH) -mabi=$(ABI) -O0 -Wall -Wextra
CFLAGS += -I.. -I../common -DSU_FIRMWARE
# 禁用浮点 printf 以避免 libgcc 浮点库依赖
CFLAGS += -DPRINTF_DISABLE_SUPPORT_FLOAT

# 源文件
FIRMWARE_SRCS = main.c
BUILD_COMMAND_HANDLERS = 1

# 包含通用构建规则
include ../generic.mk

# =============================================================================
# Spike 构建目标（默认）
# =============================================================================
.PHONY: spike install

spike:
	$(MAKE) TB_BUILD=0

install: spike
	@mkdir -p ../../build/bin
	cp build/firmware.elf ../../build/bin/firmware_su.elf

# =============================================================================
# TB 构建目标
# =============================================================================
.PHONY: tb vvp run

# TB 固件构建（generic.mk 自动处理 TB_BUILD=1 的配置）
tb:
	@echo "构建 TB 固件..."
	@$(MAKE) TB_BUILD=1
	@$(MAKE) TB_BUILD=1 vmem
	@echo "TB 固件构建完成: $(TB_VMEM)"

# TB 构建路径
TB_BUILD_DIR = build/tb
TB_VMEM = $(TB_BUILD_DIR)/firmware.vmem
TB_VVP = $(TB_BUILD_DIR)/testbench.vvp

# 构建 testbench VVP
TB_DIR = ../../tb
PICORV32_DIR = ../../../

vvp:
	@echo "构建 Testbench VVP: $(TB_VVP)"
	@mkdir -p $(TB_BUILD_DIR)
	$(IVERILOG) -o $(TB_VVP) \
		-DCOMPRESSED_ISA=1 \
		$(TB_DIR)/testbench.v \
		$(PICORV32_DIR)/picorv32.v
	@echo "VVP 构建完成"

# 运行仿真（完整流程：构建固件 -> 构建 VVP -> 运行仿真）
run: tb vvp
	@echo "运行仿真..."
	@rm -f $(TB_BUILD_DIR)/testbench.vcd $(TB_BUILD_DIR)/testbench.trace
	@cd $(TB_BUILD_DIR) && $(VVP) ./testbench.vvp +firmware="$(PWD)/$(TB_VMEM)" +vcd +trace +vcdpath="$(PWD)/$(TB_BUILD_DIR)"
	@echo "仿真完成"
	@echo "  VCD: $(TB_BUILD_DIR)/testbench.vcd"
	@echo "  Trace: $(TB_BUILD_DIR)/testbench.trace"

# =============================================================================
# 帮助信息
# =============================================================================
.PHONY: help

help:
	@echo "SU Firmware 构建帮助"
	@echo "===================="
	@echo "Spike 构建:"
	@echo "  make         - 构建 Spike 版本 (默认)"
	@echo "  make spike   - 构建 Spike 版本"
	@echo "  make install - 安装到 ../../build/bin/"
	@echo ""
	@echo "TB 构建:"
	@echo "  make tb      - 构建 Testbench 版本"
	@echo "  make vvp     - 构建 testbench.vvp"
	@echo "  make run     - 运行仿真"
	@echo ""
	@echo "清理:"
	@echo "  make clean   - 清理所有构建产物"
	@echo ""
	@echo "TB 构建输出目录: build/tb/"
	@echo "  - firmware.elf"
	@echo "  - firmware.vmem (用于 $readmemh)"
	@echo "  - testbench.vvp"
	@echo "  - testbench.vcd (运行后生成)"
