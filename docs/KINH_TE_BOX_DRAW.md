<!-- DOC-013 | Kinh tế cày chay và Box Draw | Phiên bản 1.0.1 | NGUYÊN TẮC ĐÃ DUYỆT | 2026-12-22 -->

# DOC-013 — Kinh tế cày chay, mùa thẻ và Box Draw

- Mã: DOC-013
- Phiên bản: 1.0.1
- Trạng thái: NGUYÊN TẮC KINH TẾ ĐÃ DUYỆT; THÔNG SỐ CÂN BẰNG CHỜ MÔ PHỎNG
- Liên quan: DOC-011, DOC-004, DOC-005.

## 1. Nguyên tắc kinh tế đã duyệt

- Không bán sức mạnh bằng tiền thật; mô hình dự kiến không có nạp tiền.
- Độ hiếm không đồng nghĩa với sức mạnh.
- Kiểm soát lạm phát OVR và tài nguyên.
- Người chơi có thể kiếm tài nguyên qua gameplay, sự kiện và tiến trình offline.
- Minh bạch tỷ lệ, số lượng còn lại, lịch sử quay và điều kiện bảo hiểm.

## 2. OVR và phân tầng thẻ

Đã duyệt thang OVR 40–99, trong đó 99 là trần tuyệt đối và cực hiếm (DEC-016). Cần xác định công thức OVR theo vị trí, vai trò, profile mùa và cách làm tròn; OVR không thay thế Player DNA.

Đã duyệt không dùng Team Color; chỉ có Mini Color +3 (DEC-017). Phải định nghĩa Mini Color là hiệu ứng gì, điều kiện kích hoạt, stacking, giới hạn và cách tránh biến thành power creep.

## 3. Box Draw

Đã duyệt nguyên tắc Box Draw rút không hoàn lại trong một box có số lượng hữu hạn (DEC-022). Ví dụ minh họa: 150 thẻ gồm 3 Spotlight, 8 Featured và 139 Standard. Đây chỉ là ví dụ cấu hình, không phải tỷ lệ hay cấu hình mặc định đã duyệt.

Cần quy định:
- Tính ngẫu nhiên và thuật toán rút.
- Pool/box ID, phiên bản, thời điểm mở/đóng.
- Số lượng còn lại và khả năng reset.
- Chống trùng trong cùng box và quy tắc khi pool hết.
- Lịch sử quay, phần thưởng và audit log.
- Xử lý save rollback/backup để tránh nhân bản lượt quay.
- Tương thích offline và đồng bộ online nếu có đấu bạn bè.

## 4. Pity / bảo hiểm

Đã duyệt Pity là cơ chế tùy chọn theo từng box; ngưỡng, reset và điều kiện áp dụng vẫn chưa chốt. Cần chốt ngưỡng, phần thưởng bảo đảm, cách reset, có được chuyển giữa box không và xử lý khi người chơi đóng box. Không dùng từ “bảo hiểm” nếu điều kiện không minh bạch.

## 5. Tài nguyên

- Match GP: nhận từ trận đấu thường.
- Event Tokens: nhận từ sự kiện.
- Scout Fragments: nhận từ quy đổi thẻ trùng.

Cần xác định nguồn phát sinh, sink/tiêu hao, giới hạn lưu trữ, phần thưởng offline, chống farm lặp và cân bằng theo thời gian chơi.

## 6. Mùa thẻ

SS 26/27 là mùa khởi tạo được người dùng đề cập. Các nhãn SS, TOTS, UCL, WC, LEG, EVT là nhóm Card Variant dự kiến; cần kiểm tra lịch thực tế, quyền thương mại và định nghĩa mỗi series trước khi phát hành.

## 7. Rủi ro và câu hỏi mở

- Nếu game offline-first, cách chống rollback/duplicate mà không bắt buộc server?
- Có trade/gifting hay chỉ inventory cá nhân?
- Pity có phải lựa chọn trước khi mở box?
- Box có thể reset hoặc mua lại không?
- Tỷ lệ và pool hiển thị thế nào khi số lượng còn lại thay đổi?
- Mini Color +3 cộng vào thuộc tính nào và có cộng dồn không?
- Có cần chế độ đấu online bạn bè ngay từ đầu hay là giai đoạn sau?
- Pháp lý và bảo vệ người chơi với cơ chế ngẫu nhiên cần được rà soát theo thị trường phát hành.

## 8. Trạng thái

Nguyên tắc cày chay/không nạp tiền, không Team Color, Mini Color +3, OVR 40–99, Box Draw không hoàn lại, Pity tùy chọn và ba loại tài nguyên đã được duyệt ngày 2026-12-22 (DEC-016, DEC-017, DEC-022, DEC-023). Công thức OVR, hiệu ứng Mini Color, xác suất/cấu hình box, ngưỡng Pity, nguồn/sink tài nguyên, pacing và kiểm thử kinh tế vẫn CHỜ MÔ PHỎNG; điều kiện pháp lý/quyền dữ liệu phải được rà soát trước phát hành.


## 9. Phân định nghiệm thu
- ĐÃ DUYỆT: không nạp tiền; cày chay; không bán sức mạnh; OVR 40–99; không Team Color; Mini Color +3; Box Draw không hoàn lại; minh bạch pool/lịch sử; Pity tùy chọn; Match GP, Event Tokens, Scout Fragments.
- CHỜ MÔ PHỎNG: OVR formula, weights, rounding, Mini Color target/stat/stacking, box pool sizes and probability presentation, Pity threshold/reset, resource earn/sink, offline rollback/restore and anti-duplication.
