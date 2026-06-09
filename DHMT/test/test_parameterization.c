/**
 * @file test_parameterization.c
 * @brief Kiểm thử Chord Length Parameterization.
 *
 * Kiểm tra: u[0]=0, u[m-1]=1, u[i] < u[i+1] (tăng nghiêm ngặt).
 */
#include "parameterization.h"
#include "test_util.h"

int main(void) {
    printf("[test_parameterization]\n");

    /* 4 điểm cách đều trên trục x: tham số phải đều 0, 1/3, 2/3, 1. */
    Point2D Q[4] = { {0,0}, {1,0}, {2,0}, {3,0} };
    double u[4];
    CHECK(computeChordParameters(Q, 4, u) == 0);
    CHECK_NEAR(u[0], 0.0, 1e-12);
    CHECK_NEAR(u[3], 1.0, 1e-12);
    CHECK_NEAR(u[1], 1.0 / 3.0, 1e-9);
    CHECK_NEAR(u[2], 2.0 / 3.0, 1e-9);
    /* tăng nghiêm ngặt */
    CHECK(u[0] < u[1] && u[1] < u[2] && u[2] < u[3]);

    /* Khoảng cách không đều: đoạn dài hơn -> bước tham số lớn hơn. */
    Point2D R[3] = { {0,0}, {1,0}, {5,0} }; /* L = 1 + 4 = 5 */
    double v[3];
    CHECK(computeChordParameters(R, 3, v) == 0);
    CHECK_NEAR(v[0], 0.0, 1e-12);
    CHECK_NEAR(v[1], 0.2, 1e-9);  /* 1/5 */
    CHECK_NEAR(v[2], 1.0, 1e-12);

    /* Tham số sai */
    CHECK(computeChordParameters(NULL, 4, u) != 0);
    CHECK(computeChordParameters(Q, 1, u) != 0);

    /* Mọi điểm trùng nhau -> báo lỗi */
    Point2D S[3] = { {2,2}, {2,2}, {2,2} };
    double w[3];
    CHECK(computeChordParameters(S, 3, w) != 0);

    TEST_SUMMARY();
}
