/**
 * @file test_least_square.c
 * @brief Kiểm thử khử Gauss và tính control point (least squares).
 */
#include "least_square.h"
#include "basis_function.h"
#include "knot_vector.h"
#include "parameterization.h"
#include "test_util.h"
#include <stdlib.h>

int main(void) {
    printf("[test_least_square]\n");

    /* --- Task 7.2: giải hệ 2x2 đã biết nghiệm ---
     *  2x + y = 5 ; x + 3y = 10  -> x=1, y=3. */
    double A[4] = { 2,1, 1,3 };
    double b[2] = { 5, 10 };
    double x[2];
    CHECK(gaussianElimination(A, b, x, 2) == 0);
    CHECK_NEAR(x[0], 1.0, 1e-9);
    CHECK_NEAR(x[1], 3.0, 1e-9);

    /* Hệ suy biến -> báo lỗi. */
    double S[4] = { 1,2, 2,4 };
    double sb[2] = { 1, 2 };
    double sx[2];
    CHECK(gaussianElimination(S, sb, sx, 2) != 0);

    /* --- Task 7.3: fit điểm thẳng hàng -> đường cong tái tạo đúng đường thẳng ---
     * Lấy m điểm trên đường y = 2x + 1, fit n control point bậc p.
     * Vì B-Spline tái tạo chính xác đa thức bậc 1, mọi control point
     * phải nằm trên đường thẳng đó (P.y = 2*P.x + 1). */
    int m = 10, n = 6, p = 3;
    Point2D Q[10];
    for (int i = 0; i < m; i++) {
        double t = (double)i;            /* x = 0..9 */
        Q[i].x = t;
        Q[i].y = 2.0 * t + 1.0;
    }

    double u[10], U[10];                 /* num_knot = n+p+1 = 10 */
    CHECK(computeChordParameters(Q, m, u) == 0);
    CHECK(generateClampedKnotVector(n, p, m, u, U) == 0);

    double *N = (double *)malloc(sizeof(double) * m * n);
    CHECK(buildBasisMatrix(m, n, p, u, U, n + p + 1, N) == 0);

    Point2D P[6];
    CHECK(computeControlPoints(N, m, n, Q, P) == 0);

    /* Biên khớp dữ liệu. */
    CHECK_NEAR(P[0].x, Q[0].x, 1e-9);
    CHECK_NEAR(P[0].y, Q[0].y, 1e-9);
    CHECK_NEAR(P[n - 1].x, Q[m - 1].x, 1e-9);
    CHECK_NEAR(P[n - 1].y, Q[m - 1].y, 1e-9);

    /* Mọi control point nằm trên đường thẳng y = 2x + 1. */
    int on_line = 1;
    for (int i = 0; i < n; i++)
        if (fabs(P[i].y - (2.0 * P[i].x + 1.0)) > 1e-6) on_line = 0;
    CHECK(on_line);

    free(N);
    TEST_SUMMARY();
}
