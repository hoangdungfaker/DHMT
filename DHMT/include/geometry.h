/**
 * @file geometry.h
 * @brief Cấu trúc dữ liệu hình học nền tảng cho hệ thống tái tạo B-Spline.
 *
 * Định nghĩa các kiểu điểm 2D/4D, điểm ảnh, và đường cong B-Spline.
 * Cung cấp các hàm cấp phát/giải phóng động cho mảng điểm và đường cong.
 *
 * Tuân thủ chuẩn C99.
 */
#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <stddef.h>

/**
 * @brief Điểm trong không gian 2 chiều (Descartes).
 */
typedef struct {
    double x; /**< Hoành độ. */
    double y; /**< Tung độ. */
} Point2D;

/**
 * @brief Điểm trong không gian thuần nhất 4 chiều (homogeneous).
 *
 * w là trọng số (weight); dùng cho B-Spline hữu tỉ (NURBS) nếu cần mở rộng.
 */
typedef struct {
    double x; /**< Thành phần X. */
    double y; /**< Thành phần Y. */
    double z; /**< Thành phần Z. */
    double w; /**< Trọng số (weight). */
} Point4D;

/**
 * @brief Một điểm ảnh thuộc tuyến đường, theo toạ độ pixel.
 */
typedef struct {
    int x; /**< Cột (col) trong ảnh. */
    int y; /**< Hàng (row) trong ảnh. */
} PixelPoint;

/**
 * @brief Đường cong B-Spline với cấp phát động.
 *
 * Đường cong xác định bởi: số control point (n), bậc (degree p),
 * mảng control point và vector knot (kích thước m = n + p + 1).
 */
typedef struct {
    int       num_ctrl;  /**< Số control point (n). */
    int       degree;    /**< Bậc đường cong (p). */
    int       num_knot;  /**< Số phần tử knot (= num_ctrl + degree + 1). */
    Point2D  *ctrl_pts;  /**< Mảng control point, kích thước num_ctrl. */
    double   *knots;     /**< Vector knot, kích thước num_knot. */
} BSplineCurve;

/* ---------------------------------------------------------------------------
 *  Cấp phát / giải phóng động
 * ------------------------------------------------------------------------- */

/**
 * @brief Cấp phát mảng Point2D.
 * @param n Số phần tử.
 * @return Con trỏ tới mảng (n phần tử), hoặc NULL nếu thất bại / n<=0.
 */
Point2D *alloc_point2d_array(int n);

/**
 * @brief Cấp phát mảng PixelPoint.
 * @param n Số phần tử.
 * @return Con trỏ tới mảng, hoặc NULL nếu thất bại / n<=0.
 */
PixelPoint *alloc_pixel_array(int n);

/**
 * @brief Cấp phát mảng double.
 * @param n Số phần tử.
 * @return Con trỏ tới mảng, hoặc NULL nếu thất bại / n<=0.
 */
double *alloc_double_array(int n);

/**
 * @brief Cấp phát một đường cong B-Spline (control points + knots).
 * @param num_ctrl Số control point (>0).
 * @param degree   Bậc (>=1, và num_ctrl > degree).
 * @return Con trỏ tới BSplineCurve đã cấp phát, hoặc NULL nếu tham số sai.
 *
 * num_knot được tính tự động = num_ctrl + degree + 1.
 * Bộ nhớ control point và knot được khởi tạo 0.
 */
BSplineCurve *bspline_alloc(int num_ctrl, int degree);

/**
 * @brief Giải phóng đường cong B-Spline (kể cả con trỏ trỏ tới nó).
 * @param curve Con trỏ (có thể NULL — khi đó không làm gì).
 */
void bspline_free(BSplineCurve *curve);

#endif /* GEOMETRY_H */
