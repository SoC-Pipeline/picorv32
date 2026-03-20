/* Init code for R100 firmware - based on riscv-tests/benchmarks/common/syscalls.c
 * Provides _init flow: _start -> _init -> init_tls -> thread_entry -> main -> exit
 */

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "init.h"
#include "syscalls.h"

/* TLS symbols defined by linker script */
extern char _tdata_begin, _tdata_end, _tbss_end;

/* Initialize Thread-Local Storage
 * Copies .tdata and zeros .tbss
 */
static void init_tls(void)
{
    register void* thread_pointer asm("tp");
    size_t tdata_size = &_tdata_end - &_tdata_begin;
    memcpy(thread_pointer, &_tdata_begin, tdata_size);
    size_t tbss_size = &_tbss_end - &_tdata_end;
    memset(thread_pointer + tdata_size, 0, tbss_size);
}

/* Thread entry point - can be overridden for multi-core programs
 * For single-threaded programs, only core 0 proceeds
 */
void __attribute__((weak)) thread_entry(int cid, int nc)
{
    (void)nc;
    /* For now, only let core 0 proceed (single-core mode)
     * Multi-threaded programs can override this function */
    while (cid != 0);
}

/* Main entry point - must be overridden by test firmware */
int __attribute__((weak)) main(int argc, char** argv)
{
    (void)argc;
    (void)argv;
    /* Default main - should be overridden by test code */
    return 0;
}

/* _init function - called from start.S after basic setup
 * Flow: _init -> init_tls -> thread_entry -> main -> exit
 */
void _init(int cid, int nc)
{
    /* Initialize thread-local storage */
    init_tls();

    /* Thread entry (handles multi-core synchronization) */
    thread_entry(cid, nc);

    /* Only single-threaded programs reach here */
    int ret = main(0, NULL);

    /* Exit with return code */
    exit(ret);
}
