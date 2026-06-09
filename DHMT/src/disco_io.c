/**
 * @file disco_io.c
 * @brief Cài đặt ghi bsplinecurve.dat theo chuẩn DUTMod/DISCO.
 *
 * Xuất các khối [BSPLINECURVE] phân cách bởi '=========================='.
 */
#include "disco_io.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int writeDiscoCurve(const char *path, const BSplineCurveLST *c,
                    double targetSpan) {
    if (!path || !c || !c->P4 || !c->Uknot) return 1;

    FILE *f = fopen(path, "wb");
    if (!f) return 2;
    const char *NL = "\r\n";

    /* Chuẩn hoá: tâm hộp bao về gốc, tỉ lệ đều để khẩu độ = targetSpan. */
    double minx = c->P4[0].x, maxx = c->P4[0].x;
    double miny = c->P4[0].y, maxy = c->P4[0].y;
    for (int i = 1; i < c->Unum; i++) {
        if (c->P4[i].x < minx) minx = c->P4[i].x;
        if (c->P4[i].x > maxx) maxx = c->P4[i].x;
        if (c->P4[i].y < miny) miny = c->P4[i].y;
        if (c->P4[i].y > maxy) maxy = c->P4[i].y;
    }
    double cx = (minx + maxx) / 2.0, cy = (miny + maxy) / 2.0;
    double extent = (maxx - minx > maxy - miny) ? (maxx - minx) : (maxy - miny);
    double scale = 1.0;
    if (targetSpan > 0.0 && extent > 1e-9) scale = targetSpan / extent;
    if (targetSpan <= 0.0) { cx = cy = 0.0; scale = 1.0; }

    int out_unum = c->Unum * 3;
    int out_udegree = c->Udegree;

    fprintf(f, "==========================%s", NL);
    fprintf(f, "[BSPLINECURVE]%s", NL);
    fprintf(f, "%s", NL);
    fprintf(f, "%d, %d, 1 // UNum, UDegree, UKnotType%s", out_unum, out_udegree, NL);
    fprintf(f, "%s", NL);
    fprintf(f, "// Control Points%s", NL);
    for (int i = 0; i < c->Unum; i++) {
        double x = (c->P4[i].x - cx) * scale;
        double y = -(c->P4[i].y - cy) * scale;
        for (int r = 0; r < 3; r++) {
            fprintf(f, "%.8f %.8f %.8f %.8f 0%s",
                    x, y, c->P4[i].z, c->P4[i].w, NL);
        }
    }
    fprintf(f, "%s", NL);
    fprintf(f, "// UKnot%s", NL);

    /* Sinh knot vector clamped uniform tương thích với out_unum và out_udegree */
    int nk = out_unum + out_udegree + 1;
    int num_clamped = out_udegree + 1;
    int middle_count = out_unum - out_udegree;
    for (int i = 0; i < nk; i++) {
        double val;
        if (i < num_clamped) {
            val = 0.0;
        } else if (i >= nk - num_clamped) {
            val = 1.0;
        } else {
            val = (double)(i - out_udegree) / (double)middle_count;
        }
        fprintf(f, "%.8f%s", val, NL);
    }
    fprintf(f, "%s", NL);

    fclose(f);
    return 0;
}

int writeDiscoCurves(const char *path, const BSplineCurveLST *const *curves,
                     int n, double targetSpan) {
    if (!path || !curves || n <= 0) return 1;

    /* Hộp bao chung trên mọi đỉnh của mọi đường. */
    double minx = 1e18, maxx = -1e18, miny = 1e18, maxy = -1e18;
    int any = 0;
    for (int c = 0; c < n; c++) {
        const BSplineCurveLST *cv = curves[c];
        if (!cv || !cv->P4) continue;
        for (int i = 0; i < cv->Unum; i++) {
            double x = cv->P4[i].x, y = cv->P4[i].y;
            if (x < minx) minx = x;
            if (x > maxx) maxx = x;
            if (y < miny) miny = y;
            if (y > maxy) maxy = y;
            any = 1;
        }
    }
    if (!any) return 3;

    double cx = (minx + maxx) / 2.0, cy = (miny + maxy) / 2.0;
    double extent = (maxx - minx > maxy - miny) ? (maxx - minx) : (maxy - miny);
    double scale = 1.0;
    if (targetSpan > 0.0 && extent > 1e-9) scale = targetSpan / extent;
    if (targetSpan <= 0.0) { cx = cy = 0.0; scale = 1.0; }

    FILE *f = fopen(path, "wb");
    if (!f) return 2;
    const char *NL = "\r\n";

    for (int c = 0; c < n; c++) {
        const BSplineCurveLST *cv = curves[c];
        if (!cv || !cv->P4 || !cv->Uknot) continue;

        int out_unum = cv->Unum * 3;
        int out_udegree = cv->Udegree;

        fprintf(f, "==========================%s", NL);
        fprintf(f, "[BSPLINECURVE]%s", NL);
        fprintf(f, "%s", NL);
        fprintf(f, "%d, %d, 1 // UNum, UDegree, UKnotType%s",
                out_unum, out_udegree, NL);
        fprintf(f, "%s", NL);
        fprintf(f, "// Control Points%s", NL);
        for (int i = 0; i < cv->Unum; i++) {
            double x = (cv->P4[i].x - cx) * scale;
            double y = -(cv->P4[i].y - cy) * scale;
            for (int r = 0; r < 3; r++) {
                fprintf(f, "%.8f %.8f %.8f %.8f 0%s",
                        x, y, cv->P4[i].z, cv->P4[i].w, NL);
            }
        }
        fprintf(f, "%s", NL);
        fprintf(f, "// UKnot%s", NL);

        /* Sinh knot vector clamped uniform tương thích với out_unum và out_udegree */
        int nk = out_unum + out_udegree + 1;
        int num_clamped = out_udegree + 1;
        int middle_count = out_unum - out_udegree;
        for (int i = 0; i < nk; i++) {
            double val;
            if (i < num_clamped) {
                val = 0.0;
            } else if (i >= nk - num_clamped) {
                val = 1.0;
            } else {
                val = (double)(i - out_udegree) / (double)middle_count;
            }
            fprintf(f, "%.8f%s", val, NL);
        }
        fprintf(f, "%s", NL);
    }

    fclose(f);
    return 0;
}
