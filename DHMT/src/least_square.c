/**
 * @file least_square.c
 * @brief Cài đặt xấp xỉ bình phương tối thiểu (Piegl & Tiller 9.4.1).
 */
#include "least_square.h"
#include <stdlib.h>
#include <math.h>

/* --- Task 7.1 ------------------------------------------------------------- */

int buildNormalEquation(const double *N, int m, int n, const Point2D *Q,
                        double *NN, double *Rx, double *Ry) {
    if (!N || !Q || !NN || !Rx || !Ry || n < 3 || m < n) return 1;

    const int in = n - 2; /* số control point trong */

    /* Rk = Q_k - N_{0}(u_k) Q_0 - N_{n-1}(u_k) Q_{m-1}, k = 1..m-2. */
    Point2D *Rk = (Point2D *)malloc(sizeof(Point2D) * m);
    if (!Rk) return 2;
    for (int k = 0; k < m; k++) {
        double n0 = N[k * n + 0];
        double nl = N[k * n + (n - 1)];
        Rk[k].x = Q[k].x - n0 * Q[0].x - nl * Q[m - 1].x;
        Rk[k].y = Q[k].y - n0 * Q[0].y - nl * Q[m - 1].y;
    }

    /* Rx[i] = sum_{k=1..m-2} N_{i+1}(u_k) * Rk[k].x   (tương tự Ry). */
    for (int i = 0; i < in; i++) {
        double sx = 0.0, sy = 0.0;
        int col = i + 1;
        for (int k = 1; k <= m - 2; k++) {
            double nik = N[k * n + col];
            sx += nik * Rk[k].x;
            sy += nik * Rk[k].y;
        }
        Rx[i] = sx;
        Ry[i] = sy;
    }

    /* NN[i][j] = sum_{k=1..m-2} N_{i+1}(u_k) * N_{j+1}(u_k). */
    for (int i = 0; i < in; i++) {
        for (int j = 0; j < in; j++) {
            double s = 0.0;
            for (int k = 1; k <= m - 2; k++)
                s += N[k * n + (i + 1)] * N[k * n + (j + 1)];
            NN[i * in + j] = s;
        }
    }

    free(Rk);
    return 0;
}

/* --- Task 7.2 ------------------------------------------------------------- */

int gaussianElimination(double *A, double *b, double *x, int k) {
    if (!A || !b || !x || k <= 0) return 1;

    for (int col = 0; col < k; col++) {
        /* Chọn trụ từng phần: hàng có |A[row][col]| lớn nhất. */
        int piv = col;
        double best = fabs(A[col * k + col]);
        for (int row = col + 1; row < k; row++) {
            double v = fabs(A[row * k + col]);
            if (v > best) { best = v; piv = row; }
        }
        if (best < 1e-12) return 2; /* suy biến */

        /* Hoán đổi hàng col <-> piv (trong A và b). */
        if (piv != col) {
            for (int j = 0; j < k; j++) {
                double t = A[col * k + j];
                A[col * k + j] = A[piv * k + j];
                A[piv * k + j] = t;
            }
            double tb = b[col]; b[col] = b[piv]; b[piv] = tb;
        }

        /* Khử các hàng dưới. */
        for (int row = col + 1; row < k; row++) {
            double f = A[row * k + col] / A[col * k + col];
            for (int j = col; j < k; j++)
                A[row * k + j] -= f * A[col * k + j];
            b[row] -= f * b[col];
        }
    }

    /* Thế ngược. */
    for (int i = k - 1; i >= 0; i--) {
        double s = b[i];
        for (int j = i + 1; j < k; j++)
            s -= A[i * k + j] * x[j];
        x[i] = s / A[i * k + i];
    }
    return 0;
}

/* --- Task 7.3 ------------------------------------------------------------- */

int computeControlPoints(const double *N, int m, int n,
                         const Point2D *Q, Point2D *P) {
    if (!N || !Q || !P || n < 3 || m < n) return 1;

    /* Điều kiện biên. */
    P[0]     = Q[0];
    P[n - 1] = Q[m - 1];

    const int in = n - 2;

    double *NN = (double *)malloc(sizeof(double) * in * in);
    double *Rx = (double *)malloc(sizeof(double) * in);
    double *Ry = (double *)malloc(sizeof(double) * in);
    double *Px = (double *)malloc(sizeof(double) * in);
    double *Py = (double *)malloc(sizeof(double) * in);
    /* Bản sao NN vì khử Gauss làm thay đổi ma trận. */
    double *NNc = (double *)malloc(sizeof(double) * in * in);
    if (!NN || !Rx || !Ry || !Px || !Py || !NNc) {
        free(NN); free(Rx); free(Ry); free(Px); free(Py); free(NNc);
        return 2;
    }

    int rc = buildNormalEquation(N, m, n, Q, NN, Rx, Ry);
    if (rc == 0) {
        for (int i = 0; i < in * in; i++) NNc[i] = NN[i];
        rc = gaussianElimination(NN,  Rx, Px, in);   /* trục X */
        if (rc == 0)
            rc = gaussianElimination(NNc, Ry, Py, in); /* trục Y */
    }

    if (rc == 0)
        for (int i = 0; i < in; i++) {
            P[i + 1].x = Px[i];
            P[i + 1].y = Py[i];
        }

    free(NN); free(Rx); free(Ry); free(Px); free(Py); free(NNc);
    return rc;
}
