/**
 * @file parameterization.h
 * @brief Tham số hoá dữ liệu điểm bằng phương pháp dây cung (Chord Length).
 *
 * Tuân thủ chuẩn C99.
 */
#ifndef PARAMETERIZATION_H
#define PARAMETERIZATION_H

#include "geometry.h"

/* --- Task 4.1 ------------------------------------------------------------- */

/**
 * @brief Tính tham số u[] cho m điểm theo Chord Length Parameterization.
 *
 * Công thức:
 *   u[0] = 0, u[m-1] = 1,
 *   u[i] = u[i-1] + |Q[i]-Q[i-1]| / L,  với L = tổng độ dài dây cung.
 *
 * @param Q [in]  Mảng điểm dữ liệu (m phần tử).
 * @param m [in]  Số điểm (>= 2).
 * @param u [out] Mảng tham số (m phần tử, do người gọi cấp phát).
 * @return 0 nếu thành công; khác 0 nếu tham số sai hoặc tất cả điểm trùng nhau.
 */
int computeChordParameters(const Point2D *Q, int m, double *u);

#endif /* PARAMETERIZATION_H */
