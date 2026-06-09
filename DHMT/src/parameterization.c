/**
 * @file parameterization.c
 * @brief Cài đặt Chord Length Parameterization.
 */
#include "parameterization.h"
#include <math.h>

int computeChordParameters(const Point2D *Q, int m, double *u) {
    if (!Q || !u || m < 2) return 1;

    /* Khoảng cách tích luỹ. */
    u[0] = 0.0;
    for (int i = 1; i < m; i++) {
        double dx = Q[i].x - Q[i - 1].x;
        double dy = Q[i].y - Q[i - 1].y;
        u[i] = u[i - 1] + sqrt(dx * dx + dy * dy);
    }

    double total = u[m - 1];
    if (total <= 1e-12) return 2; /* mọi điểm trùng nhau */

    /* Chuẩn hoá về [0,1]; ép biên chính xác. */
    for (int i = 1; i < m - 1; i++)
        u[i] /= total;
    u[0]     = 0.0;
    u[m - 1] = 1.0;

    return 0;
}
