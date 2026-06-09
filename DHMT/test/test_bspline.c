/**
 * @file test_bspline.c
 * @brief Kiểm thử sinh điểm trên đường cong B-Spline.
 *
 * Tính chất: đường cong clamped đi qua control point đầu và cuối:
 *   C(0) = P_0, C(1) = P_{n-1}.
 * Và: với control point thẳng hàng, mọi điểm đường cong nằm trên đường thẳng.
 */
#include "bspline.h"
#include "test_util.h"
#include <stdlib.h>

int main(void) {
    printf("[test_bspline]\n");

    /* n=5, p=3 -> num_knot=9, clamped. */
    BSplineCurve *c = bspline_alloc(5, 3);
    CHECK(c != NULL);

    double U[9] = { 0,0,0,0, 0.5, 1,1,1,1 };
    for (int i = 0; i < 9; i++) c->knots[i] = U[i];

    /* Control point thẳng hàng trên y = 3x - 2. */
    for (int j = 0; j < 5; j++) {
        c->ctrl_pts[j].x = (double)j;
        c->ctrl_pts[j].y = 3.0 * j - 2.0;
    }

    /* C(0) = P0, C(1) = P_{n-1}. */
    Point2D a = curvePoint(c, 0.0);
    Point2D z = curvePoint(c, 1.0);
    CHECK_NEAR(a.x, c->ctrl_pts[0].x, 1e-9);
    CHECK_NEAR(a.y, c->ctrl_pts[0].y, 1e-9);
    CHECK_NEAR(z.x, c->ctrl_pts[4].x, 1e-9);
    CHECK_NEAR(z.y, c->ctrl_pts[4].y, 1e-9);

    /* Mọi điểm mẫu nằm trên đường thẳng y = 3x - 2. */
    int count = 0;
    Point2D *pts = generateCurve(c, 1000, &count);
    CHECK(pts != NULL);
    CHECK(count == 1000);

    int on_line = 1;
    for (int i = 0; i < count; i++)
        if (fabs(pts[i].y - (3.0 * pts[i].x - 2.0)) > 1e-6) on_line = 0;
    CHECK(on_line);

    /* Điểm đầu/cuối của mảng mẫu khớp biên. */
    CHECK_NEAR(pts[0].x, 0.0, 1e-9);
    CHECK_NEAR(pts[count - 1].x, 4.0, 1e-9);

    /* Tham số sai */
    CHECK(generateCurve(NULL, 1000, &count) == NULL);
    CHECK(generateCurve(c, 1, &count) == NULL);

    free(pts);
    bspline_free(c);
    TEST_SUMMARY();
}
