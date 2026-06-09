/**
 * @file geometry.c
 * @brief Cài đặt cấp phát/giải phóng động cho các cấu trúc trong geometry.h.
 */
#include "geometry.h"
#include <stdlib.h>

Point2D *alloc_point2d_array(int n) {
    if (n <= 0) return NULL;
    return (Point2D *)calloc((size_t)n, sizeof(Point2D));
}

PixelPoint *alloc_pixel_array(int n) {
    if (n <= 0) return NULL;
    return (PixelPoint *)calloc((size_t)n, sizeof(PixelPoint));
}

double *alloc_double_array(int n) {
    if (n <= 0) return NULL;
    return (double *)calloc((size_t)n, sizeof(double));
}

BSplineCurve *bspline_alloc(int num_ctrl, int degree) {
    if (num_ctrl <= 0 || degree < 1 || num_ctrl <= degree) return NULL;

    BSplineCurve *c = (BSplineCurve *)malloc(sizeof(BSplineCurve));
    if (!c) return NULL;

    c->num_ctrl = num_ctrl;
    c->degree   = degree;
    c->num_knot = num_ctrl + degree + 1;
    c->ctrl_pts = alloc_point2d_array(num_ctrl);
    c->knots    = alloc_double_array(c->num_knot);

    if (!c->ctrl_pts || !c->knots) {
        bspline_free(c);
        return NULL;
    }
    return c;
}

void bspline_free(BSplineCurve *curve) {
    if (!curve) return;
    free(curve->ctrl_pts);
    free(curve->knots);
    free(curve);
}
