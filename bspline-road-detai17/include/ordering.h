/**
 * @file ordering.h
 * @brief Sắp thứ tự điểm ảnh dọc theo tuyến đường + lấy mẫu, cho LST.
 *
 * Điểm trích từ ảnh theo thứ tự quét hàng (scanline) là đám điểm rời rạc,
 * không theo thứ tự dọc đường cong. Least-square cần điểm đã sắp thứ tự.
 *
 * Tuân thủ chuẩn C99.
 */
#ifndef ORDERING_H
#define ORDERING_H

#include "geometry.h"

/**
 * @brief Sắp thứ tự điểm theo chuỗi láng giềng gần nhất, đồng thời lấy mẫu.
 *
 * Thuật toán: bắt đầu từ điểm cực biên (nhỏ nhất theo x rồi y), lặp chọn
 * điểm chưa thăm gần nhất để tạo chuỗi đi dọc tuyến. Sau đó lấy mẫu đều
 * tối đa max_out điểm để bài toán LST khả thi.
 *
 * @param pts       [in]  Mảng điểm pixel (toạ độ thực).
 * @param n         [in]  Số điểm vào.
 * @param max_out   [in]  Số điểm tối đa sau khi lấy mẫu.
 * @param out_count [out] Số điểm trả về.
 * @return Mảng Point2D đã sắp thứ tự + lấy mẫu (gọi free), hoặc NULL nếu lỗi.
 */
Point2D *orderAndSample(const Point2D *pts, int n, int max_out, int *out_count);

#endif /* ORDERING_H */
