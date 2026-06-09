/**
 * @file test_bspline_lst.c
 * @brief Kiểm thử LSTBSplineReconstruction và xuất DISCO.
 *
 * Tính chất: fit điểm thẳng hàng -> đỉnh điều khiển nằm trên đường thẳng,
 * biên khớp dữ liệu, đỉnh là 4D với z=0, w=1.
 */
#include "bspline_lst.h"
#include "disco_io.h"
#include "test_util.h"
#include <stdlib.h>
#include <stdio.h>

int main(void) {
    printf("[test_bspline_lst]\n");

    /* m điểm trên đường y = 2x + 1. */
    int m = 12, Unum = 6, Udeg = 3;
    Point2D Q[12];
    for (int i = 0; i < m; i++) { Q[i].x = i; Q[i].y = 2.0 * i + 1.0; }

    BSplineCurveLST *c = LSTBSplineReconstruction(Q, m, Unum, Udeg, 0.0);
    CHECK(c != NULL);
    if (c) {
        CHECK(c->Unum == Unum);
        CHECK(c->Udegree == Udeg);

        /* Biên khớp dữ liệu. */
        CHECK_NEAR(c->P4[0].x, Q[0].x, 1e-6);
        CHECK_NEAR(c->P4[0].y, Q[0].y, 1e-6);
        CHECK_NEAR(c->P4[Unum-1].x, Q[m-1].x, 1e-6);
        CHECK_NEAR(c->P4[Unum-1].y, Q[m-1].y, 1e-6);

        /* Mọi đỉnh trên đường y=2x+1; z=0, w=1. */
        int on_line = 1, is4d = 1;
        for (int j = 0; j < Unum; j++) {
            if (fabs(c->P4[j].y - (2.0*c->P4[j].x + 1.0)) > 1e-5) on_line = 0;
            if (c->P4[j].z != 0.0 || c->P4[j].w != 1.0) is4d = 0;
        }
        CHECK(on_line);
        CHECK(is4d);

        /* Vector knot clamped: Udeg+1 số 0 đầu, Udeg+1 số 1 cuối. */
        int nk = Unum + Udeg + 1;
        CHECK_NEAR(c->Uknot[0], 0.0, 1e-12);
        CHECK_NEAR(c->Uknot[Udeg], 0.0, 1e-12);
        CHECK_NEAR(c->Uknot[nk-1], 1.0, 1e-12);
        CHECK_NEAR(c->Uknot[Unum], 1.0, 1e-12);

        /* Xuất DISCO rồi đọc lại kiểm tra dòng đầu + CRLF. */
        const char *tmp = "data/output/_test_curve.dat";
        CHECK(writeDiscoCurve(tmp, c, 60.0) == 0);
        FILE *f = fopen(tmp, "rb");
        CHECK(f != NULL);
        if (f) {
            char line[64];
            CHECK(fgets(line, sizeof line, f) != NULL); /* read "==========================" */
            CHECK(fgets(line, sizeof line, f) != NULL); /* read "[BSPLINECURVE]" */
            CHECK(line[0]=='[' && line[1]=='B');
            /* kiểm tra có CR trước LF (chuẩn Windows DISCO) */
            size_t L = 0; while (line[L] && line[L] != '\n') L++;
            CHECK(L >= 1 && line[L-1] == '\r');
            fclose(f);
            remove(tmp);
        }
        lst_free(c);
    }

    /* Tham số sai */
    CHECK(LSTBSplineReconstruction(NULL, m, Unum, Udeg, 0.0) == NULL);
    CHECK(LSTBSplineReconstruction(Q, m, 2, Udeg, 0.0) == NULL);  /* Unum<3 */
    CHECK(LSTBSplineReconstruction(Q, 3, Unum, Udeg, 0.0) == NULL); /* m<Unum */

    TEST_SUMMARY();
}
