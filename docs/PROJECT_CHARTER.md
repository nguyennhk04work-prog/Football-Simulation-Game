<!-- DOC-001 | Điều lệ dự án | Phiên bản 1.0.1 | ĐỀ XUẤT | Cập nhật 2026-12-22. Trạng thái quyết định cụ thể theo sổ QLDA-002. -->

# Project Charter

## Tầm nhìn
Game bóng đá 3D trên PC, tập trung vào cảm giác điều khiển hợp lý, hành vi cầu thủ có logic, chiến thuật có tác động thực chất và thế giới bóng đá liên tục qua nhiều mùa. Trận đấu phải vận hành như hệ thống: nhận biết tình huống, lựa chọn hành động, phối hợp, phản ứng và chịu ảnh hưởng từ thể lực, kỹ năng, vai trò, chiến thuật.

## Mục tiêu cốt lõi
1. Mô phỏng bóng, cầu thủ, va chạm, di chuyển, AI, thủ môn và luật thi đấu nhất quán.
2. Chiến thuật thể hiện trên sân qua build-up, pressing, phòng ngự và chuyển trạng thái.
3. Cầu thủ/HLV có định danh dài hạn; profile mùa phản ánh từng giai đoạn.
4. Quản lý đội bóng, vai trò, phát triển nhân sự và mùa giải gắn với trận đấu.
5. Phần lõi chơi offline, lưu cục bộ.

## Đã xác định
- Nền tảng ban đầu: PC; game bóng đá 3D mô phỏng.
- Chơi offline, save cục bộ.
- Mùa thẻ cho cả cầu thủ và HLV.
- Manager ID ổn định; Manager Season Profile riêng theo mùa giải và nhiệm kỳ dẫn dắt CLB.

## Chưa chốt
Engine; camera và điều khiển; phạm vi chế độ chơi đầu tiên; dữ liệu/bản quyền; cấu hình PC; pipeline animation, âm thanh và asset 3D.

## Nguyên tắc thiết kế
- **Simulation before presentation:** animation thể hiện trạng thái mô phỏng, không quyết định kết quả.
- **Skill != tactics:** kỹ năng quyết định chất lượng thực thi; chiến thuật định hình lựa chọn và tổ chức.
- **Temporal data:** không ghi đè lịch sử nhân vật bằng profile mùa mới.
- **Offline-first:** khởi chạy, chơi và lưu phần lõi không cần mạng; tính năng online tương lai phải tách biệt.
- **Evidence-driven:** prototype nhỏ để kiểm chứng bóng, chuyển động, AI và hiệu năng.

## Tiêu chí thành công prototype
Chơi được trận thử từ đầu đến cuối; di chuyển, nhận/chuyền/sút/tranh chấp nhất quán; AI đồng đội/đối thủ có quyết định cơ bản; thay đổi chiến thuật làm thay đổi hành vi quan sát được; chạy offline và lưu/tải được; hiệu năng được đo trên cấu hình mục tiêu.

## Ngoài phạm vi mặc định
Multiplayer online, live-service bắt buộc, cloud save, cửa hàng online, esports server và bản quyền chính thức chưa phải cam kết.

## Quản trị yêu cầu
Áp dụng quy chế QLDA-001 tại [Quy chế quản lý dự án](QUY_CHE_QUAN_LY_DU_AN.md). Người dùng là người phê duyệt cuối cùng. Đề xuất không tự trở thành quyết định. Mọi thay đổi đối với nội dung đã duyệt phải có đề xuất sửa đổi và được xác nhận trước khi cập nhật.

Trạng thái quản lý chuẩn: ĐỀ XUẤT, ĐÃ DUYỆT, ĐANG THỰC HIỆN, ĐÃ XÁC MINH, TẠM HOÃN, ĐÃ THAY THẾ, ĐÃ HỦY, CHƯA QUYẾT ĐỊNH.

Mọi tài liệu, danh mục, đặc tả, quy chuẩn và bản ghi chính thức phải có mã định danh, định nghĩa, phiên bản và trạng thái. Tiếng Việt là ngôn ngữ chính. GitHub là kho lưu trữ chính thức; báo cáo trạng thái và sổ đăng ký quyết định là điểm tra cứu khi mở phiên làm việc mới.