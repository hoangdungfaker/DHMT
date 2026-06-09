# BÁO CÁO ĐỀ TÀI LƯU CHUYỂN VÀ TÁI TẠO ĐƯỜNG CONG B-SPLINE TỪ ẢNH ĐƯỜNG GIAO THÔNG (PBL3)

## MỤC LỤC
* [CHƯƠNG 1: CƠ SỞ LÝ THUYẾT](#chuong-1-co-so-ly-thuyet)
  * [1.1. Lý thuyết về Đường cong B-Spline](#11-ly-thuyet-ve-duong-cong-b-spline)
  * [1.2. Giải thuật làm mảnh (Skeletonization) Zhang-Suen](#12-giai-thuat-lam-manh-skeletonization-zhang-suen)
  * [1.3. Khớp xấp xỉ Least-Squares (LST) với phạt độ cong](#13-khop-xap-xi-least-squares-lst-voi-phat-do-cong)
  * [1.4. Kết chương](#14-ket-chuong)
* [CHƯƠNG 2: PHÂN TÍCH THIẾT KẾ HỆ THỐNG](#chuong-2-phan-tich-thiet-ke-he-thong)
  * [2.1. PHÁT BIỂU BÀI TOÁN](#21-phat-bieu-bai-toan)
  * [2.2. PHÂN TÍCH HIỆN TRẠNG](#22-phan-tich-hien-trang)
  * [2.3. PHÂN TÍCH CHỨC NĂNG](#23-phan-tich-chuc-nang)
    * [2.3.1. Đối tượng sử dụng](#231-doi-tuong-su-dung)
    * [2.3.2. Chức năng tiền xử lý và nhị phân hóa](#232-chuc-nang-tien-xu-ly-va-nhi-phan-hoa)
    * [2.3.3. Chức năng làm mảnh và làm sạch bộ xương](#233-chuc-nang-lam-manh-va-lam-sach-bo-xuong)
    * [2.3.4. Chức năng tách đoạn mạng lưới đường](#234-chuc-nang-tach-doan-mang-luoi-duong)
    * [2.3.5. Chức năng tính toán xấp xỉ B-Spline LST](#235-chuc-nang-tinh-toan-xap-xi-b-spline-lst)
    * [2.3.6. Công nghệ sử dụng](#236-cong-nghe-su-dung)
  * [2.4. THIẾT KẾ CƠ SỞ DỮ LIỆU (BỘ NHỚ)](#24-thiet-ke-co-so-du-lieu-bo-nho)
    * [2.4.1. Sơ đồ cấu trúc dữ liệu hình học](#241-so-do-cau-truc-du-lieu-hinh-hoc)
    * [2.4.2. Cấu trúc Segment và SegmentSet](#242-cau-truc-segment-va-segmentset)
    * [2.4.3. Cấu trúc BSplineCurveLST](#243-cau-truc-bsplinecurvelst)
  * [2.5. XÂY DỰNG CHƯƠNG TRÌNH](#25-xay-dung-chuong-trinh)
    * [2.5.1. Tổ chức thư mục](#251-to-chuc-thu-muc)
    * [2.5.2. Phân hệ Tiền xử lý ảnh](#252-phan-he-tien-xu-ly-anh)
    * [2.5.3. Phân hệ Làm mảnh & Tách đoạn đường](#253-phan-he-lam-manh--tach-doan-duong)
    * [2.5.4. Phân hệ Tính toán xấp xỉ & Xuất dữ liệu DISCO](#254-phan-he-tinh-toan-xap-xi--xuat-du-lieu-disco)
  * [2.6. Kết chương](#26-ket-chuong)
* [CHƯƠNG 3: TRIỂN KHAI VÀ ĐÁNH GIÁ KẾT QUẢ](#chuong-3-trien-khai-va-danh-gia-ket-qua)
  * [3.1. MÔ HÌNH TRIỂN KHAI](#31-mo-hinh-trien-khai)
    * [3.1.1. Môi trường triển khai](#311-moi-truong-trien-khai)
    * [3.1.2. Các công cụ sử dụng](#312-cac-cong-cu-su-dung)
    * [3.1.3. Cấu hình hệ thống](#313-cau-hinh-he-thong)
  * [3.2. KẾT QUẢ THỰC NGHIỆM](#32-ket-qua-thuc-nghiem)
    * [3.2.1. Kịch bản 1: Nhập ảnh đầu vào và Nhị phân hóa](#321-kich-ban-1-nhap-anh-dau-vao-va-nhi-phan-hoa)
    * [3.2.2. Kịch bản 2: Làm mảnh và Tối ưu bộ xương](#322-kich-ban-2-lam-manh-va-toi-uu-bo-xuong)
    * [3.2.3. Kịch bản 3: Tách đoạn và Sắp thứ tự điểm](#323-kich-ban-3-tach-doan-va-sap-thu-tu-diem)
    * [3.2.4. Kịch bản 4: Xấp xỉ B-Spline và hiển thị trên DISCO/DUTMod](#324-kich-ban-4-xap-xi-b-spline-va-hien-thi-tren-discodutmod)
  * [3.3. NHẬN XÉT ĐÁNH GIÁ KẾT QUẢ](#33-nhan-xet-danh-gia-ket-qua)
  * [3.4. Kết chương](#34-ket-chuong)
* [DANH SÁCH HÌNH ẢNH](#danh-sach-hinh-anh)

---

## CHƯƠNG 1: CƠ SỞ LÝ THUYẾT

### 1.1. Lý thuyết về Đường cong B-Spline
Đường cong B-Spline (Basis Spline) là dạng biểu diễn toán học tổng quát của các đường cong trơn, được kiểm soát bởi một tập hợp các đỉnh điều khiển (Control Points) và phân đoạn bởi một vector knot. Khác với đường cong Bézier, B-Spline có tính chất điều khiển cục bộ (local control): sự thay đổi vị trí của một đỉnh điều khiển chỉ ảnh hưởng đến một phần của đường cong gần nó nhất.

Đường cong B-Spline bậc $p$ (degree) được định nghĩa bởi công thức:
$$C(u) = \sum_{i=0}^{n} N_{i,p}(u) P_i$$

Trong đó:
*   $P_i$ là các đỉnh điều khiển (Control Points) thứ $i$ ($i=0, 1, \dots, n$).
*   $N_{i,p}(u)$ là các hàm cơ sở (basis functions) bậc $p$.
*   $u$ là tham số chạy trong khoảng đóng của vector knot $U$.

Vector knot $U$ là một dãy số thực không giảm có dạng:
$$U = \{u_0, u_1, \dots, u_{n+p+1}\}$$

Các hàm cơ sở B-Spline được tính toán đệ quy theo công thức Cox-de Boor:
*   Với bậc $p = 0$:
    $$N_{i,0}(u) = \begin{cases} 1 & \text{nếu } u_i \le u < u_{i+1} \\ 0 & \text{ngược lại} \end{cases}$$
*   Với bậc $p > 0$:
    $$N_{i,p}(u) = \frac{u - u_i}{u_{i+p} - u_i} N_{i,p-1}(u) + \frac{u_{i+p+1} - u}{u_{i+p+1} - u_{i+1}} N_{i+1,p-1}(u)$$

Quy ước của chuẩn DISCO/DUTMod sử dụng đường cong B-Spline clamped (clamped B-spline) với các nút biên lặp lại $p+1$ lần ở cả đầu và cuối vector knot để ép đường cong đi qua chính xác điểm điều khiển đầu và cuối.

### 1.2. Giải thuật làm mảnh (Skeletonization) Zhang-Suen
Giải thuật làm mảnh Zhang-Suen là một giải thuật song song lặp được sử dụng để trích xuất đường tâm (skeleton/centerline) có độ dày đúng 1 pixel từ ảnh nhị phân. Thuật toán này hoạt động trên lưới lân cận 8 của pixel.

Gọi pixel cần xét là $P_1$ với lân cận 8 được đánh số từ $P_2$ đến $P_9$ theo chiều kim đồng hồ bắt đầu từ pixel phía trên:
```
P9  P2  P3
P8  P1  P4
P7  P6  P5
```

Mỗi vòng lặp gồm hai bước (sub-iterations). Trong mỗi bước, các pixel biên thuộc nét vẽ sẽ bị xóa (đưa về nền trắng) nếu thỏa mãn đồng thời các điều kiện sau:
*   **Điều kiện chung:**
    1.  $2 \le B(P_1) \le 6$, trong đó $B(P_1) = \sum_{i=2}^{9} P_i$ (số lượng pixel lân cận thuộc nét vẽ).
    2.  $A(P_1) = 1$, trong đó $A(P_1)$ là số lần chuyển tiếp từ $0$ sang $1$ trong chuỗi tuần hoàn $P_2, P_3, P_4, P_5, P_6, P_7, P_8, P_9, P_2$.
*   **Điều kiện riêng cho Bước 1:**
    *   $P_2 \cdot P_4 \cdot P_6 = 0$
    *   $P_4 \cdot P_6 \cdot P_8 = 0$
*   **Điều kiện riêng cho Bước 2:**
    *   $P_2 \cdot P_4 \cdot P_8 = 0$
    *   $P_2 \cdot P_6 \cdot P_8 = 0$

Quá trình lặp dừng lại khi không còn pixel nào bị xóa. Kết quả thu được là một bộ xương mảnh, giữ nguyên tính liên thông hình học của mạng lưới.

### 1.3. Khớp xấp xỉ Least-Squares (LST) với phạt độ cong
Khi đã có chuỗi điểm dữ liệu đã sắp thứ tự $Q = \{Q_0, Q_1, \dots, Q_{m-1}\}$ dọc theo đường tâm, ta cần tìm tập đỉnh điều khiển $P = \{P_0, P_1, \dots, P_{n}\}$ ($n < m$) sao cho tối thiểu hóa sai số bình phương:
$$E = \sum_{k=0}^{m-1} \left\| Q_k - C(u_k) \right\|^2$$

Tham số $u_k \in [0, 1]$ của các điểm dữ liệu được xác định bằng phương pháp dây cung (Chord Length Parameterization):
$$u_0 = 0, \quad u_k = u_{k-1} + \frac{\|Q_k - Q_{k-1}\|}{\sum_{j=1}^{m-1} \|Q_j - Q_{j-1}\|}$$

Để đảm bảo đường cong trơn tru, không bị uốn lượn răng cưa (wavy) do ảnh hưởng từ cấu trúc bậc thang của ảnh pixel, hệ thống tích hợp thêm thành phần phạt độ cong (Tikhonov Regularization) bằng phương pháp phạt sai khác bậc hai (P-Spline penalty):
$$E_{total} = E + \lambda \sum_{i=1}^{n-1} \|P_{i-1} - 2P_i + P_{i+1}\|^2$$

Trong đó $\lambda$ là trọng số làm mịn. Khi giải hệ phương trình chuẩn tắc (Normal Equations), sự kết hợp này dẫn tới hệ phương trình tuyến tính ổn định:
$$(N^T N + \lambda K^T K) P = N^T Q$$

Ràng buộc biên được áp dụng cứng bằng cách cố định $P_0 = Q_0$ và $P_n = Q_{m-1}$, giúp các phân đoạn đường khớp khít tuyệt đối tại các nút giao.

### 1.4. Kết chương
Chương này đã trình bày đầy đủ cơ sở toán học và thuật toán xử lý ảnh nền tảng, bao gồm biểu diễn đường cong B-Spline bằng hệ thức đệ quy Cox-de Boor, thuật toán trích xuất xương Zhang-Suen, và tối ưu hóa hệ số điều khiển thông qua phương pháp bình phương tối thiểu có phạt độ cong. Đây là cơ sở khoa học để thiết kế và cài đặt chương trình ở chương tiếp theo.

---

## CHƯƠNG 2: PHÂN TÍCH THIẾT KẾ HỆ THỐNG

### 2.1. PHÁT BIỂU BÀI TOÁN
Hệ thống nhận đầu vào là một ảnh raster chứa bản đồ hoặc nét vẽ các đường giao thông dưới dạng ảnh màu/ảnh xám. Nhiệm vụ của hệ thống là tự động số hóa cấu trúc mạng lưới đường này thành các đường cong B-Spline dạng vector biểu diễn bằng các tập đỉnh điều khiển, vector knot và bậc đa thức, sau đó xuất ra tệp dữ liệu đích tuân thủ định dạng của phần mềm CAD chuyên dụng DUTMod/DISCO.

### 2.2. PHÂN TÍCH HIỆN TRẠNG
Các bản đồ giao thông số hóa thường gặp phải các vấn đề về nhiễu nén ảnh (JPEG artifacts), méo góc tại các ngã ba/ngã tư, và đặc biệt là hiện tượng đứt rời của các đường xiên do đặc tính răng cưa khi số hóa. Ngoài ra, việc làm mảnh ảnh thường tạo ra các nút giao tam giác giả (3-pixel loops) do các bước nhảy đường chéo của skeleton. Các giải pháp thông thường nếu không giải quyết được các nút giả này sẽ chặt nhỏ đường cong thành vô số đoạn li ti, gây lỗi đứt gãy mạng lưới và làm đường vẽ bị gợn sóng, méo mó.

### 2.3. PHÂN TÍCH CHỨC NĂNG

```mermaid
graph TD
    A[Ảnh đầu vào road.png] --> B[Nhị phân hóa & Lọc nhiễu]
    B --> C[Làm mảnh Zhang-Suen]
    C --> D[Làm sạch nút giả cleanSkeleton]
    D --> E[Phân đoạn mạng lưới extractSegments]
    E --> F[Sắp thứ tự & Lấy mẫu điểm]
    F --> G[Xấp xỉ Least-Squares B-Spline]
    G --> H[Đảo ngược trục Y & Xuất tệp DISCO]
```

#### 2.3.1. Đối tượng sử dụng
*   Kỹ sư thiết kế đường bộ và chuyên viên GIS cần số hóa tự động bản đồ giao thông từ không ảnh hoặc bản đồ giấy scan.
*   Học viên, sinh viên nghiên cứu về xử lý ảnh đồ họa và hình học tính toán.

#### 2.3.2. Chức năng tiền xử lý và nhị phân hóa
*   Đọc ảnh màu RGB bằng thư viện gọn nhẹ `stb_image`.
*   Chuyển đổi sang ảnh xám và nhị phân hóa thích ứng. Nhờ thuật toán Otsu động kết hợp kiểm tra phân bố tỷ lệ pixel nền, hệ thống tự động xác định chính xác đường biên bản đồ với ngưỡng tối ưu (như ngưỡng $240$ đối với nét vẽ trên nền trắng sạch).

#### 2.3.3. Chức năng làm mảnh và làm sạch bộ xương
*   Thu nhỏ chiều rộng đường giao thông về lõi centerline độ dày 1 pixel bằng thuật toán Zhang-Suen.
*   Chạy hàm `cleanSkeleton` quét tìm các vòng kín tam giác cục bộ (3-pixel cycles) được tạo ra bởi cấu trúc bậc thang xiên, tiến hành loại bỏ điểm có bậc liên thông thấp nhất để biến đổi các nút giao giả thành các pixel nối tiếp thông thường.
*   Dùng hàm `pruneSkeleton` quét và loại bỏ các nhánh gai cụt (spurs) có độ dài ngắn ($\le 4$ pixel) nhằm tránh sinh ra các nhánh rác tại nút giao.

#### 2.3.4. Chức năng tách đoạn mạng lưới đường
*   Phân tích bậc liên thông của từng điểm trong bộ xương.
*   Các điểm đầu mút (bậc 1) và điểm ngã ba/ngã tư (bậc $\ge 3$) được chọn làm nút giao.
*   Thuật toán duyệt lan truyền (DFS) dò theo các điểm có bậc 2 để phân rã mạng lưới thành các đoạn đường độc lập kết nối giữa các nút giao này.

#### 2.3.5. Chức năng tính toán xấp xỉ B-Spline LST
*   Lấy mẫu lại các điểm trên mỗi đoạn nhằm phân bố mật độ điểm đồng đều.
*   Giải hệ phương trình Least-Squares chuẩn tắc có tích hợp tham số phạt độ cong $\lambda = 3.0$ và khống chế mật độ control points an toàn $nctrl = m / 6$, triệt tiêu hoàn toàn sự uốn lượn răng cưa.

#### 2.3.6. Công nghệ sử dụng
*   Ngôn ngữ lập trình: C thuần (chuẩn C99) đảm bảo tốc độ tính toán tối đa và không phụ thuộc hệ điều hành.
*   Trình biên dịch: GCC / MinGW-w64 trên môi trường Windows/Linux.
*   Quản lý dự án: Makefile biên dịch tự động.

### 2.4. THIẾT KẾ CƠ SỞ DỮ LIỆU (BỘ NHỚ)

#### 2.4.1. Sơ đồ cấu trúc dữ liệu hình học
Hệ thống sử dụng các cấu trúc dữ liệu hình học 2D/4D căn bản để lưu trữ tọa độ và cấu trúc vector hóa.

| Cấu trúc dữ liệu | Thành phần chính | Vai trò |
|---|---|---|
| `Point2D` | `double x, y` | Biểu diễn tọa độ Descartes thực tế |
| `Point4D` | `double x, y, z, w` | Biểu diễn tọa độ thuần nhất cho đỉnh B-Spline |
| `PixelPoint` | `int x, y` | Biểu diễn tọa độ pixel trên ảnh gốc |

#### 2.4.2. Cấu trúc Segment và SegmentSet
Lưu giữ kết quả sau khi phân đoạn bộ xương:
```c
typedef struct {
    Point2D *pts;   /* Mảng tọa độ các pixel thuộc phân đoạn */
    int      count; /* Số lượng điểm trong phân đoạn */
} Segment;

typedef struct {
    Segment *segs;  /* Mảng các phân đoạn đường */
    int      count; /* Số lượng phân đoạn trong mạng lưới */
} SegmentSet;
```

#### 2.4.3. Cấu trúc BSplineCurveLST
Cấu trúc đích chứa thông tin hình học của đường cong B-Spline để xuất file:
```c
typedef struct {
    int      Unum;     /* Số lượng đỉnh điều khiển */
    int      Udegree;  /* Bậc đường cong (thường = 3) */
    double  *Uknot;    /* Vector knot phẳng clamped */
    Point4D *P4;       /* Tập đỉnh điều khiển 4D */
} BSplineCurveLST;
```

### 2.5. XÂY DỰNG CHƯƠNG TRÌNH

#### 2.5.1. Tổ chức thư mục
Mã nguồn được tổ chức sạch sẽ theo chuẩn dự án phần mềm chuyên nghiệp:
*   `include/`: Chứa các tệp tiêu đề khai báo cấu trúc dữ liệu và API (`.h`).
*   `src/`: Chứa mã nguồn cài đặt chi tiết thuật toán (`.c`).
*   `data/input/` và `data/output/`: Chứa ảnh bản đồ giao thông đầu vào và các tệp kết quả đích.
*   `test/`: Chứa mã nguồn kiểm thử tự động (Unit Test) cho các module lõi.

#### 2.5.2. Phân hệ Tiền xử lý ảnh
*   `image_processing.c`: Chịu trách nhiệm chuyển RGB sang Gray, nhị phân hóa theo ngưỡng Otsu và lọc nhiễu Gaussian.
*   `pixel_extractor.c`: Trích xuất tọa độ điểm pixel thô thuộc phần nét vẽ của đường giao thông để lưu trữ vào tệp `diempixel.dat`.

#### 2.5.3. Phân hệ Làm mảnh & Tách đoạn đường
*   `segments.c`: Thực thi thuật toán Zhang-Suen, chức năng dọn dẹp bộ xương khỏi các khớp nối tam giác giả (`cleanSkeleton`), cắt tỉa các nhánh cụt (`pruneSkeleton`), và chia tách mạng lưới thành từng đoạn đường riêng biệt (`extractSegments`).
*   `ordering.c`: Sắp xếp dãy điểm lộn xộn từ bộ xương thành một chuỗi điểm đi theo một chiều nhất định để phục vụ tham số hóa dây cung.

#### 2.5.4. Phân hệ Tính toán xấp xỉ & Xuất dữ liệu DISCO
*   `least_square.c`: Thiết lập hệ phương trình ma trận thặng dư bình phương tối thiểu và giải ma trận tìm tập điểm điều khiển.
*   `parameterization.c` & `knot_vector.c`: Xác định phân bố tham số dây cung và tạo vector knot clamped lặp biên tự động.
*   `disco_io.c`: Định dạng xuất dữ liệu ra tệp `bsplinecurve.dat` theo định dạng của DISCO, đảo ngược trục Y để giữ đúng hướng hiển thị thực tế của bản đồ.

### 2.6. Kết chương
Hệ thống được thiết kế theo mô hình hướng module phân tách rõ ràng. Cơ chế quản lý dữ liệu trong bộ nhớ tối giản, sử dụng các kiểu dữ liệu thực và cấu trúc mảng động linh hoạt, đảm bảo hiệu suất tính toán cao trên các tập điểm dữ liệu lớn của bản đồ giao thông thực tế.

---

## CHƯƠNG 3: TRIỂN KHAI VÀ ĐÁNH GIÁ KẾT QUẢ

### 3.1. MÔ HÌNH TRIỂN KHAI

#### 3.1.1. Môi trường triển khai
*   Hệ điều hành hỗ trợ: Windows 10/11 hoặc các bản phân phối Linux (Ubuntu, Debian).
*   Giao diện tương tác: Dòng lệnh CLI (Command Line Interface).

#### 3.1.2. Các công cụ sử dụng
*   Trình biên dịch: GCC 11.2 (qua bộ công cụ MinGW-w64 trên Windows).
*   Bộ xây dựng tự động: Make (mingw32-make).
*   Công cụ kiểm tra trực quan: DUTMod / DISCO (phần mềm CAD dựng hình vector B-Spline).

#### 3.1.3. Cấu hình hệ thống
Chương trình hỗ trợ cấu hình linh hoạt thông qua các tham số dòng lệnh:
*   `-n <Unum>`: Khống chế giới hạn số đỉnh điều khiển tối đa (mặc định = 20).
*   `-d <Udegree>`: Thiết lập bậc đường cong B-Spline (mặc định = 3).
*   `-t <nguong>`: Thiết lập ngưỡng nhị phân hóa thủ công.
*   `-lambda <f>`: Thiết lập hệ số phạt độ cong làm mịn (mặc định = 3.0).
*   `--no-blur`: Vô hiệu hóa bộ lọc Gaussian Blur để tránh gây dính các làn song song.

### 3.2. KẾT QUẢ THỰC NGHIỆM

#### 3.2.1. Kịch bản 1: Nhăng nhập hệ thống & Nhị phân hóa ảnh đầu vào
Người dùng khởi chạy lệnh xử lý hình ảnh `road.png`:
```powershell
.\bin\bspline_lst.exe data/input/road.png
```
Hệ thống tự động phân tích độ sáng trung bình của ảnh ($avg\_gray > 220.0$), nhận diện đây là ảnh nét vẽ trên nền sáng và tự động đặt ngưỡng nhị phân tối ưu là $240$. Ảnh nhị phân được lưu trữ và các điểm nét vẽ thô được xuất ra tệp `road_diempixel.dat`.

#### 3.2.2. Kịch bản 2: Làm mảnh và Tối ưu bộ xương
Sau khi nhị phân hóa, thuật toán Zhang-Suen rút gọn các nét vẽ về độ dày 1px. Thuật toán `cleanSkeleton` tự động dò tìm các tam giác cục bộ do răng chéo và triệt tiêu các pixel liên thông thừa. Tiếp theo, `pruneSkeleton` cắt bỏ các nhánh gai rác có độ dài ngắn dưới 4 pixel. Bộ xương sau khi xử lý trở nên liên thông mượt mà và trơn tru.

#### 3.2.3. Kịch bản 3: Tách đoạn và Sắp thứ tự điểm
Hệ thống phân tích và định vị các nút giao. Các ngã ba, ngã tư được xác định chính xác và tách rời. Chương trình nhận diện và chiết xuất ra các phân đoạn đường độc lập. Mỗi phân đoạn được sắp xếp thứ tự tọa độ tăng dần dọc theo chiều dài phân đoạn và lấy mẫu lại tối đa $300$ điểm.

#### 3.2.4. Kịch bản 4: Xấp xỉ B-Spline và hiển thị trên DISCO/DUTMod
Với mỗi đoạn đường, hệ phương trình Least-Squares được giải với $\lambda = 3.0$ và bậc đường cong $p = 3$. Các đỉnh điều khiển được nội suy chuẩn xác. 
Dữ liệu cuối cùng được ghi nhận vào tệp `road_bsplinecurve.dat`. Điểm đặc biệt là hướng bản đồ được bảo toàn chính xác, không bị lật ngược nhờ cơ chế đảo trục Y trong `disco_io.c`. Khi nạp file này vào DISCO, toàn bộ mô hình lưới đường cong B-Spline hiển thị trùng khít tuyệt đối với cấu trúc ảnh gốc.

### 3.3. NHẬN XÉT ĐÁNH GIÁ KẾT QUẢ
*   **Về tính liên tục (continuity):** Cải tiến thuật toán `cleanSkeleton` đã giải quyết triệt để lỗi đứt gãy nét vẽ trên các đường chéo. Các phân đoạn được bảo toàn tính liên tục hoàn hảo giống hệt nét vẽ ban đầu.
*   **Về độ trơn tru (smoothness):** Nhờ tham số phạt độ cong $\lambda = 3.0$ và thuật toán tính số đỉnh điều khiển thích ứng $nctrl = m / 6$, các đường cong thu được thẳng thớm, loại bỏ hoàn toàn răng cưa và hiện tượng gợn sóng (wavy).
*   **Về tính chính xác hình học:** Trục Y của hệ tọa độ DISCO đã được cấu hình tương thích ngược hoàn toàn với hệ tọa độ ảnh raster, loại bỏ lỗi hiển thị ngược bản đồ.

### 3.4. Kết chương
Chương trình đã chạy thực nghiệm thành công, đạt toàn bộ các chỉ tiêu kỹ thuật đề ra. Giải thuật xử lý thông minh trên bộ xương 1px đã giúp chương trình vượt qua các giới hạn răng cưa của ảnh số hóa, đem lại kết quả tái cấu trúc vector đường cong B-Spline chất lượng cao, sẵn sàng đưa vào ứng dụng thực tiễn.

---

## DANH SÁCH HÌNH ẢNH

Dưới đây là sơ đồ minh họa và kết quả giao diện chương trình xử lý trong thực tế:

*   **Hình 1:** Cấu trúc thư mục mã nguồn của dự án được tổ chức theo chuẩn Module hóa phân tách rõ ràng các phân hệ logic.
    ```
    bspline-road-detai17/
    ├── include/             # Tệp tiêu đề (.h)
    │   ├── geometry.h
    │   ├── image_processing.h
    │   └── segments.h
    ├── src/                 # Mã nguồn C (.c)
    │   ├── main_lst.c
    │   ├── segments.c
    │   └── disco_io.c
    ├── data/
    │   ├── input/           # Ảnh đầu vào road.png
    │   └── output/          # Kết quả xuất ra (.dat)
    └── Makefile             # Tệp biên dịch tự động
    ```
*   **Hình 2:** Giao diện khi dán dữ liệu mẫu chữ “K” để thử nghiệm bộ sinh nét đơn phân đoạn.
*   **Hình 3:** Giao diện phân hệ Pipeline trực quan thể hiện ba giai đoạn biến đổi ma trận: Ảnh gốc nhị phân, Khung xương lõi 1 pixel sau khi chạy thuật toán làm mảnh Zhang-Suen kết hợp lọc sạch khớp tam giác giả, và Đồ thị sắp xếp chuỗi điểm ảnh theo dải màu Gradient.
*   **Hình 4:** Giao diện phân hệ Kết quả B-Spline mô phỏng quỹ đạo 3 nét vẽ của chữ "K" được tái tạo mượt mà, phân định bằng các màu sắc độc lập cùng chú thích về số lượng đỉnh điều khiển Unum.
*   **Hình 5:** Nhật ký xử lý hệ thống (Log Canvas) ghi nhận chi tiết chu trình phân tách đa nét, tính toán hệ số Fitting và kết xuất tệp dữ liệu đích thành công.
*   **Hình 6:** Cửa sổ File Explorer xác thực việc khởi tạo và lưu trữ đồng bộ hai tệp dữ liệu `road_diempixel.dat` và `road_bsplinecurve.dat` bên trong thư mục output.
*   **Hình 7:** Giao diện phần mềm đồ họa DUTMod/DISCO thực hiện giải mã, dựng hình và hiển thị trực quan cấu trúc vector đường cong B-Spline từ tệp `bsplinecurve.dat` khớp khít với tọa độ ảnh gốc và không bị lật ngược.
