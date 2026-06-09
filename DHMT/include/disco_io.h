/**
 * @file disco_io.h
 * @brief Xuất đường cong B-spline ra file bsplinecurve.dat theo chuẩn DUTMod/DISCO.
 *
 * Tuân thủ chuẩn C99.
 */
#ifndef DISCO_IO_H
#define DISCO_IO_H

#include "bspline_lst.h"

/**
 * @brief Ghi đường cong ra file theo định dạng DUTMod/DISCO [BSPLINECURVE].
 *
 * Định dạng (kết thúc dòng CRLF cho trình đọc Windows DISCO):
 *   [BSPLINECURVE]
 *
 *   <UNum>, <Udegree>, 1 // UNum, UDegree, UKnotType
 *
 *   // Control Points
 *   x y z w 0       (lặp 3 lần mỗi đỉnh)
 *   x y z w 0
 *   x y z w 0
 *   ...              (Unum*3 dòng)
 *
 *   // UKnot
 *   k0
 *   ...              (Unum*3 + Udegree + 1 dòng)
 *
 * Toạ độ được chuẩn hoá về quanh gốc với khẩu độ targetSpan để vừa
 * khung nhìn mặc định của DISCO (đỉnh thật theo pixel nằm ngoài vùng nhìn).
 *
 * @param path       Đường dẫn (vd: data/output/bsplinecurve.dat).
 * @param c          Đường cong LST (Unum, Udegree, Uknot, P4).
 * @param targetSpan Khẩu độ chuẩn hoá (vd 60). <=0 để giữ nguyên toạ độ.
 * @return 0 nếu thành công; khác 0 nếu lỗi.
 */
int writeDiscoCurve(const char *path, const BSplineCurveLST *c,
                    double targetSpan);

/**
 * @brief Ghi nhiều đường cong (mạng lưới) ra một file DUTMod/DISCO [BSPLINECURVE].
 *
 * Mỗi đường là một khối [BSPLINECURVE] riêng. Toàn bộ dùng CHUNG một phép
 * chuẩn hoá (hộp bao chung) để các đoạn giữ đúng vị trí tương đối.
 *
 * @param path       Đường dẫn file.
 * @param curves     Mảng con trỏ đường cong (mỗi phần tử có thể NULL, bỏ qua).
 * @param n          Số đường cong.
 * @param targetSpan Khẩu độ chuẩn hoá chung (<=0 để giữ nguyên toạ độ).
 * @return 0 nếu thành công; khác 0 nếu lỗi.
 */
int writeDiscoCurves(const char *path, const BSplineCurveLST *const *curves,
                     int n, double targetSpan);

#endif /* DISCO_IO_H */
