# Dự đoán — Week 4 / Ex1

> **Commit TRƯỚC khi gửi design doc cho mentor duyệt.**

`student_id`: 2550517

1. Với `SAMPLE_RATE_HZ` của bạn, chu kỳ lấy mẫu là bao nhiêu us? Dựa trên
   latency ISR→task thật bạn đã đo ở `week3/ex1`, dự đoán task xử lý có kịp
   `ISR_TO_PROC_DEADLINE_US` không? Trình bày phép tính, không đoán.
Với SAMPLE_RATE_HZ là 400Hz, có nghĩa là lấy 400 mẫu trong 1 giây, vì thế chu kỳ lấy mẫu là 1/400 = 2.5 (ms) = 2500 us . 
Deadline từ ISR đến lúc xử lý xong một mẫu: 800 us. 
Latency ISR → task đã đo thật tại Week 3 / Ex1 (có portYIELD_FROM_ISR): 15,393 us.
Dự đoán dành tối đa 600 us cho phần công việc còn lại (lấy dữ liệu MPU6050, truyền mẫu qua queue, lọc/đóng gói; đây là ngân sách thiết kế ):
T_du_kien = 15,393 + 600 = 615,393 us < 800 us.
Dự đoán: đạt deadline, nếu tổng thời gian đọc cảm biến và xử lý thực tế không vượt 784,607 us sau phần latency đã đo.

2. Dự đoán tổng RAM (queue + stack mọi task) theo thiết kế của bạn, tính
   bằng bytes. So với `MAX_HEAP_BYTES`: còn dư bao nhiêu?
Em chọn queue 32 mẫu, mỗi mẫu 16 bytes. RAM dự kiến gồm queue 512 bytes, stack 2 task 4096 bytes, buffer UART 256 bytes và overhead 512 bytes. Tổng là 5376 bytes, còn dư 11264 - 5376 = 5888 bytes. Đây là số dự đoán theo thiết kế. 
Những con số trên được chọn là vì:
Hệ thống lấy 400 mẫu/s nên queue 32 mẫu có thể lưu tạm dữ liệu trong 80 ms nếu task xử lý bị chậm.
Dự trù mỗi task 2048 bytes để có không gian cho biến cục bộ và lời gọi hàm.
UART BUFFER có 16 mẫu/khối, mỗi mẫu 16 bytes nên cần 256 bytes để chứa một khối dữ liệu nhị phân.
Overhead được chọn dự phòng cho TCB, cấu trúc quản lý queue và chi phí cấp phát bộ nhớ.

3. Nếu task xử lý tạm thời chậm hơn ISR lấy mẫu (ví dụ do một task khác
   chiếm CPU), hàng đợi của bạn đầy sau bao nhiêu mẫu? Điều gì xảy ra với
   mẫu tiếp theo trong thiết kế của bạn?
Chọn queue dài 32 mẫu. Nếu task xử lý không lấy được mẫu nào và queue ban đầu rỗng, sau 32 mẫu queue đầy:
32 / 400 = 0,08 s = 80 ms.
Mẫu thứ 33 sẽ không ghi vào queue được. Thiết kế chọn bỏ mẫu mới khi queue đầy, giữ nguyên các mẫu đang chờ và tăng biến đếm so_mau_bi_mat để thống kê. ISR dùng xQueueSendFromISR() và kiểm tra giá trị trả về (pdPASS hoặc errQUEUE_FULL), tuyệt đối không chờ trong ISR. Khi task xử lý chạy lại, queue tiếp tục được tiêu thụ.

4. Bạn dự đoán priority nào (ISR task xử lý vs. task ghi UART) sẽ cho kết
   quả đạt deadline tốt hơn? Vì sao?
Em chọn priority 3 cho task xử lý và priority 2 cho task ghi UART. 
Chọn task xử lý ưu tiên cao hơn task UART. Vì xử lý một mẫu có deadline cứng 800 us, còn UART ghi theo khối 16 mẫu (một khối hình thành mỗi 16 / 400 = 40 ms). Khi có mẫu mới, task xử lý cần được chạy trước để tránh trễ deadline và tràn queue. Task UART không nên chiếm CPU bằng vòng lặp hoặc thao tác dài không thể bị ngắt bởi scheduler.
