OUTPUT_ARCH( "riscv" )
ENTRY(_start)

SECTIONS
{
  /* VE Firmware at 0x80800000 (1MB space, tohost at 0x808FFFF0) */
  . = 0x80800000;

  .text.init : { *(.text.init) }
  .text : { *(.text) }
  .data : { *(.data) }

  /* Small data section with global pointer for RISC-V relaxation */
  .sdata : {
    __global_pointer$ = . + 0x800;
    *(.srodata.cst16) *(.srodata.cst8) *(.srodata.cst4) *(.srodata.cst2) *(.srodata*)
    *(.sdata .sdata.* .gnu.linkonce.s.*)
  }

  /* BSS section */
  .sbss : {
    *(.sbss .sbss.* .gnu.linkonce.sb.*)
    *(.scommon)
  }
  .bss : {
    _bss_start = .;
    *(.bss)
    _bss_end = .;
  }

  /* Thread-local data segment (for multi-core support) */
  /* Must be placed BEFORE _end so stack doesn't overlap with TLS */
  .tdata : {
    _tdata_begin = .;
    *(.tdata)
    _tdata_end = .;
  }
  .tbss : {
    *(.tbss)
    _tbss_end = .;
  }

  /* _end marks the end of all initialized data */
  _end = .;

  /* 断言：确保代码大小不超过 0xFFFF0 (1MB - tohost/fromhost 保留) */
  ASSERT(. <= 0x808FFFF0, "VE firmware size exceeds 1MB limit!")

  /* tohost section at 0x808FFFF0 */
  .tohost 0x808FFFF0 : { *(.tohost) }

  /* fromhost section at 0x808FFFF8 */
  .fromhost 0x808FFFF8 : { *(.fromhost) }
}
