# Report — Week 4 / Ex3

`student_id`: 2550517   Commit của PREDICTION.md: 97acc56

## 1. CPU% / stack HWM từng task
| Task | CPU% | Stack HWM (bytes còn trống) |
|---|---|---|
| Processing task |18% | 1828 |
| logger_task | 1% | 1868 |
| measure_task |<1% | 1400 |
| Idle_task |79% | 436 |
|            |    |     |


Khi bật noise_task 

Task | CPU% | Stack HWM (bytes còn trống) |
|---|---|---|
| Processing task |18% | 1820 |
| logger_task | 1% | 1868 |
| measure_task |<1% | 1376 |
| Idle_task |1% | 436 |
| noise_task           | 79%   | 916


Ảnh log UART đính kèm.
Khi bật Noise Task: Noise Task chiếm khoảng 79% CPU, Processing Task chiếm 18%, Logger Task chiếm 1%, Idle Task giảm còn 1% và Measurement Task dưới 1%. Noise Task còn 916 bytes stack dự phòng.
So với khi không bật nhiễu, Idle Task giảm từ 79% xuống 1%, cho thấy Noise Task đã chiếm phần lớn thời gian CPU rảnh. Các task vẫn còn stack dự phòng, chưa ghi nhận tràn stack.

## 2. Cách tạo tải cao nhất
Mô tả task nhiễu / cơ chế ép worst-case đã dùng.
Em đã bật BAT_NOISE_TASK = 1 để tạo Noise Task priority 3, bằng Processing Task và cao hơn Logger Task priority 2. Noise Task chạy vòng lặp nhằm chiếm CPU, tạo điều kiện kiểm tra latency khi hệ thống chịu tải cao.

## 3. Latency worst-case vs deadline
| | Dự đoán | Đo được | Đạt `ISR_TO_PROC_DEADLINE_US`? |
|---|---|---|---|
| Latency ISR→xử lý (worst-case) | 1000 us| 1692,42 us| Không đạt  |

Ảnh logic analyzer đính kèm.
Em sử dụng Logic Analyzer với tần số lấy mẫu 12 MHz để đo độ rộng xung PA0 từ lúc TIM2 ISR bắt đầu đến khi Processing Task xử lý xong mẫu.
Khi bật Noise Task priority 3, latency lớn nhất đo được là 1692,42 µs, vượt deadline 800 µs.
Mức vượt deadline:
(1692,42 − 800) / 800 × 100 = 111,55%.
Kết luận: Hệ thống chưa đáp ứng deadline 800 µs khi có tải nhiễu. Nguyên nhân có thể do Noise Task cùng priority 3 với Processing Task, khiến task xử lý phải chờ CPU lâu hơn.
## 4. Phân tích (nếu không đạt)
Nguyên nhân cụ thể + đề xuất sửa (không bắt buộc phải sửa, chỉ cần phân
tích đúng).
Kết quả đo bằng Logic Analyzer cho thấy latency worst-case là 1692,42 µs, vượt deadline 800 µs khoảng 111,55%.
Nguyên nhân có thể do Noise Task và Processing Task cùng priority 3, khiến hai task phải chia sẻ CPU. Khi Noise Task đang chạy, Processing Task có thể bị trì hoãn trước khi xử lý mẫu. Ngoài ra, việc đọc MPU6050 qua I2C cũng làm tăng thời gian xử lý.
Hướng khắc phục: Em đề xuất tăng priority của Processing Task lên 4 hoặc giảm priority của Noise Task xuống 2, đồng thời tối ưu thời gian đọc I2C. Sau đó đo lại bằng Logic Analyzer để kiểm tra khả năng đáp ứng deadline 800 µs.

## 5. Lệch so với dự đoán
Mỗi mục lệch + nguyên nhân.
Ban đầu, em dự đoán Stack HWM của Processing Task và Logger Task còn khoảng 1024 bytes. Khi bật Noise Task, kết quả thực tế lần lượt là 1820 bytes và 1868 bytes, cao hơn dự đoán.
Em dự đoán latency worst-case khoảng 1000 µs, nhưng đo bằng Logic Analyzer được 1692,42 µs, cao hơn dự đoán 692,42 µs.
Khi bật nhiễu, Noise Task chiếm 79% CPU, Processing Task chiếm 18% và Logger Task chỉ chiếm 1%.
Như vậy, kết quả thực tế cho thấy stack còn dư nhiều hơn dự đoán, nhưng latency lớn hơn dự đoán và vượt deadline 800 µs. Nguyên nhân có thể do Noise Task cùng priority với Processing Task, gây trì hoãn quá trình xử lý.
