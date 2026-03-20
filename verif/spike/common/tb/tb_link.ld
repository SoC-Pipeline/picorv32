OUTPUT_ARCH( "riscv" )
ENTRY(_start)

SECTIONS
{
  /* TB Firmware at 0x10000 (256KB space) */
  . = 0x10000;

  .text.init : { *(.text.init) }
  .text : { *(.text) }
  .rodata : { *(.rodata) }
  .data : { *(.data) }

  /* Small data section with global pointer for RISC-V relaxation */
  .sdata : {
    __global_pointer$ = . + 0x800;
    *(.srodata.cst16) *(.srodata.cst8) *(.srodata.cst4) *(.srodata.cst2) *(.srodata*)
    *(.sdata .sdata.* .gnu.linkonce.s.*)
  }

  /* BSS section */
  _bss_start = .;
  .sbss : {
    *(.sbss .sbss.* .gnu.linkonce.sb.*)
    *(.scommon)
  }
  .bss : {
    *(.bss .bss.* .gnu.linkonce.b.*)
    *(COMMON)
  }
  _bss_end = .;

  /* Thread-local data segment */
  .tdata : {
    _tdata_begin = .;
    *(.tdata)
    _tdata_end = .;
  }
  .tbss : {
    *(.tbss)
    _tbss_end = .;
  }

  _end = .;

  /* Assert: ensure code fits in 256KB memory */
  ASSERT(. <= 0x40000, "TB firmware size exceeds 256KB limit!")
}
