## 1. TB 构建基础设施

- [x] 1.1 创建 verif/spike/common/tb/ 目录结构
  - 存放 TB 专用文件：tb_link.ld, tb_start.S, tb_test_report.c
  
- [x] 1.2 创建 tb/tb_test_report.c 实现控制码输出（test_pass/test_fail）
  - 输出到 0x10000000
  - RISCV_PASS (0x83), RISCV_FAIL (0x82), RISCV_QUIT (0x00)
  
- [x] 1.3 创建 tb/tb_link.ld 链接脚本（基地址 0x10000）
  - 256KB 内存空间，栈底固定为 0x40000
  
- [x] 1.4 创建 tb/tb_start.S 启动代码
  - 无 CSR 指令（兼容 picorv32）
  - 正确的栈初始化

## 2. Makefile 适配

- [x] 2.1 修改 verif/spike/su/Makefile 添加 tb/vvp/run 目标
  - `make tb`: 构建 TB 固件
  - `make vvp`: 构建 testbench.vvp
  - `make run`: 完整构建并运行仿真
  
- [x] 2.2 generic.mk 添加条件编译支持（TB_BUILD 宏控制）
  - TB_BUILD=1 时使用 tb/ 目录下的文件
  - TB_BUILD=0 时为 Spike 构建
  
- [x] 2.3 添加 vmem 文件生成规则
  - Python 脚本填充 0x10000 偏移
  - 总大小 262144 字节（256KB）
  
- [x] 2.4 修复 LDFLAGS 添加 -march/-mabi 确保链接 32 位 libgcc

## 3. 验证与测试

- [x] 3.1 验证 Spike 构建不受影响（make spike）
  - 构建成功，生成 build/firmware.elf
  
- [x] 3.2 验证 TB 构建成功（make tb）
  - 构建成功，生成 build/tb/firmware.vmem
  
- [x] 3.3 验证仿真运行正常（make run）
  - 输出：`[SU_FIRMWARE]: Scalar Unit starting...`
  - 输出：`[RISCV] TEST PASSED`
  - 输出：`[RISCV] Quit request - terminating simulation`
  
- [x] 3.4 检查 printf 输出到 0x10000000
  - syscalls.c 中添加 _putchar() 函数
  
- [x] 3.5 检查 test_pass 输出控制码 0x83
  - tb_test_report.c 中正确输出 RISCV_PASS
  
- [x] 3.6 验证 VCD/trace 文件生成在正确位置
  - 输出到 build/tb/testbench.vcd
  - 输出到 build/tb/testbench.trace
  - verif/tb/ 目录保持干净

## 4. 关键问题与解决方案

### 4.1 栈指针问题
**问题**：原 start.S 中 `sp = tp + 256KB` 超出 VMEM 范围（0x51838 > 0x40000）
**解决**：tb_start.S 中固定栈底为 0x40000

### 4.2 printf 浮点库依赖
**问题**：paland printf 默认需要浮点支持，链接 64 位 libgcc 失败
**解决**：添加 `-DPRINTF_DISABLE_SUPPORT_FLOAT` 禁用浮点

### 4.3 _putchar 实现
**问题**：paland printf 需要 _putchar() 函数输出字符
**解决**：在 syscalls.c 中添加 _putchar() 输出到 0x10000000

### 4.4 strnlen 缺失
**问题**：printf.c 需要 strnlen 函数
**解决**：添加 mini_libc.c 提供 strnlen/memmove

## 5. 文档与归档

- [x] 5.1 更新 verif/spike/README.md
  - 添加 "PicoRV32 Testbench 移植说明" 章节
  - 包含设计目标、关键移植点、目录结构
  - 提供移植新测试的步骤指南
  - 列出常见问题及解决方案
  
- [ ] 5.2 归档 OpenSpec 变更