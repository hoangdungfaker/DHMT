/**
 * @file bspline.h
 * @brief Sinh điểm trên đường cong B-Spline từ control points + knots.
 *
 * Tuân thủ chuẩn C99.
 */
#ifndef BSPLINE_H
#define BSPLINE_H

#include "geometry.h"

/* --- Task 8.1 ------------------------------------------------------------- */

/**
 * @brief Tính một điểm C(u) trên đường cong B-Spline.
 *
 *   C(u) = sum_{j=0}^{n-1} N_{j,p}(u) * P_j.
 * @param curve [in] Đường cong (control points + knots).
 * @param u     [in] Tham số trong [0,1].
 * @return Điểm trên đường cong.
 */
Point2D curvePoint(const BSplineCurve *curve, double u);

/* --- Task 8.2 ------------------------------------------------------------- */

/**
 * @brief Sinh num_samples điểm mẫu đều theo u trên [0,1].
 *
 * @param curve       [in]  Đường cong.
 * @param num_samples [in]  Số điểm mẫu (vd 1000).
 * @param out_count   [out] Số điểm thực sự sinh (= num_samples nếu hợp lệ).
 * @return Mảng Point2D cấp phát động (gọi free), hoặc NULL nếu lỗi.
 */
Point2D *generateCurve(const BSplineCurve *curve, int num_samples,
                       int *out_count);

#endif /* BSPLINE_H */
