# Report — Week 4 / Ex2

`student_id`: 2550517   Commit của PREDICTION.md: 1f8dc44

## 1. Mô tả lỗi non-FromISR đã sửa
Vị trí trong code, thông điệp/hành vi quan sát được trước khi sửa, và giải
thích chính xác vì sao đó là lỗi (tên macro assert nếu có, cơ chế kernel).
Em cố tình sử dụng `xQueueSend()` thay vì `xQueueSendFromISR()` trong `sampler_timer_callback()` để kiểm tra lỗi.
Kết quả GDB cho thấy chương trình dừng tại `dung_khi_assert()`, file `port.c`, dòng 439. Backtrace ghi nhận chuỗi gọi `TIM2_IRQHandler()` → `sampler_timer_callback()` → `xQueueGenericSend()` → `vPortEnterCritical()` → `configASSERT`.
Nguyên nhân là `xQueueSend()` sử dụng cơ chế critical section dành cho task, không phù hợp khi gọi trong ISR.
Sau đó, em sửa lại thành `xQueueSendFromISR()` và sử dụng `portYIELD_FROM_ISR()` để chuyển ngữ cảnh khi cần.

## 2. Kiến trúc hiện thực
So với design doc `week4/ex1/REPORT.md`: có điểm nào phải đổi so với thiết
kế ban đầu không? Vì sao?
Em giữ thiết kế 2 task: Processing Task priority 3 và UART Task priority 2. TIM2 tạo ngắt 400 Hz, gửi timestamp vào sample_queue. Processing Task nhận mẫu, đọc MPU6050 qua I2C 400 kHz và gửi sang processed_queue. UART Task gom 16 mẫu rồi truyền về máy tính.
Em chuyển việc đọc I2C từ ISR sang Processing Task để tránh blocking trong ngắt.

## 3. Thông lượng UART
| Đại lượng | Dự đoán | Đo được |
|---|---|---|
| Khối/giây |25 |25 |
| Thời gian truyền 1 khối (us) |11.111 us |13.183 us |

## 4. Lệch so với dự đoán
Mỗi mục lệch + nguyên nhân.
Số khối UART đo được là 25 khối/giây, đúng với dự đoán nên không có sai lệch.
Thời gian truyền một khối dự đoán là 11111 µs, nhưng đo thực tế là 13183 µs, chênh lệch 2072 µs. Nguyên nhân có thể do thời gian xử lý của thư viện HAL và các ngắt xảy ra trong lúc truyền UART.

## 5. AI_LOG.md
Xác nhận file tồn tại và đầy đủ: ______
