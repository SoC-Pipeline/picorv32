/*
 * ILM/DLM 双内存结构链接脚本
 *
 * 内存映射:
 *   ILM (Instruction Local Memory): 0x08200000 - 0x0821FFFF, 128KB, 只读, 存放指令
 *   DLM (Data Local Memory):      0x90000000 - 0x9003FFFF, 256KB, 可读写, 存放数据
 */

MEMORY
{
    /* ILM: 128KB 指令内存, 只读 */
    ilm (rx) : ORIGIN = 0x08200000, LENGTH = 128K

    /* DLM: 256KB 数据内存, 可读写 */
    dlm (rw) : ORIGIN = 0x90000000, LENGTH = 256K
}

SECTIONS
{
    /* ==================== 代码段 (ILM) ==================== */

    .text : ALIGN(4)
    {
        _stext = .;

        /* 启动代码必须放在最前面 */
        *(.text.start)
        *(.text.startup)

        /* 其他代码段 */
        *(.text)
        *(.text.*)
        *(.stub)
        *(.text.unlikely)
        *(.text.exit)

        /* 只读数据也放在 ILM (节省 DLM 空间) */
        *(.rodata)
        *(.rodata.*)
        *(.gnu.linkonce.r.*)

        /* 初始化表 */
        . = ALIGN(4);
        __init_array_start = .;
        KEEP (*(.init_array))
        KEEP (*(SORT(.init_array.*)))
        __init_array_end = .;

        . = ALIGN(4);
        __fini_array_start = .;
        KEEP (*(.fini_array))
        KEEP (*(SORT(.fini_array.*)))
        __fini_array_end = .;

        /* 构造函数/析构函数表 */
        . = ALIGN(4);
        KEEP (*crtbegin.o(.ctors))
        KEEP (*(EXCLUDE_FILE (*crtend.o) .ctors))
        KEEP (*(SORT(.ctors.*)))
        KEEP (*crtend.o(.ctors))

        . = ALIGN(4);
        KEEP (*crtbegin.o(.dtors))
        KEEP (*(EXCLUDE_FILE (*crtend.o) .dtors))
        KEEP (*(SORT(.dtors.*)))
        KEEP (*crtend.o(.dtors))

        _etext = .;
    } > ilm

    /* ==================== 数据段 (DLM) ==================== */

    .data : ALIGN(4)
    {
        _sdata = .;

        *(.data)
        *(.data.*)
        *(.gnu.linkonce.d.*)

        . = ALIGN(4);
        _edata = .;
    } > dlm AT > ilm

    /* 数据段加载地址 (在 ILM 中的位置) */
    _data_loadaddr = LOADADDR(.data);

    /* ==================== BSS 段 (DLM) ==================== */

    .bss : ALIGN(4)
    {
        _sbss = .;

        *(.bss)
        *(.bss.*)
        *(.gnu.linkonce.b.*)
        *(COMMON)

        . = ALIGN(4);
        _ebss = .;
    } > dlm

    /* ==================== 堆区 (DLM) ==================== */

    .heap : ALIGN(4)
    {
        _heap_start = .;
        . = . + 32K;            /* 32KB 堆空间 */
        _heap_end = .;
    } > dlm

    /* ==================== 栈区 (DLM 顶部) ==================== */

    /* 栈从 DLM 顶部向下增长 */
    __stack_bottom = ORIGIN(dlm) + LENGTH(dlm);

    /* ==================== 调试信息 (不加载) ==================== */

    .debug_info     0 : { *(.debug_info) }
    .debug_abbrev   0 : { *(.debug_abbrev) }
    .debug_loc      0 : { *(.debug_loc) }
    .debug_aranges  0 : { *(.debug_aranges) }
    .debug_ranges   0 : { *(.debug_ranges) }
    .debug_line     0 : { *(.debug_line) }
    .debug_str      0 : { *(.debug_str) }
    .comment        0 : { *(.comment) }

    /* 丢弃的段 */
    /DISCARD/ :
    {
        *(.note)
        *(.note.*)
        *(.eh_frame)
        *(.gnu.attributes)
    }
}

/* 入口点 */
ENTRY(_start)
