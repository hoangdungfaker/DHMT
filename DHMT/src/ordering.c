/**
 * @file ordering.c
 * @brief Cài đặt sắp thứ tự điểm dọc tuyến + lấy mẫu.
 */
#include "ordering.h"
#include <stdlib.h>
#include <math.h>

Point2D *orderAndSample(const Point2D *pts, int n, int max_out, int *out_count) {
    if (out_count) *out_count = 0;
    if (!pts || n < 2 || max_out < 2) return NULL;

    int take = (n <= max_out) ? n : max_out;
    Point2D *out = (Point2D *)malloc(sizeof(Point2D) * take);
    if (!out) return NULL;

    if (n <= max_out) {
        for (int i = 0; i < n; i++) out[i] = pts[i];
    } else {
        double step = (double)(n - 1) / (double)(take - 1);
        for (int i = 0; i < take; i++) {
            int idx = (int)(i * step + 0.5);
            if (idx >= n) idx = n - 1;
            out[i] = pts[idx];
        }
    }

    if (out_count) *out_count = take;
    return out;
}
