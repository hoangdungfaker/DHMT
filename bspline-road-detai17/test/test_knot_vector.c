/**
 * @file test_knot_vector.c
 * @brief Kiểm thử sinh vector knot clamped.
 *
 * Kiểm tra: (p+1) số 0 đầu, (p+1) số 1 cuối, knot tăng không giảm,
 * và mọi knot nằm trong [0,1].
 */
#include "knot_vector.h"
#include "test_util.h"

int main(void) {
    printf("[test_knot_vector]\n");

    /* Trường hợp nội suy m == n: n=7, p=3 -> num_knot = 11. */
    int n = 7, p = 3, m = 7;
    double u[7] = { 0.0, 0.1, 0.25, 0.5, 0.7, 0.9, 1.0 };
    double U[11];
    CHECK(generateClampedKnotVector(n, p, m, u, U) == 0);

    /* (p+1)=4 số 0 đầu */
    for (int i = 0; i <= p; i++) CHECK_NEAR(U[i], 0.0, 1e-12);
    /* (p+1)=4 số 1 cuối */
    for (int i = n; i < n + p + 1; i++) CHECK_NEAR(U[i], 1.0, 1e-12);

    /* tăng không giảm + trong [0,1] */
    int monotone = 1, in_range = 1;
    for (int i = 1; i < n + p + 1; i++) {
        if (U[i] < U[i - 1] - 1e-12) monotone = 0;
        if (U[i] < -1e-12 || U[i] > 1.0 + 1e-12) in_range = 0;
    }
    CHECK(monotone);
    CHECK(in_range);

    /* Trường hợp xấp xỉ m > n: n=6, p=3, m=20. */
    int n2 = 6, p2 = 3, m2 = 20;
    double u2[20], U2[10];
    for (int i = 0; i < m2; i++) u2[i] = (double)i / (m2 - 1);
    CHECK(generateClampedKnotVector(n2, p2, m2, u2, U2) == 0);
    for (int i = 0; i <= p2; i++) CHECK_NEAR(U2[i], 0.0, 1e-12);
    for (int i = n2; i < n2 + p2 + 1; i++) CHECK_NEAR(U2[i], 1.0, 1e-12);
    int mono2 = 1;
    for (int i = 1; i < n2 + p2 + 1; i++)
        if (U2[i] < U2[i - 1] - 1e-12) mono2 = 0;
    CHECK(mono2);

    /* Tham số sai */
    CHECK(generateClampedKnotVector(3, 3, 3, u, U) != 0); /* n <= p */
    CHECK(generateClampedKnotVector(7, 3, 5, u, U) != 0); /* m < n */
    CHECK(generateClampedKnotVector(7, 3, 7, NULL, U) != 0);

    TEST_SUMMARY();
}
