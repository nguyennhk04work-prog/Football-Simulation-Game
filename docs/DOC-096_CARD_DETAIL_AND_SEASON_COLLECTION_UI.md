# DOC-096 — Đặc tả Card Detail và Season Collection UI

- **Mã tài liệu:** DOC-096
- **Phiên bản:** 1.0.0
- **Trạng thái:** ĐẶC TẢ UX/UI BASELINE — CHƯA PHẢI IMPLEMENTATION
- **Ngày cập nhật:** 2026-12-24
- **Phạm vi:** Màn hình chi tiết thẻ và bộ sưu tập mùa thẻ cho Player Card và Manager Card.
- **Phụ thuộc:** PSCIS; DOC-095 Player Image Selection Standard; các quyết định kinh tế và gameplay đã được phê duyệt.

## 1. Mục tiêu và ranh giới

Thiết kế hai trải nghiệm liên kết:
1. **Season Collection:** giúp người chơi duyệt, tìm, lọc và quản lý các Card Inventory đang sở hữu cũng như các Card Variant có thể khám phá.
2. **Card Detail:** trình bày đầy đủ danh tính, mùa/variant, hình ảnh, thuộc tính hoặc triết lý HLV và trạng thái sở hữu của một thẻ.

UI chỉ trình bày và gửi yêu cầu tới application/domain services. UI không tự tính OVR, thuộc tính, hiệu quả chiến thuật, kết quả mô phỏng, quyền sở hữu hoặc phần thưởng. Những dữ liệu này phải đến từ nguồn domain/application có thẩm quyền.

Đây là đặc tả UX/UI và trạng thái sản phẩm; không tuyên bố đã có Unreal Widget, asset production, backend hay runtime integration.

## 2. Nguyên tắc trải nghiệm

- Ưu tiên nhận diện cầu thủ/HLV và artwork trước trang trí.
- Thông tin quan trọng phải đọc được ở kích thước màn hình mục tiêu và thumbnail.
- Player Card và Manager Card có cùng hệ thống điều hướng nhưng nội dung chi tiết khác nhau.
- Phân biệt rõ thẻ đang sở hữu, variant chưa sở hữu, variant chưa phát hành và dữ liệu không khả dụng.
- Không dùng trạng thái chưa sở hữu để ngụ ý người chơi có thể mua bằng tiền thật.
- Không tạo áp lực giả bằng timer, năng lượng, scarcity hoặc CTA không được hệ thống nghiệp vụ hỗ trợ.
- Offline-first: các màn hình phải thể hiện được dữ liệu local đã lưu; trạng thái chưa đồng bộ (nếu có) phải được trình bày minh bạch.
- Hỗ trợ điều khiển bằng gamepad/keyboard và focus state, không chỉ thao tác chuột.

## 3. Season Collection — cấu trúc màn hình

### 3.1 Header và điều hướng

- Tên khu vực: Collection / Bộ sưu tập.
- Chuyển tab: All, Players, Managers.
- Bộ lọc mùa/series.
- Hiển thị tổng số thẻ sở hữu và số lượng trong phạm vi bộ lọc, lấy từ dữ liệu thật.
- Không hiển thị tài nguyên hoặc số dư giả lập.

### 3.2 Grid thẻ

Mỗi tile tối thiểu gồm:
- Artwork/portrait đã được chọn theo DOC-095.
- Tên hiển thị.
- OVR và position đối với Player Card; vai trò/định danh phù hợp đối với Manager Card.
- Season/series mark.
- Trạng thái sở hữu rõ ràng.

Quy tắc:
- Thẻ sở hữu lấy từ Card Inventory gắn với SaveProfile hiện hành.
- Card Variant chưa sở hữu phải được thể hiện là catalog/discovery entry, không được giả thành inventory.
- Không suy ra quyền sở hữu từ việc variant tồn tại.
- Không tạo tile trùng chỉ vì cùng một Card Variant được tham chiếu bởi nhiều nơi; inventory instances và variant catalog phải được phân biệt.
- Nếu người chơi sở hữu nhiều inventory instance của cùng variant, hiển thị số lượng/duplicate indicator theo dữ liệu thực, nhưng không tự gộp hoặc xóa instance.

### 3.3 Bộ lọc và sắp xếp

Bộ lọc được phép khi dữ liệu nguồn có trường tương ứng:
- Player / Manager.
- Season.
- Series / Card Variant family.
- Position (Player).
- Club/national team nếu dữ liệu và quyền sử dụng cho phép.
- Owned / Not owned / unavailable.
- OVR range chỉ áp dụng Player Card và chỉ khi OVR đã được domain cung cấp.

Sắp xếp:
- Recently acquired (theo thời điểm inventory acquisition có thật).
- Name.
- OVR (Player only).
- Season/series.
- Default/relevance.

Không tự tạo timestamp, rank hoặc giá trị OVR để lấp dữ liệu thiếu. Khi thiếu dữ liệu, ẩn lựa chọn tương ứng hoặc đặt trạng thái unavailable.

### 3.4 Search, empty và error states

- Search theo tên cầu thủ/HLV và tên variant nếu có.
- Empty state phải phân biệt: collection trống; không có kết quả lọc; dữ liệu catalog chưa khả dụng.
- Error state phải giữ nguyên bộ lọc và cho phép thử lại.
- Offline state không được giả vờ catalog đã đồng bộ; vẫn hiển thị dữ liệu local có sẵn.

## 4. Card Detail — Player Card

### 4.1 Hero artwork

- Dùng ảnh thật, xác thực đúng cầu thủ và đúng khoảnh khắc theo DOC-095.
- Ưu tiên nửa thân hoặc toàn thân; tránh tối đa ảnh chân dung.
- Ảnh là presentation asset, không phải identity source.
- Không dùng AI để tạo hoặc thay thế khuôn mặt, cơ thể hay pose cầu thủ.
- Có thể tách nền/crop/cân sáng màu/hậu kỳ không làm sai lệch khoảnh khắc và nhận dạng.
- Bảo toàn khoảng trống để khung UI không che mặt, bóng hoặc hành động quan trọng.

### 4.2 Thông tin

- Player identity: tên và định danh hiển thị.
- Season Profile liên quan.
- Card Variant: series, season, variant label.
- OVR, position và attributes chỉ đọc từ domain/application response.
- Specialty/foot/traits chỉ hiển thị khi có dữ liệu được xác nhận.
- Inventory ownership state và số lượng instance lấy từ SaveProfile hiện hành.

### 4.3 Attribute presentation

- Chỉ hiển thị thuộc tính được phép công bố cho người chơi.
- Không tự tính hoặc nội suy thuộc tính ở presentation layer.
- Không tự quy đổi thuộc tính thành OVR.
- Nhóm chỉ số và thứ tự trình bày phải theo dictionary/contract có thẩm quyền.
- Missing, hidden hoặc not-assessed values phải có trạng thái riêng; không thay bằng 0.

## 5. Card Detail — Manager Card

Manager Detail phải thể hiện tactical identity thay vì sao chép giao diện Player Card.

Các nhóm nội dung có thể hiển thị khi có dữ liệu:
- Manager identity và ảnh thật/quyền sử dụng đã xác minh.
- Manager Season Profile.
- Tactical philosophy.
- Preferred/available formations.
- Build-up approach.
- Pressing approach.
- Defensive block.
- Transition.
- Team organization.

Không hiển thị một sơ đồ hoặc triết lý như thuộc tính cố định của identity HLV nếu dữ liệu thuộc Season Profile. Không tự gán bonus gameplay từ phong cách chiến thuật. Hiệu quả thực tế phải do simulation/domain quyết định.

## 6. Ownership và duplicate states

UI cần phân biệt tối thiểu:
- **Owned:** có Card Inventory hợp lệ trong SaveProfile hiện hành.
- **Not owned:** variant được catalog cung cấp nhưng không có inventory instance tương ứng.
- **Multiple copies:** có nhiều inventory instance; số lượng lấy từ dữ liệu thật.
- **Unavailable:** dữ liệu variant/asset không khả dụng hoặc bị giới hạn.
- **Unknown/loading:** trạng thái chưa xác định; không được hiển thị thành Not owned.

Card Inventory là instance sở hữu; Card Variant là mẫu phát hành. Không xóa, hợp nhất hoặc biến đổi inventory instance chỉ bằng hành vi hiển thị UI. Duplicate handling, exchange, release hoặc consume chỉ được cung cấp khi có domain command và luật nghiệp vụ được phê duyệt.

## 7. Card comparison

- Cho phép so sánh hai Player Card nếu domain cung cấp dữ liệu tương thích.
- So sánh cùng thuộc tính, cùng measurement/definition version và cùng semantics.
- Không so sánh trực tiếp Player Card với Manager Card.
- Không coi hai Season Profile khác nhau là cùng một mẫu năng lực nếu domain chưa định nghĩa phép so sánh.
- Chênh lệch chỉ là trình bày dữ liệu, không phải phép tính gameplay mới.
- Manager comparison (nếu bổ sung sau) phải so sánh tactical dimensions có định nghĩa tương thích, không quy về một OVR giả.

## 8. Navigation và actions

Các hành động có thể được cung cấp khi hệ thống domain hỗ trợ:
- Open card detail.
- Return to collection.
- Compare.
- Pin/favorite (nếu có persistence contract).
- View season/series information.
- View manager tactical profile.

Các hành động thay đổi trạng thái sở hữu hoặc tài nguyên không nằm trong phạm vi DOC-096 và không được dựng nút giả. Không thêm Sell, Exchange, Upgrade, Release, Draw hoặc Purchase nếu chưa có command, validation và quyết định kinh tế tương ứng.

## 9. Responsive, accessibility và presentation

- Grid có breakpoint theo vùng hiển thị và input mode; số cột là presentation configuration, không phải luật gameplay.
- Detail layout ưu tiên artwork + thông tin chính; màn hình nhỏ chuyển sang bố cục dọc.
- Text scale, contrast, focus indicator và controller navigation phải được hỗ trợ.
- Motion/particle effects có reduced-motion hoặc low-effects fallback.
- Card readability không phụ thuộc riêng vào màu sắc; trạng thái cần icon/label bổ trợ.
- Asset loading phải có placeholder không gây nhầm với ảnh thật.
- Không để animation cản trở thao tác hoặc đọc thông tin.

## 10. Data contract và kiến trúc

Presentation nhận read model/view model đã được application layer tổng hợp từ:
- Player/Manager identity.
- Player Season Profile/Manager Season Profile.
- Card Variant.
- Card Inventory.
- Asset reference và asset availability metadata.
- SaveProfile context.

Presentation không tự truy vấn trực tiếp persistence schema, không tự tạo quan hệ PSCIS và không tự suy diễn identity từ tên/ảnh.

Các command ghi dữ liệu (favorite, pin hoặc hành động khác nếu được duyệt) phải đi qua application/domain boundary và xử lý lỗi minh bạch. Không cho UI mutate domain objects trực tiếp.

## 11. Acceptance criteria cho UX/UI review

1. Người dùng phân biệt được Player và Manager collection.
2. Người dùng phân biệt được Card Variant với Card Inventory.
3. Owned/Not owned/Unknown không thể bị nhầm lẫn.
4. Ảnh cầu thủ đáp ứng DOC-095 và không bị crop che mất khoảnh khắc chủ đạo.
5. Manager Detail thể hiện tactical identity, không giả làm Player Card.
6. Không có OVR/attribute/bonus tự tính ở UI.
7. Filter/sort không tạo dữ liệu giả khi trường nguồn thiếu.
8. Duplicate instances không bị tự gộp hoặc xóa.
9. Offline/error/empty/loading states được thiết kế rõ.
10. Keyboard/gamepad focus và reduced-motion fallback được xem xét.
11. Không có CTA kinh tế/gameplay chưa được phê duyệt.
12. Mọi thông tin hiển thị có nguồn dữ liệu xác định.

## 12. Ngoài phạm vi và việc cần đặc tả tiếp

Chưa khóa:
- Kích thước pixel, tỷ lệ card và breakpoint production cuối cùng.
- Typography, spacing, icon token và color token chính thức.
- Unreal UMG widget hierarchy và asset import pipeline.
- Persistence schema và API/view-model implementation.
- Quy tắc favorite/pin persistence.
- Duplicate conversion/exchange/release.
- Kinh tế Box Draw, acquisition và progression.
- Localization và accessibility validation thực nghiệm.

Các nội dung này cần thiết kế/kiểm chứng riêng. DOC-096 không tự phê duyệt luật gameplay hoặc economy.
