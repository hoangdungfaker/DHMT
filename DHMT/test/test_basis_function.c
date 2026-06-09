/**
 * @file test_basis_function.c
 * @brief Kiểm thử hàm cơ sở Cox-de Boor và ma trận cơ sở.
 *
 * Tính chất chính: phân hoạch đơn vị (partition of unity):
 *   sum_{j=0}^{n-1} N_{j,p}(u) = 1  với mọi u trong [0,1].
 * Và: mỗi N_{j,p}(u) >= 0.
 */
#include "basis_function.h"
#include "test_util.h"
#include <stdlib.h>

int main(void) {
    printf("[test_basis_function]\n");

    /* n=5 control point, p=2 -> num_knot = 8. Knot clamped đều. */
    int n = 5, p = 2, num_knot = n + p + 1;
    double U[8] = { 0,0,0, 0.33,0.66, 1,1,1 };

    /* Phân hoạch đơn vị tại nhiều giá trị u. */
    double samples[] = { 0.0, 0.1, 0.33, 0.5, 0.66, 0.9, 1.0 };
    int ok_unity = 1, ok_nonneg = 1;
    for (size_t s = 0; s < sizeof(samples)/sizeof(samples[0]); s++) {
        double u = samples[s], sum = 0.0;
        for (int j = 0; j < n; j++) {
            double b = basisFunction(j, p, u, U, num_knot);
            if (b < -1e-12) ok_nonneg = 0;
            sum += b;
        }
        if (sum < 1.0 - 1e-9 || sum > 1.0 + 1e-9) ok_unity = 0;
    }
    CHECK(ok_unity);
    CHECK(ok_nonneg);

    /* Tại u=0 (clamped): chỉ N_0 = 1, các hàm khác = 0. */
    CHECK_NEAR(basisFunction(0, p, 0.0, U, num_knot), 1.0, 1e-9);
    CHECK_NEAR(basisFunction(1, p, 0.0, U, num_knot), 0.0, 1e-9);

    /* Tại u=1 (clamped): chỉ N_{n-1} = 1. */
    CHECK_NEAR(basisFunction(n - 1, p, 1.0, U, num_knot), 1.0, 1e-9);

    /* Task 6.2: ma trận cơ sở m x n. Mỗi hàng tổng = 1. */
    int m = 7;
    double u[7] = { 0.0, 0.15, 0.33, 0.5, 0.66, 0.85, 1.0 };
    double *N = (double *)malloc(sizeof(double) * m * n);
    CHECK(buildBasisMatrix(m, n, p, u, U, num_knot, N) == 0);

    int rows_unity = 1;
    for (int k = 0; k < m; k++) {
        double rsum = 0.0;
        for (int j = 0; j < n; j++) rsum += N[k * n + j];
        if (rsum < 1.0 - 1e-9 || rsum > 1.0 + 1e-9) rows_unity = 0;
    }
    CHECK(rows_unity);

    /* Tham số sai */
    CHECK(buildBasisMatrix(m, n, p, u, U, num_knot + 1, N) != 0);
    CHECK(buildBasisMatrix(0, n, p, u, U, num_knot, N) != 0);

    free(N);
    TEST_SUMMARY();
}
