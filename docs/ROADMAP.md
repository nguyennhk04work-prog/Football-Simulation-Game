<!-- DOC-005 | Lộ trình phát triển | Phiên bản 1.0.2 | ĐỀ XUẤT | Cập nhật 2026-12-22 -->

# DOC-005 — Lộ trình phát triển Game Bóng Đá Chân Thực

- Mã: DOC-005
- Phiên bản: 1.0.2
- Trạng thái: ĐỀ XUẤT
- Thời gian: Chưa cam kết; phụ thuộc kết quả prototype và phê duyệt phạm vi.

## 1. Tầm nhìn trải nghiệm

Ba trụ cột tham chiếu do người dùng đề xuất:
- Gameplay mô phỏng chân thực, quán tính và tương tác bóng/cầu thủ có chiều sâu (tham chiếu PES).
- Sự kiện, thử thách và nội dung theo mùa đa dạng (tham chiếu FC 25).
- Hệ thống mùa thẻ phân tầng theo thời kỳ, có tính sưu tập (tham chiếu FO3, gồm SS Vàng).

Đây là định hướng tham chiếu, không sao chép tài sản, giao diện, mã nguồn hay nội dung độc quyền của sản phẩm khác.

## 2. Nguyên tắc thiết kế đang đề xuất

- Offline-first; phần lõi trận đấu và lưu tiến trình phải hoạt động offline.
- Online đấu bạn bè là khả năng mở rộng được đề xuất, không được làm điều kiện bắt buộc cho trải nghiệm lõi.
- Cày chay 100%, không nạp tiền; OVR đề xuất 40–99; độ hiếm không đồng nghĩa sức mạnh.
- Không Team Color; Mini Color +3 là đề xuất cần định nghĩa.
- Ngôn ngữ sản phẩm 100% tiếng Việt, trừ tên riêng và thuật ngữ chuyên môn cần thiết.
- Simulation là nguồn sự thật; hoạt ảnh/UI chỉ trình bày trạng thái do mô phỏng tạo ra.
- Công nghệ dự kiến: thử nghiệm Unreal Engine 5 (C++/Blueprint/Motion Matching), Unity là phương án dự phòng. Engine vẫn chờ phê duyệt và kết quả prototype.

## 3. Lộ trình 10 giai đoạn đề xuất

### GĐ 0 — Nền tảng
Chốt phạm vi, quy chuẩn tiếng Việt, kiến trúc 5 lớp, quản trị GitHub; tạo project mở/biên dịch được.
**Bàn giao:** tài liệu thiết kế nền, project mẫu build được, tiêu chí kiểm thử.

### GĐ 1 — Dữ liệu (ưu tiên)
Player ID/Manager ID; PSCIS bốn tầng; từ điển chỉ số và Player DNA; AI design; xác minh dữ liệu cầu thủ các giải mục tiêu.
**Bàn giao:** danh mục nền tảng V1.0, schema quan hệ, pipeline nhập/kiểm tra dữ liệu.
Ghi chú: workbook 16 sheet, workbook SS 26/27 và danh sách 25 cầu thủ là thông tin người dùng báo cáo; chưa được kiểm tra tệp thực tế trong repository tại ngày cập nhật.

### GĐ 2 — Vật lý và chuyển động
Quán tính, va chạm, tì đè, xoáy bóng, tương tác chân/đầu; kiểm soát timestep và khả năng tái lập.
**Bàn giao:** prototype điều khiển bóng và cầu thủ, scenario tests.

### GĐ 3 — AI cầu thủ
Nhận thức giới hạn, scan trước khi nhận bóng, chạy chỗ, thoát pressing, bọc lót, cá tính và sai số có nguyên nhân.
**Bàn giao:** bộ test AI và archetype thử nghiệm; tên cầu thủ thật chỉ dùng khi dữ liệu/quyền sử dụng được xác minh.

### GĐ 4 — Chiến thuật tập thể
Sơ đồ, cự ly, pressing, build-up, chuyển trạng thái và triết lý HLV tạo khác biệt quan sát được.
**Bàn giao:** hệ thống điều hành chiến thuật HLV và kiểm thử đối chiếu.

### GĐ 5 — Hệ thống trận đấu
Luật việt vị, thẻ, penalty, trọng tài, thủ môn, thống kê; trận 22 cầu thủ.
**Bàn giao:** trận offline hoàn chỉnh và có thể tái hiện lỗi.

### GĐ 6 — Quản lý và mùa giải
Đội hình, chuyển nhượng, chấn thương, lịch thi đấu, tiến trình và lưu offline.
**Bàn giao:** Career/Season có save/load và migration.

### GĐ 7 — Mùa thẻ và sự kiện
Mùa SS 26/27, thẻ HLV, Box Draw, tài nguyên cày chay, sự kiện lịch sử/tuần.
**Bàn giao:** hệ thống sưu tập, phần thưởng, lịch sử và kiểm thử kinh tế.
Điều kiện: chỉ triển khai Gacha sau khi nguyên tắc kinh tế, quyền dữ liệu và các yêu cầu pháp lý được duyệt.

### GĐ 8 — Đồ họa và âm thanh
3D, hoạt ảnh riêng, sân vận động, khán giả, bình luận, UI và tối ưu trình diễn.
**Bàn giao:** trải nghiệm trình bày hoàn thiện, tuân thủ kết quả Simulation.

### GĐ 9 — Kiểm thử và phát hành
Tối ưu PC, cân bằng AI/vật lý, kiểm thử lưu trữ, bảo mật, tương thích và đóng gói.
**Bàn giao:** bản chơi thử và bản phát hành sau khi đạt tiêu chí chất lượng.

## 4. Thứ tự ưu tiên kỹ thuật

1. Mô hình dữ liệu và từ điển thuộc tính có schema/version.
2. Prototype vật lý/chuyển động có scenario test.
3. AI nhận thức và ra quyết định có debug telemetry.
4. Chiến thuật tập thể và luật trận đấu.
5. Match loop 22 cầu thủ.
6. Career/offline save.
7. Mùa thẻ, kinh tế và sự kiện.
8. Presentation, tối ưu và phát hành.

## 5. Tiêu chí qua giai đoạn

Mỗi giai đoạn phải có sản phẩm bàn giao kiểm chứng được, test cases, tiêu chí chấp nhận, rủi ro và quyết định phụ thuộc. Không đánh dấu hoàn thành chỉ vì tài liệu đã viết; cần build, dữ liệu hoặc kết quả test tương ứng.

## 6. Các quyết định cần phê duyệt

Các nguyên tắc mới trong bản lộ trình này được ghi nhận là đề xuất trong QLDA-002: online đấu bạn bè; OVR 40–99; không nạp tiền; không Team Color/Mini Color +3; PSCIS bốn tầng; nhóm chỉ số DNA; phân cấp sở trường; Box Draw không hoàn lại; Pity; Match GP/Event Tokens/Scout Fragments; phạm vi mùa SS 26/27 và 5 giải mục tiêu. Không tự coi nội dung roadmap là phê duyệt quyết định.
