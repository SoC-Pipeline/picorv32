.text
    .balign 4
    .global _start
_start:
    /* Setup the global pointer, which the ABI assumes points to the
     * __global_pointer$ symbol. */
    .option push
    .option norelax
    .option pop

    /* 设置栈指针到 0x80080000（SU 固件栈区域，代码在 0x80000000-0x800FFFF0） */
    li   sp, 0x80080000

    /* 启用 FPU 和向量扩展 */
    li   t0, 0x2600
    csrs mstatus, t0

    /* 跳转到 main 函数 */
    call main

    /* 主函数不应返回，如果返回则循环等待 */
1:
    wfi
    j    1b