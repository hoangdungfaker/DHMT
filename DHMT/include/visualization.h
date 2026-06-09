/**
 * @file visualization.h
 * @brief Trực quan hoá bằng OpenGL (GLUT): điểm ảnh, đa giác điều khiển, đường cong.
 *
 * Các hàm draw* phát sinh lệnh vẽ trong ngữ cảnh OpenGL hiện hành
 * (giả định toạ độ đã ở hệ chuẩn hoá của khung nhìn do người gọi thiết lập).
 *
 * Tuân thủ chuẩn C99.
 */
#ifndef VISUALIZATION_H
#define VISUALIZATION_H

#include "geometry.h"

/* --- Task 9.1 ------------------------------------------------------------- */

/**
 * @brief Vẽ tập điểm ảnh gốc (dạng GL_POINTS).
 * @param pts   Mảng điểm.
 * @param count Số điểm.
 * @param r,g,b Màu [0,1].
 * @param size  Kích thước điểm (pixel).
 */
void drawPixels(const Point2D *pts, int count,
                float r, float g, float b, float size);

/* --- Task 9.2 ------------------------------------------------------------- */

/**
 * @brief Vẽ đa giác điều khiển (đường gấp khúc nối control point + đỉnh).
 * @param ctrl  Mảng control point.
 * @param n     Số control point.
 * @param r,g,b Màu [0,1].
 */
void drawControlPolygon(const Point2D *ctrl, int n,
                        float r, float g, float b);

/* --- Task 9.3 ------------------------------------------------------------- */

/**
 * @brief Vẽ đường cong B-Spline (đường gấp khúc nối các điểm mẫu).
 * @param curve Mảng điểm mẫu trên đường cong.
 * @param count Số điểm mẫu.
 * @param r,g,b Màu [0,1].
 * @param width Bề rộng nét (pixel).
 */
void drawBSplineCurve(const Point2D *curve, int count,
                      float r, float g, float b, float width);

/* --- Tiện ích chạy cửa sổ ------------------------------------------------- */

/**
 * @brief Khởi tạo cửa sổ GLUT và chạy vòng lặp hiển thị toàn bộ kết quả.
 *
 * Hàm thiết lập khung nhìn chính tắc bao toàn bộ dữ liệu, rồi vẽ:
 * điểm ảnh (đỏ), đa giác điều khiển (xám), đường cong B-Spline (xanh).
 * Hàm trả về khi người dùng đóng cửa sổ (ESC).
 *
 * @param pixels  Điểm ảnh gốc (có thể NULL).
 * @param npix    Số điểm ảnh.
 * @param ctrl    Control point (có thể NULL).
 * @param nctrl   Số control point.
 * @param curve   Điểm mẫu đường cong (có thể NULL).
 * @param ncurve  Số điểm mẫu.
 * @param argc,argv  Đối số dòng lệnh (chuyển cho glutInit).
 */
void runVisualization(const Point2D *pixels, int npix,
                      const Point2D *ctrl,   int nctrl,
                      const Point2D *curve,  int ncurve,
                      int *argc, char **argv);

#endif /* VISUALIZATION_H */
