# DOC-097 — Production Card Design System V1

- **Mã tài liệu:** DOC-097
- **Phiên bản:** 1.0.0
- **Trạng thái:** PRODUCTION DESIGN BASELINE — TOKEN VALUES LÀ ĐỀ XUẤT, CHỜ VISUAL QA VÀ ENGINE VALIDATION
- **Ngày:** 2026-12-24
- **Phạm vi:** Hệ thống thiết kế Player Card, Manager Card và các presentation surface liên quan trong Card Seasons.
- **Phụ thuộc:** PSCIS; DOC-095; DOC-096; các quyết định gameplay/economy đã được duyệt.

## 1. Mục tiêu

Tạo một hệ thống thiết kế có thể mở rộng qua nhiều mùa/series mà không phải thiết kế lại từ đầu. Một bộ khung chung đảm bảo nhận diện, khả năng đọc, tính nhất quán và khả năng triển khai; các lớp theme chỉ thay đổi phần presentation được cho phép.

DOC-097 là design specification. Nó không chứng minh rằng production assets, Unreal UMG widgets, material shaders, animation blueprint hay import pipeline đã được triển khai.

## 2. Design principles

1. **Football-first:** cầu thủ/HLV và khoảnh khắc/triết lý là trọng tâm; frame và hiệu ứng không lấn át nội dung.
2. **Readable at every scale:** tên, OVR/vai trò, vị trí và series phải đọc được ở card tile lẫn detail.
3. **Evidence-led artwork:** mọi ảnh cầu thủ tuân DOC-095; không dùng ảnh AI tạo hoặc thay thế cầu thủ.
4. **PSCIS-safe:** card visual là projection của identity/profile/variant/inventory; không trở thành nguồn dữ liệu chuẩn.
5. **Theme without gameplay implication:** màu, ánh sáng, animation, frame tier không tự biểu thị gameplay strength nếu không có quy ước được duyệt.
6. **Accessible by design:** không truyền tải trạng thái chỉ bằng màu; hỗ trợ focus, text scale, reduced motion và low-effects.
7. **Reusable, not repetitive:** cùng grammar, khác biệt có chủ đích giữa series và giữa Player/Manager.

## 3. Card geometry và layout grid

### 3.1 Aspect ratio

- Card portrait master target: **2:3** (width:height) làm tỷ lệ thiết kế cơ sở.
- Các thumbnail có thể crop từ master theo container, nhưng không được kéo giãn artwork hoặc frame.
- Detail hero có thể dùng bố cục rộng hơn; không thay đổi tỷ lệ nguồn của card master.
- 2:3 là design target, chưa phải pixel-size/import contract. Pixel dimensions, DPI, texture compression và platform variants cần được xác nhận bằng Unreal target-device profiling.

### 3.2 Safe zones

Chia card thành các vùng logic:
- **Artwork zone:** vùng lớn nhất, ưu tiên mặt, thân người, bóng và hành động chủ đạo.
- **Identity zone:** tên/định danh hiển thị.
- **Performance zone:** OVR + position cho Player; role/identity label cho Manager.
- **Season/series zone:** mùa, series mark, variant mark.
- **Metadata zone:** specialty/traits hoặc tactical signature khi được phép hiển thị.
- **Frame zone:** decorative border, material và effects.

Safe-zone rules:
- Không để typography, badge hoặc frame che mặt, bóng hay điểm tiếp xúc quan trọng.
- Không đặt thông tin thiết yếu sát mép crop.
- Giữ vùng nhận diện đủ tương phản với artwork.
- Crop anchor phải được lưu theo asset/variant metadata; không hardcode một anchor chung cho mọi cầu thủ.
- Nếu crop không thể bảo toàn khoảnh khắc theo DOC-095, asset không đạt.

### 3.3 Layout proportions

Tỷ lệ vùng được hiệu chỉnh qua visual QA, không khóa thành luật dữ liệu. Ưu tiên theo thứ tự: artwork > identity/performance > season mark > decorative frame. Bản mobile/small tile được phép ẩn metadata phụ nhưng không được làm mất identity và season/series recognition.

## 4. Design tokens

Token values dưới đây là **đề xuất khởi điểm cho prototype**, không phải luật gameplay hay brand colors đã được project owner phê duyệt. Tất cả token phải tập trung trong một registry, không rải literal values trong widget.

### 4.1 Color roles

Dùng semantic roles thay vì gắn màu trực tiếp với widget:
- `surface.canvas`: nền ứng dụng.
- `surface.card`: nền card.
- `surface.elevated`: panel nổi.
- `text.primary`, `text.secondary`, `text.disabled`.
- `border.default`, `border.focus`.
- `state.owned`, `state.notOwned`, `state.unavailable`, `state.error`.
- `series.<seriesId>.*`: theme series riêng.

Prototype palette direction:
- Canvas: deep navy/near-black.
- Primary text: warm white.
- Secondary text: cool neutral grey.
- Focus: high-contrast cyan/ice-blue.
- Owned: neutral positive indicator; Not owned: neutral outline; Unavailable: muted state.
- Gold/silver/purple/cyan chỉ là theme direction, không đại diện rarity hoặc sức mạnh khi taxonomy chưa được duyệt.

Contrast acceptance:
- Text thông thường hướng tới WCAG 2.2 AA contrast 4.5:1.
- Text lớn và component boundary hướng tới tối thiểu 3:1.
- Kiểm tra thực tế trên artwork sáng/tối, không chỉ trên nền trơn.

### 4.2 Typography

Tạo semantic text styles:
- `display.cardRating`
- `display.cardName`
- `label.position`
- `label.series`
- `body.attributeName`
- `body.attributeValue`
- `caption.metadata`
- `ui.sectionTitle`, `ui.body`, `ui.caption`.

Rules:
- Dùng tối đa hai font families trong cùng một surface.
- Ưu tiên font có đủ Vietnamese diacritics và glyph coverage cho localization.
- OVR có hierarchy cao nhưng không lấn át tên cầu thủ.
- Không dùng condensed display font cho nội dung dài.
- Không encode rarity solely bằng font weight/size.
- Pixel sizes, font files, fallback chain và localization expansion phải được chốt sau target-device test.

### 4.3 Spacing, radius, stroke, elevation

Dùng token scale thống nhất theo đơn vị logical UI:
- Spacing scale đề xuất: 4 / 8 / 12 / 16 / 24 / 32 / 48.
- Radius roles: `radius.small`, `radius.card`, `radius.panel`, `radius.pill`.
- Stroke roles: `stroke.subtle`, `stroke.default`, `stroke.focus`.
- Elevation roles: `elevation.card`, `elevation.modal`.
- Không dùng shadow dày làm phương tiện duy nhất để tách lớp.
- Các con số trên là token candidates; cần kiểm tra DPI, safe area, input mode và scale factor trước khi freeze.

## 5. Player Card template

Bố cục chuẩn:
1. Artwork thật theo DOC-095.
2. OVR và position.
3. Player display name.
4. Season/series identity.
5. Specialty/trait indicators nếu có nguồn domain hợp lệ.
6. Optional club/national team mark khi dữ liệu hiển thị phù hợp; rights clearance không phải blocker của prototype cá nhân.

Rules:
- OVR chỉ hiển thị từ authoritative read model.
- Position không tự suy ra từ artwork hoặc tên.
- Không tự cộng Mini Color hoặc bonus visual vào OVR.
- Không dùng frame tier để thay thế OVR hoặc attribute.
- Không ép một cầu thủ vào một pose cố định; mỗi variant có artwork phù hợp khoảnh khắc riêng.

## 6. Manager Card template

Manager Card dùng cùng outer card grammar nhưng có information hierarchy riêng:
1. Manager artwork/identity, ảnh phù hợp với identity và thiết kế.
2. Manager name.
3. Season Profile / variant identity.
4. Tactical philosophy headline.
5. Formation hoặc tactical signature nếu domain cung cấp.
6. Tactical dimensions: build-up, pressing, defensive block, transition, team organization.

Rules:
- Không hiển thị OVR giả cho Manager.
- Không chuyển tactical philosophy thành một con số tổng hợp nếu chưa có domain contract.
- Không biến formation thành identity bất biến của Manager.
- Không dùng cùng attribute bars của Player Card cho Manager Card.
- HLV không có ảnh đạt tiêu chuẩn thì dùng fallback identity treatment, không tạo ảnh AI giả người thật.

## 7. Series theme system

Theme system tách thành:
- **Core structure:** geometry, hierarchy, spacing, readability.
- **Series skin:** palette, frame material, ornament, background motif.
- **Variant signature:** một dấu hiệu riêng của variant.
- **Artwork:** ảnh thật được quản lý độc lập.

Theme directions hiện có (chưa phải phát hành/taxonomy approval):
- SS 26/27: sapphire / silver.
- TOTS: cyan / turquoise.
- LEG: classic gold / champagne.
- Future Stars: electric purple.
- UCL: midnight blue / starlight.
- WC: tournament-specific theme subject to rights.
- EVT: event-specific theme.

Không mặc định tất cả series đều được phát hành. Tên, logo, giải đấu, trophy, kit và marks có thể được dùng trong prototype cá nhân theo định hướng project owner; không tổ chức licensing review như cổng chặn tiến độ. Nếu phạm vi phân phối thay đổi, project owner sẽ tự đánh giá lại. Không sao chép trade dress/UI của sản phẩm khác.

## 8. Rarity và visual tier

- Visual tier là presentation classification riêng.
- Gameplay balance, OVR và acquisition probability là các hệ thống độc lập.
- Chưa có rarity ladder được duyệt thì không tự tạo Common/Rare/Epic/Legendary hoặc màu sắc hàm ý tỷ lệ rơi.
- Không dùng glow/particle density để ngụ ý card mạnh hơn.
- Khi rarity taxonomy được phê duyệt, map bằng semantic token và metadata; không hardcode theo tên card.

## 9. Iconography

Icon categories:
- Position.
- Footedness.
- Specialty/trait.
- Season/series.
- Ownership state.
- Tactical dimensions cho Manager.

Rules:
- Icon phải có label hoặc accessible name.
- Không tạo icon mới để biểu thị một gameplay effect chưa được định nghĩa.
- Dùng một stroke/fill family thống nhất; tránh trộn nhiều icon styles.
- Icon không thay thế text cho trạng thái quan trọng.
- Logo CLB/giải đấu/liên đoàn không cần rights-clearance gate trong prototype cá nhân; giữ khả năng truy xuất nguồn khi có thể.

## 10. Artwork production and integration workflow

1. **Variant brief:** xác định Player/Manager, Season Profile, Card Variant và khoảnh khắc cần khắc họa.
2. **Candidate research:** tìm ảnh thật, đúng người và đúng sự kiện/khoảnh khắc.
3. **DOC-095 scoring:** đánh giá tuần tự bốn tiêu chí; tiêu chí sau không bù cho lỗi ở tiêu chí trước.
4. **Source note:** ghi URL/nguồn tìm thấy, photographer/agency nếu nhận diện được và ghi chú attribution khi có sẵn; không yêu cầu license dossier hoặc rights gate cho prototype cá nhân.
5. **Selection approval:** lưu candidate được chọn cùng lý do và evidence.
6. **Non-destructive edit:** cutout, crop, exposure/color correction và background treatment; không thay đổi danh tính, cơ thể, pose hoặc sự kiện.
7. **Composition QA:** kiểm tra crop anchor, safe zones, silhouette, hand/limb integrity từ ảnh nguồn và readability.
8. **Asset packaging:** asset ID ổn định, source reference, license metadata, subject/variant mapping, crop focal point, dimensions, color profile, format, checksum và revision.
9. **Import staging:** validate metadata, dimensions, color profile, transparency, file size và duplicate hash trước khi import.
10. **Runtime binding:** chỉ dùng asset reference qua presentation/application read model; không dùng file path hoặc artwork làm identity key.
11. **Regression QA:** kiểm tra card tile, detail, collection, localization, low-effects, memory/performance và missing asset fallback.

AI có thể hỗ trợ tạo frame/background/ornamental effects nếu không vi phạm quyền; tuyệt đối không tạo hoặc thay thế cầu thủ/HLV có thật bằng AI-generated face/body/pose.

## 11. Motion and effects

Motion categories:
- Card reveal.
- Detail transition.
- Focus/selection response.
- Subtle ambient series effect.

Rules:
- Motion phục vụ phản hồi thao tác, không che nội dung.
- Không tự động phát hiệu ứng nặng trong collection grid.
- Không tạo animation lặp liên tục gây mỏi mắt.
- Reduced-motion: tắt parallax, camera shake, looping particles và chuyển động không thiết yếu; thay bằng state transition ngắn hoặc static state.
- Low-effects: tắt bloom/particles/expensive material layers, giữ nguyên contrast và readability.
- Gameplay outcome, OVR, rarity probability không được thay đổi bởi animation.

## 12. Responsive and platform presentation

- Card master artwork không bị kéo giãn.
- Grid columns, card display size và detail layout là presentation configuration.
- Hỗ trợ gamepad/keyboard focus ring và navigation order.
- Touch targets phải đủ lớn theo platform guidelines.
- Safe area, text scale, localization và ultrawide layouts cần kiểm thử trên target devices.
- Không khóa pixel dimensions trước khi có Unreal DPI scaling/import profiling.

## 13. Asset states and fallback

Mỗi asset reference cần state rõ:
- Ready.
- Pending import.
- Missing.
- Unavailable/removed (nếu nguồn không còn truy cập được).
- Unsupported format.
- Load failed.

Fallback:
- Không tự lấy ảnh cầu thủ khác thay thế.
- Không dùng AI-generated likeness.
- Có thể dùng neutral silhouette/series placeholder không gây nhầm là ảnh thật.
- Không chặn prototype chỉ vì thiếu license metadata; asset unavailable/removed phải có fallback rõ ràng.
- Log lỗi bằng asset ID; không đưa đường dẫn nhạy cảm vào UI.

## 14. Quality gates

### Visual QA
- Đúng cầu thủ/HLV, đúng khoảnh khắc và đúng variant.
- DOC-095 pass cho player artwork.
- Artwork không bị crop phá hỏng khoảnh khắc.
- Tên/OVR/position/series đọc được ở các kích thước mục tiêu.
- Player và Manager có hierarchy phù hợp.
- Không nhầm visual tier với gameplay strength.

### Data/architecture QA
- Tất cả hiển thị lấy từ read model có nguồn.
- Không suy ra identity từ tên/ảnh.
- Không tự tính OVR/attributes/tactical effects.
- Không phụ thuộc trực tiếp persistence schema.
- Inventory và Variant được phân biệt.
- Missing/unavailable không bị biến thành zero hoặc not-owned.

### Accessibility/performance QA
- Contrast, focus, keyboard/gamepad và localization được test.
- Reduced-motion/low-effects hoạt động.
- Collection grid không tải đồng thời toàn bộ full-resolution artwork.
- Thumbnail/hero variants có memory budget và streaming policy.
- Target frame-time/memory budgets cần được xác định bằng profiling trên thiết bị mục tiêu; không đặt số giả khi chưa có benchmark.

## 15. Deliverables and open decisions

DOC-097 xác lập design grammar, semantic token roles và workflow. Các deliverables triển khai còn thiếu:
- Token registry machine-readable và Unreal style data asset.
- Final font family/files và licensed asset list.
- Final pixel dimensions, texture formats/compression and mip policy.
- Unreal UMG component/widget hierarchy.
- Material instances và shader cost profile.
- Artwork library, rights ledger và import automation.
- Device-specific memory/frame-time budgets.
- Visual QA reference set và accessibility test report.

Các mục trên chỉ được đánh dấu hoàn thành sau khi có implementation artifact và bằng chứng test/profile. DOC-097 không tự phê duyệt economy, gameplay, rarity, licensing hoặc release calendar.
