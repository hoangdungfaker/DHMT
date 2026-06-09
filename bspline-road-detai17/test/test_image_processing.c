/**
 * @file test_image_processing.c
 * @brief Kiểm thử module xử lý ảnh: gray, threshold, blur, load.
 */
#include "image_processing.h"
#include "test_util.h"
#include <stdlib.h>

/* Tạo ảnh RGB 2x1 thủ công để kiểm tra công thức xám. */
static Image *make_rgb_2x1(void) {
    Image *img = (Image *)malloc(sizeof(Image));
    img->width = 2; img->height = 1; img->channels = 3;
    img->data = (unsigned char *)malloc(6);
    /* pixel 0: trắng (255,255,255) -> 255 ; pixel 1: đỏ (255,0,0) -> 76 */
    img->data[0] = 255; img->data[1] = 255; img->data[2] = 255;
    img->data[3] = 255; img->data[4] = 0;   img->data[5] = 0;
    return img;
}

int main(void) {
    printf("[test_image_processing]\n");

    /* Task 2.2: rgbToGray */
    Image *rgb  = make_rgb_2x1();
    Image *gray = rgbToGray(rgb);
    CHECK(gray != NULL);
    CHECK(gray->channels == 1);
    CHECK(gray->data[0] == 255);          /* trắng */
    CHECK(gray->data[1] == 76);           /* 0.299*255 = 76.245 -> 76 */
    CHECK(rgbToGray(NULL) == NULL);

    /* Task 2.3: thresholdImage (0=đường, 255=nền) */
    Image *bin = thresholdImage(gray, 128);
    CHECK(bin != NULL);
    CHECK(bin->data[0] == 255);           /* 255 >= 128 -> nền */
    CHECK(bin->data[1] == 0);             /*  76 <  128 -> đường */

    /* Task 2.4: gaussianBlur5x5 — ảnh phẳng giữ nguyên giá trị */
    Image *flat = (Image *)malloc(sizeof(Image));
    flat->width = 8; flat->height = 8; flat->channels = 1;
    flat->data = (unsigned char *)malloc(64);
    for (int i = 0; i < 64; i++) flat->data[i] = 100;
    Image *blurred = gaussianBlur5x5(flat);
    CHECK(blurred != NULL);
    CHECK(blurred->width == 8 && blurred->height == 8);
    CHECK(blurred->data[27] == 100);      /* vùng giữa: trung bình của 100 = 100 */

    /* Task 2.1: load ảnh thật (nếu tồn tại) */
    Image *real = loadImage("data/input/test1.png", 3);
    if (real) {
        CHECK(real->width > 0 && real->height > 0);
        CHECK(real->channels == 3);
        Image *rg = rgbToGray(real);
        CHECK(rg != NULL);
        freeImage(real);
        freeImage(rg);
    } else {
        printf("  [skip] data/input/test1.png không đọc được\n");
    }

    freeImage(rgb);  freeImage(gray); freeImage(bin);
    freeImage(flat); freeImage(blurred);

    TEST_SUMMARY();
}
