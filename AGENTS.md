# PicoRV32 - 项目上下文指南

## 项目概述

**PicoRV32** 是一个尺寸优化的 RISC-V CPU 核心，实现了 [RISC-V RV32IMC 指令集](http://riscv.org/)。该项目由 YosysHQ 维护，采用 ISC 许可证开源。

### 核心特性

- **小型化**: 在 Xilinx 7-Series 架构上仅需 750-2000 LUTs
- **高时钟频率**: 在 Xilinx 7-Series FPGAs 上可达 250-450 MHz
- **可配置 ISA**: 支持 RV32E、RV32I、RV32IC、RV32IM、RV32IMC 配置
- **可选中断控制器**: 内置中断支持（使用简单自定义 ISA）
- **协处理器接口**: 支持 PCPI（Pico Co-Processor Interface）
- **多种接口**: 原生内存接口、AXI4-Lite Master、Wishbone Master

### 典型应用场景

作为 FPGA 设计和 ASIC 中的辅助处理器使用。由于其高时钟频率，可以集成到大多数现有设计中而无需跨时钟域。当以较低频率运行时，具有大量时序余量，可以添加到设计中而不会影响时序收敛。

---

## 项目结构

```
/home/korben/workspace/project/R100/picorv32/
├── picorv32.v          # 核心 Verilog 文件（包含所有模块）
├── picorv32.core       # FuseSoC 核心描述文件
├── Makefile            # 主构建脚本
├── testbench.v         # 主测试平台（Icarus Verilog）
├── testbench_ez.v      # 简化测试平台（无需外部固件）
├── testbench_wb.v      # Wishbone 接口测试平台
├── testbench.cc        # Verilator C++ 测试平台
├── showtrace.py        # 跟踪解码脚本
├── firmware/           # 固件示例代码
├── tests/              # 指令级测试（来自 riscv-tests）
├── dhrystone/          # Dhrystone 基准测试
├── picosoc/            # 示例 SoC 实现
└── scripts/            # 各种工具脚本
    ├── csmith/         # CSmith 随机测试
    ├── cxxdemo/        # C++ 示例
    ├── icestorm/       # IceStorm 合成脚本
    ├── presyn/         # 预合成脚本
    ├── quartus/        # Intel Quartus 脚本
    ├── romload/        # ROM 加载示例
    ├── smtbmc/         # SMT 形式验证
    ├── torture/        # 压力测试
    ├── vivado/         # Xilinx Vivado 脚本
    ├── yosys/          # Yosys 合成脚本
    └── yosys-cmp/      # Yosys 比较脚本
```

---

## 核心 Verilog 模块

`picorv32.v` 包含以下模块：

| 模块名 | 描述 |
|--------|------|
| `picorv32` | PicoRV32 CPU 核心（原生内存接口） |
| `picorv32_axi` | AXI4-Lite 接口版本 |
| `picorv32_axi_adapter` | 原生接口到 AXI4-Lite 的适配器 |
| `picorv32_wb` | Wishbone Master 接口版本 |
| `picorv32_pcpi_mul` | PCPI 乘法器核心（MUL/H/SU/U 指令） |
| `picorv32_pcpi_fast_mul` | 单周期乘法器版本 |
| `picorv32_pcpi_div` | PCPI 除法器核心（DIV/REM/U 指令） |

---

## 关键配置参数

| 参数名 | 默认值 | 描述 |
|--------|--------|------|
| `ENABLE_COUNTERS` | 1 | 启用 RDCYCLE[H]、RDTIME[H]、RDINSTRET[H] 指令 |
| `ENABLE_REGS_16_31` | 1 | 启用寄存器 x16-x31（RV32E 禁用） |
| `ENABLE_REGS_DUALPORT` | 1 | 双端口寄存器文件（提升性能） |
| `COMPRESSED_ISA` | 0 | 启用 RISC-V 压缩指令集（C 扩展） |
| `ENABLE_MUL` | 0 | 启用 MUL 指令（通过 PCPI） |
| `ENABLE_FAST_MUL` | 0 | 启用快速单周期乘法器 |
| `ENABLE_DIV` | 0 | 启用 DIV/REM 指令 |
| `ENABLE_IRQ` | 0 | 启用中断支持 |
| `BARREL_SHIFTER` | 0 | 使用桶形移位器（加速移位操作） |
| `TWO_STAGE_SHIFT` | 1 | 两级移位（默认优化） |
| `ENABLE_TRACE` | 0 | 生成执行跟踪 |

---

## 构建与测试

### 环境要求

- **Verilog 仿真器**: Icarus Verilog（建议使用最新 Git 版本，0.9.7 有 bug）
- **RISC-V 工具链**: 安装在 `/opt/riscv32i[m][c]`（可选，用于完整测试）
- **Python 3**: 用于脚本处理
- **Verilator**: 用于 C++ 仿真（可选）

### 常用命令

```bash
# 运行标准测试（需要 RISC-V 工具链）
make test

# 运行简化测试（无需工具链）
make test_ez

# 生成 VCD 波形和跟踪文件
make test_vcd

# 运行 Wishbone 接口测试
make test_wb

# Verilator 仿真
make test_verilator

# 形式验证检查
make check

# 合成测试
make test_synth
```

### 构建 RISC-V 工具链

```bash
# 下载工具链源码
make download-tools

# 构建所有工具链（RV32I/IC/IM/IMC）
make -j$(nproc) build-tools

# 或单独构建
make -j$(nproc) build-riscv32i-tools
make -j$(nproc) build-riscv32imc-tools
```

---

## 原生内存接口

PicoRV32 使用简单的 valid-ready 握手接口：

```verilog
output        mem_valid    // 传输有效
output        mem_instr    // 指令获取（高电平）
input         mem_ready    // 从设备就绪

output [31:0] mem_addr     // 地址
output [31:0] mem_wdata    // 写数据
output [ 3:0] mem_wstrb    // 写字节使能
input  [31:0] mem_rdata    // 读数据
```

### 写使能编码

| mem_wstrb | 操作 |
|-----------|------|
| 4'b0000 | 读操作 |
| 4'b1111 | 写 32 位 |
| 4'b1100 | 写高 16 位 |
| 4'b0011 | 写低 16 位 |
| 4'b1000 | 写字节 3 |
| 4'b0100 | 写字节 2 |
| 4'b0010 | 写字节 1 |
| 4'b0001 | 写字节 0 |

### 预读接口（Look-Ahead）

```verilog
output        mem_la_read   // 下一周期读操作预告
output        mem_la_write  // 下一周期写操作预告
output [31:0] mem_la_addr   // 预读地址
output [31:0] mem_la_wdata  // 预读写数据
output [ 3:0] mem_la_wstrb  // 预读写字节使能
```

---

## PCPI 协处理器接口

用于在外部核心中实现非分支指令：

```verilog
output        pcpi_valid    // PCPI 指令有效
output [31:0] pcpi_insn     // 指令字
output [31:0] pcpi_rs1      // rs1 寄存器值
output [31:0] pcpi_rs2      // rs2 寄存器值
input         pcpi_wr       // 写回使能
input  [31:0] pcpi_rd       // 写回数据
input         pcpi_wait     // 等待（防止超时）
input         pcpi_ready    // 指令完成
```

---

## 中断处理

**注意**: 不使用标准 RISC-V 特权 ISA，而是使用自定义指令集。

### 内置中断源

| IRQ | 源 |
|-----|-----|
| 0 | 定时器中断 |
| 1 | EBREAK/ECALL 或非法指令 |
| 2 | 总线错误（非对齐内存访问） |

### 自定义指令

| 指令 | 描述 |
|------|------|
| `getq rd, qs` | 从 q-寄存器读取到通用寄存器 |
| `setq qd, rs` | 从通用寄存器写入 q-寄存器 |
| `retirq` | 从中断返回 |
| `maskirq` | 设置中断掩码 |
| `waitirq` | 等待中断 |
| `timer` | 设置定时器计数器 |

---

## 固件开发

### 固件目录结构

```
firmware/
├── start.S         # 启动代码和中断处理
├── custom_ops.S    # 自定义指令宏定义
├── firmware.h      # 固件头文件
├── print.c         # 简单打印函数
├── hello.c         # Hello world 示例
├── irq.c           # 中断处理示例
├── sieve.c         # 素数筛示例
├── multest.c       # 乘法测试
├── stats.c         # 统计信息
├── sections.lds    # 链接脚本
└── makehex.py      # 生成 HEX 文件脚本
```

### 编译固件

固件使用 RISC-V GCC 交叉编译器编译，生成 `.hex` 文件供仿真使用：

```bash
# 在 Makefile 中定义
TOOLCHAIN_PREFIX = riscv64-unknown-elf-

# 编译选项
-mabi=ilp32 -march=rv32imc -ffreestanding -nostdlib
```

---

## 测试套件

### 指令测试 (`tests/`)

包含 40+ 个汇编测试，每个测试验证一条 RISC-V 指令：

- **算术指令**: `add.S`, `addi.S`, `sub.S`, `mul.S`, `div.S` 等
- **逻辑指令**: `and.S`, `or.S`, `xor.S` 等
- **移位指令**: `sll.S`, `srl.S`, `sra.S` 等
- **分支指令**: `beq.S`, `bne.S`, `blt.S`, `bge.S` 等
- **加载/存储**: `lb.S`, `lh.S`, `lw.S`, `sb.S`, `sh.S`, `sw.S`
- **其他**: `lui.S`, `auipc.S`, `jal.S`, `jalr.S` 等

### Dhrystone 基准测试

```bash
cd dhrystone
make
```

典型性能（启用 `ENABLE_FAST_MUL`、`ENABLE_DIV`、`BARREL_SHIFTER`）：
- **0.516 DMIPS/MHz** (908 Dhrystones/Second/MHz)
- 平均 CPI: 4.100

---

## 合成与实现

### 支持的合成工具

- **Yosys**: 开源合成工具（推荐）
- **Xilinx Vivado**: 7-Series、UltraScale、UltraScale+
- **Intel Quartus**: 用于 Intel/Altera FPGA
- **IceStorm**: 用于 Lattice iCE40

### 性能基准（Xilinx 7-Series）

| 配置 | LUTs | 频率 |
|------|------|------|
| 小型（无计数器、单端口寄存器） | ~750 | - |
| 标准 | ~1000 | 250-400 MHz |
| 大型（PCPI、IRQ、MUL、DIV、C 扩展） | ~2000 | - |

### Vivado 时序结果（Kintex UltraScale+）

- **-2 速度等级**: 714 MHz (1.4 ns)
- **-3 速度等级**: 769 MHz (1.3 ns)

---

## 开发约定

### 代码风格

- Verilog 使用 `snake_case` 命名
- 参数使用大写（如 `ENABLE_MUL`）
- 模块名使用小写（如 `picorv32_axi`）

### 测试实践

- 使用 Icarus Verilog 进行功能仿真
- 使用 Verilator 进行快速仿真
- 使用 Yosys SMTBMC 进行形式验证
- 使用 CSmith 进行随机测试

### 贡献指南

- 遵循 ISC 许可证要求
- 保持与现有代码风格一致
- 提供适当的测试用例

---

## 参考资源

- **GitHub**: https://github.com/YosysHQ/picorv32
- **RISC-V 规范**: https://riscv.org/specifications/
- **Yosys 文档**: https://yosyshq.readthedocs.io/
- **FuseSoC**: https://fusesoc.readthedocs.io/

---

## 快速开始示例

```bash
# 1. 克隆仓库
git clone https://github.com/YosysHQ/picorv32.git
cd picorv32

# 2. 运行简化测试（无需工具链）
make test_ez

# 3. 查看仿真输出
# 如果安装了 RISC-V 工具链，运行完整测试
make test

# 4. 生成波形文件
make test_vcd
# 使用 GTKWave 查看: gtkwave testbench.vcd
```

---

*本文档由 AI Agent 根据项目分析自动生成，用于为后续交互提供上下文。*
