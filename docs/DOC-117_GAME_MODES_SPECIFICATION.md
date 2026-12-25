<!-- DOC-117 | Đặc tả chế độ chơi | Phiên bản 1.1.0 | ĐÃ DUYỆT DANH MỤC VÀ THỨ TỰ ƯU TIÊN | 2026-12-25 -->

# DOC-117 — Đặc tả chế độ chơi (Game Modes Specification)

- **Mã tài liệu:** DOC-117
- **Phiên bản:** 1.1.0
- **Trạng thái:** ĐÃ DUYỆT DANH MỤC VÀ THỨ TỰ ƯU TIÊN; CHI TIẾT TỪNG MODE CÒN CHỜ ĐẶC TẢ
- **Ngày:** 2026-12-25
- **Nguồn thẩm quyền:** QLDA-002 / DEC-029.

## 1. Mục đích và ranh giới

Tài liệu này lập bản đồ các chế độ chơi có căn cứ trong repository, phân biệt:
1. Nguyên tắc/khả năng đã được duyệt.
2. Định hướng có trong roadmap nhưng chưa phải mode được duyệt độc lập.
3. Những hạng mục ngoài danh mục đã duyệt.
4. Nội dung chưa đủ bằng chứng.

Danh mục và thứ tự ưu tiên sáu mode đã được Project Owner phê duyệt theo DEC-029. Các mô tả chi tiết ngoài phạm vi đã chốt vẫn là nội dung cần đặc tả, không được tự suy diễn.

## 2. Căn cứ repository đã rà soát

- `docs/PROJECT_CHARTER.md` (DOC-001): PC, 3D football simulation; offline/local save; phạm vi mode đầu tiên còn chưa chốt; online multiplayer và live-service không phải cam kết mặc định.
- `docs/GAMEPLAY_SYSTEMS.md` (DOC-002): mô tả hệ thống trận đấu, AI, chiến thuật, thẻ cầu thủ/HLV, luật và trình bày; không định nghĩa danh mục mode.
- `docs/ROADMAP.md` (DOC-005): Career/Season ở giai đoạn quản lý và mùa giải; đây là roadmap đề xuất, không phải nghiệm thu hoặc quyết định mode độc lập.
- `docs/SO_DANG_KY_QUYET_DINH.md` (QLDA-002): DEC-001/002 xác nhận game PC, lõi offline và local save; DEC-015 xác nhận online đấu bạn bè là khả năng mở rộng, không được làm lõi offline phụ thuộc server.
- `docs/KINH_TE_BOX_DRAW.md` (DOC-013): nguyên tắc kinh tế, Box Draw, tài nguyên và mùa thẻ; đây là hệ thống meta/economy, không tự động là một chế độ chơi.

## 3. Phân loại trạng thái

| Hạng mục | Phân loại hiện tại | Căn cứ / giới hạn |
|---|---|---|
| MyClub Offline | ĐÃ DUYỆT — ƯU TIÊN 1 | DEC-029; xây dựng/sưu tập đội hình và thi đấu với AI khi offline |\n| Offline-first và local save | ĐÃ DUYỆT | DEC-001, DEC-002; là nguyên tắc nền, không phải một mode cụ thể |
| Online với bạn bè | ĐÃ DUYỆT — ƯU TIÊN 5 | DEC-015 và DEC-029; vẫn là mở rộng, không làm lõi offline phụ thuộc server |
| Player / Manager Career | ĐÃ DUYỆT — ƯU TIÊN 4 | DEC-029; roadmap và chi tiết mode tiếp tục được cụ thể hóa |
| Card collection / Box Draw / Events | NGUYÊN TẮC HỆ THỐNG ĐÃ DUYỆT, CHI TIẾT CÒN MỞ | DEC-016/017/022/023; không coi là mode trận đấu |
| National Team gameplay | CHƯA ĐƯỢC DUYỆT LÀ MODE RIÊNG | Dữ liệu đội tuyển không tự động tạo mode riêng |
| Exhibition | ĐÃ DUYỆT — ƯU TIÊN 2 | DEC-029; chi tiết trận giao hữu cần đặc tả |
| Tournament | ĐÃ DUYỆT — ƯU TIÊN 3 | DEC-029; thể thức và quy mô giải cần đặc tả |
| Standalone League mode | CHƯA ĐƯỢC DUYỆT RIÊNG | Không tự suy ra League độc lập từ Tournament hoặc Career |
| Player Career | ĐÃ DUYỆT — THUỘC ƯU TIÊN 4 | DEC-029; gameplay loop cần đặc tả |
| Manager Career | ĐÃ DUYỆT — THUỘC ƯU TIÊN 4 | DEC-029; gameplay loop cần đặc tả |
| Training / Practice | ĐÃ DUYỆT — ƯU TIÊN 6 | DEC-029; bài tập và hệ thống đánh giá cần đặc tả |
| Online ranked PvP | CHƯA CÓ CĂN CỨ | DEC-015 chỉ nói đấu bạn bè; không suy rộng thành ranked matchmaking |
| Online co-op / clubs / esports | CHƯA CÓ CĂN CỨ | Không có quyết định được tìm thấy |

## 4. Phân nhóm mode đã duyệt và hệ thống liên quan

Danh mục sáu mode và thứ tự của chúng đã được duyệt theo DEC-029. Các nhóm dưới đây mô tả cách phân lớp, không thay đổi thứ tự ưu tiên:

### 4.1 Match modes
- **MyClub Offline:** mode ưu tiên số 1; xây dựng/sưu tập đội hình và thi đấu với AI khi offline.
- **Exhibition:** trận đơn lẻ, chọn hai đội và thiết lập trận.
- **Tournament / Cup:** giải đấu loại trực tiếp hoặc thể thức tùy chọn.
- **Standalone League:** chưa được duyệt là mode riêng; không tự suy ra từ Tournament hoặc Career.
- **Training / Practice:** tập điều khiển, kỹ năng và tình huống cố định.

### 4.2 Long-term progression
- **Player Career:** điều khiển một cầu thủ và phát triển sự nghiệp; thuộc hạng mục ưu tiên số 4 theo DEC-029, chi tiết gameplay cần đặc tả.
- **Manager Career:** quản lý CLB qua nhiều mùa; đội hình, chuyển nhượng, hợp đồng, chấn thương, tài chính, lịch và kết quả; thuộc hạng mục ưu tiên số 4 theo DEC-029.
- **Career/Season orchestration:** cần xác định cấu trúc hub, tiến trình và mức độ dùng chung giữa hai hướng sự nghiệp.

### 4.3 Online extension
- **Friend Match:** đấu trực tuyến với bạn bè, là khả năng mở rộng đã duyệt ở cấp nguyên tắc.
- **Ranked PvP / matchmaking / co-op:** không nằm trong phạm vi đã duyệt; cần quyết định mới.

### 4.4 Meta progression (không phải match mode)
- Player/Manager card collection.
- Box Draw và các nguồn tài nguyên.
- Sự kiện theo mùa/lịch sử.
- Inventory và tiến trình sưu tập.

Các hệ thống này có thể cấp nội dung hoặc phần thưởng cho nhiều mode, nhưng không được gộp thành một mode nếu không có vòng lặp gameplay riêng.

## 5. Phân lớp dùng chung

Các mode trận đấu nên tái sử dụng cùng Match Runtime thay vì tạo nhiều bộ mô phỏng độc lập:
- Match setup/configuration.
- Team/line-up selection và eligibility.
- Match simulation, player/team AI, tactics.
- Rules/refereeing, clock, score và match events.
- Match statistics và result summary.
- Rewards/progression adapter (chỉ bật theo mode và quyết định kinh tế).
- Save/load và mode-specific persistence.
- Presentation/UI flow.

Career/Season cần lớp điều phối ngoài trận đấu: competition calendar, standings, squad registration, transfers/contracts/injuries, season progression và save migration. Không đưa các trách nhiệm này vào lõi Match Runtime.

## 6. Các câu hỏi thiết kế còn mở (không làm thay đổi quyết định danh mục)

1. MyClub Offline sẽ mở đầu bằng hub tổng hay đi thẳng vào quản lý đội hình?
2. Flow chọn đội, đội hình và thiết lập trận của Exhibition sẽ như thế nào?
3. Tournament có những thể thức, quy mô và cấu trúc giải nào? (League độc lập chưa được duyệt.)
4. Player Career và Manager Career dùng chung hub/tiến trình hay có flow riêng?
5. Nội dung và lộ trình mở khóa của Training / Practice là gì?
6. Phạm vi phiên bản và kiến trúc kết nối của Online với bạn bè sẽ được xác định thế nào, vẫn bảo đảm offline độc lập?
7. Ranked PvP, co-op và matchmaking công khai không nằm trong phạm vi đã duyệt; chỉ xem xét bằng quyết định mới.
8. Card collection, Events và Box Draw được truy cập từ hub chung hay tích hợp theo từng mode?
9. Mode nào phải hoàn toàn offline; dữ liệu nào được đồng bộ khi online?
10. Thứ tự phát triển và tiêu chí nghiệm thu của từng mode là gì?

## 7. Thứ tự ưu tiên triển khai đã duyệt

Thứ tự sản phẩm phải tuân thủ DEC-029: MyClub Offline → Exhibition → Tournament → Player / Manager Career → Online với bạn bè → Training / Practice. Các nền tảng kỹ thuật dùng chung có thể được xây dựng trước khi cần để hỗ trợ mode đang ưu tiên; không được hiểu đó là đảo thứ tự sản phẩm. Ranked PvP và co-op không nằm trong danh mục đã duyệt.

## 8. Tiêu chí nghiệm thu cho từng mode

Mỗi mode đã được duyệt phải có đặc tả chi tiết gồm:
- Mục tiêu người chơi và core gameplay loop.
- Entry/exit flow, setup và điều kiện kết thúc.
- Các trạng thái, luật và trường hợp biên.
- Dữ liệu đầu vào/đầu ra và quyền sở hữu dữ liệu.
- Offline/online behavior, save/load và recovery.
- Phần thưởng/kinh tế (nếu có) gắn với quyết định đã duyệt.
- UI screens, analytics/debug needs và accessibility.
- Test matrix: happy path, invalid setup, interruption, save/load, deterministic/replay where applicable.
- Acceptance criteria có thể kiểm chứng trên build thực tế.

Không coi tài liệu thiết kế, CI pass hoặc một trận mô phỏng C++ riêng lẻ là nghiệm thu mode trong Unreal Engine.

## 9. Quy tắc quản trị

- DOC-117 ghi nhận danh mục và thứ tự ưu tiên đã được duyệt theo DEC-029.
- Các mode ngoài sáu mục được duyệt không được tự ý thêm vào phạm vi.
- Nếu quyết định mới mâu thuẫn DEC hiện hành, phải tạo decision record mới và liên kết quyết định bị thay thế.
- Không đưa Ranked PvP, esports, live-service, cửa hàng online hoặc online co-op vào phạm vi chỉ dựa trên suy đoán.
- GitHub là nguồn lưu trữ chính thức; mọi cập nhật phải có version, trạng thái và lịch sử thay đổi.

## 10. Kết luận

Danh mục chính thức gồm sáu mode theo DEC-029. MyClub Offline là ưu tiên số 1 và phải đấu với AI khi offline. Thứ tự ưu tiên đã được duyệt; chi tiết triển khai và tiêu chí nghiệm thu của từng mode vẫn cần đặc tả riêng.


## 11. Quyết định chính thức về danh mục và thứ tự ưu tiên — DEC-029

**Trạng thái: ĐÃ DUYỆT bởi Project Owner — 2026-12-25.**

Danh mục chế độ chơi và thứ tự ưu tiên triển khai được chốt như sau:

| Ưu tiên | Chế độ chính thức | Phạm vi đã chốt |
|---:|---|---|
| 1 | **MyClub Offline** | Xây dựng/sưu tập đội hình MyClub và thi đấu với máy (AI); chế độ này vận hành offline |
| 2 | **Exhibition** | Trận đấu giao hữu độc lập |
| 3 | **Tournament** | Chế độ giải đấu |
| 4 | **Player / Manager Career** | Hai hướng sự nghiệp: cầu thủ và quản lý |
| 5 | **Online với bạn bè** | Thi đấu trực tuyến với bạn bè |
| 6 | **Training / Practice** | Chế độ luyện tập |

### 11.1 Ranh giới quyết định

- Thứ tự trên là thứ tự ưu tiên sản phẩm/triển khai, không phải cam kết lịch phát hành hoặc ước lượng thời gian.
- MyClub ở ưu tiên số 1 là **offline và đấu với AI**. Không được diễn giải thành MyClub online, live-service hoặc bắt buộc kết nối máy chủ.
- Hệ thống thẻ cầu thủ, sưu tập và Box Draw đã có các quyết định kinh tế liên quan; cách tích hợp cụ thể vào MyClub cần đặc tả và không được tự ý thay đổi các quyết định kinh tế hiện hành.
- Player Career và Manager Career đều nằm trong hạng mục ưu tiên số 4; cấu trúc giao diện, vòng lặp và mức độ dùng chung cần thiết kế tiếp.
- Online với bạn bè giữ nguyên ranh giới DEC-015: tính năng mở rộng, không làm phần lõi offline phụ thuộc server.
- Không tự động thêm Ranked PvP, matchmaking công khai, co-op, esports, live-service hoặc các mode khác ngoài sáu hạng mục đã chốt.
- Các chi tiết như luật, cấu hình trận, phần thưởng, tiến trình, save schema, UI và tiêu chí nghiệm thu của từng mode vẫn cần đặc tả riêng.

### 11.2 Thứ tự xây dựng cấp cao

1. MyClub Offline.
2. Exhibition.
3. Tournament.
4. Player / Manager Career.
5. Online với bạn bè.
6. Training / Practice.

Các nền tảng kỹ thuật dùng chung (Match Runtime, AI, luật, dữ liệu đội hình, save/load, UI framework) có thể được xây dựng sớm khi cần thiết để hỗ trợ mode ưu tiên số 1; việc đó không làm thay đổi thứ tự ưu tiên sản phẩm.

### 11.3 Lịch sử thay đổi

- **1.1.0 — 2026-12-25:** Chuyển danh mục và thứ tự ưu tiên thành quyết định chính thức theo xác nhận trực tiếp của Project Owner. Thay thế trạng thái ứng viên/đang chờ quyết định trong các mục liên quan. Chi tiết triển khai vẫn mở.
