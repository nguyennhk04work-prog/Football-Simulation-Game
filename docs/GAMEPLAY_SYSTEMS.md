<!-- DOC-002 | Các hệ thống lối chơi | Phiên bản 1.0.2 | ĐỀ XUẤT | Cập nhật 2026-12-22. Trạng thái quyết định cụ thể theo sổ QLDA-002. -->

# Gameplay Systems — Baseline

Đây là thiết kế nền, chưa phải thông số cuối cùng.

## Match Simulation
Trận đấu là tương tác giữa trạng thái bóng, cầu thủ, tổ chức hai đội, quyết định chiến thuật, luật, thời gian, tỷ số và sự kiện. Simulation là nguồn sự thật cho diễn biến; animation/presentation chỉ thể hiện trạng thái.

## Ball & Physical Interaction
Prototype bóng lăn, nảy, bay, giảm tốc; đỡ bước một, chuyền, sút, đánh đầu, phá bóng; tương tác bóng–cầu thủ/mặt sân; va chạm và tranh chấp. Thông số cần kiểm thử lặp lại, không chỉ tinh chỉnh cho vài pha đẹp.

## Player Movement & Control
Phân biệt di chuyển có/không bóng, tăng/giảm tốc, đổi hướng, xoay thân, thăng bằng, tì đè và phục hồi sau va chạm. Thể lực ảnh hưởng khả năng thực thi. Input người chơi và AI nên dùng chung nền vận động.

## Player Decision AI
Chu trình: nhận thức tình huống → đánh giá theo vai trò/kỹ năng/thể lực/chiến thuật → chọn hành động → thực thi → đánh giá lại. AI không được biết trước thông tin mà cầu thủ không thể hợp lý nhận biết.

## Team AI & Tactical Organization
Bao gồm sơ đồ, vị trí tham chiếu, cự ly tuyến, chiều rộng/chiều sâu, build-up, lựa chọn chuyền, pressing (thời điểm/cường độ/khu vực/bọc lót), defensive block và chuyển trạng thái. Chỉ đạo phải tạo khác biệt quan sát được.

## Manager Card & Manager Season Profile
**Confirmed:** mỗi HLV có Manager ID ổn định xuyên sự nghiệp. Mỗi mùa giải và mỗi nhiệm kỳ dẫn dắt CLB có Manager Season Profile riêng, phản ánh đúng triết lý và cách tổ chức đội bóng ở giai đoạn đó.

Profile có thể mô tả triết lý, sơ đồ ưa dùng, build-up, pressing, khối phòng ngự, chuyển trạng thái, phân công vai trò và điều chỉnh theo bối cảnh trận. Thẻ HLV là lớp chiến thuật/tổ chức đội bóng, không đơn thuần cộng chỉ số: tác động đến sơ đồ, build-up, pressing, defensive block và hành vi phối hợp.

Phải tách năng lực cầu thủ (chất lượng thực thi), hệ thống HLV (cách tổ chức/ra quyết định) và tình huống thực tế (điều kiện pha bóng).

## Player Seasonal Cards
Có mùa thẻ cầu thủ song song với HLV. Player ID dài hạn tách khỏi profile/thẻ theo mùa. Cấu trúc chi tiết và quy tắc tiến triển cần đặc tả sau.

## Goalkeeper
Thủ môn là AI chuyên biệt: định vị, đánh giá bắt/đấm/đổ/lao ra/giữ vị trí, phản ứng bóng bổng, phối hợp hàng thủ và phân phối bóng.

## Rules & Refereeing
Subsystem riêng cho bóng trong/ngoài cuộc, bàn thắng, việt vị, phạm lỗi, thẻ, phạt đền, đá phạt, phạt góc, ném biên và bù giờ.

## Presentation
Camera, âm thanh, bình luận, UI và animation phải phản ánh trạng thái mô phỏng, không thay đổi logic kết quả.

## Player DNA và Contextual Advantage
Tham chiếu DOC-011: chín nhóm thuộc tính là taxonomy đề xuất; sở trường/đặc tính ẩn có cấp Đồng/Bạc/Vàng và chỉ kích hoạt theo ngữ cảnh. Lợi thế phải được giải thích bằng thuộc tính, tư thế, không gian, áp lực và điều kiện pha bóng, không phải bonus cố định chỉ dựa trên vóc dáng.

## Perception-first Player AI
Tham chiếu DOC-012: AI chỉ hành động trên thông tin quan sát được/hợp lệ; có scan trước khi nhận bóng, bộ nhớ tình huống, ước lượng, quyết định và thực thi. Sai số nhận thức, dự đoán, lựa chọn và thực thi được mô hình hóa riêng; AI có thể mắc lỗi có nguyên nhân.

## Card Economy và Events
Tham chiếu DOC-013 cho Box Draw, Pity, Match GP, Event Tokens, Scout Fragments, OVR và Mini Color. Đây là thiết kế đề xuất; không đưa vào build trước khi được duyệt và cân bằng.
