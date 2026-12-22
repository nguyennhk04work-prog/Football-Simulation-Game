<!-- DOC-005 | Lộ trình phát triển | Phiên bản 1.1.13 | ĐỀ XUẤT | Cập nhật 2026-12-22 -->

# DOC-005 — Lộ trình phát triển Game Bóng Đá Chân Thực

- Mã: DOC-005
- Phiên bản: 1.1.13
- Trạng thái: ĐỀ XUẤT
- Thời gian: Chưa cam kết; phụ thuộc kết quả prototype và phê duyệt phạm vi.

## 1. Tầm nhìn trải nghiệm

Ba trụ cột tham chiếu do người dùng đề xuất:
- Gameplay mô phỏng chân thực, quán tính và tương tác bóng/cầu thủ có chiều sâu (tham chiếu PES).
- Sự kiện, thử thách và nội dung theo mùa đa dạng (tham chiếu FC 25).
- Hệ thống mùa thẻ phân tầng theo thời kỳ, có tính sưu tập (tham chiếu FO3, gồm SS Vàng).

Đây là định hướng tham chiếu, không sao chép tài sản, giao diện, mã nguồn hay nội dung độc quyền của sản phẩm khác.

## 2. Nguyên tắc thiết kế đã được duyệt ngày 2026-12-22

- Offline-first; phần lõi trận đấu và lưu tiến trình phải hoạt động offline.
- Online đấu bạn bè là khả năng mở rộng được đề xuất, không được làm điều kiện bắt buộc cho trải nghiệm lõi.
- Cày chay 100%, không nạp tiền; OVR đề xuất 40–99; độ hiếm không đồng nghĩa sức mạnh.
- Không Team Color; Mini Color +3 là đề xuất cần định nghĩa.
- Ngôn ngữ sản phẩm 100% tiếng Việt, trừ tên riêng và thuật ngữ chuyên môn cần thiết.
- Simulation là nguồn sự thật; hoạt ảnh/UI chỉ trình bày trạng thái do mô phỏng tạo ra.
- Công nghệ prototype đã duyệt: thử nghiệm Unreal Engine 5 (C++/Blueprint/Motion Matching), Unity là phương án dự phòng. Chưa khóa engine sản phẩm cuối cùng; quyết định cuối phụ thuộc prototype.

## 3. Lộ trình 10 giai đoạn đề xuất

### GĐ 0 — Nền tảng
Chốt phạm vi, quy chuẩn tiếng Việt, kiến trúc 5 lớp, quản trị GitHub; tạo project mở/biên dịch được.
**Bàn giao:** tài liệu thiết kế nền, project mẫu build được, tiêu chí kiểm thử.

### GĐ 1 — Dữ liệu (ưu tiên)
Player ID/Manager ID; PSCIS bốn tầng; từ điển chỉ số và Player DNA; AI design; xác minh dữ liệu cầu thủ các giải mục tiêu.
**Bàn giao:** danh mục nền tảng V1.0, schema quan hệ, pipeline nhập/kiểm tra dữ liệu.
Ghi chú: workbook 16 sheet đã được kiểm tra toàn bộ trong DOC-014; kết quả là bản khung thiết kế, chưa phải schema sản xuất hoặc dữ liệu cầu thủ đã xác minh.

### GĐ 2 — Vật lý và chuyển động
Quán tính, va chạm, tì đè, xoáy bóng, tương tác chân/đầu; kiểm soát timestep và khả năng tái lập.
**Bàn giao:** prototype điều khiển bóng và cầu thủ, scenario tests.

### GĐ 3 — AI cầu thủ
Nhận thức giới hạn, scan trước khi nhận bóng, chạy chỗ, thoát pressing, bọc lót, cá tính và sai số có nguyên nhân.
**Bàn giao:** bộ test AI và archetype thử nghiệm; tên cầu thủ thật chỉ dùng khi dữ liệu/quyền sử dụng được xác minh.

### GĐ 4 — Chiến thuật tập thể
Sơ đồ, cự ly, pressing, build-up, chuyển trạng thái và triết lý HLV tạo khác biệt quan sát được.
**Bàn giao:** hệ thống điều hành chiến thuật HLV và kiểm thử đối chiếu.

### GĐ 5 — Hệ thống trận đấu
Luật việt vị, thẻ, penalty, trọng tài, thủ môn, thống kê; trận 22 cầu thủ.
**Bàn giao:** trận offline hoàn chỉnh và có thể tái hiện lỗi.

### GĐ 6 — Quản lý và mùa giải
Đội hình, chuyển nhượng, chấn thương, lịch thi đấu, tiến trình và lưu offline.
**Bàn giao:** Career/Season có save/load và migration.

### GĐ 7 — Mùa thẻ và sự kiện
Mùa SS 26/27, thẻ HLV, Box Draw, tài nguyên cày chay, sự kiện lịch sử/tuần.
**Bàn giao:** hệ thống sưu tập, phần thưởng, lịch sử và kiểm thử kinh tế.
Điều kiện: chỉ triển khai Gacha sau khi nguyên tắc kinh tế, quyền dữ liệu và các yêu cầu pháp lý được duyệt.

### GĐ 8 — Đồ họa và âm thanh
3D, hoạt ảnh riêng, sân vận động, khán giả, bình luận, UI và tối ưu trình diễn.
**Bàn giao:** trải nghiệm trình bày hoàn thiện, tuân thủ kết quả Simulation.

### GĐ 9 — Kiểm thử và phát hành
Tối ưu PC, cân bằng AI/vật lý, kiểm thử lưu trữ, bảo mật, tương thích và đóng gói.
**Bàn giao:** bản chơi thử và bản phát hành sau khi đạt tiêu chí chất lượng.

## 4. Thứ tự ưu tiên kỹ thuật

1. Mô hình dữ liệu và từ điển thuộc tính có schema/version.
2. Prototype vật lý/chuyển động có scenario test.
3. AI nhận thức và ra quyết định có debug telemetry.
4. Chiến thuật tập thể và luật trận đấu.
5. Match loop 22 cầu thủ.
6. Career/offline save.
7. Mùa thẻ, kinh tế và sự kiện.
8. Presentation, tối ưu và phát hành.

## 5. Tiêu chí qua giai đoạn

Mỗi giai đoạn phải có sản phẩm bàn giao kiểm chứng được, test cases, tiêu chí chấp nhận, rủi ro và quyết định phụ thuộc. Không đánh dấu hoàn thành chỉ vì tài liệu đã viết; cần build, dữ liệu hoặc kết quả test tương ứng.

## 6. Trạng thái phê duyệt

Các quyết định DEC-014 đến DEC-026, DEC-012 và nguyên tắc kiến trúc đã được người dùng duyệt ngày 2026-12-22; nguồn thẩm quyền là QLDA-002. Phạm vi và điều kiện prototype được ghi rõ trong sổ quyết định. Không dùng roadmap thay thế sổ quyết định.

## 7. Nền móng dữ liệu — rà soát và nghiệm thu

### Trạng thái công việc
- **Phạm vi rà soát:** ĐÃ DUYỆT bởi người dùng ngày 2026-12-22.
- **Rà soát workbook 16 sheet:** ĐÃ HOÀN THÀNH; kết quả tại DOC-014.
- **Nghiệm thu schema/dữ liệu nền V1:** CHƯA THỰC HIỆN; AUD-001 đã hoàn tất quyết định khái niệm, schema vật lý và workbook normalization còn chờ.
- **Các kiến nghị chuẩn hóa:** ĐỀ XUẤT; chưa được duyệt thành thiết kế hoặc quyết định.

### Căn cứ và kết quả
- Repository đang ở giai đoạn tiền sản xuất; chưa có bản game playable được xác minh. Portable C++ simulation-core prototype đã có runtime slices và CI build/test; điều này chưa đồng nghĩa với playable match hoặc Unreal Engine integration.
- DOC-004 là baseline mô hình dữ liệu; PSCIS và taxonomy Player DNA trong DOC-011 vẫn là đề xuất.
- Workbook `Bo_danh_muc_nen_tang_game_bong_da_v1.xlsx` đã được kiểm tra toàn bộ 16 sheet, 314 dòng dữ liệu. Kết quả: workbook có cấu trúc danh mục tốt nhưng chưa đủ điều kiện làm schema sản xuất hoặc nguồn nhập dữ liệu thật.
- Các vấn đề chặn chính: mô hình thực thể/khóa PSCIS chưa đầy đủ; định nghĩa thuộc tính chưa đo lường được; khóa chính ở một số sheet chưa rõ; dữ liệu thực tế chưa có bằng chứng gắn theo từng giá trị.
- Chi tiết vấn đề và thứ tự ưu tiên nằm trong DOC-014.

### Công việc đề xuất tiếp theo
1. Giải quyết AUD-001: chốt bản đồ thực thể, khóa chính/khóa ngoại, cardinality và vòng đời profile theo mùa.
2. Giải quyết AUD-002/AUD-005: rà từng thuộc tính, thống nhất taxonomy và định nghĩa đo lường.
3. Giải quyết AUD-003: quy định khóa dòng và quy tắc tham chiếu cho mọi bảng.
4. Giải quyết AUD-004: thiết kế Source Registry, Evidence Record, Verification Record và lịch sử dữ liệu.
5. Sau đó mới tạo schema version, validation và bộ dữ liệu mẫu có nhãn SAMPLE.

### Tiêu chí nghiệm thu
- Mỗi thực thể có ID ổn định, khóa ngoại và quy tắc vòng đời rõ ràng.
- Mỗi thuộc tính có định nghĩa đủ để hai người độc lập hiểu và áp dụng nhất quán; không còn thuộc tính trùng nghĩa chưa xử lý.
- Mỗi giá trị dữ liệu thực tế có nguồn, ngày kiểm tra, bằng chứng và trạng thái xác minh.
- Có schema/version và bộ kiểm tra tự động hoặc checklist có thể lặp lại.
- Các câu hỏi ảnh hưởng quyết định được ghi trong QLDA-002 và chỉ chuyển thành ĐÃ DUYỆT sau khi người dùng xác nhận.

### Thứ tự sau khi nghiệm thu
Dữ liệu nền → prototype vật lý/chuyển động tối thiểu → AI nhận thức trong tình huống hẹp → mở rộng lên đội hình và trận đấu. Không xây gacha, mùa thẻ đầy đủ hoặc nội dung quy mô lớn trước khi các lớp nền tương ứng đạt tiêu chí.


### Tiến độ AUD-001 — bản đồ thực thể và định danh

- **Trạng thái:** HOÀN TẤT PHẦN QUYẾT ĐỊNH KHÁI NIỆM; Q-001 đến Q-007 đã được người dùng duyệt ngày 2026-12-22. DOC-015 v0.1.7 là baseline khái niệm.
- **Đã hoàn thành trong lượt này:** đọc lại DOC-004, DOC-011, QLDA-002, DOC-014 và workbook sheet 02; lập phương án phân lớp identity, profile theo thời gian, quan hệ đăng ký, kỳ giải/trận đấu và inventory; xác định PK/FK đề xuất, cardinality và 7 câu hỏi cần người dùng quyết định.
- **Phát hiện trọng yếu:** sheet 02 đang gộp MANAGER_ID hoặc PLAYER_ID vào một loại TENURE; phương án tách ManagerTenure khỏi lịch sử đăng ký cầu thủ. DOC-004 thiếu thực thể CompetitionSeason/Match trong sheet định danh; PSCIS bốn tầng còn phụ thuộc DEC-018 chưa duyệt.
- **Chưa thực hiện:** chưa sửa DOC-004, workbook hoặc QLDA-002; chưa tạo schema vật lý, migration, import hay validation.
- **Cập nhật Q-001 (2026-12-22):** Người dùng xác nhận phương án C — profile mùa làm nền, profile theo giải chỉ tạo khi cần; chi tiết tại DOC-015 phiên bản 0.1.1.\n- **Cập nhật Q-002 (2026-12-22):** Người dùng chọn phương án A — giữ NationalTeam và các quan hệ dữ liệu nền trong V1; gameplay đội tuyển triển khai sau.
- **Cập nhật Q-003 (2026-12-22):** Người dùng chọn phương án A — có Stadium ID và metadata định danh/địa điểm tối thiểu trong V1; asset 3D/trình diễn sân để giai đoạn sau.
- **Cập nhật Q-004 (2026-12-22):** Người dùng chọn phương án A — SaveProfile đại diện một slot tiến trình offline độc lập; hỗ trợ nhiều slot; CardInventory thuộc SaveProfile; backup/restore bảo toàn ID/revision và chống nhân đôi phần thưởng.
- **Cập nhật Q-005 (2026-12-22):** Người dùng chọn phương án A — PK nội bộ opaque ID; mã hiển thị và external/source ID tách riêng; UUIDv7/ULID để bước schema quyết định.
- **Q-001 đến Q-007:** ĐÃ ĐƯỢC NGƯỜI DÙNG DUYỆT; AUD-001 hoàn tất phần quyết định khái niệm.
- **DOC-004:** Đã cập nhật baseline khái niệm theo các quyết định được duyệt.
- **Workbook:** Đã có bản cập nhật V1.1, bổ sung thực thể và sheet trạng thái duyệt; vẫn là danh mục thiết kế, chưa phải schema sản xuất.
- **Còn lại:** physical schema, migration, import, validation và kiểm thử constraint là công việc kỹ thuật tiếp theo; không còn là câu hỏi AUD-001 chờ người dùng trả lời.

**Lưu ý:** DOC-014 vẫn là báo cáo rà soát snapshot của workbook gốc tại thời điểm kiểm tra; các phát hiện trong báo cáo không bị ghi đè bởi bản cập nhật workbook.


## 8. Gói phê duyệt tổng hợp — 2026-12-22

- Đã duyệt: DEC-014 đến DEC-026 (với DEC-011 hợp nhất phạm vi vào DEC-026), DEC-012, Q-006/Q-007 và các nguyên tắc Simulation-first, engine-independent boundary, versioned data/validation/migration, offline-first.
- Đã chốt 5 giải ưu tiên: Premier League, La Liga, Bundesliga, Serie A, Ligue 1; mùa dữ liệu mục tiêu 2026/27.
- Chờ prototype: DEC-013; vật lý bóng Physics-driven/Hybrid; hiệu năng UE5/Unity; camera/điều khiển/đồ họa; thuật toán AI và tham số scan; cân bằng OVR/Mini Color/Box Draw/Pity/tài nguyên.
- Chờ thiết kế kỹ thuật: UUIDv7/ULID; lựa chọn SQLite/JSON/binary; physical schema, migration, validation và pipeline import.
- Không đánh dấu hoàn thành giai đoạn nếu chưa có build/test/bằng chứng thực tế.
\n\n## 9. Tiến độ AUD-002 — chuẩn hóa từ điển thuộc tính và Player DNA\n\n- **Trạng thái:** ĐANG TRIỂN KHAI; NHÓM KỸ THUẬT CÓ BẢN NHÁP CHỜ DUYỆT.\n- **Đầu vào:** workbook V1.1 đã duyệt; DOC-011, DOC-012 và DOC-014.\n- **Kết quả:** xác nhận 88 thuộc tính thuộc 9 nhóm hiện tại; 88/88 dòng đang dùng định nghĩa và phân biệt chung; nhóm “Thể trạng & ổn định” chưa khớp taxonomy “Phong độ” đã duyệt; một số cụm có nguy cơ chồng lấn; chiều đo rủi ro chấn thương cần tách.\n- **Bàn giao:** DOC-016 v0.2.0 và workbook V1.3 có sheet 18 đề xuất chuẩn hóa 19 thuộc tính Kỹ thuật; sheet gốc 04 được giữ nguyên.\n- **Ranh giới:** chưa thay đổi sheet 04, chưa xóa/gộp/đổi tên thuộc tính; chưa chốt điểm neo 0–99, OVR, trọng số hay tác động mô phỏng.\n- **Bước tiếp theo:** hoàn thiện nhóm Thể chất và Tư duy; sau đó rà các nhóm còn lại, kiểm thử tính phân biệt và ánh xạ subsystem.\n

### Tiến độ AUD-002 — nhóm Thể chất

- **Trạng thái:** ĐÃ SOẠN BẢN NHÁP 11/11 THUỘC TÍNH; CHỜ DUYỆT VÀ KIỂM CHỨNG.
- **Bàn giao:** DOC-016 v0.3.0 và workbook V1.4, sheet `19_AUD002_THE_CHAT`; sheet dữ liệu gốc 04 không bị thay đổi.
- **Phạm vi:** định nghĩa thao tác, ranh giới gần nghĩa, phân lớp, chiều giá trị, subsystem mô phỏng, scenario test và đơn vị/ghi chú đo lường cho 11 thuộc tính Thể chất.
- **Rủi ro trọng yếu:** tương quan Tăng tốc–Sức bùng nổ–Sức mạnh; phân biệt Nhanh nhẹn–Phối hợp cơ thể–Thăng bằng; phân biệt Thể lực–Khả năng hồi phục; cách đo Độ linh hoạt.
- **Giới hạn:** chưa hiệu chuẩn điểm 0–99, chưa gán OVR/trọng số, chưa thay đổi taxonomy hoặc danh sách thuộc tính gốc.
- **Bước kế tiếp:** rà soát nhóm Tư duy & tâm lý (11 thuộc tính), sau đó kiểm tra chéo các ranh giới và phân lớp giữa các nhóm.


### Tiến độ AUD-002 — nhóm Tư duy & tâm lý

- **Trạng thái:** ĐÃ SOẠN BẢN NHÁP 11/11 THUỘC TÍNH; CHỜ DUYỆT VÀ KIỂM CHỨNG.
- **Bàn giao:** DOC-016 v0.4.0 và workbook V1.5, sheet `20_AUD002_TU_DUY_TAM_LY`; sheet dữ liệu gốc 04 không bị thay đổi.
- **Phạm vi:** định nghĩa thao tác, ranh giới gần nghĩa, phân lớp, chiều giá trị, subsystem AI/mô phỏng và scenario test cho 11 thuộc tính.
- **Rủi ro trọng yếu:** tách nhận thức–tập trung–nhận thức không gian; phán đoán–đánh giá rủi ro–ra quyết định; sáng tạo–ra quyết định; tư duy chiến thuật–thích nghi; mô hình lãnh đạo theo tương tác nhóm.
- **Giới hạn:** chưa hiệu chuẩn 0–99, chưa gán OVR/trọng số, chưa thay đổi taxonomy hoặc danh sách thuộc tính gốc.
- **Bước tiếp theo:** rà soát chéo 41 thuộc tính đã có bản nháp ở ba nhóm; sau đó tiếp tục nhóm Tấn công và Phòng ngự theo thứ tự taxonomy.


### Tiến độ AUD-002 — nhóm Tấn công

- **Trạng thái:** ĐÃ SOẠN BẢN NHÁP 8/8 THUỘC TÍNH; CHỜ DUYỆT VÀ KIỂM CHỨNG.
- **Bàn giao:** DOC-016 v0.5.0 và workbook V1.6, sheet `21_AUD002_TAN_CONG`; sheet dữ liệu gốc 04 không bị thay đổi.
- **Phạm vi:** định nghĩa thao tác, ranh giới gần nghĩa, phân lớp, chiều giá trị, subsystem, scenario test và ghi chú đo lường cho 8 thuộc tính Tấn công.
- **Rủi ro trọng yếu:** tách vị trí–di chuyển–khai thác khoảng trống; di chuyển trong vòng cấm–thời điểm chạy; thoát áp sát–rê bóng/kiểm soát bóng; phối hợp nhóm–lãnh đạo; chuyển trạng thái–ra quyết định/chiến thuật.
- **Giới hạn:** chưa hiệu chuẩn 0–99, chưa gán OVR/trọng số, chưa thay đổi taxonomy hoặc danh sách thuộc tính gốc.
- **Bước tiếp theo:** chuẩn hóa nhóm Phòng ngự (9 thuộc tính), sau đó rà soát chéo các nhóm đã có bản nháp.


## 8. Cập nhật trạng thái sau AUD-001 và AUD-002 — 2026-12-22

Phần dưới đây là trạng thái hiện hành, thay thế mọi ghi chú tiến độ cũ trong tài liệu nếu có mâu thuẫn. QLDA-002 là nguồn thẩm quyền cho quyết định.

### AUD-001 — bản đồ thực thể và định danh
- Q-001 đến Q-007: ĐÃ ĐƯỢC NGƯỜI DÙNG DUYỆT; DOC-015 v0.1.7 là baseline khái niệm.
- Q-001: PlayerSeasonProfile làm nền; PlayerCompetitionProfile chỉ tạo khi cần và lưu delta/override sparse.
- Q-002: NationalTeam cùng quan hệ dữ liệu nền được giữ trong V1; gameplay đội tuyển triển khai sau.
- Q-003: có Stadium ID và metadata định danh/địa điểm tối thiểu trong V1; asset trình diễn để sau.
- Q-004: SaveProfile là slot tiến trình offline độc lập, hỗ trợ nhiều slot; CardInventory thuộc SaveProfile; backup/restore bảo toàn ID/revision và chống nhân đôi phần thưởng.
- Q-005: PK nội bộ opaque ID; display ID và external/source ID tách riêng; UUIDv7/ULID chờ quyết định kỹ thuật.
- Q-006: CardVariant dùng mô hình chung, XOR giữa profile cầu thủ và HLV.
- Q-007: MatchParticipant hỗ trợ Club và NationalTeam.
- Chưa hoàn thành: physical schema, DDL, migration, import, validation và DB integration test.

### AUD-002 — từ điển thuộc tính Player DNA
- Workbook V2.1 có 39 sheet; sheet 04 có 88 thuộc tính; sheet 36 ánh xạ 88 ID; sheet 37 truy vết subsystem; sheet 38 đối chiếu toàn vẹn.
- Workbook ghi nhận 88/88 ID mapping và 22/22 fixture logic tham chiếu đạt theo phạm vi validator trong workbook. Đây là kiểm tra cấu trúc/logic tham chiếu, không phải xác nhận thực nghiệm.
- 0/88 thuộc tính được xác minh thực nghiệm; chưa có dataset/telemetry/prototype làm bằng chứng.
- Chưa có physical schema/DDL hoặc DB integration; runtime binding chưa bật.
- OVR/G10 tiếp tục khóa. Không gán điểm cầu thủ thật, không bật gameplay binding và không dùng workbook như schema sản xuất.

### Trạng thái giai đoạn
Giai đoạn nền dữ liệu đã có baseline khái niệm và bản nháp ánh xạ logic. Chưa được nghiệm thu như schema sản xuất. Công việc kế tiếp là review định nghĩa/đo lường và ranh giới nghiệp vụ, chuẩn bị thiết kế DB V1 có migration/validation, sau đó kiểm chứng bằng dữ liệu thử có provenance và test tích hợp. Prototype vật lý/chuyển động vẫn là cổng riêng; không đánh dấu hoàn thành giai đoạn nếu chưa có build/test thực tế.


## 10. Cập nhật prototype C++ — va chạm bóng/cầu thủ (2026-12-22)

- **Trạng thái:** CÁC ENGINEERING SLICE ĐỘC LẬP ĐÃ BUILD/TEST PASS; CHƯA NGHIỆM THU GAMEPLAY.
- Đã có collision geometry sphere/sphere và sphere/capsule; swept sphere CCD; capsule tịnh tiến tuyến tính qua relative motion; normal impulse, Coulomb friction và positional correction primitive.
- Đã nối ball-foot kick/pass/trap contact gate với swept contact. Đã bổ sung `resolveSweptBallPlayerContact()` để giải quyết normal impulse và friction tại time-of-impact sớm nhất của bóng/capsule.
- CI mới nhất cho swept ball-player response: #57, #58, #59 và #60 đều SUCCESS. Các test bao phủ bóng nhanh va vào cầu thủ đứng yên, chân/capsule di chuyển va vào bóng đứng yên, miss, friction tiếp tuyến và restitution.
- **Giới hạn còn lại:** single-contact; chưa có multi-contact/world collision manager, angular impulse/spin, capsule rotation/deformation, post-impact remainder-of-step integration, animation/rig, Unreal integration hoặc empirical calibration. Các hệ số và inverse mass vẫn do caller cung cấp.
- **Bước kỹ thuật tiếp theo:** thiết kế ranh giới world-step/contact scheduling để gom các primitive thành một luồng mô phỏng có thứ tự thời gian; không vội triển khai multi-contact solver khi chưa chốt ownership của state, timestep, substep và xử lý sự kiện.
- **Cổng nghiệm thu:** build/test CI không đồng nghĩa mô phỏng đã chân thực; cần scenario test có provenance, dữ liệu đo/telemetry, đối chiếu chuyển động bóng/cầu thủ và kiểm tra gameplay trong prototype trước khi khóa tham số.


## 11. Ranh giới điều phối world-step — DOC-087 (2026-12-22)

- **Trạng thái:** ĐƯỢC NGƯỜI DÙNG DUYỆT; phạm vi triển khai V1 được cụ thể hóa trong DOC-088.
- DOC-087 xác lập world-step coordinator sở hữu sequencing, earliest TOI, advance đến contact, response, event và phần thời gian còn lại; motion model/solver tiếp tục độc lập.
- Không tự ánh xạ player 2D sang 3D capsule; V1 nhận world-space capsule và vận tốc do caller cung cấp.

## 12. World-step coordinator V1 — DOC-088 (2026-12-22)

- **Trạng thái:** ĐÃ CÓ RUNTIME IMPLEMENTATION; CI #73–#76 SUCCESS; Configure, warning-as-error Build và 7/7 CTest suites pass, gồm assertion stable ball ID.
- CI #77 SUCCESS sau khi bổ sung kiểm thử tính ổn định theo hoán vị thứ tự cầu thủ và advance capsule trong free-flight; không thay đổi runtime production.
- CI #78 SUCCESS sau khi bổ sung kiểm thử player tĩnh, input immutability và bảo toàn thời gian cả khi hoàn tất lẫn hết contact budget; không thay đổi runtime production.
- CI #79–#83 SUCCESS cho generic sphere-plane CCD primitive, numeric-overflow hardening và regression tests.
- CI #84–#87 SUCCESS cho mở rộng World-Step với static plane: so sánh TOI plane/capsule, phản hồi normal/friction với mặt phẳng tĩnh, typed contact event, tie-break xác định và kiểm thử remainder advancement. CI #86 bắt được fixture test có thứ tự va chạm sai; fixture đã được sửa và CI #87 PASS.
- Phạm vi: một ball sphere và N player capsule tịnh tiến tuyến tính; lọc collision; earliest TOI; tie-break theo player ID; normal/friction response; advance phần thời gian còn lại; ordered contact events.
- Caller bắt buộc cung cấp duration, restitution, friction và maximum contact iterations. Khi hết budget, trả về remaining time thay vì âm thầm bỏ thời gian.
- BallMotionKernel có gravity/rolling prototype độc lập; CI #91 bổ sung exact constant-acceleration free-flight primitive; CI #92 bổ sung exact accelerated sphere-plane TOI query. Cả hai primitive gia tốc vẫn chưa tích hợp vào World-Step event scheduling. Chưa có gravity-aware contact loop, rotation, angular response/spin, simultaneous contact manifold, finite pitch/goal geometry, animation/rig mapping hoặc empirical calibration. Static plane chỉ là mặt phẳng vô hạn do caller cung cấp, không phải sân bóng hoàn chỉnh.
- CI pass chỉ xác nhận build/test kỹ thuật, không chứng minh gameplay realism. Technical record: DOC-088.


## Cập nhật gravity kernel — 2026-12-22
- DOC-076 bổ sung `integrateConstantAcceleration` với công thức động học chính xác cho gia tốc không đổi; CI #91 SUCCESS, warning-as-error Build và 7/7 CTest PASS.
- Primitive hiện độc lập, chưa được dùng trong World-Step. Việc tích hợp phải giải quyết TOI khi quỹ đạo cong do gia tốc, không được giả định chuyển động tuyến tính cả frame.


## Cập nhật CCD gia tốc — 2026-12-22
- DOC-089 v0.2.0 bổ sung giải TOI chính xác cho sphere chuyển động với gia tốc không đổi khi va chạm mặt phẳng tĩnh; chọn nghiệm không âm sớm nhất và kiểm tra quỹ đạo hai nghiệm.
- CI #92 SUCCESS: Configure, warning-as-error Build, 7/7 CTest PASS.
- Đây là primitive hình học độc lập; chưa tích hợp vào World-Step và chưa giải quyết va chạm với capsule cầu thủ trên quỹ đạo cong.


## Bổ sung kiểm thử CCD gia tốc — 2026-12-22
- CI #95 SUCCESS sau khi bổ sung regression cho nghiệm kép tiếp tuyến và đối chiếu zero-acceleration với linear plane sweep.
- Configure, warning-as-error Build và 7/7 CTest suites PASS.
- Chỉ tăng độ phủ kiểm thử cho primitive độc lập; chưa thay đổi phạm vi runtime và chưa tích hợp gravity-aware World-Step.


## Bổ sung kiểm thử biên thời gian CCD gia tốc — 2026-12-22
- CI #96 SUCCESS sau khi bổ sung kiểm thử va chạm đúng cuối khoảng thời gian (`timeFraction = 1`) và quy tắc `duration = 0` (chỉ báo tiếp xúc ban đầu, không dự đoán va chạm tương lai).
- Configure, warning-as-error Build và 7/7 CTest suites PASS.
- Chỉ tăng regression coverage; accelerated CCD vẫn là primitive độc lập, chưa tích hợp World-Step.


## Bổ sung kiểm thử nghiệm gần tuyến tính cho CCD gia tốc — 2026-12-22
- CI #97 SUCCESS sau khi thêm regression với gia tốc khác 0 nhưng rất nhỏ, xác nhận bộ giải vẫn tìm được nghiệm va chạm hữu hạn sớm nhất.
- Configure, warning-as-error Build và 7/7 CTest suites PASS.
- Chỉ tăng kiểm thử số học; chưa tích hợp accelerated CCD vào World-Step.

## Tích hợp bước đầu gia tốc bóng vào World-Step — 2026-12-22
- WorldStepInput.ballAcceleration cho phép mô phỏng bóng chịu gia tốc không đổi; khi không có cầu thủ, World-Step dùng accelerated sphere-plane TOI, phản hồi tại vận tốc đúng thời điểm tiếp xúc và tiếp tục phần thời gian còn lại, kể cả phát hiện lần nảy tiếp theo.
- Để tránh bỏ sót va chạm trên quỹ đạo cong, bước mô phỏng có gia tốc bị từ chối nếu danh sách cầu thủ không rỗng. Trạng thái bóng đang tì trên mặt phẳng với gia tốc hướng vào mặt phẳng cũng chưa được hỗ trợ.
- CI #98 phát hiện lỗi trong kiểm thử vị trí cuối sau tích hợp; đã sửa cách tính phản hồi theo vận tốc tại TOI. CI #99 SUCCESS: Configure, warning-as-error Build, 7/7 CTest suites PASS.
- Đây là vertical slice có giới hạn, chưa phải mô phỏng trận đấu có trọng lực đầy đủ.

## Cập nhật CCD bóng gia tốc – capsule và World-Step — DOC-092 / DEC-028 (2026-12-22)

- Người dùng đã duyệt hướng kỹ thuật DOC-092; DEC-028 ghi nhận phạm vi phê duyệt là hướng triển khai/test, không phải chứng nhận độ bền số học hoặc gameplay realism.
- Đã thêm `sweepAcceleratedSphereAgainstTranslatingCapsule()`: relative-motion reduction, chia miền start-cap/cylinder/end-cap theo projection boundary, giải đa thức bậc bốn bằng derivative-root partition + critical-point check + bisection.
- World-Step đã tích hợp accelerated ball/player CCD, tính vận tốc bóng tại TOI, so sánh với accelerated static-plane TOI, áp dụng response và advance phần thời gian còn lại.
- Bỏ blanket guard từ chối accelerated ball khi có player list. Giữ fail-fast cho unresolved contact khi gia tốc hướng vào contact normal; giữ guard resting ball/plane ban đầu.
- CI #111 SUCCESS cho query; CI #114 SUCCESS cho tích hợp World-Step; CI #115 SUCCESS cho mixed plane/player earliest-event, collision-filter và stable-ID regression. Mỗi run: warning-as-error Build và 7/7 CTest PASS.
- **Giới hạn chưa đóng:** long-double + epsilon-scaled root isolation chưa phải formal interval arithmetic; chưa có bounded TOI/uncertainty status; còn thiếu adversarial scale/overflow/regime-transition tests và resting-contact/manifold solver. Chưa hiệu chuẩn tham số, chưa có finite pitch/goal geometry, angular response/spin, animation/rig hoặc Unreal gameplay validation.
- Vì vậy trạng thái là IMPLEMENTED CANDIDATE, không phải physics production-ready. Tham chiếu DOC-092.

## Regression mở rộng DOC-092 — CI #117 (2026-12-22)

- Kiểm thử thêm initial-touch semantics (approaching/separating/later re-contact), tiny acceleration, translated large coordinates và non-finite input rejection.
- CI #117 SUCCESS: warning-as-error Build và 7/7 CTest PASS.
- Trạng thái vẫn IMPLEMENTED CANDIDATE; numerical proof/uncertainty reporting và resting-contact policy còn mở.

## Guard resting-contact accelerated ball/player — CI #118 (2026-12-22)

- Regression xác nhận inward acceleration ở unresolved touching contact bị từ chối rõ ràng; outward acceleration cho phép bóng tách khỏi cầu thủ.
- CI #118 SUCCESS: warning-as-error Build và 7/7 CTest PASS.
- Resting-contact/manifold solver vẫn là hạng mục chưa triển khai.

## DOC-093 — Numerical certification cho accelerated CCD (2026-12-22)

- Review implementation DOC-092 xác nhận solver hiện dựa trên `long double`, derivative-root partition, epsilon-scaled near-zero và bisection; API chưa có TOI interval hoặc trạng thái Uncertain.
- Đã tạo DOC-093 đề xuất interval arithmetic outward-rounded, root isolation bảo thủ, Hit/NoHit/Uncertain/InvalidInput và quy tắc World-Step fail-closed khi TOI intervals không phân định được.
- **Trạng thái:** PROPOSAL — CHỜ PROJECT OWNER DUYỆT. Chưa thay đổi runtime, API hoặc gameplay behavior.

## DOC-093 — Phase 1 interval foundation (2026-12-22)

- Project owner approved DOC-093; approval recorded as DEC-029. Implementation is isolated on branch `feat/doc093-interval-certified-ccd`, with draft PR #2; main branch has not been merged or modified by this code branch.
- Added `Interval.h` with outward nextafter widening, finite/overflow guards, division-by-zero rejection, IEEE-754 round-to-nearest environment guard and strict floating-point compiler flags.
- Added interval-coefficient Horner polynomial evaluation and conservative root isolation returning `NoRoot`, `RootBracket` or `Uncertain`. Tangencies, ambiguous boundaries and exhausted search are fail-closed.
- Dedicated `interval_tests` suite added. CI #119 and #120 SUCCESS: Configure, warning-as-error Build, 8/8 CTest PASS. CI #120 includes near-miss, closely spaced roots and boundary-root uncertainty.
- **Not integrated yet:** geometry coefficient construction, accelerated sphere-plane/capsule public result types, bounded TOI propagation and World-Step interval ordering. DOC-092 legacy behavior remains unchanged. Do not claim production numerical certification.

## DOC-093 — Phase 2/3: certified CCD queries và World-Step fail-closed (2026-12-22)

- Thêm `CertifiedCollision.h/.cpp`: API mới trả `Hit / NoHit / Uncertain / InvalidInput`, kèm TOI interval và contact geometry đại diện; triển khai query gia tốc bóng–mặt phẳng và bóng–capsule tịnh tiến.
- Coefficient và khoảng cách/projection capsule được bao bằng interval arithmetic. Near-tangent, initial touch mơ hồ, overflow hoặc hết khả năng phân loại không bị biến thành NoHit.
- CI #134/#135 SUCCESS: warning-as-error Build, 9/9 CTest PASS.
- World-Step accelerated path đã chuyển sang query certified; so sánh TOI intervals. Nếu khoảng chồng lấn hoặc query uncertain, trả `NumericalUncertainty`; event lưu absolute `timeSecondsBracket`.
- CI #143 SUCCESS: warning-as-error Build, 9/9 CTest PASS.
- **Giới hạn chức năng:** post-impact touching/resting contact hiện trả NumericalUncertainty và giữ remaining time; repeated accelerated rebounds chưa chạy trọn vẹn. Cần thiết kế certified post-impact/resting-contact policy và manifold.
- **Giới hạn số học:** CI hiện chỉ Ubuntu/GCC; Clang/MSVC và formal platform contract chưa được xác nhận. Contact geometry là đại diện tại midpoint; TOI interval mới là phần có bound.

## DOC-093 — strict floating-point compiler matrix (CI #145, 2026-12-22)

- C++ core CI now builds with both GCC and Clang on Ubuntu.
- CI #145 SUCCESS: both compiler jobs pass warning-as-error Build and 9/9 CTest suites.
- MSVC/Windows remains an open verification target; no cross-platform certification claim beyond the tested compilers.

## DOC-093 — MSVC/Windows strict floating-point verification (CI #148, 2026-12-22)

- C++ core CI matrix now includes Ubuntu/GCC, Ubuntu/Clang and Windows/MSVC using strict floating-point compile flags.
- CI #148 SUCCESS: all three compiler/platform jobs pass warning-as-error Build and 9/9 CTest suites.
- This validates the current implementation on the tested toolchains; formal proof of all floating-point environment assumptions, other compiler versions/architectures and broader adversarial numeric ranges remain open.

## DOC-094 — Đề xuất resting contact và contact manifold (2026-12-22)

- DOC-093 đã chuyển accelerated World-Step sang certified TOI intervals và fail-closed. Sau impact, trạng thái touching chưa có persistent support solver nên World-Step trả NumericalUncertainty và giữ remaining time.
- Tạo DOC-094 đề xuất tách impact response khỏi resting/support constraints; deterministic PGS với accumulated normal multipliers, residual check và iteration cap; clustering manifold chỉ khi TOI intervals thỏa điều kiện intersection/hull width.
- Giai đoạn đầu đề xuất chỉ giải normal support constraints; friction impact giữ nguyên, static friction/rolling/spin để sau.
- **Trạng thái:** PROPOSAL — CHỜ PROJECT OWNER DUYỆT; chưa thay đổi runtime/World-Step.

## DOC-094 — Project owner duyệt hướng và Phase 1 implementation (2026-12-22)

- DEC-030 ghi nhận năm nguyên tắc DOC-094 được duyệt: tách impact/resting support; deterministic PGS; clustering theo TOI brackets; normal support trước; không warm-start qua World-Step.
- Phase 1 thêm PGS normal-impact manifold solver và static-support acceleration projection với residual/iteration cap/fail-closed.
- Bổ sung test độc lập cho multi-contact, restitution-once, dynamic target, deterministic ordering và multi-normal support.
- World-Step có hỗ trợ thử nghiệm narrow-scope cho bóng resting trên static infinite plane, không có player bodies.
- CI #162 SUCCESS: Ubuntu/GCC, Ubuntu/Clang và Windows/MSVC; mỗi job warning-as-error Build + 10/10 CTest PASS.
- **Giới hạn:** chưa tích hợp impact manifold vào World-Step; chưa TOI bracket clustering; chưa hỗ trợ persistent capsule support/dynamic support acceleration.

## DOC-094 — Phase 2: TOI interval clustering foundation (2026-12-22)

- Thêm helper chọn earliest certified contact cluster theo common intersection và temporal hull width.
- Overlap theo từng cặp nhưng không có giao chung, hoặc hull quá rộng, trả Uncertain; candidate muộn không bị gom vào cluster đầu.
- Thêm test cases cho bốn tình huống cluster.
- CI #165 SUCCESS trên GCC/Clang/MSVC; mỗi job warning-as-error Build và 10/10 CTest PASS.
- Helper chưa tích hợp vào World-Step.


## DOC-094 — World-Step integration readiness review (CI #169/#170, 2026-12-22)

- CI #169 SUCCESS on GCC/Clang/MSVC after adding rejection tests for duplicate stable contact identities.
- CI #170 SUCCESS on GCC/Clang/MSVC after normalizing accelerated World-Step impact-state integration to use the active acceleration value consistently.
- Code review confirms the TOI clustering helper and PGS manifold solver remain standalone foundations; World-Step still fails closed on overlapping accelerated TOI intervals and processes only one selected impact.
- Next integration gate: preserve all certified candidate brackets, form the earliest cluster, reconstruct/validate contact geometry at a shared event time, then solve the normal impact manifold. Multi-contact friction must remain disabled/fail-closed until a coupled solver is implemented. Persistent capsule support and moving-normal re-query remain open.
- PR #3 remains Draft and retains DOC-093 as its base dependency.


## CI verification follow-up — 2026-12-22

- CI #171 SUCCESS: GCC, Clang and MSVC; validates the active-acceleration consistency fix in World-Step.
- CI #172 SUCCESS: GCC, Clang and MSVC; validates the documentation/catalogue synchronization commit.
- These runs confirm build/test health for their respective commits only. They do not close the outstanding World-Step TOI-cluster/PGS manifold integration gate, and do not constitute empirical or production physics certification.


### DOC-094 Phase 3 safety gate — shared-time contact geometry

TOI brackets with a common intersection are not proof of identical physical roots. Before PGS can be wired into World-Step, the coordinator must choose one event-time policy, reconstruct every contact at that same time, and bound geometry/normal error from the certified brackets and motion bounds. If this cannot be established within a documented geometric tolerance, World-Step must return NumericalUncertainty without applying impulses or consuming the uncertain interval. Multi-contact friction remains fail-closed until a coupled friction solver exists.


### DOC-094: prerequisite trước khi tích hợp manifold vào World-Step

Rà soát source xác nhận TOI interval được chứng nhận, nhưng `CertifiedCcdHit::contact` hiện chỉ là hình học đại diện tại midpoint; API chưa chứng nhận bao ngoài cho contact point/normal. `querySphereCapsuleContact()` chỉ kiểm tra tiếp xúc tại một thời điểm và không cung cấp enclosure hình học, đặc biệt không đủ cho cấu hình gần suy biến. Vì vậy chưa được lấy midpoint chung rồi ghép các geometry midpoint riêng thành manifold. Bước kế tiếp bắt buộc là xây dựng certified contact-geometry enclosure, chọn một shared event time trong common intersection, tái dựng mọi pose tại cùng thời điểm và fail-closed nếu không đạt geometric tolerance. Trong lúc đó accelerated World-Step tiếp tục trả NumericalUncertainty khi TOI brackets chồng lấn.


## DOC-095 — Certified contact geometry enclosure design (2026-12-22)

- Added DOC-095 as the implementation contract for interval enclosures of contact point/normal, shared-event residual and temporal-to-spatial uncertainty for sphere versus translating capsule.
- Tolerances remain open pending unit-aware calibration; no arbitrary production thresholds are introduced.
- This is a design handoff, not an implementation or certification claim. Accelerated overlapping TOI candidates continue to fail closed until enclosure code, tests and three-toolchain CI pass.


## DOC-095 — Phase 1 enclosure primitive implementation (2026-12-22)

- Added a standalone certified sphere-versus-translating-capsule contact-geometry enclosure API and implementation using the existing outward-rounded interval arithmetic.
- Enclosure includes contact point, normal, signed separation and conservative point/normal deviation bounds over one caller-supplied shared event-time interval.
- Added dedicated tests for static and moving geometry, broad brackets, degenerate capsule, near-axis ambiguity, strict tolerance and invalid inputs.
- CI run 51079419632 SUCCESS: GCC, Clang and MSVC all Build PASS and 11/11 CTest PASS, including the dedicated geometry-enclosure target.
- Not integrated into World-Step; no multi-contact TOI clustering or production certification is claimed.


### DOC-095 Phase 1 verification update (2026-12-22)

- Added an independent signed-separation residual tolerance; a common-time geometry enclosure is not certified merely because its point and normal widths are small.
- Added endpoint/clamp-transition and acceleration-width regression cases.
- CI #51079419632 SUCCESS on GCC, Clang and MSVC; all three Build PASS and 11/11 CTest PASS.
- Phase 1 is verified as a standalone primitive only. The World-Step integration gate, multi-contact cluster coordinator and production tolerance calibration remain open.


## DOC-094 Phase 3 — shared event-time selector foundation (2026-12-22)

- Added deterministic `selectSharedContactEventTime()`: midpoint of the common TOI intersection, with invalid/range checks and singleton support.
- Added regression tests for deterministic repeatability and invalid intervals.
- This helper does not certify contact geometry and is not wired into World-Step. Each candidate must still pass DOC-095 point/normal/residual enclosure at the same selected time before a manifold may be solved.
- Three-toolchain verification for this latest helper/test change is pending; do not treat the earlier DOC-095 Phase 1 CI result as covering this new helper.


## DOC-095 Phase 2 — atomic shared-time geometry coordinator (2026-12-22)

- Added standalone coordinator that clusters earliest TOI candidates, chooses one common event time and certifies every sphere/capsule contact enclosure at that same time.
- All-or-nothing result: any uncertain/invalid contact clears the contact list and rejects the whole candidate manifold.
- Added tests for shared-time identity, stable ordering, all-contact success, one-contact residual failure, no common intersection and invalid geometry.
- Not integrated into World-Step; no impulse application, friction coupling or runtime multi-contact activation.
- Three-toolchain CI for the newest coordinator/tests is pending.


## DOC-095 Phase 2 — atomic shared-time geometry coordinator (2026-12-22)

- **Đã triển khai độc lập:** gom cụm TOI sớm nhất, chọn thời điểm chung xác định và chứng nhận hình học sphere-capsule của mọi candidate tại cùng thời điểm.
- **Nguyên tắc:** all-or-nothing; một contact không đạt thì danh sách kết quả bị xóa và toàn cụm trả uncertainty/invalid, không áp dụng impulse.
- **Hardening bổ sung:** coordinator chỉ hỗ trợ PlayerCapsule; StaticPlane bị từ chối cho tới khi có mô hình hình học và enclosure riêng.
- **Kiểm thử:** baseline commit `5db58e8cb7c7ba9c093b5ee18721febc3468512e` đã qua GCC/Clang/MSVC, 11/11 CTest mỗi toolchain. Guard loại mục tiêu không hỗ trợ là thay đổi mới, đang chờ CI.
- **Chưa hoàn thành:** chưa nối coordinator hoặc PGS vào World-Step; chưa có persistent capsule support hay coupled multi-contact friction.


## DOC-094 PGS shared target-state hardening (2026-12-22)

- **Đã triển khai:** các feature contact cùng `(targetKind, targetId)` dùng chung một vận tốc mục tiêu tích lũy trong mọi vòng lặp PGS; impulse vẫn được lưu riêng theo feature.
- **Fail-closed:** nếu cùng identity nhưng snapshot vận tốc hoặc inverse mass ban đầu không khớp chính xác, solver trả InvalidInput.
- **Regression tests:** hai tiếp xúc trực giao cùng tác động lên một mục tiêu động; snapshot mâu thuẫn bị từ chối.
- **Giới hạn:** solver vẫn chỉ có xung lực pháp tuyến, không ma sát, không phản hồi góc, không persistent contact và chưa tích hợp World-Step. CI mới đang chờ.


## 10. Handoff sau DOC-099 — DOC-100 scenario-based physics validation

- DOC-099 Phases A–E đã có implementation candidate, audit và GCC/Clang/MSVC CI pass; PR #5 vẫn Draft và phụ thuộc PR #4.
- Khoảng trống tiếp theo: CTest hiện xác nhận thuật toán và invariant trong fixtures, nhưng chưa chứng minh kích thước proxy, vận tốc/gia tốc, phản ứng va chạm hoặc cảm giác gameplay đã được hiệu chuẩn theo bóng đá thực tế.
- DOC-100 đề xuất scenario fixtures, reference oracle độc lập, SI units, timestep/robustness matrix và calibration report trước khi mở engine integration.
- **Trạng thái DOC-100:** PROPOSAL — CHỜ PROJECT OWNER DUYỆT; chưa thay đổi runtime/World-Step. Chỉ triển khai Phase A sau khi người dùng duyệt các nguyên tắc tại Mục 6 của DOC-100.
- **Không suy diễn:** fixture tổng hợp và CI pass không được ghi nhận là empirical/gameplay validation.


## 11. DOC-100 — Scenario-based physics validation

- Project Owner đã duyệt sáu nguyên tắc DOC-100 ngày 2026-12-22.
- Phase A PASS: fixture contract cố định SI, provenance/calibration metadata, deterministic seed, stable IDs và schema validation; CI #51117331056 GCC/Clang/MSVC, 12/12 CTest mỗi compiler.
- Các fixture tổng hợp được đánh dấu chưa hiệu chuẩn gameplay. Reference oracle phải độc lập; chưa có oracle thì chỉ được xếp exploratory.
- Phase B PASS: analytic 1D TOI oracle độc lập dùng long-double/stable quadratic roots; CI #51121053533 GCC/Clang/MSVC, 13/13 CTest mỗi compiler. Phase C football scenarios đang triển khai; Phase D robustness matrix và Phase E calibration report chỉ mở sau khi phase trước đạt kiểm thử.
- DOC-100 không thay đổi World-Step hoặc production physics; chưa tích hợp UE5/Unity.
