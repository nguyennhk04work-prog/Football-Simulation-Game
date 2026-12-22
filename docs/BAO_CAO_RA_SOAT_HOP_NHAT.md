# DOC-010 — Báo cáo rà soát và hợp nhất dữ liệu dự án

- **Mã tài liệu:** DOC-010
- **Phiên bản:** 1.1.1
- **Trạng thái:** ĐÃ XÁC MINH
- **Ngày rà soát:** 2026-12-22
- **Phạm vi:** Repository chính thức và dữ liệu hội thoại thuộc ngữ cảnh hiện có của Project.
- **Người phê duyệt nội dung thiết kế:** Người dùng; báo cáo này chỉ ghi nhận hiện trạng, không phê duyệt thiết kế mới.

## 1. Kết luận phạm vi

Đã truy cập trực tiếp repository `nguyennhk04work-prog/Football-Simulation-Game`, nhánh mặc định `main`; quyền đọc/ghi hoạt động. Đã kiểm tra danh sách tệp gốc, các tài liệu quản lý, quyết định, mô hình dữ liệu, hệ thống lối chơi, kiến trúc, lộ trình, kế hoạch prototype, thiết lập phát triển, ADR và issue #1.

**Không có quyền truy cập tự động vào toàn bộ nội dung của hai cuộc trò chuyện khác chỉ vì chúng thuộc cùng Project.** Ngữ cảnh hiện tại chỉ cung cấp một phần tóm tắt dự án. Do đó, báo cáo này không tuyên bố đã đọc hoặc hợp nhất toàn bộ lịch sử hai cuộc trò chuyện kia. Những quyết định chỉ có trong hai cuộc trò chuyện nhưng chưa xuất hiện trong tài liệu có thể vẫn còn thiếu.

## 2. Nội dung đã đối chiếu và giữ nguyên

Các nội dung sau đã có trong sổ quyết định QLDA-002 và được giữ nguyên:
- DEC-001: Game bóng đá 3D trên PC, ưu tiên mô phỏng chân thực và chơi ngoại tuyến.
- DEC-002: Phần lõi phải chơi và lưu tiến trình ngoại tuyến.
- DEC-003: Có mùa thẻ cầu thủ và huấn luyện viên.
- DEC-004: Mỗi huấn luyện viên có Manager ID ổn định.
- DEC-005: Manager Season Profile riêng theo mùa giải và nhiệm kỳ dẫn dắt câu lạc bộ.
- DEC-006: Tiếng Việt là ngôn ngữ chính.
- DEC-007 đến DEC-009: Quy chế ba lớp, bảo toàn quyết định và quy chuẩn tài liệu.
- DEC-010: Người dùng mô tả máy phát triển ở mức cấu hình cao; thông số phần cứng cụ thể chưa có.

Các đề xuất Unreal Engine 5.9, C++ cho lõi và Blueprint cho thử nghiệm vẫn là đề xuất, không được chuyển thành quyết định đã duyệt.

## 3. Phát hiện trong repository

### 3.1. Tài liệu và quản trị
- Các tài liệu nền đã tồn tại: điều lệ dự án, gameplay, kiến trúc kỹ thuật, mô hình dữ liệu, lộ trình, so sánh engine, kế hoạch prototype và thiết lập phát triển.
- Trước đợt rà soát, tám tài liệu nền này chưa có mã tài liệu, phiên bản và trạng thái ở đầu tệp theo quy chuẩn.
- Đã bổ sung mã DOC-001 đến DOC-008 và siêu dữ liệu phiên bản 1.0.1; trạng thái tài liệu nền là ĐỀ XUẤT. Các quyết định đã duyệt bên trong vẫn do QLDA-002 điều khiển.
- Đã tạo danh mục tài liệu DOC-009 và báo cáo rà soát DOC-010.
- Đã cập nhật báo cáo trạng thái và nhật ký thay đổi để phản ánh đợt rà soát.

### 3.2. Mô hình dữ liệu
Đã có các thực thể nền: Player, Player Season Profile, Manager, Manager Season Profile, Club, Competition, Season, Manager Tenure và Match. Mô hình đã tách danh tính dài hạn khỏi hồ sơ mùa/nhiệm kỳ.

Các mục còn mở trong tài liệu gốc vẫn chưa được tự quyết: profile cầu thủ theo mùa hay theo giải; dữ liệu hư cấu/bản quyền; độ chi tiết chỉ số; một HLV dẫn dắt nhiều đội trong cùng mùa; lịch sử chuyển nhượng/đăng ký thi đấu.

### 3.3. Hệ thống lối chơi
Đã có các nhóm mô phỏng trận đấu, bóng và tương tác vật lý, di chuyển/điều khiển cầu thủ, AI cá nhân, AI chiến thuật đội, thẻ HLV, thẻ cầu thủ, thủ môn, luật/trọng tài và trình diễn. Tài liệu hiện là thiết kế nền, chưa phải thông số cuối cùng.

### 3.4. Công cụ phát triển
Tài liệu và ADR đề xuất Unreal Engine 5.9 cho prototype; Unity là phương án thay thế. Chưa có bằng chứng trong repository về project Unreal thực tế, mã nguồn game, bản build hoặc kết quả benchmark.
Issue #1 là công việc chuẩn bị môi trường prototype; nội dung issue cũng ghi engine recommendation vẫn provisional. Issue không phải bằng chứng người dùng đã duyệt engine.

### 3.5. Ngôn ngữ
Một số tên tệp, tiêu đề và thuật ngữ trong tài liệu hiện hữu vẫn dùng tiếng Anh. Đợt này không viết lại toàn bộ nội dung chuyên môn để tránh thay đổi ý nghĩa thiết kế khi chưa có đối chiếu đầy đủ hai cuộc trò chuyện. Các lần sửa nội dung tiếp theo phải ưu tiên tiếng Việt theo DEC-006, giữ thuật ngữ chuyên môn cần thiết và giải nghĩa khi phù hợp.

## 4. Những gì đã cập nhật trong GitHub

- Bổ sung mã và siêu dữ liệu quản lý cho DOC-001 đến DOC-008.
- Tạo DOC-009 — Danh mục tài liệu chuẩn.
- Tạo DOC-010 — Báo cáo rà soát và hợp nhất.
- Cập nhật QLDA-004 — Báo cáo trạng thái dự án.
- Cập nhật QLDA-005 — Nhật ký thay đổi.
- Bổ sung liên kết tài liệu vào README.

## 5. Những việc chưa thể kết luận hoặc cần dữ liệu bổ sung

1. Chưa thể xác nhận đã hợp nhất toàn bộ hai cuộc trò chuyện khác; cần có nội dung xuất ra hoặc tài liệu được lưu trong Project/GitHub.
2. Chưa xác minh cấu hình phần cứng thực tế: CPU, GPU/VRAM, RAM, SSD, màn hình và phiên bản Windows.
3. Chưa có xác nhận cuối cùng về engine.
4. Chưa có project Unreal, bản build, prototype hoặc kết quả benchmark được xác minh.
5. Chưa chốt schema chi tiết cho chỉ số cầu thủ, thuộc tính mùa thẻ, thuộc tính HLV, chiến thuật, phong cách chơi, vật lý bóng và AI.
6. Chưa xác minh quyền sử dụng dữ liệu cầu thủ, hình ảnh, câu lạc bộ, giải đấu, trang phục, sân vận động và âm thanh.

## 6. Quy tắc xử lý phần dữ liệu sẽ nhập thêm

Khi nội dung hai cuộc trò chuyện còn lại được cung cấp:
- Đối chiếu từng ý với QLDA-002 và tài liệu chuyên môn.
- Phân loại thành quyết định đã duyệt, đề xuất, câu hỏi mở, dữ kiện đã xác minh hoặc dữ liệu mẫu.
- Nếu mâu thuẫn với quyết định đã duyệt, không tự sửa; lập mục cần người dùng xác nhận.
- Chỉ sau khi đối chiếu mới cập nhật tài liệu, tăng phiên bản, ghi nhật ký và commit.
- Không tạo lại mã đã cấp và không xóa lịch sử.

## 7. Kết luận

Repository đã được rà soát và bổ sung cấu trúc quản lý tài liệu. Những dữ liệu hiện có đã được lập chỉ mục và trạng thái engine/prototype được giữ đúng là chưa chốt/chưa xác minh. Đây là **đợt hợp nhất dữ liệu có thể truy cập**, không phải xác nhận rằng toàn bộ lịch sử của ba cuộc trò chuyện đã được đồng bộ.


## 8. Đợt hợp nhất lộ trình bổ sung — 2026-12-22

Người dùng cung cấp bản rút gọn lộ trình toàn diện với ba trụ cột trải nghiệm, PSCIS, Player DNA, AI nhận thức, Box Draw, kinh tế cày chay và 10 giai đoạn. Đã tiếp nhận và đưa vào repository theo phân loại sau:

### Đã cập nhật
- DOC-005: thay lộ trình cũ bằng lộ trình 10 giai đoạn, giữ trạng thái ĐỀ XUẤT.
- DOC-004: bổ sung PSCIS bốn tầng, nhóm Player DNA và Card Inventory.
- DOC-002: bổ sung Player DNA, Contextual Advantage, perception-first AI và kinh tế thẻ.
- DOC-003: bổ sung kiến trúc Perception/Decision/Telemetry và pipeline PSCIS.
- QLDA-002: ghi DEC-014 đến DEC-026 ở trạng thái ĐỀ XUẤT; không phê duyệt thay người dùng.
- DOC-011: đặc tả PSCIS và Player DNA.
- DOC-012: đặc tả AI nhận thức và quyết định.
- DOC-013: đặc tả kinh tế cày chay và Box Draw.
- DOC-009: cập nhật danh mục tài liệu và phiên bản.

### Phân loại và giới hạn xác minh
- Ba trụ cột PES/FC 25/FO3 là định hướng tham chiếu, không phải quyền sao chép nội dung/tài sản của các game đó.
- OVR 40–99, không nạp tiền, Mini Color +3, online đấu bạn bè, PSCIS, Box Draw/Pity và tài nguyên GP/Tokens/Fragments đều là đề xuất chờ duyệt.
- Thông tin workbook 16 sheet, workbook SS 26/27 và danh sách 25 cầu thủ mục tiêu được ghi nhận là do người dùng báo cáo; chưa thấy/kiểm tra tệp trong repository ở đợt này.
- “5 giải hàng đầu châu Âu” chưa được định nghĩa thành danh sách cụ thể; không tự suy đoán giải.
- Không nhập/chấm dữ liệu cầu thủ mùa 2026/27 hoặc gán DNA khi chưa xác minh danh tính, mùa, CLB và nguồn dữ liệu.
- Cơ chế online cần thiết kế để không làm lõi offline phụ thuộc mạng.
- Quyền sử dụng tên, hình ảnh, likeness, kit, logo và dữ liệu thi đấu cần được kiểm tra trước phát hành.

### Kết luận
Đây là hợp nhất tài liệu thiết kế dựa trên nội dung người dùng vừa cung cấp. Các mục DEC-014 đến DEC-026 chưa phải quyết định đã duyệt. Không có project game, build, workbook hay bộ dữ liệu cầu thủ nào được tuyên bố là đã tạo hoặc kiểm thử trong đợt này.


## 9. Đính chính và đối chiếu quyết định — 2026-12-22

Mục này cập nhật báo cáo theo QLDA-002 v1.0.2 và DOC-016 v1.4.0; nếu nội dung ở các mục trước mâu thuẫn, áp dụng trạng thái trong mục này và sổ quyết định.

### 9.1. Quyết định
- DEC-011: Unreal Engine 5.9 đã duyệt trong phạm vi prototype; không khóa engine sản phẩm cuối.
- DEC-012 và DEC-014–DEC-026: ĐÃ DUYỆT với ranh giới/điều kiện trong QLDA-002. DEC-013 vẫn CHỜ PROTOTYPE.
- Q-001–Q-007: ĐÃ DUYỆT trong AUD-001. Các quyết định bao gồm profile mùa + profile giải dạng delta khi cần, NationalTeam, Stadium metadata, SaveProfile, opaque ID, CardVariant XOR và MatchParticipant Club/NationalTeam.
- Danh sách 5 giải ưu tiên mùa 2026/27 đã chốt: Premier League, La Liga, Bundesliga, Serie A và Ligue 1.
- SS 26/27 là mùa khởi tạo hệ thống mùa thẻ.

### 9.2. Workbook AUD-002 V2.1
Tệp nguồn đã được cung cấp trong Project và được mở kiểm tra cấu trúc ở phiên làm việc này:
- 39 sheet; sheet 04 có 88 thuộc tính; các sheet 36–38 chứa ánh xạ 88 ID, truy vết subsystem và đối chiếu.
- Sheet 38 ghi C01–C09 và C12 PASS/PASS_WITH_CAVEAT; C10 (thực nghiệm) và C11 (DB/DDL) NOT_RUN.
- Bộ nghiệm thu trong sheet 29 ghi G01 đạt ở mức kiểm tra cấu trúc; G02–G09 còn chờ review/kiểm tra/thực nghiệm; G10 OVR/gameplay integration bị KHÓA.
- Kết quả logic fixture 22/22 được ghi nhận trong workbook là kiểm tra tham chiếu logic, không phải kiểm thử database hoặc thực nghiệm.
- Kết luận ranh giới: 88/88 mapping logic; 22/22 fixture logic tham chiếu; 0/88 thực nghiệm; chưa physical schema/DDL/DB integration; runtime binding chưa bật.

Tại thời điểm cập nhật, workbook được xác nhận có trong Project và đọc được tại phiên làm việc, nhưng **chưa được commit nhị phân lên GitHub**. Không tuyên bố GitHub đã chứa workbook.

### 9.3. Phân loại trạng thái hiện hành
- ĐÃ DUYỆT: yêu cầu/định hướng và các quyết định liệt kê trong QLDA-002; không đồng nghĩa dữ liệu cầu thủ bên ngoài đã xác minh.
- BẢN NHÁP LOGIC: từ điển, đo lường, schema khái niệm và subsystem mapping trong AUD-002.
- CHƯA XÁC MINH THỰC NGHIỆM: dữ liệu 88 thuộc tính, độ tin cậy đo, calibration, fairness/drift và hiệu quả gameplay.
- CHƯA TRIỂN KHAI: physical schema, DDL, migration, import pipeline và DB integration.
