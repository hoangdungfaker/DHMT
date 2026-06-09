/**
 * @file image_processing.h
 * @brief Module xử lý ảnh: đọc ảnh, chuyển xám, nhị phân hoá, khử nhiễu.
 *
 * Quy ước ảnh xám/nhị phân: mảng 1 kênh, kích thước width*height,
 * lưu theo hàng (row-major): pixel(x,y) = data[y*width + x].
 *
 * Quy ước nhị phân: 0 = đường giao thông, 255 = nền.
 *
 * Tuân thủ chuẩn C99.
 */
#ifndef IMAGE_PROCESSING_H
#define IMAGE_PROCESSING_H

/**
 * @brief Ảnh trong bộ nhớ (1 hoặc nhiều kênh).
 */
typedef struct {
    int            width;    /**< Chiều rộng (px). */
    int            height;   /**< Chiều cao (px). */
    int            channels; /**< Số kênh màu (1=gray, 3=RGB, 4=RGBA). */
    unsigned char *data;     /**< Dữ liệu pixel, kích thước width*height*channels. */
} Image;

/* --- Task 2.1: Đọc / giải phóng ảnh --------------------------------------- */

/**
 * @brief Đọc ảnh từ file (PNG/JPG/...) qua stb_image.
 * @param path           Đường dẫn file ảnh.
 * @param desired_channels Số kênh mong muốn (0=giữ nguyên, 1=gray, 3=RGB).
 * @return Con trỏ Image đã cấp phát (gọi freeImage để giải phóng),
 *         hoặc NULL nếu lỗi.
 */
Image *loadImage(const char *path, int desired_channels);

/**
 * @brief Giải phóng ảnh (kể cả con trỏ Image).
 * @param img Con trỏ (có thể NULL).
 */
void freeImage(Image *img);

/* --- Task 2.2: Chuyển ảnh xám --------------------------------------------- */

/**
 * @brief Chuyển ảnh RGB(A) sang ảnh xám 1 kênh.
 *
 * Công thức: Gray = 0.299R + 0.587G + 0.114B.
 * @param src Ảnh nguồn (channels >= 3).
 * @return Ảnh xám mới (1 kênh), hoặc NULL nếu lỗi.
 */
Image *rgbToGray(const Image *src);

/* --- Task 2.3: Nhị phân hoá ----------------------------------------------- */

/**
 * @brief Nhị phân hoá ảnh xám theo ngưỡng.
 *
 * Pixel < threshold  -> 0   (đường giao thông).
 * Pixel >= threshold -> 255 (nền).
 * @param gray      Ảnh xám 1 kênh.
 * @param threshold Ngưỡng [0..255].
 * @return Ảnh nhị phân mới (1 kênh), hoặc NULL nếu lỗi.
 */
Image *thresholdImage(const Image *gray, int threshold);

/* --- Task 2.4: Khử nhiễu (Gaussian Blur 5x5) ------------------------------ */

/**
 * @brief Làm mờ Gaussian với kernel 5x5 (tự cài đặt tích chập).
 *
 * Biên xử lý bằng clamp (lặp pixel mép). Áp dụng cho ảnh xám 1 kênh.
 * @param gray Ảnh xám 1 kênh.
 * @return Ảnh xám đã làm mờ (1 kênh), hoặc NULL nếu lỗi.
 */
Image *gaussianBlur5x5(const Image *gray);

#endif /* IMAGE_PROCESSING_H */
