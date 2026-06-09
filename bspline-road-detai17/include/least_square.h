/**
 * @file least_square.h
 * @brief Xấp xỉ bình phương tối thiểu (Least Squares) tìm control point.
 *
 * Phương pháp Piegl & Tiller (The NURBS Book, mục 9.4.1): cố định
 * P0 = Q0 và P_{n-1} = Q_{m-1}, giải (n-2) control point trong qua
 * hệ phương trình chuẩn (N^T N) P = R.
 *
 * Tuân thủ chuẩn C99.
 */
#ifndef LEAST_SQUARE_H
#define LEAST_SQUARE_H

#include "geometry.h"

/* --- Task 7.1 ------------------------------------------------------------- */

/**
 * @brief Xây dựng hệ phương trình chuẩn cho phần control point trong.
 *
 * Cho ma trận cơ sở N (m x n), tính:
 *   NN = Nint^T * Nint            (kích thước (n-2) x (n-2))
 *   Rx = Nint^T * Rk_x , Ry = ... (vế phải cho X và Y)
 * trong đó Rk = Q_k - N_{0}(u_k) Q_0 - N_{n-1}(u_k) Q_{m-1}.
 *
 * @param N   [in]  Ma trận cơ sở m*n (row-major).
 * @param m   [in]  Số điểm dữ liệu.
 * @param n   [in]  Số control point.
 * @param Q   [in]  Mảng điểm dữ liệu (m phần tử).
 * @param NN  [out] Ma trận (n-2)*(n-2) (row-major), do người gọi cấp phát.
 * @param Rx  [out] Vế phải X, (n-2) phần tử.
 * @param Ry  [out] Vế phải Y, (n-2) phần tử.
 * @return 0 nếu thành công; khác 0 nếu tham số sai.
 */
int buildNormalEquation(const double *N, int m, int n, const Point2D *Q,
                        double *NN, double *Rx, double *Ry);

/* --- Task 7.2 ------------------------------------------------------------- */

/**
 * @brief Giải hệ tuyến tính A x = b bằng khử Gauss có chọn trụ từng phần.
 *
 * A bị thay đổi (in-place). b cũng vậy. Nghiệm trả về trong x.
 * @param A [in,out] Ma trận k*k (row-major).
 * @param b [in,out] Vế phải (k phần tử).
 * @param x [out]    Nghiệm (k phần tử).
 * @param k [in]     Kích thước hệ.
 * @return 0 nếu thành công; khác 0 nếu ma trận suy biến / tham số sai.
 */
int gaussianElimination(double *A, double *b, double *x, int k);

/* --- Task 7.3 ------------------------------------------------------------- */

/**
 * @brief Tính toàn bộ n control point thoả điều kiện biên.
 *
 * Điều kiện biên: P[0] = Q[0], P[n-1] = Q[m-1].
 * Các control point trong giải bằng least squares (xây hệ + khử Gauss
 * cho cả hai trục X, Y).
 *
 * @param N [in]  Ma trận cơ sở m*n (row-major).
 * @param m [in]  Số điểm dữ liệu.
 * @param n [in]  Số control point (n >= 3, n <= m).
 * @param Q [in]  Mảng điểm dữ liệu (m phần tử).
 * @param P [out] Mảng control point (n phần tử, do người gọi cấp phát).
 * @return 0 nếu thành công; khác 0 nếu lỗi.
 */
int computeControlPoints(const double *N, int m, int n,
                         const Point2D *Q, Point2D *P);

#endif /* LEAST_SQUARE_H */
