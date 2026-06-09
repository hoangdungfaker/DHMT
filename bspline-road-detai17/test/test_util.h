/**
 * @file test_util.h
 * @brief Khung kiểm thử tối giản (không phụ thuộc thư viện ngoài).
 *
 * Dùng macro CHECK / CHECK_NEAR; gọi TEST_SUMMARY() ở cuối main test.
 */
#ifndef TEST_UTIL_H
#define TEST_UTIL_H

#include <stdio.h>
#include <math.h>

static int g_test_pass = 0; /**< Số kiểm thử đạt. */
static int g_test_fail = 0; /**< Số kiểm thử hỏng. */

/** @brief Khẳng định điều kiện đúng. */
#define CHECK(cond)                                                        \
    do {                                                                   \
        if (cond) { g_test_pass++; }                                       \
        else {                                                             \
            g_test_fail++;                                                 \
            printf("  [FAIL] %s:%d  %s\n", __FILE__, __LINE__, #cond);     \
        }                                                                  \
    } while (0)

/** @brief Khẳng định hai số thực gần nhau trong sai số eps. */
#define CHECK_NEAR(a, b, eps)                                              \
    do {                                                                   \
        double _d = fabs((double)(a) - (double)(b));                       \
        if (_d <= (eps)) { g_test_pass++; }                                \
        else {                                                             \
            g_test_fail++;                                                 \
            printf("  [FAIL] %s:%d  |%s - %s| = %g > %g\n",                \
                   __FILE__, __LINE__, #a, #b, _d, (double)(eps));         \
        }                                                                  \
    } while (0)

/** @brief In tổng kết và trả mã thoát (0 nếu tất cả đạt). */
#define TEST_SUMMARY()                                                     \
    do {                                                                   \
        printf("  ---- %d passed, %d failed ----\n",                       \
               g_test_pass, g_test_fail);                                  \
        return g_test_fail == 0 ? 0 : 1;                                   \
    } while (0)

#endif /* TEST_UTIL_H */
