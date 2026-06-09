/**
 * @file bspline_lst.h
 * @brief Tái tạo đường cong B-spline non-uniform bằng least-square (LST).
 *
 * Theo quy ước khai báo của Đề tài 17:
 *   - int     Unum    : số đỉnh điều khiển của đường cong.
 *   - int     Udegree : bậc của đường cong.
 *   - double *Uknot   : vector knot (kích thước Unum + Udegree + 1).
 *   - Point4D *P4      : toạ độ đỉnh điều khiển, mỗi đỉnh (x, y, z, w).
 *
 * Tuân thủ chuẩn C99.
 */
#ifndef BSPLINE_LST_H
#define BSPLINE_LST_H

#include "geometry.h"

/**
 * @brief Đường cong B-spline theo quy ước Đề tài 17.
 */
typedef struct {
    int      Unum;     /**< Số đỉnh điều khiển. */
    int      Udegree;  /**< Bậc đường cong. */
    double  *Uknot;    /**< Vector knot, kích thước Unum + Udegree + 1. */
    Point4D *P4;       /**< Đỉnh điều khiển (x, y, z, w), Unum phần tử. */
} BSplineCurveLST;

/**
 * @brief Cấp phát đường cong LST.
 * @param Unum    Số đỉnh điều khiển (> Udegree).
 * @param Udegree Bậc (>= 1).
 * @return Con trỏ đã cấp phát hoặc NULL nếu tham số sai.
 */
BSplineCurveLST *lst_alloc(int Unum, int Udegree);

/** @brief Giải phóng đường cong LST. */
void lst_free(BSplineCurveLST *c);

/**
 * @brief Tính các hàm cơ sở Nip(u) tại tham số u cho toàn bộ Unum đỉnh.
 *
 * @param c    Đường cong (dùng Uknot, Udegree, Unum).
 * @param u    Tham số trong [0,1].
 * @param N    [out] Mảng Unum giá trị Nip(u) (do người gọi cấp phát).
 */
void basisFuncs(const BSplineCurveLST *c, double u, double *N);

/**
 * @brief Tái tạo đường cong B-spline non-uniform bằng least-square.
 *
 * Cho tập điểm dữ liệu Q (đã sắp thứ tự dọc đường cong), tìm Unum đỉnh
 * điều khiển sao cho ||N P - Q||^2 nhỏ nhất. Cố định biên P[0]=Q[0],
 * P[Unum-1]=Q[m-1]. Tuỳ chọn làm mịn bằng phạt độ cong (lambda).
 *
 * @param Q       [in]  Điểm dữ liệu 2D (m phần tử), đã sắp thứ tự.
 * @param m       [in]  Số điểm dữ liệu (>= Unum).
 * @param Unum    [in]  Số đỉnh điều khiển mong muốn (>= 3).
 * @param Udegree [in]  Bậc đường cong (>= 1, < Unum).
 * @param lambda  [in]  Hệ số làm mịn P-spline (0 = không làm mịn).
 * @return Đường cong tái tạo (gọi lst_free), hoặc NULL nếu lỗi.
 */
BSplineCurveLST *LSTBSplineReconstruction(const Point2D *Q, int m,
                                          int Unum, int Udegree,
                                          double lambda);

#endif /* BSPLINE_LST_H */
