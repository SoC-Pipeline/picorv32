# Spike 固件目录

本目录包含用于 Spike RISC-V 模拟器的固件代码，以及移植到 PicoRV32 Testbench 的支持。

## 目录结构

```
verif/spike/
├── common/              # 通用代码（Spike + TB 共享）
│   ├── start.S         # Spike 启动代码
│   ├── syscalls.c/h    # 系统调用（含 _putchar）
│   ├── printf.c/h      # paland printf
│   ├── init.c/h        # _init 初始化
│   ├── test_report.c/h # Spike 测试报告
│   └── tb/             # TB 专用文件
│       ├── tb_link.ld       # TB 链接脚本
│       ├── tb_start.S       # TB 启动代码（无 CSR）
│       └── tb_test_report.c # TB 测试报告
├── su/                 # Scalar Unit 固件示例
│   ├── main.c          # 固件主代码
│   └── Makefile        # 支持 tb/vvp/run 目标
├── generic.mk          # 通用 Makefile 模板
└── README.md           # 本文件
```

## 快速开始

### Spike 构建

```bash
cd verif/spike/su
make clean
make spike
# 输出：build/firmware.elf
```

### PicoRV32 Testbench 构建与运行

```bash
cd verif/spike/su
make clean
make run
# 输出：build/tb/firmware.vmem（用于 $readmemh）
#       build/tb/testbench.vcd（波形文件）
```

## PicoRV32 Testbench 移植说明

本章节描述如何将 Spike 固件移植到 PicoRV32 Testbench 环境运行。

### 设计目标

- **双模式构建**：同一套固件代码，通过 `TB_BUILD` 宏控制，分别构建用于 Spike 模拟器和 PicoRV32 Testbench
- **零侵入修改**：不修改原有 Spike 固件代码，仅通过 Makefile 和条件编译添加 TB 支持
- **独立文件存放**：TB 专用文件存放在 `common/tb/` 目录，与 Spike 文件分离

### 关键移植点

#### 1. 启动代码差异 (tb_start.S)

| 特性 | Spike (start.S) | PicoRV32 TB (tb_start.S) |
|------|----------------|-------------------------|
| CSR 指令 | 支持（`csrs mstatus`, `csrw mtvec`） | 不支持（picorv32 无 Zicsr） |
| 中断向量 | 设置 `mtvec` | 无中断支持 |
| 多核支持 | 通过 `mhartid` 区分 | 单核固定 |
| 栈初始化 | `sp = tp + 256KB` | 固定栈底 `0x40000` |

**核心问题**：原 Spike 启动代码设置 `sp = tp + 256KB`，在 TB 模式下 VMEM 只有 256KB（0x10000-0x40000），导致栈溢出。
**解决方案**：`tb_start.S` 中固定栈底为 `0x40000`。

#### 2. 测试报告输出 (tb_test_report.c)

| 模式 | 输出方式 | 地址 | 控制码 |
|------|---------|------|--------|
| Spike | HTIF `tohost` | 特殊符号 | `(code << 1) \| 1` |
| TB | 内存映射 UART | `0x10000000` | `0x83` (PASS), `0x82` (FAIL) |

**testbench.v 控制码识别**：
```verilog
RISCV_START  = 8'h80;  // 测试开始
RISCV_FINISH = 8'h81;  // 测试完成
RISCV_FAIL   = 8'h82;  // 测试失败
RISCV_PASS   = 8'h83;  // 测试通过
RISCV_QUIT   = 8'h00;  // 退出仿真
```

#### 3. printf 输出重定向

**paland printf** 需要 `_putchar()` 函数输出字符：

```c
// syscalls.c (TB_BUILD=1 时编译)
#define TB_OUTPUT_ADDR 0x10000000

void _putchar(char character)
{
    *(volatile char *)TB_OUTPUT_ADDR = character;
}
```

#### 4. 链接脚本差异

| 段 | Spike (su_link.ld) | TB (tb_link.ld) |
|----|-------------------|-----------------|
| 基地址 | 0x80000000 | 0x10000 |
| 内存大小 | 1GB+ | 256KB |
| 栈位置 | 动态分配 | 固定 0x40000 |

#### 5. Makefile 条件编译

**generic.mk** 关键逻辑：
```makefile
ifeq ($(TB_BUILD),1)
  # TB 模式
  LD_SCRIPT = $(COMMON_DIR)/tb/tb_link.ld
  UTIL_SRCS += $(COMMON_DIR)/tb/tb_test_report.c
  CFLAGS += -DUART_BASE=0x10000000
  
  # 使用 tb_start.S
  $(BUILD_DIR)/start.o: $(COMMON_DIR)/tb/tb_start.S
else
  # Spike 模式
  LD_SCRIPT = $(COMMON_DIR)/su_link.ld
  UTIL_SRCS += $(COMMON_DIR)/test_report.c
  
  # 使用普通 start.S
  $(BUILD_DIR)/start.o: $(COMMON_DIR)/start.S
endif
```

### 移植新的 Spike 测试

以 `test_xxx` 为例：

**步骤 1：创建目录结构**
```bash
cd verif/spike
mkdir -p test_xxx/su
```

**步骤 2：创建 Makefile**
```makefile
# test_xxx/su/Makefile
ARCH = rv32imc_zicsr
ABI = ilp32
CFLAGS = -march=$(ARCH) -mabi=$(ABI) -O0 -Wall -Wextra
CFLAGS += -I.. -I../common -DTEST_XXX_FIRMWARE
CFLAGS += -DPRINTF_DISABLE_SUPPORT_FLOAT  # 禁用浮点

FIRMWARE_SRCS = main.c

include ../generic.mk

.PHONY: spike tb run
spike:
	$(MAKE) TB_BUILD=0

tb:
	$(MAKE) TB_BUILD=1
	$(MAKE) TB_BUILD=1 vmem

run: tb
	@$(MAKE) TB_BUILD=1 vvp
	@cd build/tb && vvp testbench.vvp +firmware="firmware.vmem" +vcd +trace
```

**步骤 3：编写固件代码**
```c
// test_xxx/su/main.c
#include "../common/test_report.h"

bool test_feature(void) {
    // 测试代码...
    return true; // 或 false
}

void main(void) {
    printf("[TEST_XXX] Starting...\n");
    
    if (test_feature()) {
        test_pass();
    } else {
        test_fail(TEST_FAIL_VERIFY);
    }
    
    while (1); // test_pass 不会返回
}
```

**步骤 4：关键注意事项**

| 注意点 | 说明 |
|--------|------|
| `-O0` 优化 | RV32 固件必须用 `-O0`，否则 printf 被优化掉 |
| `test_pass()` | 输出 `0x83` 控制码并退出仿真 |
| `while(1)` | main 函数最后加无限循环，防止意外返回 |
| 内存访问 | 只访问 0x10000-0x40000 范围（VMEM 大小） |
| 浮点 | 必须加 `-DPRINTF_DISABLE_SUPPORT_FLOAT` |

### 常见问题

#### Q1: 仿真卡在 `testbench.vvp` 无输出
**原因**：栈指针设置错误，访问超出 VMEM 范围（0x10000-0x40000）
**检查**：`tb_start.S` 中栈底是否为 `0x40000`

#### Q2: printf 无输出
**原因**：编译优化导致 `_putchar` 被优化
**解决**：确保使用 `-O0` 编译

#### Q3: 链接错误 `undefined reference to '_putchar'`
**原因**：syscalls.c 未包含 _putchar 函数
**解决**：检查 syscalls.c 末尾是否有 `_putchar()` 实现

#### Q4: 链接错误 `file class ELFCLASS64 incompatible`
**原因**：链接了 64 位 libgcc
**解决**：确保 LDFLAGS 包含 `-march=rv32imc -mabi=ilp32`

### 参考实现

完整示例请参考 `verif/spike/su/` 目录：
- `Makefile` - 构建脚本
- `main.c` - 固件主代码
- `../common/tb/` - TB 专用启动代码和测试报告