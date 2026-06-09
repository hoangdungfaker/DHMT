/**
 * @file segments.h
 * @brief Trích xuất các đoạn đường (centerline) từ ảnh nhị phân mạng lưới.
 *
 * Quy trình: làm mảnh Zhang-Suen -> bộ xương 1px -> tách tại nút giao
 * (điểm có số láng giềng != 2) thành các đoạn điểm đã sắp thứ tự.
 *
 * Quy ước ảnh nhị phân: 0 = đường, 255 = nền (giống pixel_extractor).
 *
 * Tuân thủ chuẩn C99.
 */
#ifndef SEGMENTS_H
#define SEGMENTS_H

#include "geometry.h"
#include "image_processing.h"

/**
 * @brief Một đoạn đường: dãy điểm đã sắp thứ tự dọc tuyến (toạ độ pixel).
 */
typedef struct {
    Point2D *pts;   /**< Mảng điểm. */
    int      count; /**< Số điểm. */
} Segment;

/**
 * @brief Tập hợp các đoạn đường.
 */
typedef struct {
    Segment *segs;  /**< Mảng đoạn. */
    int      count; /**< Số đoạn. */
} SegmentSet;

/* --- Làm mảnh ------------------------------------------------------------- */

/**
 * @brief Làm mảnh Zhang-Suen ảnh nhị phân về bộ xương 1px (in-place).
 *
 * Thao tác trên ảnh 1 kênh, quy ước 0 = đường (foreground), 255 = nền.
 * @param binary [in,out] Ảnh nhị phân 1 kênh.
 * @return 0 nếu thành công; khác 0 nếu tham số sai.
 */
int thinZhangSuen(Image *binary);

/* --- Tách đoạn ------------------------------------------------------------ */

/**
 * @brief Tách bộ xương thành các đoạn đường đã sắp thứ tự.
 *
 * Nút (node) là pixel xương có số láng giềng 8 khác 2 (đầu mút: 1, ngã: >=3).
 * Mỗi đoạn là chuỗi pixel bậc-2 nối giữa hai nút. Vòng kín (không nút) cũng
 * được truy vết. Chỉ giữ đoạn có >= min_len điểm.
 *
 * @param skel    [in] Ảnh xương 1px (0 = đường).
 * @param min_len [in] Số điểm tối thiểu của một đoạn được giữ.
 * @return Tập đoạn cấp phát động (gọi freeSegments), hoặc NULL nếu lỗi.
 */
SegmentSet *extractSegments(const Image *skel, int min_len);

/** @brief Giải phóng tập đoạn. */
void freeSegments(SegmentSet *s);

/**
 * @brief Tỉa bỏ các nhánh xương cụt (spurs) có độ dài <= max_spur_len.
 */
void pruneSkeleton(Image *skel, int max_spur_len);

/**
 * @brief Loại bỏ các pixel thừa (tam giác 3-pixel, ô 2x2) trong bộ xương.
 */
void cleanSkeleton(Image *skel);

#endif /* SEGMENTS_H */
