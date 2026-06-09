/**
 * @file basis_function.h
 * @brief Hàm cơ sở B-Spline (Cox-de Boor) và ma trận cơ sở.
 *
 * Tuân thủ chuẩn C99.
 */
#ifndef BASIS_FUNCTION_H
#define BASIS_FUNCTION_H

/* --- Task 6.1 ------------------------------------------------------------- */

/**
 * @brief Tính giá trị hàm cơ sở N_{i,p}(u) bằng đệ quy Cox-de Boor.
 *
 * @param i     Chỉ số hàm cơ sở (0-based).
 * @param p     Bậc.
 * @param u     Tham số.
 * @param U     Vector knot.
 * @param num_knot Số phần tử của U.
 * @return Giá trị N_{i,p}(u).
 */
double basisFunction(int i, int p, double u,
                     const double *U, int num_knot);

/* --- Task 6.2 ------------------------------------------------------------- */

/**
 * @brief Xây dựng ma trận cơ sở N (m x n): N[k*n + j] = N_{j,p}(u[k]).
 *
 * @param m  Số điểm dữ liệu (số hàng).
 * @param n  Số control point (số cột).
 * @param p  Bậc.
 * @param u  Mảng tham số dữ liệu (m phần tử).
 * @param U  Vector knot.
 * @param num_knot Số phần tử của U (= n + p + 1).
 * @param N  [out] Ma trận kết quả, kích thước m*n (row-major), do người gọi cấp phát.
 * @return 0 nếu thành công; khác 0 nếu tham số sai.
 */
int buildBasisMatrix(int m, int n, int p,
                     const double *u, const double *U, int num_knot,
                     double *N);

#endif /* BASIS_FUNCTION_H */
