# Report — Week 4 / Ex1 (Design doc)

`student_id`: 2550517    Commit của PREDICTION.md: be76902
> File này ĐÓNG VAI TRÒ design doc 2–3 trang nộp cho mentor duyệt trước khi
> viết code. Điền đủ số liệu — không mô tả chung chung.

## 1. Task diagram
Mô tả (sơ đồ ASCII hoặc ảnh chèn vào) luồng: ISR lấy mẫu MPU6050 → hàng đợi
→ task xử lý → task ghi UART. Ghi rõ priority từng task.
![Task diagram](./Image/task_diagram.jpg)

Hệ thống sử dụng TIM2 ISR để tạo yêu cầu lấy mẫu định kỳ với tần số 400 Hz, tương ứng chu kỳ 2.5 ms. ISR chỉ ghi nhận timestamp và gửi mẫu chứa timestamp vào sample_queue bằng xQueueSendFromISR(), không thực hiện đọc I2C trực tiếp trong ISR.
Processing Task (priority 3) nhận dữ liệu từ sample_queue bằng xQueueReceive(), sau đó đọc 14 bytes dữ liệu từ MPU6050 qua I2C 400 kHz. Sau khi xử lý, mẫu hoàn chỉnh được gửi vào processed_queue bằng xQueueSend().
UART Task (priority 2) nhận dữ liệu từ processed_queue, gom 16 mẫu thành một block và truyền về PC qua UART với baud rate 230400.
Lý do lựa chọn priority:
Processing Task được đặt priority 3, cao hơn UART Task có priority 2, vì quá trình đọc và xử lý mẫu phải đáp ứng deadline 800 µs tính từ thời điểm ISR phát sinh. Do đó, Processing Task cần được ưu tiên CPU khi có mẫu mới.
UART Task chỉ thực hiện gom mẫu và truyền dữ liệu về PC, không có deadline chặt như Processing Task. Vì vậy, UART Task được đặt priority thấp hơn để tránh làm trì hoãn quá trình xử lý mẫu.
## 2. Timing budget
| Đại lượng | Công thức / nguồn số liệu | Giá trị |
|---|---|---|
| Chu kỳ lấy mẫu | 1 / `SAMPLE_RATE_HZ` | 2500 us|
| Latency ISR→task (đo thật, week3/ex1) |Week3 / ex1 |15.393 us |
| T_read                                      | 	Ghi đọc 14 bytes từ MPU6050 qua I2C 400 kHz           | 382.5 us         |
| Thời gian xử lý 1 mẫu (ước lượng) |Ngân sách thiết kế| 600 us|
| Tổng so với `ISR_TO_PROC_DEADLINE_US` |15.393 + 600 = 615.393 us | Dự kiến đạt  |

Thời gian đọc 14 bytes từ MPU6050 qua I2C 400 kHz được ước tính là 382.5 µs dựa trên 153 chu kỳ clock. Em lựa chọn ngân sách Processing Task là 600 µs, dành thêm 217.5 µs cho HAL overhead, thao tác xử lý dữ liệu và gửi mẫu vào Queue.  
Kết hợp với latency ISR → task 15.393 µs đã đo ở Week 3, tổng thời gian dự kiến là 615.393 µs, thấp hơn deadline 800 µs và còn dự phòng 184.607 µs.
## 3. RAM budget
| Thành phần | Kích thước | Ghi chú |
|---|---|---|
| sample_queue  (độ dài × cỡ phần tử) |512 bytes | 32 * 16 = 512 bytes|
| processed_queue                                    | 512 bytes         | 32 * 16 = 512 bytes                   |
| Stack của Idle task                                    | 512 bytes         | 128 * 4 = 512 bytes ( theo minimal stack size)                   |
| Timer Task stack                                    | 0         | Chỉ có khi bật software timer task                   |
| TCB của task xử lí, UART, Idle                                                    | 384 bytes                      | 128 * 3 = 384 bytes, ước lượng                                                     |
| Queue headers                                                    | 192 bytes                      | 96 bytes cho 1 queue, ước lượng                                                     |
| Stack task lấy mẫu |0 bytes |Lấy mẫu bằng ISR/DMA,  tránh thêm task riêng |
| Stack task xử lý |2048 bytes|Ước lượng |
| Stack task ghi UART |2048 bytes |Ước lượng
| UART block buffer (static) |256 bytes |16 mẫu × 16 bytes, RAM tĩnh, ngoài FreeRTOS heap
| Dự phòng overhead của heap allocator và các cấp phát phát sinh khác.|512  bytes |Dự phòng TCB, Queue và cấp phát |
| **Tổng** |6720 bytes | Còn dư 4544 bytes so với `MAX_HEAP_BYTES` |

Dựa trên Week 1/Ex4, em đã đo Stack High Water Mark của dyn_task là 540 bytes, stat_task là 544 bytes và ram_report_task là 1456 bytes còn trống. Vì các task của Week 4 có chức năng khác nhau, em dự trù 2048 bytes stack cho mỗi task ứng dụng.
Tổng FreeRTOS heap dự trù là 6720 bytes, thấp hơn giới hạn 11264 bytes, còn dự phòng 4544 bytes. UART block buffer sử dụng thêm 256 bytes RAM tĩnh, không thuộc FreeRTOS heap. Kích thước TCB và Queue headers hiện là số liệu ước lượng, cần được kiểm chứng khi đo heap thực tế.
## 4. Lựa chọn API đồng bộ
Queue / event group / stream buffer — vì sao chọn cái này cho pipeline này.
Em chọn Queue để truyền dữ liệu từ ISR sang task xử lý vì Queue có thể lưu nhiều mẫu và giữ đúng thứ tự. Event Group chỉ dùng để báo sự kiện, không phù hợp để lưu từng mẫu. Stream Buffer phù hợp truyền luồng byte hơn là các mẫu dữ liệu có cấu trúc.
## 5. Xử lý khi hàng đợi đầy
Drop mẫu mới hay mẫu cũ? Có đếm số mẫu bị rớt để báo cáo ở ex3 không?
Em chọn bỏ mẫu mới khi queue đầy để giữ nguyên các mẫu đang chờ xử lý. ISR kiểm tra kết quả xQueueSendFromISR(), nếu gửi thất bại thì tăng biến so_mau_bi_mat để thống kê và báo cáo ở Ex3. ISR không được chờ queue có chỗ trống.
## 6. Mentor duyệt
Chữ ký / ghi chú của mentor sau buổi duyệt thiết kế: ______
