/**
 * @file knot_vector.h
 * @brief Sinh vector knot dạng Clamped Non-uniform bằng phương pháp Averaging.
 *
 * Tuân thủ chuẩn C99.
 */
#ifndef KNOT_VECTOR_H
#define KNOT_VECTOR_H

/* --- Task 5.1 ------------------------------------------------------------- */

/**
 * @brief Sinh vector knot clamped (kẹp) theo phương pháp trung bình (averaging).
 *
 * Cho n control point, bậc p, và m = số điểm dữ liệu (kèm tham số u[]),
 * sinh ra vector knot kích thước (n + p + 1):
 *   - (p+1) phần tử đầu  = 0
 *   - (p+1) phần tử cuối = 1
 *   - knot trong: trung bình trượt của u[] (de Boor averaging) khi m == n,
 *     hoặc lấy mẫu u[] khi m > n (xấp xỉ least-squares).
 *
 * @param n  [in]  Số control point (n > p).
 * @param p  [in]  Bậc đường cong (>= 1).
 * @param m  [in]  Số điểm dữ liệu (>= n).
 * @param u  [in]  Mảng tham số dữ liệu (m phần tử), đã chuẩn hoá [0,1].
 * @param U  [out] Vector knot (n + p + 1 phần tử, do người gọi cấp phát).
 * @return 0 nếu thành công; khác 0 nếu tham số sai.
 */
int generateClampedKnotVector(int n, int p, int m,
                              const double *u, double *U);

#endif /* KNOT_VECTOR_H */
