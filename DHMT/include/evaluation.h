/**
 * @file evaluation.h
 * @brief Đánh giá sai số tái tạo (RMS) giữa điểm dữ liệu và đường cong.
 *
 * Tuân thủ chuẩn C99.
 */
#ifndef EVALUATION_H
#define EVALUATION_H

#include "geometry.h"

/* --- Task 10.1 ------------------------------------------------------------ */

/**
 * @brief Tính sai số RMS giữa các điểm dữ liệu và đường cong.
 *
 * Với mỗi điểm dữ liệu, lấy khoảng cách tới điểm gần nhất trên tập điểm
 * mẫu của đường cong; RMS = sqrt( mean( d_i^2 ) ).
 *
 * @param data        [in] Mảng điểm dữ liệu (toạ độ thực, cùng hệ với curve).
 * @param data_count  [in] Số điểm dữ liệu (>0).
 * @param curve       [in] Mảng điểm mẫu trên đường cong.
 * @param curve_count [in] Số điểm mẫu (>0).
 * @return RMS error (>=0), hoặc -1.0 nếu tham số sai.
 */
double computeRMSError(const Point2D *data, int data_count,
                       const Point2D *curve, int curve_count);

#endif /* EVALUATION_H */
