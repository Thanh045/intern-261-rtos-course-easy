# Dự đoán — Week 4 / Ex3

> **Commit TRƯỚC khi đo tải cao nhất.**

`student_id`: 2550517

1. Dự đoán CPU% của `logger_task` khi hệ thống ở tải cao nhất — ước lượng
   dựa trên `SAMPLE_RATE_HZ` và thời gian xử lý 1 mẫu bạn đã ước lượng ở
   `week4/ex1`.
Với tần số 400 mẫu/giây và thời gian xử lý dự kiến 600 µs/mẫu, thời gian xử lý tương ứng 400 × 600 = 240000 µs/giây, tức khoảng 24% thời gian CPU nếu toàn bộ thời gian đó CPU thực sự chạy xử lý. Em dự đoán Logger Task có CPU% thấp hơn vì phần lớn thời gian chờ Queue hoặc UART.

2. Dự đoán stack HWM (bytes còn trống) của từng task — task nào bạn nghĩ
   sẽ có margin thấp nhất? Vì sao?
Em cấp 2048 bytes stack cho mỗi task. Dự đoán Stack HWM của Processing Task còn khoảng 1024 bytes và Logger Task còn khoảng 1024 bytes. Logger Task có thể có margin thấp hơn do gọi hàm truyền UART của HAL.

3. Dự đoán latency ISR→xử lý ở worst-case có còn nằm trong
   `ISR_TO_PROC_DEADLINE_US` không khi có task nhiễu priority cao hơn
   chạy cùng? Nếu không đạt, bạn dự đoán lệch bao nhiêu %?
Em dự đoán khi thêm task nhiễu priority 3, cùng mức với Processing Task và cao hơn Logger Task priority 2, latency có nguy cơ vượt deadline 800 µs. Nếu bị trì hoãn khoảng 1 ms, mức vượt deadline là (1000 − 800) / 800 × 100 = 25%.