/**
 * @file bspline.c
 * @brief Cài đặt sinh điểm trên đường cong B-Spline.
 */
#include "bspline.h"
#include "basis_function.h"
#include <stdlib.h>

Point2D curvePoint(const BSplineCurve *curve, double u) {
    Point2D c = { 0.0, 0.0 };
    if (!curve || !curve->ctrl_pts || !curve->knots) return c;

    const int n = curve->num_ctrl;
    const int p = curve->degree;
    for (int j = 0; j < n; j++) {
        double b = basisFunction(j, p, u, curve->knots, curve->num_knot);
        c.x += b * curve->ctrl_pts[j].x;
        c.y += b * curve->ctrl_pts[j].y;
    }
    return c;
}

Point2D *generateCurve(const BSplineCurve *curve, int num_samples,
                       int *out_count) {
    if (out_count) *out_count = 0;
    if (!curve || num_samples < 2) return NULL;

    Point2D *pts = alloc_point2d_array(num_samples);
    if (!pts) return NULL;

    for (int i = 0; i < num_samples; i++) {
        double u = (double)i / (double)(num_samples - 1); /* 0..1 đều */
        if (u > 1.0) u = 1.0;
        pts[i] = curvePoint(curve, u);
    }

    if (out_count) *out_count = num_samples;
    return pts;
}
