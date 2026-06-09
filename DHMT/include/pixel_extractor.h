/**
 * @file pixel_extractor.h
 * @brief Trích xuất điểm ảnh thuộc tuyến đường từ ảnh nhị phân và lưu ra file.
 *
 * Tuân thủ chuẩn C99.
 */
#ifndef PIXEL_EXTRACTOR_H
#define PIXEL_EXTRACTOR_H

#include "geometry.h"
#include "image_processing.h"

/* --- Task 3.1 ------------------------------------------------------------- */

/**
 * @brief Trích xuất các pixel thuộc tuyến đường (giá trị == 0) từ ảnh nhị phân.
 *
 * Toạ độ trả về theo hệ pixel của ảnh: x = cột, y = hàng.
 * @param binary    Ảnh nhị phân 1 kênh (0 = đường, 255 = nền).
 * @param out_count [out] Số điểm trích xuất được.
 * @return Mảng PixelPoint cấp phát động (gọi free), hoặc NULL nếu lỗi/không có điểm.
 */
PixelPoint *extractRoadPixels(const Image *binary, int *out_count);

/* --- Task 3.2 ------------------------------------------------------------- */

/**
 * @brief Lưu danh sách điểm ra file văn bản theo định dạng "x y" mỗi dòng.
 * @param path   Đường dẫn file (vd: data/diempixel.dat).
 * @param pts    Mảng điểm.
 * @param count  Số điểm.
 * @return 0 nếu thành công, khác 0 nếu lỗi.
 */
int savePixelData(const char *path, const PixelPoint *pts, int count);

/**
 * @brief Đọc lại danh sách điểm từ file "x y".
 * @param path      Đường dẫn file.
 * @param out_count [out] Số điểm đọc được.
 * @return Mảng PixelPoint cấp phát động (gọi free), hoặc NULL nếu lỗi.
 */
PixelPoint *loadPixelData(const char *path, int *out_count);

#endif /* PIXEL_EXTRACTOR_H */
