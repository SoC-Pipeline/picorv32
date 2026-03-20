## Context

verif/spike 目录包含为 Spike 模拟器设计的 RISC-V 测试固件。这些固件使用 HTIF (Host-Target Interface) 协议与主机通信，输出地址为 0x11000000。为了复用这些测试代码在 picorv32 的 Verilog testbench 上执行，需要创建一个适配层，使相同的源代码能在两种不同的执行环境中运行。

## Goals / Non-Goals

**Goals:**
- 在不修改 verif/spike/common/*.c 源文件的前提下，支持 tb 构建
- 通过 Makefile 条件编译实现地址和协议适配
- 提供统一的 `make tb` 和 `make run` 命令
- 保持 Spike 构建完全不受影响

**Non-Goals:**
- 修改 Spike 固件的业务逻辑代码
- 支持除 SU 以外的其他固件类型（如 VE）
- 实现复杂的构建系统（保持简单 Makefile）

## Decisions

### Decision 1: 使用 CFLAGS 宏覆盖而非源文件修改
**Rationale:** 保持 spike/common/*.c 不变，通过 -DUART_BASE=0x10000000 和 -DTB_BUILD=1 在编译时覆盖行为。

**Alternative:** 创建 tb_printf.c 和 tb_test_report.c 副本。
**Rejected because:** 需要维护两份几乎相同的代码。

### Decision 2: 使用独立的 tb/ 目录存放构建产物
**Rationale:** 将 tb 构建输出隔离到 build/tb/，避免与 Spike 构建产物冲突。

**Structure:**
```
verif/spike/su/
├── Makefile           # 添加 tb 目标
└── tb/
    ├── Makefile       # tb 专用配置
    └── build/         # tb 构建输出
```

### Decision 3: 创建 tb_test_report.c 替代原有实现
**Rationale:** test_report.c 使用 HTIF 协议（写 tohost 符号），需要完全不同的实现（写 0x10000000）。通过 Makefile 条件编译选择源文件。

**Implementation:**
```makefile
ifdef TB_BUILD
  UTIL_SRCS += tb/tb_test_report.c  # 替代 common/test_report.c
else
  UTIL_SRCS += common/test_report.c
endif
```

### Decision 4: 使用 tb_link.ld 链接脚本
**Rationale:** Spike 使用 0x80000000 基地址，tb 使用 0x10000。通过条件选择链接脚本。

## Risks / Trade-offs

**Risk:** TB_BUILD 宏未正确定义导致地址错误 → Mitigation: Makefile 强制设置，编译错误明显

**Risk:** 维护两个链接脚本可能不同步 → Mitigation: 保持简单，仅修改基地址

**Trade-off:** tb_test_report.c 和 common/test_report.c 函数签名必须完全一致 → Risk: API 变更时需要修改两处

## Migration Plan

1. 创建 verif/spike/su/tb/Makefile 继承主 Makefile
2. 创建 verif/spike/su/tb/tb_test_report.c 实现控制码输出
3. 创建 verif/spike/su/tb/tb_link.ld 链接脚本
4. 修改 verif/spike/su/Makefile 添加 tb 目标
5. 验证 Spike 构建不受影响
6. 验证 tb 构建和运行正常
