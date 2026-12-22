# QLDA-004 — Báo cáo trạng thái dự án

- **Mã tài liệu:** QLDA-004
- **Phiên bản:** 1.0.3
- **Trạng thái:** ĐÃ XÁC MINH tại thời điểm 2026-12-22
- **Ngày cập nhật:** 2026-12-22
- **Mục đích:** Điểm bắt đầu nhanh cho mọi cuộc trò chuyện và phiên làm việc mới.

## 1. Danh tính dự án
- Tên: Football Simulation Game
- Kho mã nguồn chính thức: https://github.com/nguyennhk04work-prog/Football-Simulation-Game
- Nhánh mặc định đã kiểm tra: main
- Giai đoạn: Tiền sản xuất
- Nền tảng định hướng: PC
- Kiểu chơi đã duyệt: ngoại tuyến là nền tảng
- Ngôn ngữ chính: tiếng Việt

## 2. Quyết định đã duyệt
Xem đầy đủ tại [Sổ đăng ký quyết định](SO_DANG_KY_QUYET_DINH.md):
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

Không được mô tả các đề xuất này là quyết định chính thức. Issue #1 chuẩn bị môi trường prototype cũng không thay thế việc người dùng phê duyệt engine.

## 4. Tình trạng sản phẩm đã kiểm tra
- Repository có README, cấu hình Git/Git LFS và các tài liệu nền trong docs/.
- Đã có danh mục tài liệu DOC-009 và báo cáo rà soát DOC-010.
- Đã bổ sung mã và siêu dữ liệu cho tám tài liệu nền DOC-001 đến DOC-008.
- Chưa tìm thấy trong danh sách tệp gốc project Unreal (.uproject), thư mục Source/ hoặc Content/ của game.
- Chưa có bản build game được xác minh.
- Chưa có prototype bóng/cầu thủ/AI hoặc kết quả benchmark được xác minh.
- Cấu hình PC mới được mô tả chung là cấu hình cao; model CPU/GPU/RAM/SSD chưa được ghi nhận.

## 5. Phạm vi rà soát nhiều cuộc trò chuyện
Đã rà soát repository và phần ngữ cảnh hội thoại hiện có. Không thể khẳng định đã đọc toàn bộ hai cuộc trò chuyện khác chỉ dựa trên việc chúng thuộc cùng Project. Những quyết định chỉ tồn tại trong lịch sử hai cuộc trò chuyện nhưng chưa được đưa vào ngữ cảnh hoặc tài liệu vẫn có thể chưa được hợp nhất. Xem [Báo cáo rà soát và hợp nhất](BAO_CAO_RA_SOAT_HOP_NHAT.md).

## 6. Việc tiếp theo
1. Đưa nội dung hoặc bản xuất của hai cuộc trò chuyện còn lại vào phạm vi có thể truy cập để đối chiếu.
2. Người dùng xác nhận có dùng Unreal Engine 5.9 làm engine prototype hay không.
3. Ghi nhận cấu hình PC cụ thể.
4. Cài toolchain phù hợp và tạo project C++ nếu engine được duyệt.
5. Mở, biên dịch và chạy bản đồ trống.
6. Kiểm tra Git LFS, quy tắc bỏ qua file sinh tự động và clone sạch.
7. Bắt đầu prototype sân, camera và một cầu thủ.

## 7. Cách tiếp tục ở cuộc trò chuyện mới
Đọc theo thứ tự:
1. README.md
2. docs/QUY_CHE_QUAN_LY_DU_AN.md
3. docs/BAO_CAO_TRANG_THAI_DU_AN.md
4. docs/SO_DANG_KY_QUYET_DINH.md
5. docs/DANH_MUC_TAI_LIEU.md
6. Báo cáo rà soát và tài liệu chuyên môn của hạng mục đang làm.

Trước khi thay đổi nội dung đã duyệt, kiểm tra sổ quyết định và xin phê duyệt.


## 8. Lộ trình thiết kế vừa hợp nhất
Đã tiếp nhận bản lộ trình 10 giai đoạn, PSCIS, Player DNA, AI nhận thức, Box Draw và kinh tế cày chay. Chi tiết nằm trong DOC-005 và DOC-011 đến DOC-013. Các DEC-014 đến DEC-026 hiện là ĐỀ XUẤT, chưa được duyệt.

**Ưu tiên thiết kế kế tiếp được đề xuất:** hoàn thiện bộ máy AI nhận thức và từ điển chỉ số. Chưa tiến hành chấm chỉ số cầu thủ hoặc gán DNA trước khi xác minh danh tính, mùa, CLB và nguồn dữ liệu.

**Tài sản dữ liệu người dùng báo cáo:** bộ danh mục 16 sheet, workbook SS 26/27 và danh sách 25 cầu thủ mục tiêu. Chưa xác minh tệp trong repository; cần đưa tệp vào Project hoặc GitHub để kiểm tra trước khi coi là dữ liệu chính thức.


## 9. Trạng thái hiện hành sau khi đối chiếu nguồn — 2026-12-22

### Quyết định và phạm vi
- Q-001 đến Q-007 trong AUD-001 đã được người dùng duyệt; DOC-015 v0.1.7 là baseline khái niệm.
- DEC-011, DEC-012 và DEC-014 đến DEC-026 đã được duyệt theo QLDA-002 v1.0.2; DEC-013 vẫn chờ prototype.
- 5 giải ưu tiên SS 26/27: Premier League, La Liga, Bundesliga, Serie A, Ligue 1.
- Unreal Engine 5.9/C++/Blueprint/Motion Matching được duyệt cho thử nghiệm prototype; Unity dự phòng. Engine sản phẩm cuối chưa khóa.

### AUD-002 và workbook
- Workbook AUD-002 V2.1 trong Project có 39 sheet; 88 thuộc tính nguồn, 88 ID mapping, ma trận truy vết subsystem và sheet đối chiếu.
- 88/88 mapping logic; 22/22 fixture logic tham chiếu theo workbook; 0/88 thực nghiệm.
- Chưa có physical schema/DDL, DB integration, migration/import production; runtime binding chưa bật; OVR/G10 khóa.
- Workbook chưa được commit nhị phân lên GitHub tại thời điểm báo cáo này.

### Sản phẩm và kiểm chứng
- Repository vẫn ở giai đoạn tiền sản xuất. Chưa xác minh project game/build/prototype hoặc benchmark chạy được.
- Baseline khái niệm dữ liệu đã được duyệt không đồng nghĩa schema vật lý đã nghiệm thu.
- Dữ liệu cầu thủ mùa 2026/27 và quyền sử dụng nguồn/likeness vẫn cần xác minh theo từng giá trị.

### Ưu tiên tiếp theo
1. Review nghiệp vụ DOC-016 và workbook V2.1: định nghĩa thao tác, phân lớp, ranh giới thuộc tính và phép đo.
2. Thiết kế physical schema DB V1 từ DOC-004/DOC-016, giữ versioning, provenance, constraint và migration.
3. Xây validator/import test và DB integration test bằng dữ liệu mẫu có nhãn SAMPLE.
4. Sau khi nền dữ liệu qua cổng kiểm thử, triển khai prototype vật lý/chuyển động theo DEC-026; chưa mở OVR/G10.
