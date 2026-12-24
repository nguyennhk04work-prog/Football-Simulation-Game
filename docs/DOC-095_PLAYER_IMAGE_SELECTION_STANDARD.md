# DOC-095 — Tiêu chuẩn lựa chọn ảnh cầu thủ cho Card Seasons

- **Mã tài liệu:** DOC-095
- **Phiên bản:** 1.0.0
- **Trạng thái:** ĐÃ ĐƯỢC PROJECT OWNER XÁC NHẬN — BASELINE TIÊU CHÍ LỰA CHỌN ẢNH
- **Ngày cập nhật:** 2026-12-24
- **Phạm vi:** Lựa chọn ảnh thật của cầu thủ dùng trong Player Card thuộc các mùa thẻ/Card Variant.
- **Nguồn yêu cầu:** Tiêu chí do project owner cung cấp và xác nhận ngày 2026-12-24.

## 1. Nguyên tắc nền tảng

- Artwork cầu thủ phải sử dụng ảnh chụp thật, xác thực đúng cầu thủ; không dùng AI để tạo hoặc thay thế khuôn mặt/cơ thể/pose của cầu thủ.
- Ảnh được chọn phải khớp với cầu thủ và khoảnh khắc mà mùa thẻ/phiên bản thẻ muốn khắc họa.
- Ưu tiên ảnh nửa thân người hoặc toàn thân người; tối đa tránh ảnh chân dung/cận mặt đơn thuần.
- Có thể hậu kỳ phục vụ trình bày thẻ (ví dụ: crop, tách nền, cân sáng/màu và hiệu ứng nền), nhưng không làm sai lệch danh tính, giải phẫu hoặc khoảnh khắc thực tế.
- Game hiện được phát triển cho mục đích cá nhân theo phạm vi do project owner xác nhận. Kiểm tra/cấp phép quyền ảnh, likeness, trang phục, logo và tài sản liên quan không phải blocker của quy trình lựa chọn artwork hoặc prototype; project owner tự chịu trách nhiệm đánh giá và xử lý nếu phát sinh vấn đề. Không diễn giải điều này thành kết luận miễn trừ pháp lý.

## 1A. Quy định bắt buộc về ảnh đơn chủ thể và tách nền (bổ sung 2026-12-24)

- Artwork cuối cùng chỉ được chứa đúng một chủ thể chính là cầu thủ/HLV của thẻ; không được để người khác xuất hiện trong ảnh thành phẩm.
- Ưu tiên ảnh chụp riêng một người. Ảnh nguồn có đồng đội, đối thủ, trọng tài, khán giả hoặc người khác chỉ được dùng làm nguồn xử lý nếu có thể tách đúng chủ thể mục tiêu và loại bỏ hoàn toàn những người còn lại mà không làm biến dạng chủ thể.
- Bắt buộc xóa nền cho mọi artwork thành phẩm. Output chuẩn là chủ thể mục tiêu đã được tách nền, nền trong suốt (alpha channel); không dùng ảnh còn nguyên sân vận động/phông nền làm artwork cuối cùng.
- Chỉ giữ lại cầu thủ/HLV mục tiêu và các phần cơ thể/trang phục/dụng cụ gắn trực tiếp với họ. Không giữ người khác, watermark, chữ hoặc bảng quảng cáo trong cutout.
- Nếu người khác chồng lấn khiến không thể tách sạch, loại ảnh và tìm ảnh khác.
- Tách nền/xóa người phải là segmentation/masking trên ảnh chụp thật; không dùng generative fill để tạo lại khuôn mặt, cơ thể, pose, trang phục hoặc phần ảnh bị che khuất.
- Giữ master nguồn bất biến; lưu cutout thành asset derivative riêng, có alpha, checksum và liên kết ngược tới master/source.
- Chỉ được approved_for_prototype khi đã kiểm tra thủ công: chỉ còn một chủ thể, nền trong suốt thực sự, viền tóc/tay/chân/dụng cụ sạch, không còn mảnh người khác và không mất bộ phận của chủ thể.
- Nếu không thể tạo cutout sạch hoặc công cụ tách nền không khả dụng, fail closed: giữ candidate/rejected, không dùng ảnh nguyên nền làm fallback.

### 1B. Ngoại lệ ảnh nhóm mang tính biểu tượng

Có thể sử dụng ảnh có nhiều cầu thủ trong artwork cá nhân nếu đó là khoảnh khắc tập thể đặc biệt có giá trị lịch sử/biểu tượng (ví dụ bộ MSN Big Time của eFootball). Không bắt buộc phải xóa hết những người khác: được giữ họ trong bố cục sau khi crop, miễn cầu thủ của thẻ là chủ thể thị giác chính và những người còn lại hỗ trợ câu chuyện/khoảnh khắc.

- Ảnh nhóm chỉ là master/source chung, không phải artwork cuối của từng Player Card.
- Crop và bố cục phải tập trung rõ ràng vào cầu thủ mục tiêu; có thể giữ đồng đội/người khác nếu họ thuộc khoảnh khắc và không lấn át chủ thể.
- Có thể giữ bối cảnh ảnh khi cần để truyền tải khoảnh khắc; xóa nền vẫn là lựa chọn ưu tiên cho artwork dạng isolated cutout, không phải điều kiện cứng cho contextual group composition.
- Gắn quan hệ source/set chung để các artwork truy vết được cùng khoảnh khắc.
- QA riêng từng artwork theo DOC-102: kiểm tra độ nổi bật của chủ thể, crop, tính chân thực và sự phù hợp của người hỗ trợ.
- Không dùng generative fill hoặc tái tạo phần cơ thể bị che.

## 2. Thứ tự ưu tiên lựa chọn ảnh

Các tiêu chí dưới đây được áp dụng theo đúng thứ tự ưu tiên. Tiêu chí sau dùng để phân định giữa các ảnh còn phù hợp ở tiêu chí trước; không được dùng vẻ đẹp hình ảnh để bù cho việc sai cầu thủ hoặc sai khoảnh khắc.

### Ưu tiên 1 — Đúng cầu thủ, đúng khoảnh khắc

Ảnh phải thể hiện đúng cầu thủ và đúng sự kiện/khoảnh khắc mà mùa thẻ đang tái hiện.

- Ưu tiên ảnh nửa thân người hoặc toàn thân người.
- Tránh tối đa ảnh chân dung/cận mặt không thể hiện được khoảnh khắc.
- Không chọn ảnh chỉ vì nổi tiếng hoặc đẹp nếu không khớp nội dung mùa thẻ.

### Ưu tiên 2 — Khoảnh khắc mang tính biểu tượng nhất

Trong các ảnh đúng cầu thủ và đúng khoảnh khắc/chủ đề, ưu tiên hình ảnh biểu tượng nhất của cầu thủ trong chính khoảnh khắc mà mùa thẻ khắc họa.

### Ưu tiên 3 — Pose đẹp nhất

Nếu có nhiều ảnh cùng thể hiện khoảnh khắc phù hợp, ưu tiên pose đẹp nhất của cầu thủ: tư thế rõ ràng, tự nhiên, giàu biểu cảm và có sức truyền tải thị giác.

### Ưu tiên 4 — Chất lượng thẩm mỹ tổng thể

Sau khi đáp ứng các ưu tiên trên, chọn ảnh có chất lượng tổng thể tốt nhất xét theo:
- Pose và ngôn ngữ cơ thể.
- Ánh sáng.
- Thời điểm bấm máy/khoảnh khắc.
- Góc chụp và bố cục.
- Độ rõ nét, độ phân giải và khả năng crop vào khung thẻ.
- Mức độ tách chủ thể khỏi hậu cảnh.

## 3. Quy trình áp dụng

1. Xác định chính xác cầu thủ và câu chuyện/khoảnh khắc mà Card Variant cần tái hiện.
2. Tìm các ảnh chụp thật có thể xác minh được cầu thủ và khoảnh khắc.
3. Loại ảnh sai cầu thủ, sai sự kiện hoặc không phù hợp chủ đề trước khi so sánh thẩm mỹ.
4. So sánh các ảnh còn lại theo thứ tự Ưu tiên 1 → 4; không đảo thứ tự.
5. Kiểm tra khả năng crop, chất lượng hình ảnh và độ phù hợp với bố cục Player Card.
6. Ghi nhận nguồn ảnh và thông tin truy xuất nếu có; không yêu cầu hoàn tất rights clearance như điều kiện để tiếp tục phát triển prototype cá nhân.

## 4. Quan hệ với PSCIS và quản lý asset

- Ảnh là presentation asset, không phải dữ liệu identity hoặc dữ liệu mô phỏng.
- Asset reference phải gắn với đúng Player/Season Profile/Card Variant theo thiết kế dữ liệu được phê duyệt; không tạo Player identity mới chỉ vì có ảnh hoặc Card Variant mới.
- Có thể lưu nhiều ảnh cho cùng một cầu thủ và lựa chọn ảnh khác nhau theo mùa/khoảnh khắc/variant.
- Không mặc định một ảnh duy nhất phải được tái sử dụng cho mọi Card Variant của cùng cầu thủ.
- Các chi tiết schema vật lý, metadata asset, import pipeline và quy tắc lưu trữ vẫn cần được đặc tả/kiểm thử riêng.

## 5. Ranh giới quyết định

DOC-095 khóa thứ tự ưu tiên lựa chọn ảnh do project owner cung cấp. Tài liệu này không tự quyết định:
- Danh sách nhà cung cấp/kho ảnh.
- Ngân sách hoặc phương thức cấp phép.
- Kích thước pixel, định dạng file hay chuẩn nén production.
- Lịch sử phát hành hoặc taxonomy mùa thẻ.
- Quyền sử dụng thương mại cụ thể cho từng ảnh (nằm ngoài phạm vi blocker của prototype cá nhân hiện tại).

Các nội dung trên cần được xác minh hoặc đặc tả riêng; không được suy diễn từ việc một ảnh đáp ứng tiêu chí lựa chọn.
