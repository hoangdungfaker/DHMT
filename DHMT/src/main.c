/**
 * @file main.c
 * @brief Pipeline tái tạo đường cong B-Spline từ ảnh đường giao thông.
 *
 * Luồng xử lý (theo IMPLEMENTPLAN mục 14):
 *   đọc ảnh -> xám -> nhị phân -> khử nhiễu -> trích điểm -> diempixel.dat
 *   -> tham số hoá -> knot vector -> ma trận cơ sở -> least squares
 *   -> control points -> sinh đường cong -> RMS -> (tuỳ chọn) OpenGL.
 *
 * Cách dùng:
 *   ./bspline_road <ảnh> [-n N] [-d P] [-t NGUONG] [-s MAX] [--gl] [--no-blur]
 */
#include "geometry.h"
#include "image_processing.h"
#include "pixel_extractor.h"
#include "parameterization.h"
#include "knot_vector.h"
#include "basis_function.h"
#include "least_square.h"
#include "bspline.h"
#include "evaluation.h"
#include "visualization.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Lấy mẫu đều count điểm từ danh sách pixel (theo thứ tự duyệt ảnh). */
static Point2D *subsample(const PixelPoint *pts, int n, int max, int *out) {
    int take = (n <= max) ? n : max;
    Point2D *s = alloc_point2d_array(take);
    if (!s) { *out = 0; return NULL; }
    if (n <= max) {
        for (int i = 0; i < n; i++) { s[i].x = pts[i].x; s[i].y = pts[i].y; }
    } else {
        double step = (double)(n - 1) / (double)(take - 1);
        for (int i = 0; i < take; i++) {
            int idx = (int)(i * step + 0.5);
            if (idx >= n) idx = n - 1;
            s[i].x = pts[idx].x;
            s[i].y = pts[idx].y;
        }
    }
    *out = take;
    return s;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Cach dung: %s <anh> [-n N] [-d P] [-t NGUONG] [-s MAX] [--gl] [--no-blur]\n", argv[0]);
        return 1;
    }

    const char *image_path = argv[1];
    int  n_ctrl = 20, degree = 3, threshold = 128, max_samples = 400;
    int  use_gl = 0, do_blur = 1;

    for (int i = 2; i < argc; i++) {
        if      (!strcmp(argv[i], "-n") && i+1 < argc) n_ctrl    = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-d") && i+1 < argc) degree    = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-t") && i+1 < argc) threshold = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-s") && i+1 < argc) max_samples = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--gl"))      use_gl  = 1;
        else if (!strcmp(argv[i], "--no-blur")) do_blur = 0;
    }

    /* 1. Đọc ảnh -------------------------------------------------------- */
    Image *src = loadImage(image_path, 3);
    if (!src) { fprintf(stderr, "Loi: khong doc duoc anh '%s'\n", image_path); return 1; }
    printf("Anh: %dx%d, %d kenh\n", src->width, src->height, src->channels);

    /* 2. Chuyển xám ----------------------------------------------------- */
    Image *gray = rgbToGray(src);

    /* 3. Khử nhiễu (tuỳ chọn) ------------------------------------------- */
    Image *work = gray;
    Image *blur = NULL;
    if (do_blur) { blur = gaussianBlur5x5(gray); if (blur) work = blur; }

    /* 4. Nhị phân hoá --------------------------------------------------- */
    Image *bin = thresholdImage(work, threshold);

    /* 5. Trích điểm + 6. Lưu diempixel.dat ------------------------------ */
    int npix = 0;
    PixelPoint *pix = extractRoadPixels(bin, &npix);
    if (!pix || npix == 0) {
        printf("Canh bao: Nguong %d khong trich duoc diem nao. Tu dong fallback sang Otsu...\n", threshold);
        
        /* Tinh lai nguong bang Otsu */
        long hist[256] = {0};
        int np = work->width * work->height;
        for (int i = 0; i < np; i++) hist[work->data[i]]++;
        long total = np;
        double sum = 0; for (int t = 0; t < 256; t++) sum += (double)t * hist[t];
        double sumB = 0; long wB = 0; double maxVar = -1; int best = 128;
        for (int t = 0; t < 256; t++) {
            wB += hist[t]; if (wB == 0) continue;
            long wF = total - wB; if (wF == 0) break;
            sumB += (double)t * hist[t];
            double mB = sumB / wB, mF = (sum - sumB) / wF;
            double varBetween = (double)wB * (double)wF * (mB - mF) * (mB - mF);
            if (varBetween > maxVar) { maxVar = varBetween; best = t; }
        }
        threshold = best;
        
        /* Tu dong nang nguong thich ung neu ty le pixel duong qua thap (< 12%) */
        long acc_p = 0;
        for (int i = 0; i < threshold; i++) acc_p += hist[i];
        double ratio = (double)acc_p / np;
        if (ratio < 0.12) {
            printf("[DEBUG] Fallback: Nguong Otsu cu %d qua thap (%.1f%% pixel). Dang tu dong dieu chinh...\n", threshold, ratio * 100.0);
            for (int t = threshold; t < 255; t++) {
                long temp_acc = 0;
                for (int i = 0; i < t; i++) temp_acc += hist[i];
                if ((double)temp_acc / np >= 0.15) {
                    threshold = t;
                    break;
                }
            }
        }
        printf("Nguong Otsu tu dong: %d\n", threshold);
        
        if (bin) freeImage(bin);
        bin = thresholdImage(work, threshold);
        
        pix = extractRoadPixels(bin, &npix);
        if (!pix || npix == 0) {
            fprintf(stderr, "Loi: Van khong trich duoc diem voi nguong Otsu %d\n", threshold);
            if (pix) free(pix);
            freeImage(bin); if (blur) freeImage(blur); freeImage(gray); freeImage(src);
            return 1;
        }
    }
    printf("Trich duoc %d diem duong\n", npix);
    if (savePixelData("data/diempixel.dat", pix, npix) != 0)
        fprintf(stderr, "Canh bao: khong ghi duoc data/diempixel.dat\n");
    else
        printf("Da luu data/diempixel.dat\n");

    /* Lấy mẫu để bài toán least-squares khả thi. */
    int m = 0;
    Point2D *Q = subsample(pix, npix, max_samples, &m);
    if (!Q || m < n_ctrl) {
        fprintf(stderr, "Loi: so diem mau (%d) < so control point (%d)\n", m, n_ctrl);
        return 1;
    }
    printf("Fit tren %d diem mau, n=%d, p=%d\n", m, n_ctrl, degree);

    /* 7. Tham số hoá ---------------------------------------------------- */
    double *u = alloc_double_array(m);
    if (computeChordParameters(Q, m, u) != 0) {
        fprintf(stderr, "Loi: tham so hoa that bai\n"); return 1;
    }

    /* 8. Knot vector ---------------------------------------------------- */
    int num_knot = n_ctrl + degree + 1;
    double *U = alloc_double_array(num_knot);
    if (generateClampedKnotVector(n_ctrl, degree, m, u, U) != 0) {
        fprintf(stderr, "Loi: sinh knot vector that bai\n"); return 1;
    }

    /* 9. Ma trận cơ sở -------------------------------------------------- */
    double *N = (double *)malloc(sizeof(double) * m * n_ctrl);
    if (!N || buildBasisMatrix(m, n_ctrl, degree, u, U, num_knot, N) != 0) {
        fprintf(stderr, "Loi: xay ma tran co so that bai\n"); return 1;
    }

    /* 10-11. Least squares -> control points ---------------------------- */
    BSplineCurve *curve = bspline_alloc(n_ctrl, degree);
    for (int i = 0; i < num_knot; i++) curve->knots[i] = U[i];
    if (computeControlPoints(N, m, n_ctrl, Q, curve->ctrl_pts) != 0) {
        fprintf(stderr, "Loi: giai least squares that bai\n"); return 1;
    }

    /* 12. Sinh đường cong ----------------------------------------------- */
    int ncurve = 0;
    Point2D *samples = generateCurve(curve, 1000, &ncurve);
    printf("Sinh %d diem tren duong cong\n", ncurve);

    /* 13. Đánh giá RMS -------------------------------------------------- */
    double rms = computeRMSError(Q, m, samples, ncurve);
    printf("RMS error (px): %.4f\n", rms);

    /* 14. Hiển thị OpenGL (tuỳ chọn) ------------------------------------ */
    if (use_gl)
        runVisualization(Q, m, curve->ctrl_pts, n_ctrl, samples, ncurve, &argc, argv);
    else
        printf("(Bo qua OpenGL; them --gl de hien thi)\n");

    /* Dọn bộ nhớ. */
    free(samples); bspline_free(curve); free(N); free(U); free(u); free(Q);
    free(pix); freeImage(bin); freeImage(blur); freeImage(gray); freeImage(src);
    return 0;
}
