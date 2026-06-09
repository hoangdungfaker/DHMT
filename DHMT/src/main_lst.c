/**
 * @file main_lst.c
 * @brief Đề tài 17 — Tái tạo đường cong B-spline từ ảnh đường giao thông.
 *
 * Luồng:
 *   1) Đọc ảnh -> xám -> (khử nhiễu) -> nhị phân.
 *   2) Trích điểm ảnh tuyến đường -> xuất diempixel.dat.
 *   3) Làm mảnh -> bộ xương 1px -> tách thành các đoạn đường.
 *   4) Mỗi đoạn đường -> sắp thứ tự + lấy mẫu.
 *   5) LSTBSplineReconstruction (non-uniform, least-square).
 *   6) Xuất bsplinecurve.dat theo chuẩn DUTMod/DISCO (gồm nhiều phần [BSPLINECURVE]).
 *
 * Cách dùng:
 *   ./bspline_lst <anh> [-n Unum] [-d Udegree] [-t nguong] [-s maxmau]
 *                 [-lambda f] [-span f] [--no-blur] [--bright-road]
 *                 [-p diempixel.dat] [-o bsplinecurve.dat]
 */
#include "geometry.h"
#include "image_processing.h"
#include "pixel_extractor.h"
#include "segments.h"
#include "ordering.h"
#include "bspline_lst.h"
#include "disco_io.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* Lay ten goc cua anh (bo thu muc va duoi mo rong).
 * vd: "data/input/road.png" -> "road". Ghi vao buf (kich thuoc cap). */
static void base_name(const char *path, char *buf, size_t cap) {
    const char *slash = strrchr(path, '/');
    const char *start = slash ? slash + 1 : path;
    const char *dot = strrchr(start, '.');
    size_t len = dot ? (size_t)(dot - start) : strlen(start);
    if (len >= cap) len = cap - 1;
    memcpy(buf, start, len);
    buf[len] = '\0';
    if (buf[0] == '\0') { /* phong khi ten rong */
        strncpy(buf, "output", cap - 1); buf[cap - 1] = '\0';
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Cach dung: %s <anh> [-n Unum] [-d Udegree] [-t nguong] "
               "[-s maxmau] [-lambda f] [-span f] [--no-blur] [--bright-road] "
               "[-p diempixel.dat] [-o bsplinecurve.dat]\n", argv[0]);
        return 1;
    }

    const char *image_path = argv[1];
    const char *pixel_path = NULL;  /* NULL = tu suy ra tu ten anh */
    const char *out_path   = NULL;  /* NULL = tu suy ra tu ten anh */
    int Unum = 20, Udegree = 3, threshold = -1, max_samples = 300;
    int do_blur = 0, bright_road = -1;  /* -1 = tu dong */
    double lambda = 3.0, span = 60.0;

    for (int i = 2; i < argc; i++) {
        if      (!strcmp(argv[i], "-n") && i+1 < argc) Unum        = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-d") && i+1 < argc) Udegree     = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-t") && i+1 < argc) threshold   = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-s") && i+1 < argc) max_samples = atoi(argv[++i]);
        else if (!strcmp(argv[i], "-lambda") && i+1 < argc) lambda = atof(argv[++i]);
        else if (!strcmp(argv[i], "-span") && i+1 < argc)   span   = atof(argv[++i]);
        else if (!strcmp(argv[i], "-p") && i+1 < argc) pixel_path  = argv[++i];
        else if (!strcmp(argv[i], "-o") && i+1 < argc) out_path    = argv[++i];
        else if (!strcmp(argv[i], "--no-blur"))        do_blur     = 0;
        else if (!strcmp(argv[i], "--bright-road"))    bright_road = 1;
    }

    /* Suy ra ten file dau ra tu ten anh neu nguoi dung khong chi dinh.
     * vd: road.png -> data/output/road_diempixel.dat,
     *                 data/output/road_bsplinecurve.dat */
    char base[256], pixel_buf[512], out_buf[512];
    base_name(image_path, base, sizeof base);
    if (!pixel_path) {
        snprintf(pixel_buf, sizeof pixel_buf, "data/output/%s_diempixel.dat", base);
        pixel_path = pixel_buf;
    }
    if (!out_path) {
        snprintf(out_buf, sizeof out_buf, "data/output/%s_bsplinecurve.dat", base);
        out_path = out_buf;
    }

    /* 1) Ảnh -> xám -> (blur) -> nhị phân. */
    Image *src = loadImage(image_path, 3);
    if (!src) { fprintf(stderr, "Loi: khong doc duoc anh '%s'\n", image_path); return 1; }
    printf("Anh: %dx%d, %d kenh\n", src->width, src->height, src->channels);

    Image *gray = rgbToGray(src);
    Image *work = gray;
    Image *blur = NULL;
    if (do_blur) { blur = gaussianBlur5x5(gray); if (blur) work = blur; }

    /* [DEBUG] In ra phan tram pixel duoi cac nguong de nguoi dung tien chon -t */
    {
        long hist[256] = {0};
        int np = work->width * work->height;
        for (int i = 0; i < np; i++) hist[work->data[i]]++;
        printf("[DEBUG] Phan tram pixel toi hon nguong:\n");
        long acc = 0;
        for (int t = 160; t <= 240; t += 10) {
            acc = 0;
            for (int i = 0; i < t; i++) acc += hist[i];
            printf("  -t %d: %.1f%% pixel duong\n", t, 100.0 * acc / np);
        }
    }

    /* Tu dong chon nguong (Otsu) neu nguoi dung khong chi dinh -t. */
    if (threshold < 0) {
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
            printf("[DEBUG] Nguong Otsu cu %d qua thap (%.1f%% pixel). Dang tu dong dieu chinh...\n", threshold, ratio * 100.0);
            for (int t = threshold; t < 255; t++) {
                long temp_acc = 0;
                for (int i = 0; i < t; i++) temp_acc += hist[i];
                if ((double)temp_acc / np >= 0.15) {
                    threshold = t;
                    break;
                }
            }
        }
        printf("Tu dong chon nguong (Otsu thich ung): %d\n", threshold);
    }

    Image *bin = thresholdImage(work, threshold);
    printf("[DEBUG] threshold = %d, bin = %s\n", threshold, bin ? "OK" : "NULL");

    /* Tu dong chon huong duong neu nguoi dung khong chi dinh --bright-road:
     * duong la thieu so (mong), nen chon ben co it pixel hon lam duong. */
    if (bin && bright_road < 0) {
        int np = bin->width * bin->height, dark = 0;
        for (int i = 0; i < np; i++) if (bin->data[i] == 0) dark++;
        printf("[DEBUG] dark = %d / %d (%.1f%%)\n", dark, np, 100.0*dark/np);
        bright_road = (dark > np / 2) ? 1 : 0;  /* dark chiem da so -> dao */
        printf("Tu dong chon huong duong: %s\n",
               bright_road ? "duong sang tren nen toi" : "duong toi tren nen sang");
    }
    /* Đường sáng trên nền tối (vd ảnh Google Maps): đảo nhị phân để
     * pixel sáng (>= nguong) trở thành đường (giá trị 0). */
    if (bin && bright_road == 1)
        for (int i = 0; i < bin->width * bin->height; i++)
            bin->data[i] = (unsigned char)(255 - bin->data[i]);

    /* 2) Trích điểm + xuất diempixel.dat. */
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
        
        /* Tinh lai bright_road neu tu dong */
        int dark = 0;
        for (int i = 0; i < np; i++) if (bin->data[i] == 0) dark++;
        bright_road = (dark > np / 2) ? 1 : 0;
        printf("Huong duong tu dong (Otsu): %s\n",
               bright_road ? "duong sang tren nen toi" : "duong toi tren nen sang");
               
        if (bright_road == 1) {
            for (int i = 0; i < np; i++)
                bin->data[i] = (unsigned char)(255 - bin->data[i]);
        }
        
        pix = extractRoadPixels(bin, &npix);
        if (!pix || npix == 0) {
            fprintf(stderr, "Loi: Van khong trich duoc diem voi nguong Otsu %d\n", threshold);
            if (pix) free(pix);
            freeImage(bin); if (blur) freeImage(blur); freeImage(gray); freeImage(src);
            return 1;
        }
    }
    printf("Trich %d diem duong\n", npix);
    if (savePixelData(pixel_path, pix, npix) == 0)
        printf("Da luu %s\n", pixel_path);
    free(pix);

    /* 3) Làm mảnh -> bộ xương 1px -> tách thành các đoạn đường. */
    if (thinZhangSuen(bin) != 0) {
        fprintf(stderr, "Loi: lam manh that bai\n"); return 1;
    }

    cleanSkeleton(bin);
    pruneSkeleton(bin, 4);
    cleanSkeleton(bin);

    int min_len = (Udegree + 2 > 5) ? Udegree + 2 : 5;
    SegmentSet *segs = extractSegments(bin, min_len);
    if (!segs || segs->count == 0) {
        fprintf(stderr, "Loi: khong tach duoc doan duong nao\n");
        freeImage(bin); if (blur) freeImage(blur); freeImage(gray); freeImage(src);
        return 1;
    }
    printf("Tach %d doan duong (mang luoi)\n", segs->count);

    /* 4) Mỗi đoạn -> sắp/lấy mẫu -> tái tạo least-square. */
    BSplineCurveLST **curves =
        (BSplineCurveLST **)calloc((size_t)segs->count, sizeof(BSplineCurveLST *));
    if (!curves) {
        fprintf(stderr, "Loi: het bo nho\n");
        freeSegments(segs);
        freeImage(bin); if (blur) freeImage(blur); freeImage(gray); freeImage(src);
        return 1;
    }

    int nfit = 0;
    for (int s = 0; s < segs->count; s++) {
        /* Bỏ mẩu nối quá ngắn không có ý nghĩa (junction stub) */
        const double min_arc_len = 8.0;
        double arc = 0.0;
        for (int i = 1; i < segs->segs[s].count; i++) {
            double ddx = segs->segs[s].pts[i].x - segs->segs[s].pts[i-1].x;
            double ddy = segs->segs[s].pts[i].y - segs->segs[s].pts[i-1].y;
            arc += sqrt(ddx*ddx + ddy*ddy);
        }
        if (arc < min_arc_len) continue;

        int m = 0;
        Point2D *Q = orderAndSample(segs->segs[s].pts, segs->segs[s].count,
                                    max_samples, &m);
        if (!Q) continue;

        /* Tính số đỉnh điều khiển an toàn để hệ phương trình luôn ổn định và không suy biến */
        int nctrl = m / 6;
        if (nctrl > Unum) nctrl = Unum;
        if (nctrl < Udegree + 1) nctrl = Udegree + 1;

        /* Yêu cầu hệ phương trình thặng dư để tránh nhiễu và suy biến */
        if (m >= nctrl + 2) {
            BSplineCurveLST *c =
                LSTBSplineReconstruction(Q, m, nctrl, Udegree, lambda);
            if (c) {
                /* Kiểm tra tính ổn định của đỉnh điều khiển (tránh văng ra vô cực gây co cụm ảnh) */
                int ok = 1;
                for (int i = 0; i < c->Unum; i++) {
                    if (c->P4[i].x < -200.0 || c->P4[i].x > src->width + 200.0 ||
                        c->P4[i].y < -200.0 || c->P4[i].y > src->height + 200.0 ||
                        isnan(c->P4[i].x) || isnan(c->P4[i].y) || isinf(c->P4[i].x) || isinf(c->P4[i].y)) {
                        ok = 0;
                        break;
                    }
                }
                if (ok) {
                    curves[nfit++] = c;
                } else {
                    printf("[DEBUG] Loai bo duong cong khong on dinh (outlier/NaN/Inf) tai doan %d\n", s);
                    lst_free(c);
                }
            }
        }
        free(Q);
    }
    freeSegments(segs);

    if (nfit == 0) {
        fprintf(stderr, "Loi: khong fit duoc duong cong nao\n");
        free(curves);
        freeImage(bin); if (blur) freeImage(blur); freeImage(gray); freeImage(src);
        return 1;
    }
    printf("Fit %d duong cong (Udegree=%d, lambda=%g)\n", nfit, Udegree, lambda);

    /* 5) Xuất tất cả các đường ra bsplinecurve.dat (DUTMod/DISCO). */
    if (writeDiscoCurves(out_path, (const BSplineCurveLST *const *)curves,
                         nfit, span) != 0) {
        fprintf(stderr, "Loi: khong ghi duoc %s\n", out_path);
        for (int i = 0; i < nfit; i++) lst_free(curves[i]);
        free(curves);
        freeImage(bin); if (blur) freeImage(blur); freeImage(gray); freeImage(src);
        return 1;
    }
    printf("Da xuat %s (%d duong, chuan DUTMod/DISCO, span=%g)\n",
           out_path, nfit, span);
    printf("Mo file trong DUTMod/DISCO de xem duong cong.\n");

    for (int i = 0; i < nfit; i++) lst_free(curves[i]);
    free(curves);
    freeImage(bin); if (blur) freeImage(blur); freeImage(gray); freeImage(src);
    return 0;
}
