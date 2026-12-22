# QLDA-002 — Sổ đăng ký quyết định

- **Mã tài liệu:** QLDA-002
- **Phiên bản:** 1.0.0
- **Trạng thái:** ĐÃ DUYỆT
- **Ngày cập nhật:** 2026-12-22

Sổ này ghi các quyết định có ảnh hưởng đến dự án. Chỉ mục có trạng thái ĐÃ DUYỆT mới là quyết định chính thức.

## Danh sách quyết định

| Mã quyết định | Nội dung | Trạng thái | Căn cứ / tài liệu |
|---|---|---|---|
| DEC-001 | Game bóng đá 3D trên PC, ưu tiên mô phỏng chân thực và chơi ngoại tuyến | ĐÃ DUYỆT | Project Charter |
| DEC-002 | Phần lõi phải chơi và lưu tiến trình ngoại tuyến; tính năng trực tuyến không phải điều kiện bắt buộc | ĐÃ DUYỆT | Project Charter |
| DEC-003 | Có hệ thống mùa thẻ cho cả cầu thủ và huấn luyện viên | ĐÃ DUYỆT | Data Model |
| DEC-004 | Mỗi huấn luyện viên có mã định danh dài hạn ổn định (Manager ID) | ĐÃ DUYỆT | Data Model |
| DEC-005 | Mỗi mùa giải và mỗi nhiệm kỳ dẫn dắt câu lạc bộ có hồ sơ mùa huấn luyện viên riêng (Manager Season Profile) | ĐÃ DUYỆT | Data Model |
| DEC-006 | Tiếng Việt là ngôn ngữ chính; giữ nguyên tên riêng và thuật ngữ chuyên môn cần thiết | ĐÃ DUYỆT | QLDA-001 |
| DEC-007 | Áp dụng mô hình quản lý Project ChatGPT – Tài liệu chuẩn – GitHub; GitHub là kho lưu trữ chính thức | ĐÃ DUYỆT | QLDA-001 |
| DEC-008 | Không tự ý thay đổi quyết định đã duyệt; đề xuất không được xem là quyết định | ĐÃ DUYỆT | QLDA-001 |
| DEC-009 | Mọi tài liệu, danh mục và bản ghi chính thức có mã định danh, định nghĩa, phiên bản và trạng thái | ĐÃ DUYỆT | QLDA-001 |
| DEC-010 | Cấu hình máy phát triển được người dùng mô tả ở mức cao | ĐÃ DUYỆT | Cần xác minh cấu hình phần cứng cụ thể |

## Đề xuất đang mở

| Mã quyết định | Nội dung | Trạng thái | Điều kiện để quyết định |
|---|---|---|---|
| DEC-011 | Dùng Unreal Engine 5.9 làm engine prototype | ĐỀ XUẤT | Người dùng xác nhận lựa chọn; sau đó vẫn phải kiểm chứng bằng prototype |
| DEC-012 | Dùng C++ cho lõi mô phỏng và Blueprint cho lắp ráp/thử nghiệm/trình diễn | ĐỀ XUẤT | Duyệt kiến trúc kỹ thuật |
| DEC-013 | Chốt camera, điều khiển, cấu hình đồ họa và mục tiêu hiệu năng | CHƯA QUYẾT ĐỊNH | Có prototype và thông tin PC cụ thể |

## Quy tắc ghi sổ
- Mỗi quyết định có một mã DEC duy nhất.
- Không tái sử dụng mã.
- Khi thay đổi quyết định, tạo mục mới liên kết mục cũ; mục cũ chuyển ĐÃ THAY THẾ sau khi người dùng duyệt.
- Ghi người/nguồn phê duyệt và ngày phê duyệt trong bản ghi chi tiết nếu cần truy vết.
- Không suy diễn sự im lặng hoặc việc tiếp tục trao đổi thành chấp thuận.

## Mẫu bản ghi chi tiết
- Mã:
- Tên:
- Bối cảnh:
- Nội dung quyết định:
- Trạng thái:
- Người/nguồn phê duyệt:
- Ngày:
- Phạm vi ảnh hưởng:
- Tài liệu liên quan:
- Quyết định bị thay thế (nếu có):


## Đề xuất mới ghi nhận từ bản lộ trình hợp nhất ngày 2026-12-22

Các mục dưới đây **chưa được duyệt**. Việc ghi vào sổ chỉ xác nhận đã tiếp nhận đề xuất, không tạo hiệu lực quyết định.

| Mã quyết định | Nội dung đề xuất | Trạng thái | Tài liệu |
|---|---|---|---|
| DEC-014 | Mở rộng trải nghiệm theo ba trụ cột tham chiếu: mô phỏng kiểu PES, sự kiện/thử thách kiểu FC 25, mùa thẻ phân tầng kiểu FO3; không sao chép tài sản/nội dung độc quyền | ĐỀ XUẤT | DOC-005 |
| DEC-015 | Hỗ trợ online đấu bạn bè bên cạnh lõi offline-first | ĐỀ XUẤT | DOC-005 |
| DEC-016 | OVR trong khoảng 40–99, 99 là trần cực hiếm; độ hiếm không đồng nghĩa sức mạnh | ĐỀ XUẤT | DOC-013 |
| DEC-017 | Không nạp tiền; kinh tế cày chay; không Team Color, chỉ Mini Color +3 | ĐỀ XUẤT | DOC-013 |
| DEC-018 | PSCIS bốn tầng: Player → Player Season Profile → Card Variant → Card Inventory | ĐỀ XUẤT | DOC-011 |
| DEC-019 | Player DNA gồm chín nhóm thuộc tính: Kỹ thuật, Thể chất, Tư duy, Tấn công, Phòng ngự, Thủ môn, Tương tác bóng, Chuyển động, Phong độ | ĐỀ XUẤT | DOC-011 |
| DEC-020 | Sở trường/đặc tính ẩn phân cấp Đồng/Bạc/Vàng và kích hoạt theo ngữ cảnh | ĐỀ XUẤT | DOC-011 |
| DEC-021 | AI nhận thức giới hạn, scan sân trước khi nhận bóng, quyết định từ chiến thuật HLV + DNA + tình huống, có sai số có nguyên nhân | ĐỀ XUẤT | DOC-012 |
| DEC-022 | Box Draw rút không hoàn lại, chống trùng trong box, lịch sử minh bạch và Pity tùy chọn | ĐỀ XUẤT | DOC-013 |
| DEC-023 | Ba loại tài nguyên cày chay: Match GP, Event Tokens, Scout Fragments | ĐỀ XUẤT | DOC-013 |
| DEC-024 | Ưu tiên xác minh dữ liệu cầu thủ 5 giải VĐQG hàng đầu châu Âu mùa 2026/27 trước khi chấm chỉ số/gán DNA | ĐỀ XUẤT | DOC-005 |
| DEC-025 | Dùng SS 26/27 làm mùa khởi tạo cho hệ thống mùa thẻ | ĐỀ XUẤT | DOC-005 |
| DEC-026 | Thử nghiệm Unreal Engine 5 (C++/Blueprint/Motion Matching), Unity dự phòng | ĐỀ XUẤT; thay thế phạm vi DEC-011 nếu được duyệt | DOC-005, DOC-003 |

### Ghi chú cần làm rõ
- PSCIS là tên viết tắt làm việc; cần xác nhận tên đầy đủ và ý nghĩa.
- “5 giải hàng đầu” cần xác định chính xác danh sách giải, mùa và quy tắc chuyển nhượng/đăng ký.
- Online đấu bạn bè cần kiến trúc mạng, đồng bộ, lưu trữ và xử lý cheat/rollback; không làm suy yếu offline.
- Pity, chống trùng, Mini Color và quy tắc Box Draw cần đặc tả toán học và kiểm thử kinh tế.
- Việc dùng tên/hình ảnh cầu thủ thật cần xác minh nguồn và quyền sử dụng.
- Chưa xác minh workbook 16 sheet, workbook SS 26/27 hoặc danh sách 25 cầu thủ từ repository; các nội dung đó hiện chỉ là thông tin người dùng báo cáo.
