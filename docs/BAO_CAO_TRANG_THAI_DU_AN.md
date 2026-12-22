# QLDA-004 — Báo cáo trạng thái dự án

- **Mã tài liệu:** QLDA-004
- **Phiên bản:** 1.0.0
- **Trạng thái:** ĐÃ XÁC MINH tại thời điểm ghi nhận
- **Ngày cập nhật:** 2026-12-22
- **Mục đích:** Điểm bắt đầu nhanh cho mọi cuộc trò chuyện và phiên làm việc mới.

## 1. Danh tính dự án
- Tên: Football Simulation Game
- Kho mã nguồn chính thức: https://github.com/nguyennhk04work-prog/Football-Simulation-Game
- Giai đoạn: Tiền sản xuất
- Nền tảng định hướng: PC
- Kiểu chơi đã duyệt: ngoại tuyến là nền tảng
- Ngôn ngữ chính: tiếng Việt

## 2. Quyết định đã duyệt
Xem đầy đủ tại [Sổ đăng ký quyết định](SO_DANG_KY_QUYET_DINH.md). Các điểm chính:
- Game bóng đá 3D mô phỏng chân thực trên PC.
- Phần lõi chơi và lưu cục bộ, không bắt buộc Internet.
- Có mùa thẻ cầu thủ và huấn luyện viên.
- Manager ID ổn định; Manager Season Profile riêng theo mùa giải và nhiệm kỳ.
- Áp dụng quy chế quản lý ba lớp: Project ChatGPT, tài liệu chuẩn, GitHub.
- Không tự ý sửa quyết định đã duyệt.
- Tài liệu/danh mục/bản ghi chính thức phải có mã, định nghĩa, phiên bản và trạng thái.

## 3. Đề xuất chưa được duyệt
- Unreal Engine 5.9 cho prototype.
- C++ cho lõi mô phỏng; Blueprint cho lắp ráp, thử nghiệm và trình diễn.
- Các mục tiêu camera, điều khiển, đồ họa và hiệu năng cụ thể.

Không được mô tả các đề xuất này là quyết định chính thức.

## 4. Tình trạng sản phẩm
- Tài liệu nền và quy chế quản lý đã được lưu trong GitHub.
- Có tài liệu so sánh engine và kế hoạch prototype.
- Chưa xác minh project Unreal thực tế đã được tạo trên máy phát triển.
- Chưa có bản build game được xác minh.
- Chưa có prototype bóng/cầu thủ/AI được xác minh.
- Cấu hình PC mới được mô tả chung là cấu hình cao; model CPU/GPU/RAM/SSD chưa được ghi nhận.

## 5. Việc tiếp theo
1. Người dùng xác nhận có dùng Unreal Engine 5.9 làm engine prototype hay không.
2. Ghi nhận cấu hình PC cụ thể.
3. Cài toolchain phù hợp và tạo project C++.
4. Mở, biên dịch và chạy bản đồ trống.
5. Kiểm tra Git LFS, quy tắc bỏ qua file sinh tự động và clone sạch.
6. Bắt đầu prototype sân, camera và một cầu thủ.

## 6. Cách tiếp tục ở cuộc trò chuyện mới
Đọc theo thứ tự:
1. README.md
2. docs/QUY_CHE_QUAN_LY_DU_AN.md
3. docs/BAO_CAO_TRANG_THAI_DU_AN.md
4. docs/SO_DANG_KY_QUYET_DINH.md
5. Tài liệu chuyên môn của hạng mục đang làm.

Trước khi thay đổi nội dung đã duyệt, kiểm tra sổ quyết định và xin phê duyệt.
