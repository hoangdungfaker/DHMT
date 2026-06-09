/**
 * @file evaluation.c
 * @brief Cài đặt tính sai số RMS.
 */
#include "evaluation.h"
#include <math.h>

double computeRMSError(const Point2D *data, int data_count,
                       const Point2D *curve, int curve_count) {
    if (!data || !curve || data_count <= 0 || curve_count <= 0)
        return -1.0;

    double sum_sq = 0.0;
    for (int i = 0; i < data_count; i++) {
        double best = -1.0;
        for (int j = 0; j < curve_count; j++) {
            double dx = data[i].x - curve[j].x;
            double dy = data[i].y - curve[j].y;
            double d2 = dx * dx + dy * dy;
            if (best < 0.0 || d2 < best) best = d2;
        }
        sum_sq += best;
    }
    return sqrt(sum_sq / (double)data_count);
}
