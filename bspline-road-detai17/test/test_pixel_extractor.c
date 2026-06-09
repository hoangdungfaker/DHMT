/**
 * @file test_pixel_extractor.c
 * @brief Kiểm thử trích xuất pixel đường và lưu/đọc diempixel.dat.
 */
#include "pixel_extractor.h"
#include "test_util.h"
#include <stdlib.h>

/* Ảnh nhị phân 3x3: đặt 2 pixel đường (==0) tại (1,0) và (0,2). */
static Image *make_binary_3x3(void) {
    Image *img = (Image *)malloc(sizeof(Image));
    img->width = 3; img->height = 3; img->channels = 1;
    img->data = (unsigned char *)malloc(9);
    for (int i = 0; i < 9; i++) img->data[i] = 255;
    img->data[0 * 3 + 1] = 0; /* (x=1,y=0) */
    img->data[2 * 3 + 0] = 0; /* (x=0,y=2) */
    return img;
}

int main(void) {
    printf("[test_pixel_extractor]\n");

    /* Task 3.1 */
    Image *bin = make_binary_3x3();
    int count = 0, dummy = 0;
    PixelPoint *pts = extractRoadPixels(bin, &count);
    CHECK(pts != NULL);
    CHECK(count == 2);
    /* duyệt theo hàng: điểm đầu (1,0), điểm sau (0,2) */
    CHECK(pts[0].x == 1 && pts[0].y == 0);
    CHECK(pts[1].x == 0 && pts[1].y == 2);

    CHECK(extractRoadPixels(NULL, &dummy) == NULL);

    /* Task 3.2: lưu rồi đọc lại, dữ liệu phải khớp */
    const char *tmp = "data/output/_test_pixels.dat";
    CHECK(savePixelData(tmp, pts, count) == 0);

    int rc = 0;
    PixelPoint *back = loadPixelData(tmp, &rc);
    CHECK(back != NULL);
    if (back) {
        CHECK(rc == count);
        CHECK(back[0].x == pts[0].x && back[0].y == pts[0].y);
        CHECK(back[1].x == pts[1].x && back[1].y == pts[1].y);
    }

    free(pts); free(back); freeImage(bin);
    remove(tmp);

    TEST_SUMMARY();
}
