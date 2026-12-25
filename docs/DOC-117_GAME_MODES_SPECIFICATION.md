<!-- DOC-117 | Đặc tả chế độ chơi | Phiên bản 1.1.0 | ĐÃ DUYỆT DANH MỤC VÀ THỨ TỰ ƯU TIÊN | 2026-12-25 -->

# DOC-117 — Đặc tả chế độ chơi (Game Modes Specification)

- **Mã tài liệu:** DOC-117
- **Phiên bản:** 1.1.0
- **Trạng thái:** ĐÃ DUYỆT DANH MỤC VÀ THỨ TỰ ƯU TIÊN; CHI TIẾT TỪNG MODE CÒN CHỜ ĐẶC TẢ
- **Ngày:** 2026-12-25
- **Nguồn thẩm quyền:** QLDA-002; tài liệu đề xuất không thay thế quyết định đã duyệt.

## 1. Mục đích và ranh giới

Tài liệu này lập bản đồ các chế độ chơi có căn cứ trong repository, phân biệt:
1. Nguyên tắc/khả năng đã được duyệt.
2. Định hướng có trong roadmap nhưng chưa phải mode được duyệt độc lập.
3. Mode ứng viên cần Project Owner quyết định.
4. Nội dung chưa đủ bằng chứng.

**Không có mode mới nào được phê duyệt bởi tài liệu này.** Việc đưa một mode vào bảng ứng viên không tạo cam kết triển khai.

## 2. Căn cứ repository đã rà soát

- `docs/PROJECT_CHARTER.md` (DOC-001): PC, 3D football simulation; offline/local save; phạm vi mode đầu tiên còn chưa chốt; online multiplayer và live-service không phải cam kết mặc định.
- `docs/GAMEPLAY_SYSTEMS.md` (DOC-002): mô tả hệ thống trận đấu, AI, chiến thuật, thẻ cầu thủ/HLV, luật và trình bày; không định nghĩa danh mục mode.
- `docs/ROADMAP.md` (DOC-005): Career/Season ở giai đoạn quản lý và mùa giải; đây là roadmap đề xuất, không phải nghiệm thu hoặc quyết định mode độc lập.
- `docs/SO_DANG_KY_QUYET_DINH.md` (QLDA-002): DEC-001/002 xác nhận game PC, lõi offline và local save; DEC-015 xác nhận online đấu bạn bè là khả năng mở rộng, không được làm lõi offline phụ thuộc server.
- `docs/KINH_TE_BOX_DRAW.md` (DOC-013): nguyên tắc kinh tế, Box Draw, tài nguyên và mùa thẻ; đây là hệ thống meta/economy, không tự động là một chế độ chơi.

## 3. Phân loại trạng thái

| Hạng mục | Phân loại hiện tại | Căn cứ / giới hạn |
|---|---|---|
| Offline-first và local save | ĐÃ DUYỆT | DEC-001, DEC-002; là nguyên tắc nền, không phải một mode cụ thể |
| Online đấu bạn bè | ĐÃ DUYỆT Ở MỨC KHẢ NĂNG MỞ RỘNG | DEC-015; không xác nhận đã có gameplay, network stack hay ngày phát hành |
| Career / Season progression | CÓ TRONG ROADMAP ĐỀ XUẤT | DOC-005 GĐ6; phạm vi mode và vòng lặp chưa được phê duyệt riêng |
| Card collection / Box Draw / Events | NGUYÊN TẮC HỆ THỐNG ĐÃ DUYỆT, CHI TIẾT CÒN MỞ | DEC-016/017/022/023; không coi là mode trận đấu |
| National Team gameplay | CHƯA ĐƯỢC XÁC NHẬN LÀ MODE | Q-002 giữ quan hệ dữ liệu nền; gameplay đội tuyển để giai đoạn sau |
| Exhibition / Quick Match | ỨNG VIÊN — CHƯA QUYẾT ĐỊNH | Chưa thấy quyết định chính thức |
| Tournament / Cup | ỨNG VIÊN — CHƯA QUYẾT ĐỊNH | Chưa thấy đặc tả/decision chính thức |
| Standalone League mode | ỨNG VIÊN — CHƯA QUYẾT ĐỊNH | Không đồng nhất với lịch thi đấu trong Career |
| Player Career | ỨNG VIÊN — CHƯA QUYẾT ĐỊNH | Chưa thấy quyết định chính thức |
| Manager Career độc lập | ỨNG VIÊN — CHƯA QUYẾT ĐỊNH | Có quản lý/season trong roadmap, chưa chốt cấu trúc mode |
| Training / Practice | ỨNG VIÊN — CHƯA QUYẾT ĐỊNH | Chưa thấy quyết định chính thức |
| Online ranked PvP | CHƯA CÓ CĂN CỨ | DEC-015 chỉ nói đấu bạn bè; không suy rộng thành ranked matchmaking |
| Online co-op / clubs / esports | CHƯA CÓ CĂN CỨ | Không có quyết định được tìm thấy |

## 4. Đề xuất cấu trúc danh mục để Project Owner xem xét

Đây là cấu trúc ứng viên, không phải danh sách đã duyệt:

### 4.1 Match modes
- **Quick Match / Exhibition:** trận đơn lẻ, chọn hai đội và thiết lập trận.
- **Tournament / Cup:** giải đấu loại trực tiếp hoặc thể thức tùy chọn.
- **League:** mùa giải theo lịch và bảng xếp hạng độc lập với Career.
- **Training / Practice:** tập điều khiển, kỹ năng và tình huống cố định.

### 4.2 Long-term progression
- **Manager Career:** quản lý CLB qua nhiều mùa; đội hình, chuyển nhượng, hợp đồng, chấn thương, tài chính, lịch và kết quả.
- **Player Career:** điều khiển một cầu thủ và phát triển sự nghiệp. Chưa có căn cứ quyết định trong repository; cần quyết định riêng trước khi thiết kế sâu.
- **Career/Season hiện tại:** roadmap đã nêu quản lý và mùa giải; cần xác định đây là một mode thống nhất hay nhiều mode liên kết.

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

## 6. Các câu hỏi bắt buộc trước khi chốt danh mục

1. Mode đầu tiên người chơi thấy khi mở game là Quick Match, Career hay một hub?
2. Có duyệt Quick Match/Exhibition thành mode chính thức không?
3. Tournament/Cup và League là mode độc lập hay chỉ là hoạt động trong Career?
4. Career là Manager Career, Player Career hay chỉ Manager Career?
5. Training có nằm trong phạm vi bản đầu tiên không?
6. Friend Match có cần ở bản đầu tiên hay là giai đoạn mở rộng sau?
7. Có chủ trương Ranked PvP, co-op hoặc matchmaking không? Không mặc định có.
8. Card collection, Events và Box Draw được truy cập từ hub chung hay tích hợp theo từng mode?
9. Mode nào phải hoàn toàn offline; dữ liệu nào được đồng bộ khi online?
10. Thứ tự phát triển và tiêu chí nghiệm thu của từng mode là gì?

## 7. Đề xuất thứ tự triển khai (chưa phê duyệt)

1. **Playable Match Foundation:** một trận offline từ setup đến kết quả, dùng chung Match Runtime. Đây là nền tảng kỹ thuật, chưa khẳng định Quick Match là mode sản phẩm đã được duyệt.
2. **Quick Match candidate:** nếu được duyệt, dùng để kiểm chứng vòng lặp trận đơn và UI trận đấu.
3. **Career/Season:** chỉ sau khi Match Runtime, lịch, dữ liệu đội hình và offline save đủ ổn định.
4. **Tournament/League:** tái sử dụng competition/calendar/result systems sau khi có quyết định phạm vi.
5. **Collection/Events:** triển khai theo điều kiện dữ liệu, kinh tế và pháp lý; không chặn playable match.
6. **Friend Match:** triển khai như online extension sau khi có thiết kế đồng bộ, authority, reconnect, anti-cheat và bảo đảm offline độc lập.
7. **Player Career / Ranked / Co-op:** chỉ bắt đầu sau quyết định riêng.

## 8. Tiêu chí nghiệm thu cho từng mode

Mỗi mode khi được duyệt phải có:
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

- DOC-117 là tài liệu ĐỀ XUẤT, không sửa đổi DEC hiện hành.
- Mọi mode ứng viên phải giữ trạng thái CHƯA QUYẾT ĐỊNH cho đến khi Project Owner phê duyệt.
- Nếu quyết định mới mâu thuẫn DEC hiện hành, phải tạo decision record mới và liên kết quyết định bị thay thế.
- Không đưa Ranked PvP, Player Career, esports, live-service, cửa hàng online hoặc online co-op vào phạm vi chỉ dựa trên suy đoán.
- GitHub là nguồn lưu trữ chính thức; mọi cập nhật phải có version, trạng thái và lịch sử thay đổi.

## 10. Kết luận

Repository xác nhận nguyên tắc offline-first/local save, khả năng mở rộng Friend Match, và định hướng Career/Season trong roadmap. Repository chưa cung cấp danh sách mode chính thức đầy đủ. DOC-117 tạo khung phân loại và câu hỏi cần Project Owner quyết định; **chưa mode ứng viên nào được phê duyệt bởi tài liệu này**.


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
