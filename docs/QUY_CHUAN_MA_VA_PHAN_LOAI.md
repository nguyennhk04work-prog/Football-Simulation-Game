# QLDA-003 — Quy chuẩn mã định danh, trạng thái và phiên bản

- **Mã tài liệu:** QLDA-003
- **Phiên bản:** 1.0.0
- **Trạng thái:** ĐÃ DUYỆT
- **Ngày cập nhật:** 2026-12-22

## 1. Mục tiêu
Bảo đảm mọi đối tượng được quản lý có thể tham chiếu chính xác, không phụ thuộc tên gọi hoặc vị trí tệp.

## 2. Hệ mã
| Loại | Tiền tố | Ví dụ | Đối tượng |
|---|---|---|---|
| Tài liệu | DOC | DOC-001 | Tài liệu độc lập |
| Quyết định | DEC | DEC-001 | Quyết định thiết kế/quản lý |
| Hệ thống | SYS | SYS-001 | Hệ thống gameplay/kỹ thuật |
| Danh mục | CAT | CAT-001 | Danh mục có tập giá trị được quản lý |
| Đặc tả | SPEC | SPEC-001 | Yêu cầu và hành vi chi tiết |
| Quy chuẩn | STD | STD-001 | Quy tắc bắt buộc |
| Công việc | TASK | TASK-001 | Hạng mục triển khai |
| Phiên bản dữ liệu | DATA | DATA-001 | Bộ dữ liệu có phiên bản |

## 3. Quy tắc cấp mã
- Dạng mã: TIỀN_TỐ-3_CHỮ_SỐ; tăng tuần tự trong từng nhóm.
- Mã không đổi khi đổi tên, chuyển thư mục hoặc cập nhật nội dung.
- Không tái sử dụng mã đã hủy hoặc lưu trữ.
- Mã thực thể trong game (Player ID, Manager ID, Club ID...) có quy tắc riêng trong đặc tả dữ liệu; không dùng mã tài liệu thay cho mã thực thể.
- Mọi tham chiếu chéo dùng mã, không chỉ dùng tên gọi.

## 4. Trạng thái chuẩn
ĐỀ XUẤT; ĐÃ DUYỆT; ĐANG THỰC HIỆN; ĐÃ XÁC MINH; TẠM HOÃN; ĐÃ THAY THẾ; ĐÃ HỦY; CHƯA QUYẾT ĐỊNH.

Trạng thái mô tả tình trạng quản lý, không thay thế kết quả xác minh kỹ thuật/dữ liệu.

## 5. Phân loại độ tin cậy
- ĐÃ XÁC MINH: có bằng chứng và nguồn.
- CHƯA XÁC MINH: thiếu bằng chứng.
- GIẢ ĐỊNH: dùng tạm để phân tích.
- DỮ LIỆU MẪU: không phải dữ liệu sản phẩm.
- ĐÃ DUYỆT: người dùng chấp thuận nội dung làm căn cứ dự án; không mặc nhiên chứng minh tính đúng đắn khách quan.

## 6. Phiên bản
Dùng MAJOR.MINOR.PATCH:
- MAJOR: thay đổi cấu trúc, nguyên tắc hoặc tương thích.
- MINOR: thêm nội dung, yêu cầu hoặc mục mới tương thích.
- PATCH: sửa lỗi trình bày, chính tả hoặc làm rõ mà không đổi nghĩa.

Khi phát hành phiên bản mới, cập nhật lịch sử phiên bản và nhật ký thay đổi. Tài liệu đã duyệt nếu có thay đổi nội dung quyết định phải được người dùng duyệt lại.

## 7. Trường thông tin tối thiểu
Mọi tài liệu/danh mục/đặc tả/quy chuẩn:
- Mã định danh.
- Tên.
- Phiên bản.
- Trạng thái.
- Ngày cập nhật.
- Định nghĩa/mục đích.
- Phạm vi.
- Nguồn phê duyệt hoặc nguồn xác minh.
- Tài liệu liên quan.

Mọi mục trong danh mục:
- Mã mục.
- Tên hiển thị.
- Định nghĩa.
- Trạng thái.
- Phiên bản/phiên bản danh mục.
- Nguồn và ghi chú xác minh nếu có.

## 8. Ngôn ngữ
Tên trường kỹ thuật có thể dùng tiếng Anh khi cần tương thích mã nguồn; tài liệu giải nghĩa bằng tiếng Việt. Giao diện người chơi và nội dung hiển thị mặc định dùng tiếng Việt, trừ tên riêng và thuật ngữ cần giữ nguyên.
