# IMPLEMENTPLAN — Tái tạo đường cong B-Spline từ ảnh đường giao thông

Tài liệu kế hoạch gốc do giảng viên cung cấp. Hệ thống được xây dựng
theo phương pháp chia nhỏ module: mỗi module có header (API) riêng,
file cài đặt `.c`, và unit test độc lập trong `test/`.

## Cấu trúc

```
include/   — API (.h) từng module
src/       — cài đặt (.c) + main.c
test/      — unit test từng module (test_util.h là khung kiểm thử)
data/input — ảnh đầu vào
data/output— kết quả sinh ra
docs/      — tài liệu
```

## Các giai đoạn (đã hoàn thành)

| GĐ | Module              | Hàm chính                                             |
|----|---------------------|-------------------------------------------------------|
| 1  | geometry            | Point2D/Point4D/PixelPoint/BSplineCurve + cấp phát    |
| 2  | image_processing    | loadImage, rgbToGray, thresholdImage, gaussianBlur5x5 |
| 3  | pixel_extractor     | extractRoadPixels, savePixelData                      |
| 4  | parameterization    | computeChordParameters                                |
| 5  | knot_vector         | generateClampedKnotVector (averaging)                 |
| 6  | basis_function      | basisFunction (Cox-de Boor), buildBasisMatrix         |
| 7  | least_square        | buildNormalEquation, gaussianElimination, computeControlPoints |
| 8  | bspline             | curvePoint, generateCurve (1000 mẫu)                  |
| 9  | visualization       | drawPixels, drawControlPolygon, drawBSplineCurve (OpenGL) |
| 10 | evaluation          | computeRMSError                                       |

## Cách build & chạy

```
make          # biên dịch -> bin/bspline_road
make test     # chạy toàn bộ unit test
make run      # pipeline trên data/input/test1.png (không OpenGL)
make gl       # pipeline kèm hiển thị OpenGL
```

## Ghi chú quan trọng về dữ liệu

Pipeline theo kế hoạch giả định `diempixel.dat` là tập điểm **đã được
sắp thứ tự dọc theo MỘT đường cong duy nhất**. Ảnh `test1.png` là một
*mạng lưới đường* (nhiều tuyến), nên điểm trích ra là đám điểm 2D rời rạc
chưa sắp thứ tự — fit một đường cong duy nhất sẽ cho RMS lớn. Đây là giới
hạn của đề bài, không phải lỗi cài đặt. Để có kết quả đẹp, dùng ảnh chứa
một tuyến đường đơn, hoặc bổ sung bước sắp thứ tự điểm (skeleton + longest
path) trước khi fit.
