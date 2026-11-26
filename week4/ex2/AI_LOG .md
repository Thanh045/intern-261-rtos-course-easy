# AI_LOG.md — Week 4 / Ex2

**student_id:** 2550517

| # | Prompt (tóm tắt) | AI dùng | Mình giữ lại gì / sửa gì |
|---|---|---|---|
| 1 | Vì sao không dùng `xQueueSend()` trong ISR mà phải dùng `xQueueSendFromISR()`? | ChatGPT | Hiểu sự khác nhau giữa API cho task và ISR; dùng API `FromISR` trong `sampler_timer_callback()`. |
| 2 | Hướng dẫn hoàn thiện các file `app_main.c`, `sampler_isr.c`, `mpu6050.c`, `logger_task.c` của Ex2. | ChatGPT | Tham khảo code, điều chỉnh theo cấu trúc project STM32 và kiểm tra bằng cách build, nạp thực tế. |
| 3 | Lỗi `processed_queue undeclared` là gì và khai báo `extern QueueHandle_t processed_queue` như thế nào? | ChatGPT | Bổ sung khai báo `extern` trong `logger_task.h`, giữ định nghĩa biến trong `logger_task.c`. |
| 4 | Hướng dẫn dùng GDB kiểm tra lỗi giao tiếp I2C với MPU6050. | ChatGPT | Kiểm tra `hi2c1.ErrorCode`, `cam_bien_san_sang` và thanh ghi I2C/GPIO để tìm nguyên nhân. |
| 5 | Vì sao đọc I2C blocking trong ISR có thể gây kẹt? Chuyển sang Processing Task thế nào? | ChatGPT | Sửa ISR chỉ ghi timestamp và gửi Queue; Processing Task đọc dữ liệu MPU6050. |
| 6 | Giải thích luồng hoạt động TIM2 ISR → `sample_queue` → Processing Task → `processed_queue` → UART Task. | ChatGPT | Hiểu chức năng từng task và hai Queue, giữ Processing Task priority 3 và UART Task priority 2. |
| 7 | Vì sao phải chia số chu kỳ DWT CYCCNT cho 72 và kiểm tra mốc 1000 ms? | ChatGPT | Hiểu cách đổi chu kỳ CPU 72 MHz sang µs và đếm số khối UART theo cửa sổ một giây. |
