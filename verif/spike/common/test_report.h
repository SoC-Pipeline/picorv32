#ifndef TEST_REPORT_H
#define TEST_REPORT_H

#include <stdint.h>

// ============================================================================
// Test Result Codes
// ============================================================================
// Standardized error codes for firmware test reporting via tohost.
// Uses HTIF encoding: tohost = (exit_code << 1) | 1

typedef enum {
    TEST_OK = 0,                // Test passed
    TEST_FAIL_GENERAL = 1,      // General/Unspecified failure
    TEST_FAIL_TIMEOUT = 2,      // Timeout waiting for device/response
    TEST_FAIL_MEMORY = 3,       // Memory access or verification error
    TEST_FAIL_DEVICE = 4,       // Device access error
    TEST_FAIL_VERIFY = 5,       // Data verification mismatch
    TEST_ERROR_INTERNAL = 0xFF  // Internal error
} test_result_t;

// ============================================================================
// Test Reporting Interface
// ============================================================================

/**
 * @brief Report test result with specific error code
 * @param result Test result code
 */
void test_report(test_result_t result);

/**
 * @brief Report test pass (TEST_OK)
 */
void test_pass(void);

/**
 * @brief Report test failure with reason
 * @param reason Failure reason code
 */
void test_fail(test_result_t reason);

/**
 * @brief Report test failure with error count
 * @param error_count Number of errors encountered
 * @note If error_count > 0x7FFFFFFF, it will be capped
 */
void test_fail_with_count(uint32_t error_count);

/**
 * @brief Report test timeout
 */
static inline void test_timeout(void) {
    test_fail(TEST_FAIL_TIMEOUT);
}

/**
 * @brief Report memory verification failure
 */
static inline void test_memory_error(void) {
    test_fail(TEST_FAIL_MEMORY);
}

/**
 * @brief Report device access failure
 */
static inline void test_device_error(void) {
    test_fail(TEST_FAIL_DEVICE);
}

/**
 * @brief Report data verification failure
 */
static inline void test_verify_error(void) {
    test_fail(TEST_FAIL_VERIFY);
}

#endif // TEST_REPORT_H
