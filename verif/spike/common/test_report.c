#include "test_report.h"
#include "syscalls.h"

// ============================================================================
// Test Reporting Implementation
// ============================================================================
// Unified test reporting interface that uses HTIF encoding via tohost_exit()

void test_report(test_result_t result) {
    // Cap the result to valid range
    uint64_t exit_code = (result <= 0x7FFFFFFF) ? result : TEST_FAIL_GENERAL;
    tohost_exit(exit_code);
}

void test_pass(void) {
    tohost_exit(0);  // TEST_OK = 0
}

void test_fail(test_result_t reason) {
    // Ensure reason is valid
    if (reason == TEST_OK) {
        reason = TEST_FAIL_GENERAL;  // Can't call test_fail with OK
    }
    tohost_exit(reason);
}

void test_fail_with_count(uint32_t error_count) {
    if (error_count == 0) {
        // This shouldn't happen, but handle gracefully
        test_pass();
    } else {
        // Use error count as exit code, capped to avoid overflow
        uint64_t exit_code = (error_count <= 0x7FFFFFFF) ? error_count : TEST_FAIL_GENERAL;
        tohost_exit(exit_code);
    }
}
