/**
 * @file basis_function.c
 * @brief Cài đặt Cox-de Boor và ma trận cơ sở B-Spline.
 */
#include "basis_function.h"

double basisFunction(int i, int p, double u,
                     const double *U, int num_knot) {
    if (!U || i < 0 || p < 0 || i + p + 1 >= num_knot) return 0.0;

    /* Bậc 0: hàm chỉ thị trên nửa khoảng [U[i], U[i+1]). */
    if (p == 0) {
        if (U[i] <= u && u < U[i + 1]) return 1.0;
        /* Xử lý mép phải: u == knot cuối (=1) thuộc khoảng cuối cùng. */
        if (u == U[num_knot - 1] && U[i] < U[i + 1] && U[i + 1] == U[num_knot - 1])
            return 1.0;
        return 0.0;
    }

    double left = 0.0, right = 0.0;
    double d1 = U[i + p]     - U[i];
    double d2 = U[i + p + 1] - U[i + 1];

    if (d1 > 1e-12)
        left = (u - U[i]) / d1 * basisFunction(i, p - 1, u, U, num_knot);
    if (d2 > 1e-12)
        right = (U[i + p + 1] - u) / d2 * basisFunction(i + 1, p - 1, u, U, num_knot);

    return left + right;
}

int buildBasisMatrix(int m, int n, int p,
                     const double *u, const double *U, int num_knot,
                     double *N) {
    if (!u || !U || !N || m <= 0 || n <= 0 || p < 1) return 1;
    if (num_knot != n + p + 1) return 2;

    for (int k = 0; k < m; k++)
        for (int j = 0; j < n; j++)
            N[k * n + j] = basisFunction(j, p, u[k], U, num_knot);

    return 0;
}
