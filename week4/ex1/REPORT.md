# Report — Week 4 / Ex1 (Design doc)

`student_id`: 2550517    Commit của PREDICTION.md: be76902
> File này ĐÓNG VAI TRÒ design doc 2–3 trang nộp cho mentor duyệt trước khi
> viết code. Điền đủ số liệu — không mô tả chung chung.

## 1. Task diagram
Mô tả (sơ đồ ASCII hoặc ảnh chèn vào) luồng: ISR lấy mẫu MPU6050 → hàng đợi
→ task xử lý → task ghi UART. Ghi rõ priority từng task.

## 2. Timing budget
| Đại lượng | Công thức / nguồn số liệu | Giá trị |
|---|---|---|
| Chu kỳ lấy mẫu | 1 / `SAMPLE_RATE_HZ` | 2500 us|
| Latency ISR→task (đo thật, week3/ex1) |Week3 / ex1 |15.393 us |
| Thời gian xử lý 1 mẫu (ước lượng) |Ngân sách thiết kế| 600 us|
| Tổng so với `ISR_TO_PROC_DEADLINE_US` |15.393 + 600 = 615.393 us | Đạt  |

## 3. RAM budget
| Thành phần | Kích thước | Ghi chú |
|---|---|---|
| Queue (độ dài × cỡ phần tử) |512 bytes | 32 * 16 = 512 bytes|
| Stack task lấy mẫu |0 bytes |Lấy mẫu bằng ISR/DMA,  tránh thêm task riêng |
| Stack task xử lý |2048 bytes|Ước lượng |
| Stack task ghi UART |2048 bytes |Ước lượng
| UART buffer |256 bytes |16 mẫu × 16 bytes
| Overhead|512  bytes |Dự phòng TCB, Queue và cấp phát |
| **Tổng** |5376 bytes | Còn dư 5888 bytes so với `MAX_HEAP_BYTES` |

Dựa trên Week 1/Ex4, em đã đo Stack High Water Mark của dyn_task là 540 bytes, stat_task là 544 bytes và ram_report_task là 1456 bytes còn trống. Vì các task ở Week 4 có chức năng khác nhau, em dự kiến cấp 2048 bytes stack cho mỗi task để có dư địa an toàn. Tổng bộ nhớ dự trù cho thiết kế là 5376 bytes, thấp hơn giới hạn 11264 bytes. Em sẽ đo lại HWM và heap thực tế khi triển khai để xác nhận.
## 4. Lựa chọn API đồng bộ
Queue / event group / stream buffer — vì sao chọn cái này cho pipeline này.
Em chọn Queue để truyền dữ liệu từ ISR sang task xử lý vì Queue có thể lưu nhiều mẫu và giữ đúng thứ tự. Event Group chỉ dùng để báo sự kiện, không phù hợp để lưu từng mẫu. Stream Buffer phù hợp truyền luồng byte hơn là các mẫu dữ liệu có cấu trúc.
## 5. Xử lý khi hàng đợi đầy
Drop mẫu mới hay mẫu cũ? Có đếm số mẫu bị rớt để báo cáo ở ex3 không?
Em chọn bỏ mẫu mới khi queue đầy để giữ nguyên các mẫu đang chờ xử lý. ISR kiểm tra kết quả xQueueSendFromISR(), nếu gửi thất bại thì tăng biến so_mau_bi_mat để thống kê và báo cáo ở Ex3. ISR không được chờ queue có chỗ trống.
## 6. Mentor duyệt
Chữ ký / ghi chú của mentor sau buổi duyệt thiết kế: ______
