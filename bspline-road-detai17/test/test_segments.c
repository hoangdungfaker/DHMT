/**
 * @file test_segments.c
 * @brief Kiểm thử làm mảnh + tách đoạn.
 */
#include "segments.h"
#include "test_util.h"
#include <stdlib.h>

/* tạo ảnh nhị phân w x h, nền 255. */
static Image *blank(int w, int h) {
    Image *im = (Image *)malloc(sizeof(Image));
    im->width = w; im->height = h; im->channels = 1;
    im->data = (unsigned char *)malloc((size_t)w * h);
    for (int i = 0; i < w * h; i++) im->data[i] = 255;
    return im;
}
static void put(Image *im, int x, int y) { im->data[y * im->width + x] = 0; }

int main(void) {
    printf("[test_segments]\n");

    /* Một đường thẳng ngang dài 10px -> 1 đoạn. */
    Image *line = blank(14, 5);
    for (int x = 2; x < 12; x++) put(line, x, 2);
    CHECK(thinZhangSuen(line) == 0);
    SegmentSet *s1 = extractSegments(line, 3);
    CHECK(s1 != NULL);
    CHECK(s1 && s1->count == 1);
    if (s1 && s1->count == 1) CHECK(s1->segs[0].count >= 8);
    freeSegments(s1); freeImage(line);

    /* Ngã ba chữ T: thân dọc + nhánh ngang -> 3 đoạn từ nút giao.
     * min_len=4 loại các nối ngắn 2-điểm giữa các pixel-nút liền kề. */
    Image *t = blank(21, 21);
    for (int y = 2; y < 18; y++) put(t, 10, y);   /* thân dọc */
    for (int x = 2; x < 10; x++) put(t, x, 10);   /* nhánh trái tại y=10 */
    CHECK(thinZhangSuen(t) == 0);
    SegmentSet *s2 = extractSegments(t, 4);
    CHECK(s2 != NULL);
    CHECK(s2 && s2->count == 3);  /* trên, dưới, trái từ nút (10,10) */
    freeSegments(s2); freeImage(t);

    /* Tham số sai. */
    CHECK(extractSegments(NULL, 3) == NULL);
    CHECK(thinZhangSuen(NULL) != 0);

    TEST_SUMMARY();
}
