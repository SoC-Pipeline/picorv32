/* Simplified start code for TB build (no CSR instructions)
 * Based on start.S but removes all CSR operations
 */

#if __riscv_xlen == 64
# define LREG ld
# define SREG sd
# define REGBYTES 8
#else
# define LREG lw
# define SREG sw
# define REGBYTES 4
#endif

  .section ".text.init"
  .globl _start
_start:
  /* Clear all general-purpose registers (x1-x31) */
  li  x1, 0
  li  x2, 0
  li  x3, 0
  li  x4, 0
  li  x5, 0
  li  x6, 0
  li  x7, 0
  li  x8, 0
  li  x9, 0
  li  x10,0
  li  x11,0
  li  x12,0
  li  x13,0
  li  x14,0
  li  x15,0
  li  x16,0
  li  x17,0
  li  x18,0
  li  x19,0
  li  x20,0
  li  x21,0
  li  x22,0
  li  x23,0
  li  x24,0
  li  x25,0
  li  x26,0
  li  x27,0
  li  x28,0
  li  x29,0
  li  x30,0
  li  x31,0

  /* Initialize global pointer (for RISC-V relaxation) */
.option push
.option norelax
  la gp, __global_pointer$
.option pop

  /* Initialize TLS pointer to end of BSS, aligned to 64 bytes */
  la  tp, _end
  addi tp, tp, 63
  and tp, tp, -64

  /* Single core only for TB */
  li a0, 0

  /* Set stack pointer to end of VMEM (256KB = 0x40000)
   * Stack grows downward from 0x40000
   * This ensures stack is within VMEM range (0x10000 - 0x40000)
   */
  li sp, 0x40000

  /* Clear BSS section */
  la a3, _bss_start
  la a4, _bss_end
  ble a4, a3, 2f
1:
  SREG x0, 0(a3)
  add a3, a3, REGBYTES
  blt a3, a4, 1b
2:

  /* Jump to init (which calls main then exit) */
  j _init

  /* Should never reach here */
3:
  j 3b
