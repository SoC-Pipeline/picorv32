/* Init header for R100 firmware
 * Based on riscv-tests/benchmarks/common/syscalls.c
 */

#ifndef INIT_H
#define INIT_H

#ifdef __cplusplus
extern "C" {
#endif

/* Thread entry point - can be overridden for multi-core programs
 * cid: core ID (mhartid)
 * nc: number of cores
 */
void __attribute__((weak)) thread_entry(int cid, int nc);

/* Main entry point - must be overridden by test firmware */
int __attribute__((weak)) main(int argc, char** argv);

/* _init function - called from start.S after basic setup
 * Flow: _init -> init_tls -> thread_entry -> main -> exit
 */
void _init(int cid, int nc);

#ifdef __cplusplus
}
#endif

#endif /* INIT_H */
