/**
 * @file test_evaluation.c
 * @brief Kiểm thử sai số RMS.
 */
#include "evaluation.h"
#include "test_util.h"

int main(void) {
    printf("[test_evaluation]\n");

    /* Đường cong là đoạn trên trục x: y=0, x in {0,1,2,3,4}. */
    Point2D curve[5] = { {0,0},{1,0},{2,0},{3,0},{4,0} };

    /* Dữ liệu trùng đường cong -> RMS = 0. */
    Point2D d0[3] = { {0,0},{2,0},{4,0} };
    CHECK_NEAR(computeRMSError(d0, 3, curve, 5), 0.0, 1e-12);

    /* Dữ liệu cách đều đường cong khoảng 1 theo y -> RMS = 1. */
    Point2D d1[3] = { {0,1},{2,1},{4,1} };
    CHECK_NEAR(computeRMSError(d1, 3, curve, 5), 1.0, 1e-9);

    /* Hai điểm: khoảng cách 3 và 4 -> RMS = sqrt((9+16)/2) = sqrt(12.5). */
    Point2D d2[2] = { {0,3},{4,4} };
    CHECK_NEAR(computeRMSError(d2, 2, curve, 5), sqrt(12.5), 1e-9);

    /* Tham số sai */
    CHECK(computeRMSError(NULL, 3, curve, 5) < 0.0);
    CHECK(computeRMSError(d0, 0, curve, 5) < 0.0);

    TEST_SUMMARY();
}
