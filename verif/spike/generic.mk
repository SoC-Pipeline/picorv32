# Generic Makefile for RISC-V firmware
# 使用方法：在子目录的 Makefile 中定义 ARCH, FIRMWARE_SRCS 等，然后包含此文件

# 工具链配置（如果在包含此文件前未定义，则使用默认值）
RISCV_PREFIX ?= riscv64-unknown-elf-
CC = $(RISCV_PREFIX)gcc
OBJCOPY = $(RISCV_PREFIX)objcopy
OBJDUMP = $(RISCV_PREFIX)objdump
SIZE = $(RISCV_PREFIX)size
AS = $(RISCV_PREFIX)as

# =============================================================================
# TB_BUILD 模式支持
# =============================================================================
# TB_BUILD=0: 构建用于 Spike 模拟器（默认）
# TB_BUILD=1: 构建用于 Verilog Testbench
TB_BUILD ?= 0

ifeq ($(TB_BUILD),1)
  # TB 模式：使用 tb/tb_link.ld 和 tb/tb_test_report.c
  TB_MODE_SUFFIX = /tb
  # 覆盖 UART 输出地址
  CFLAGS += -DUART_BASE=0x10000000
  # 强制使用 TB 链接脚本
  LD_SCRIPT = $(COMMON_DIR)/tb/tb_link.ld
else
  TB_MODE_SUFFIX =
endif

# 架构配置（必须在包含此文件前定义）
ARCH ?= rv32imc
ABI ?= ilp32

# 编译选项（可在包含此文件前扩展）
CFLAGS ?= -march=$(ARCH) -mabi=$(ABI) -O2 -Wall -Wextra
CFLAGS += -ffreestanding -nostdlib -fno-builtin
CFLAGS += -I$(COMMON_DIR)
CFLAGS += -mcmodel=medany
CFLAGS += -fdata-sections -ffunction-sections

# 栈保护选项：检测栈使用和冲突
# -fstack-usage: 生成栈使用报告(.su文件)
# -Wstack-usage: 警告超过阈值的栈使用
CFLAGS += -fstack-usage -Wstack-usage=256

# 禁用可能导致栈冲突的优化
# -fno-optimize-sibling-calls: 禁用兄弟调用优化，保持栈帧一致
CFLAGS += -fno-optimize-sibling-calls

# 汇编选项
ASFLAGS = -march=$(ARCH) -mabi=$(ABI) -mcmodel=medany

# 自动检测固件类型并选择对应的 linker 脚本
# 如果 TB_BUILD=1，强制使用 tb_link.ld
# 如果子 Makefile 显式定义了 LD_SCRIPT，则使用指定的
ifeq ($(TB_BUILD),1)
  # TB 模式：使用 tb/tb_link.ld
  LD_SCRIPT = $(COMMON_DIR)/tb/tb_link.ld
else ifeq ($(LD_SCRIPT),)
  # 自动检测固件类型
  ifneq ($(findstring -DSU_FIRMWARE,$(CFLAGS)),)
    LD_SCRIPT = $(COMMON_DIR)/su_link.ld
  else ifneq ($(findstring -DVE_FIRMWARE,$(CFLAGS)),)
    LD_SCRIPT = $(COMMON_DIR)/ve_link.ld
  else
    # 默认使用 memmap.ld（向后兼容）
    LD_SCRIPT = $(COMMON_DIR)/memmap.ld
  endif
endif

# 链接选项（根据架构选择 32-bit 或 64-bit 输出格式）
ifeq ($(findstring rv32,$(ARCH)),rv32)
  LD_EMULATION = -Wl,-melf32lriscv
else
  LD_EMULATION = -Wl,-melf64lriscv
endif
LDFLAGS = -T $(LD_SCRIPT) -nostdlib -static $(LD_EMULATION) -march=$(ARCH) -mabi=$(ABI) -lgcc

# 目录配置
COMMON_DIR ?= ../common
BUILD_DIR ?= build$(TB_MODE_SUFFIX)

# 源文件配置（必须在包含此文件前定义 FIRMWARE_SRCS）
FIRMWARE_SRCS ?= $(wildcard *.c)
UTIL_SRCS = $(COMMON_DIR)/printf.c

# 新固件框架文件（riscv-tests 兼容）
UTIL_SRCS += $(COMMON_DIR)/syscalls.c
UTIL_SRCS += $(COMMON_DIR)/init.c

# Test report 实现：TB_BUILD=1 时使用 tb/tb_test_report.c
ifeq ($(TB_BUILD),1)
  UTIL_SRCS += $(COMMON_DIR)/tb/tb_test_report.c
else
  UTIL_SRCS += $(COMMON_DIR)/test_report.c
endif

# 如果没有设置 NO_MAILBOX，添加 mailbox.c
ifndef NO_MAILBOX
UTIL_SRCS += $(COMMON_DIR)/mailbox.c
endif

# 如果设置了 BUILD_COMMAND_HANDLERS，添加 command_handlers.c
ifdef BUILD_COMMAND_HANDLERS
UTIL_SRCS += $(COMMON_DIR)/command_handlers.c
endif

SRCS = $(FIRMWARE_SRCS) $(UTIL_SRCS)

# 目标文件
OBJS = $(patsubst %.c,$(BUILD_DIR)/%.o,$(FIRMWARE_SRCS))
OBJS += $(BUILD_DIR)/printf.o

# 新固件框架对象文件
OBJS += $(BUILD_DIR)/syscalls.o
OBJS += $(BUILD_DIR)/init.o

# Test report 对象文件：TB_BUILD=1 时使用 tb_test_report.o
ifeq ($(TB_BUILD),1)
  OBJS += $(BUILD_DIR)/tb_test_report.o
else
  OBJS += $(BUILD_DIR)/test_report.o
endif

# 如果没有设置 NO_MAILBOX，添加 mailbox.o
ifndef NO_MAILBOX
OBJS += $(BUILD_DIR)/mailbox.o
endif

OBJS += $(BUILD_DIR)/start.o

# 如果设置了 BUILD_COMMAND_HANDLERS，添加 command_handlers.o
ifdef BUILD_COMMAND_HANDLERS
OBJS += $(BUILD_DIR)/command_handlers.o
endif

# 构建目标
ELF = $(BUILD_DIR)/firmware.elf
BIN = $(BUILD_DIR)/firmware.bin
HEX = $(BUILD_DIR)/firmware.hex
DUMP = $(BUILD_DIR)/firmware.dump

# 默认目标
ifeq ($(TB_BUILD),1)
  # TB 模式：额外生成 VMEM
  all: $(BUILD_DIR) $(ELF) $(BIN) $(HEX) $(VMEM) $(DUMP) size
else
  all: $(BUILD_DIR) $(ELF) $(BIN) $(HEX) $(DUMP) size
endif

# 创建构建目录
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# 编译 C 文件
$(BUILD_DIR)/%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# 编译 common/printf.c
$(BUILD_DIR)/printf.o: $(COMMON_DIR)/printf.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# 编译 common/mailbox.c（如果需要）
ifndef NO_MAILBOX
$(BUILD_DIR)/mailbox.o: $(COMMON_DIR)/mailbox.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@
endif

# 编译 common/command_handlers.c
$(BUILD_DIR)/command_handlers.o: $(COMMON_DIR)/command_handlers.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# 编译 start.S（TB_BUILD=1 时使用 tb/tb_start.S）
ifeq ($(TB_BUILD),1)
$(BUILD_DIR)/start.o: $(COMMON_DIR)/tb/tb_start.S
	$(CC) $(ASFLAGS) -c $< -o $@
else
$(BUILD_DIR)/start.o: $(COMMON_DIR)/start.S
	$(CC) $(ASFLAGS) -c $< -o $@
endif

# 编译 common/syscalls.c
$(BUILD_DIR)/syscalls.o: $(COMMON_DIR)/syscalls.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# 编译 common/init.c
$(BUILD_DIR)/init.o: $(COMMON_DIR)/init.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# 编译 common/test_report.c
$(BUILD_DIR)/test_report.o: $(COMMON_DIR)/test_report.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# 编译 common/tb/tb_test_report.c（TB_BUILD=1 时使用）
$(BUILD_DIR)/tb_test_report.o: $(COMMON_DIR)/tb/tb_test_report.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# 链接
$(ELF): $(OBJS)
	$(CC) -Wl,--gc-sections $(OBJS) $(LDFLAGS) -o $@

# 生成二进制
$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@

# 生成十六进制
$(HEX): $(ELF)
	$(OBJCOPY) -O verilog $< $@

# 生成 VMEM 文件（用于 testbench $readmemh，带 0x10000 偏移）
VMEM = $(BUILD_DIR)/firmware.vmem

vmem: $(VMEM)

$(VMEM): $(BIN)
	@echo "生成 VMEM 文件: $(VMEM)"
	@python3 -c "import sys; f=open('$(BIN)','rb'); data=f.read(); f.close(); padding=b'\x00'*0x10000; full_data=padding+data; full_data=full_data+b'\x00'*(262144-len(full_data)) if len(full_data)<262144 else full_data; f=open('$(VMEM)','w'); [f.write(f'{b:02x}\n') for b in full_data]; f.close(); print(f'生成 $(VMEM), 大小: {len(full_data)} 字节')"

# 生成反汇编
$(DUMP): $(ELF)
	$(OBJDUMP) -D $< > $@

# 显示大小
size: $(ELF)
	@echo "=== Firmware Size Information ==="
	$(SIZE) $<
	@echo "================================="

# 清理
clean:
	rm -rf $(BUILD_DIR)

# 重新构建
rebuild: clean all

# 安装目标（默认不定义，由子 Makefile 定义）
install:
	@echo "No install target defined. Please define it in the sub Makefile."

.PHONY: all clean rebuild size install
