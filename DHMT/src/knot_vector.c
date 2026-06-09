/**
 * @file knot_vector.c
 * @brief Cài đặt sinh vector knot clamped (Piegl & Tiller, averaging).
 */
#include "knot_vector.h"
#include <math.h>

int generateClampedKnotVector(int n, int p, int m,
                              const double *u, double *U) {
    if (!u || !U || p < 1 || n <= p || m < n) return 1;

    const int num_knot = n + p + 1;

    /* (p+1) số 0 đầu, (p+1) số 1 cuối. */
    for (int i = 0; i <= p; i++)        U[i] = 0.0;
    for (int i = n; i < num_knot; i++)  U[i] = 1.0;

    /* Knot trong: j = 1 .. n-p-1.
     * Theo Piegl & Tiller eq.9.68-9.69 (quy đổi sang đếm 1-based ở đây):
     *   d = m / (n - p)
     *   i = floor(j*d), alpha = j*d - i
     *   U[p+j] = (1-alpha)*u[i-1] + alpha*u[i]
     */
    const double d = (double)m / (double)(n - p);
    for (int j = 1; j <= n - p - 1; j++) {
        int    i     = (int)floor(j * d);
        double alpha = j * d - (double)i;
        if (i < 1)     { i = 1;     alpha = 0.0; }
        if (i > m - 1) { i = m - 1; alpha = 1.0; }
        U[p + j] = (1.0 - alpha) * u[i - 1] + alpha * u[i];
    }

    return 0;
}
