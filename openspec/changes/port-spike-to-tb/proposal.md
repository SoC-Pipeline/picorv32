## Why

当前 verif/spike 目录下的 RISC-V 测试固件只能在 Spike 模拟器中运行，需要将其移植到 picorv32 的 Verilog testbench 上执行，以利用现有的仿真环境进行测试验证。这能复用已有的测试代码，避免重复编写测试用例。

## What Changes

- **在 verif/spike/su/Makefile 中添加 tb 构建目标**：添加 `make tb` 和 `make run` 命令，用于构建 testbench 和运行仿真
- **创建 verif/spike/su/tb/Makefile**：继承 spike/su/Makefile 的配置，覆盖 printf 和 test_report 的地址定义
- **适配 printf 输出地址**：通过 CFLAGS 覆盖 UART_BASE，将输出地址从 0x11000000 改为 0x10000000（与 tb 匹配）
- **适配 test_report 机制**：创建 tb_test_report.c，将 HTIF 协议（写 tohost）改为 tb 控制码（写 0x10000000）
- **创建链接脚本适配**：使用 tb 专用的链接脚本，将程序起始地址从 0x80000000 改为 0x10000

## Capabilities

### New Capabilities
- `spike-tb-build`: 为 verif/spike 测试提供 tb 构建支持，使 Spike 测试能在 picorv32 testbench 上运行

### Modified Capabilities
- 无现有 spec 需要修改

## Impact

**受影响的文件和目录**：
- `verif/spike/su/Makefile` - 添加 tb 构建目标
- `verif/spike/su/tb/` - 新增目录，包含 tb 专用构建文件
- `verif/tb/testbench.v` - 无需修改，已支持 0x10000000 输出和控制码
- `verif/tests/hello/Makefile` - 作为参考模板

**依赖关系**：
- 依赖现有的 verif/tb/testbench.v 仿真环境
- 依赖 RISC-V 工具链（riscv64-unknown-elf-gcc）
- 依赖 Icarus Verilog（iverilog + vvp）
