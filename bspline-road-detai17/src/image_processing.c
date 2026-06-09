/**
 * @file image_processing.c
 * @brief Cài đặt module xử lý ảnh (xem image_processing.h).
 */
#include "image_processing.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <stdlib.h>

/* --- Task 2.1 ------------------------------------------------------------- */

Image *loadImage(const char *path, int desired_channels) {
    if (!path) return NULL;

    int w, h, ch;
    unsigned char *px = stbi_load(path, &w, &h, &ch, desired_channels);
    if (!px) return NULL;

    Image *img = (Image *)malloc(sizeof(Image));
    if (!img) { stbi_image_free(px); return NULL; }

    img->width    = w;
    img->height   = h;
    img->channels = (desired_channels != 0) ? desired_channels : ch;
    img->data     = px; /* sở hữu bộ nhớ do stb cấp phát */
    return img;
}

void freeImage(Image *img) {
    if (!img) return;
    if (img->data) stbi_image_free(img->data);
    free(img);
}

/* Hàm trợ giúp: cấp phát ảnh 1 kênh, dữ liệu khởi tạo 0. */
static Image *alloc_gray(int w, int h) {
    Image *img = (Image *)malloc(sizeof(Image));
    if (!img) return NULL;
    img->width = w; img->height = h; img->channels = 1;
    img->data = (unsigned char *)calloc((size_t)w * h, 1);
    if (!img->data) { free(img); return NULL; }
    return img;
}

/* --- Task 2.2 ------------------------------------------------------------- */

Image *rgbToGray(const Image *src) {
    if (!src || !src->data || src->channels < 3) return NULL;

    Image *dst = alloc_gray(src->width, src->height);
    if (!dst) return NULL;

    const int n  = src->width * src->height;
    const int ch = src->channels;
    for (int i = 0; i < n; i++) {
        const unsigned char *p = src->data + (size_t)i * ch;
        double g = 0.299 * p[0] + 0.587 * p[1] + 0.114 * p[2];
        if (g < 0.0) g = 0.0;
        if (g > 255.0) g = 255.0;
        dst->data[i] = (unsigned char)(g + 0.5);
    }
    return dst;
}

/* --- Task 2.3 ------------------------------------------------------------- */

Image *thresholdImage(const Image *gray, int threshold) {
    if (!gray || !gray->data || gray->channels != 1) return NULL;

    Image *dst = alloc_gray(gray->width, gray->height);
    if (!dst) return NULL;

    const int n = gray->width * gray->height;
    for (int i = 0; i < n; i++)
        dst->data[i] = (gray->data[i] < threshold) ? 0 : 255;
    return dst;
}

/* --- Task 2.4 ------------------------------------------------------------- */

/* Kernel Gaussian 5x5 chuẩn (tổng = 256), sigma ~ 1.0. */
static const int GAUSS5[5][5] = {
    {  1,  4,  6,  4,  1 },
    {  4, 16, 24, 16,  4 },
    {  6, 24, 36, 24,  6 },
    {  4, 16, 24, 16,  4 },
    {  1,  4,  6,  4,  1 }
};
#define GAUSS5_SUM 256

/* clamp chỉ số vào [0, max-1] để xử lý biên. */
static int clampi(int v, int max) {
    if (v < 0) return 0;
    if (v >= max) return max - 1;
    return v;
}

Image *gaussianBlur5x5(const Image *gray) {
    if (!gray || !gray->data || gray->channels != 1) return NULL;

    const int w = gray->width, h = gray->height;
    Image *dst = alloc_gray(w, h);
    if (!dst) return NULL;

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            int acc = 0;
            for (int ky = -2; ky <= 2; ky++) {
                int sy = clampi(y + ky, h);
                for (int kx = -2; kx <= 2; kx++) {
                    int sx = clampi(x + kx, w);
                    acc += GAUSS5[ky + 2][kx + 2] * gray->data[sy * w + sx];
                }
            }
            dst->data[y * w + x] = (unsigned char)(acc / GAUSS5_SUM);
        }
    }
    return dst;
}
