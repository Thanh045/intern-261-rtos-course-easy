# Dự đoán — Week 4 / Ex2

> **Commit TRƯỚC khi nạp chương trình.**

`student_id`: 2550517

1. Lỗi gọi API queue không phải `FromISR` bên trong ISR sẽ gây ra hiện
   tượng gì khi chạy (configASSERT? treo? reset?). Giải thích bằng cơ chế
   (ngăn xếp ISR, gọi `vTaskSuspendAll`/scheduler từ ngữ cảnh ngắt), không
   chỉ "nó bị lỗi".
Nếu gọi xQueueSend() trong ISR thay vì xQueueSendFromISR(), chương trình có thể bị treo, kích hoạt configASSERT hoặc hoạt động sai. Nguyên nhân là xQueueSend() được thiết kế cho task, có thể thao tác với scheduler không đúng cách trong ngữ cảnh ngắt. Sử dụng cơ chế quản lý Task không phù hợp với ngữ cảnh ngắt. Ngay cả khi đặt thời gian chờ bằng 0, vẫn không được dùng API này trong ISR.

2. Sau khi sửa đúng API `FromISR`, dự đoán số mẫu ghi UART mỗi giây =
   `SAMPLE_RATE_HZ` / `LOG_BLOCK_SAMPLES` khối/giây. Tính ra con số.
Với SAMPLE_RATE_HZ = 400 Hz và LOG_BLOCK_SAMPLES = 16, số khối UART mỗi giây là:
400 / 16 = 25 khối/giây.
Như vậy cứ 40 ms sẽ có một khối 16 mẫu được tạo ra.

3. Với `UART_BAUD` của bạn, một khối `LOG_BLOCK_SAMPLES` mẫu mất bao lâu để
   truyền xong? Có nguy cơ UART chưa gửi xong khối cũ mà khối mới đã sẵn
   sàng không?
Mỗi mẫu chiếm 16 bytes, nên một khối gồm 16 mẫu có kích thước 256 bytes,UART 230400 baud, chế độ 8N1:
T = 256 × 10 / 230400 = 11,11 ms.
Thời gian truyền 11,11 ms nhỏ hơn thời gian tạo khối 40 ms nên về lý thuyết UART có đủ tốc độ để gửi dữ liệu, nếu không có độ trễ lớn khác.
