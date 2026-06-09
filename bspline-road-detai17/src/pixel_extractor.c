/**
 * @file pixel_extractor.c
 * @brief Cài đặt trích xuất và lưu/đọc điểm ảnh tuyến đường.
 */
#include "pixel_extractor.h"
#include <stdio.h>
#include <stdlib.h>

/* --- Task 3.1 ------------------------------------------------------------- */

PixelPoint *extractRoadPixels(const Image *binary, int *out_count) {
    if (out_count) *out_count = 0;
    if (!binary || !binary->data || binary->channels != 1) return NULL;

    const int w = binary->width, h = binary->height;
    const int n = w * h;

    /* Đếm trước số pixel đường (== 0). */
    int count = 0;
    for (int i = 0; i < n; i++)
        if (binary->data[i] == 0) count++;
    if (count == 0) return NULL;

    PixelPoint *pts = alloc_pixel_array(count);
    if (!pts) return NULL;

    int k = 0;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            if (binary->data[y * w + x] == 0) {
                pts[k].x = x;
                pts[k].y = y;
                k++;
            }

    if (out_count) *out_count = count;
    return pts;
}

/* --- Task 3.2 ------------------------------------------------------------- */

int savePixelData(const char *path, const PixelPoint *pts, int count) {
    if (!path || !pts || count <= 0) return 1;

    FILE *f = fopen(path, "w");
    if (!f) return 2;

    for (int i = 0; i < count; i++)
        fprintf(f, "%d %d\n", pts[i].x, pts[i].y);

    fclose(f);
    return 0;
}

PixelPoint *loadPixelData(const char *path, int *out_count) {
    if (out_count) *out_count = 0;
    if (!path) return NULL;

    FILE *f = fopen(path, "r");
    if (!f) return NULL;

    /* Đếm số dòng hợp lệ. */
    int count = 0, x, y;
    while (fscanf(f, "%d %d", &x, &y) == 2) count++;
    if (count == 0) { fclose(f); return NULL; }

    PixelPoint *pts = alloc_pixel_array(count);
    if (!pts) { fclose(f); return NULL; }

    rewind(f);
    int k = 0;
    while (k < count && fscanf(f, "%d %d", &x, &y) == 2) {
        pts[k].x = x; pts[k].y = y; k++;
    }
    fclose(f);

    if (out_count) *out_count = k;
    return pts;
}
