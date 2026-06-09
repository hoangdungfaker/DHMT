/**
 * @file test_geometry.c
 * @brief Kiểm thử cấp phát/giải phóng cấu trúc geometry.
 */
#include "geometry.h"
#include "test_util.h"
#include <stdlib.h>

int main(void) {
    printf("[test_geometry]\n");

    /* Mảng cơ bản */
    Point2D *p = alloc_point2d_array(5);
    CHECK(p != NULL);
    CHECK(p[0].x == 0.0 && p[0].y == 0.0); /* calloc khởi tạo 0 */
    free(p);

    CHECK(alloc_point2d_array(0) == NULL);
    CHECK(alloc_point2d_array(-3) == NULL);
    CHECK(alloc_double_array(4) != NULL);

    PixelPoint *px = alloc_pixel_array(3);
    CHECK(px != NULL);
    CHECK(px[0].x == 0 && px[0].y == 0);
    free(px);

    /* Đường cong B-Spline hợp lệ: n=6, p=3 -> num_knot = 10 */
    BSplineCurve *c = bspline_alloc(6, 3);
    CHECK(c != NULL);
    CHECK(c->num_ctrl == 6);
    CHECK(c->degree == 3);
    CHECK(c->num_knot == 10);
    CHECK(c->ctrl_pts != NULL);
    CHECK(c->knots != NULL);
    bspline_free(c);

    /* Tham số không hợp lệ */
    CHECK(bspline_alloc(3, 3) == NULL);  /* num_ctrl <= degree */
    CHECK(bspline_alloc(0, 2) == NULL);
    CHECK(bspline_alloc(5, 0) == NULL);

    /* free(NULL) an toàn */
    bspline_free(NULL);

    TEST_SUMMARY();
}
