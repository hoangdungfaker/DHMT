/**
 * @file bspline_lst.c
 * @brief Cài đặt tái tạo B-spline non-uniform bằng least-square (Đề tài 17).
 */
#include "bspline_lst.h"
#include "basis_function.h"
#include "parameterization.h"
#include "knot_vector.h"
#include "least_square.h"
#include <stdlib.h>

BSplineCurveLST *lst_alloc(int Unum, int Udegree) {
    if (Unum <= Udegree || Udegree < 1) return NULL;
    BSplineCurveLST *c = (BSplineCurveLST *)malloc(sizeof(BSplineCurveLST));
    if (!c) return NULL;
    c->Unum = Unum;
    c->Udegree = Udegree;
    c->Uknot = (double *)calloc((size_t)(Unum + Udegree + 1), sizeof(double));
    c->P4    = (Point4D *)calloc((size_t)Unum, sizeof(Point4D));
    if (!c->Uknot || !c->P4) { lst_free(c); return NULL; }
    return c;
}

void lst_free(BSplineCurveLST *c) {
    if (!c) return;
    free(c->Uknot);
    free(c->P4);
    free(c);
}

void basisFuncs(const BSplineCurveLST *c, double u, double *N) {
    if (!c || !N) return;
    int nk = c->Unum + c->Udegree + 1;
    for (int j = 0; j < c->Unum; j++)
        N[j] = basisFunction(j, c->Udegree, u, c->Uknot, nk);
}

BSplineCurveLST *LSTBSplineReconstruction(const Point2D *Q, int m,
                                          int Unum, int Udegree,
                                          double lambda) {
    if (!Q || m < Unum || Unum < 3 || Udegree < 1 || Udegree >= Unum)
        return NULL;

    BSplineCurveLST *curve = lst_alloc(Unum, Udegree);
    if (!curve) return NULL;
    int num_knot = Unum + Udegree + 1;

    /* 1) Tham số hoá theo dây cung. */
    double *u = (double *)malloc(sizeof(double) * m);
    /* 2) Vector knot clamped (averaging). */
    /* 3) Ma trận cơ sở N (m x Unum). */
    double *N = (double *)malloc(sizeof(double) * m * Unum);
    if (!u || !N) { free(u); free(N); lst_free(curve); return NULL; }

    if (computeChordParameters(Q, m, u) != 0 ||
        generateClampedKnotVector(Unum, Udegree, m, u, curve->Uknot) != 0 ||
        buildBasisMatrix(m, Unum, Udegree, u, curve->Uknot, num_knot, N) != 0) {
        free(u); free(N); lst_free(curve); return NULL;
    }

    /* 4) Đỉnh điều khiển trong qua least-square, cố định biên.
     *    Tận dụng computeControlPoints (Point2D), rồi nâng lên 4D. */
    Point2D *P2 = (Point2D *)malloc(sizeof(Point2D) * Unum);
    if (!P2) { free(u); free(N); lst_free(curve); return NULL; }

    int rc = computeControlPoints(N, m, Unum, Q, P2);

    /* Nâng cao: làm mịn bằng phạt sai phân bậc 2 trên đỉnh trong
     * (P-spline). Giải lại với hệ (NtN + lambda*DtD) nếu lambda>0. */
    if (rc == 0 && lambda > 0.0 && Unum >= 5) {
        int in = Unum - 2;
        double *NtN = (double *)calloc((size_t)in * in, sizeof(double));
        double *Rx  = (double *)malloc(sizeof(double) * in);
        double *Ry  = (double *)malloc(sizeof(double) * in);
        if (NtN && Rx && Ry &&
            buildNormalEquation(N, m, Unum, Q, NtN, Rx, Ry) == 0) {
            /* + lambda * D^T D, D = sai phân bậc 2 [1 -2 1]. */
            for (int r = 0; r + 2 < in; r++) {
                int idx[3] = { r, r + 1, r + 2 };
                double v[3] = { 1.0, -2.0, 1.0 };
                for (int a = 0; a < 3; a++)
                    for (int b = 0; b < 3; b++)
                        NtN[idx[a] * in + idx[b]] += lambda * v[a] * v[b];
            }
            double *A2 = (double *)malloc(sizeof(double) * in * in);
            double *Px = (double *)malloc(sizeof(double) * in);
            double *Py = (double *)malloc(sizeof(double) * in);
            if (A2 && Px && Py) {
                for (int i = 0; i < in * in; i++) A2[i] = NtN[i];
                int s1 = gaussianElimination(NtN, Rx, Px, in);
                int s2 = gaussianElimination(A2,  Ry, Py, in);
                if (s1 == 0 && s2 == 0)
                    for (int i = 0; i < in; i++) {
                        P2[i + 1].x = Px[i];
                        P2[i + 1].y = Py[i];
                    }
            }
            free(A2); free(Px); free(Py);
        }
        free(NtN); free(Rx); free(Ry);
    }

    if (rc != 0) { free(P2); free(u); free(N); lst_free(curve); return NULL; }

    /* 5) Nâng lên 4D: z=0, w=1 (B-spline non-rational). */
    for (int j = 0; j < Unum; j++) {
        curve->P4[j].x = P2[j].x;
        curve->P4[j].y = P2[j].y;
        curve->P4[j].z = 0.0;
        curve->P4[j].w = 1.0;
    }

    free(P2); free(u); free(N);
    return curve;
}
