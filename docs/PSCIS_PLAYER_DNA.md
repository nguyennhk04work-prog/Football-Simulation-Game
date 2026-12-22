<!-- DOC-011 | Đặc tả PSCIS và Player DNA | Phiên bản 1.0.1 | KHUNG ĐÃ DUYỆT | 2026-12-22 -->

# DOC-011 — Đặc tả dữ liệu cầu thủ PSCIS và Player DNA

- Mã: DOC-011
- Phiên bản: 1.0.1
- Trạng thái: KHUNG PSCIS VÀ TAXONOMY ĐÃ DUYỆT; CHI TIẾT ĐỊNH LƯỢNG CHỜ THIẾT KẾ/PROTOTYPE
- Phạm vi: Danh tính cầu thủ, hồ sơ mùa, biến thể thẻ và kho thẻ sở hữu.
- Quan hệ: DOC-004, DOC-012, QLDA-002.

## 1. Mục tiêu

Tách biệt danh tính thật/chuẩn của cầu thủ, năng lực theo mùa, phiên bản phát hành thẻ và bản ghi thẻ trong tài khoản/đội hình người chơi. Không để việc phát hành thẻ mới tạo ra một cầu thủ mới hoặc làm mất lịch sử mùa cũ.

## 2. Mô hình PSCIS bốn tầng

1. **Player** — Player ID ổn định, đại diện danh tính cầu thủ.
2. **Player Season Profile** — hồ sơ chuyên môn gắn với một mùa (và khi cần một giải đấu); lưu dữ liệu thực tế đã xác minh, chỉ số nền và DNA.
3. **Card Variant** — mẫu/phiên bản thẻ được phát hành từ profile, ví dụ SS, TOTS, UCL, WC, LEG, EVT. Mã loại thẻ chỉ là taxonomy; không hàm ý mọi loại đều được phát hành.
4. **Card Inventory** — bản ghi mỗi thẻ người chơi sở hữu, có owner/save profile, trạng thái khóa/giao dịch, ngày nhận và nguồn nhận. Inventory không phải dữ liệu gốc cầu thủ.

Mô hình bốn tầng PSCIS đã được người dùng duyệt ngày 2026-12-22 (DEC-018). Tên đầy đủ của chữ viết tắt vẫn là thuật ngữ làm việc, không tự suy diễn expansion.

## 3. Quan hệ và khóa

- Player 1:N Player Season Profile.
- Player Season Profile 1:N Card Variant.
- Card Variant 1:N Card Inventory.
- ID nội bộ bất biến; không dùng tên, số áo, CLB hoặc OVR làm khóa.
- Mọi phiên bản phải có data_version/schema_version và nguồn dữ liệu.
- Giữ lịch sử mùa; cập nhật dữ liệu đã xác minh không được ghi đè dữ liệu lịch sử mà không có versioning.

## 4. Player DNA — taxonomy chín nhóm đã duyệt

| Nhóm | Phạm vi dự kiến |
|---|---|
| Kỹ thuật | Kiểm soát, xử lý, chuyền, rê, sút, kỹ thuật cá nhân |
| Thể chất | Tốc độ, sức mạnh, sức bền, thăng bằng, bật nhảy |
| Tư duy | Nhận thức, phán đoán, quyết định, đọc tình huống |
| Tấn công | Di chuyển tấn công, chọn vị trí, xâm nhập, hỗ trợ |
| Phòng ngự | Kèm người, cắt bóng, áp sát, tranh chấp, bọc lót |
| Thủ môn | Phản xạ, chọn vị trí, bắt bóng, đấm bóng, phát bóng |
| Tương tác bóng | Chạm bước một, tiếp xúc bóng, chân thuận/nghịch, xử lý dưới áp lực |
| Chuyển động | Gia tốc, giảm tốc, đổi hướng, xoay thân, nhịp chạy |
| Phong độ | Trạng thái ngắn hạn theo trận/giai đoạn; không đồng nhất với năng lực nền |

Người dùng đã duyệt chín nhóm này làm taxonomy cấp cao ngày 2026-12-22 (DEC-019). Danh sách thuộc tính con, định nghĩa, thang đo, đơn vị, nguồn dữ liệu và công thức vẫn chờ chuẩn hóa và kiểm thử.

## 5. Sở trường và đặc tính ẩn — nguyên tắc đã duyệt

Đã duyệt phân cấp Đồng / Bạc / Vàng (DEC-020). Cấp độ biểu thị độ chuyên biệt/độ thành thục của đặc tính, không tự động là cộng OVR. Cần định nghĩa điều kiện kích hoạt, phạm vi ảnh hưởng, giới hạn và cách kiểm thử.

## 6. Contextual Advantage

Lợi thế phải phát sinh từ tình huống có thể quan sát và giải thích:
- Cầu thủ nhỏ, nhanh nhẹn có thể xoay trở/lách trong không gian hẹp tốt hơn.
- Cầu thủ to khỏe có thể có lợi thế trong tranh chấp vai và che chắn bóng.
- Cầu thủ đọc tình huống tốt có thể chọn vị trí/cắt đường chuyền sớm hơn.

Không biến các ví dụ thành quy tắc cứng theo chiều cao/cân nặng. Tác động phải dựa trên thuộc tính liên quan, tình huống, tư thế, tốc độ, hướng lực và sai số thực thi; tránh định kiến một chiều.

## 7. Hình ảnh và hoạt ảnh

Dữ liệu hình ảnh có thể tham chiếu dáng chạy, tư thế rê/sút, ăn mừng, khuôn mặt và trang phục theo mùa. Asset reference tách khỏi dữ liệu mô phỏng; animation/presentation không được tự quyết định kết quả trận đấu. Phải xác minh quyền sử dụng likeness, kit, logo và asset.

## 8. Câu hỏi mở

- PSCIS là tên chính thức hay tên làm việc?
- Profile được tổ chức theo mùa hay theo mùa + giải?
- OVR tính từ nhóm chỉ số nào, trọng số theo vị trí ra sao?
- Thẻ cùng Card Variant có thể khác chỉ số do phong độ hay chỉ do event?
- Cấp Đồng/Bạc/Vàng tác động định lượng như thế nào?
- Cơ chế duplicate, trade, discard, fragment và ownership cần ràng buộc gì?
- Dữ liệu cầu thủ mùa 2026/27 được cấp phép hay dùng dữ liệu hư cấu?

## 9. Trạng thái

Khung PSCIS bốn tầng, taxonomy Player DNA chín nhóm và phân cấp sở trường Đồng/Bạc/Vàng đã được duyệt ngày 2026-12-22. Công thức, chỉ số con, trọng số, điều kiện kích hoạt và schema sản xuất vẫn chờ đặc tả/kiểm thử.


## 10. Phân định nghiệm thu
- ĐÃ DUYỆT: bốn tầng PSCIS; chín nhóm DNA; sở trường Đồng/Bạc/Vàng; phân tách identity/profile/variant/inventory.
- CHỜ ĐẶC TẢ: định nghĩa từng thuộc tính con, đơn vị/thang đo, nguồn, trọng số OVR, điều kiện sở trường, hiệu ứng lên mô phỏng, schema vật lý và validation.
