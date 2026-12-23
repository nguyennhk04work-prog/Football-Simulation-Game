# QLDA-004 — Báo cáo trạng thái dự án

- **Mã tài liệu:** QLDA-004
- **Phiên bản:** 1.3.21
- **Trạng thái:** ĐÃ XÁC MINH snapshot GitHub tại thời điểm 2026-12-23
- **Ngày cập nhật:** 2026-12-23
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

## 4.1 Cập nhật AUD-002 W1 gần nhất

- CC-03 (intentional release) có fixture và hai kiểm thử riêng; GitHub Actions #119 SUCCESS, bao gồm TECH_03 CLI validation. Coverage được cập nhật lên 7 executable, 17 typed-draft partial, 43 design-only. Fixture giữ INTENTIONAL_RELEASE tách khỏi uncontrolled loss; annotation NOT_CALIBRATED.
- Production v0.4.0 không thay đổi; không có threshold, scoring, OVR/G10 hoặc runtime gameplay mới.

- Nhóm FT có thêm kiểm tra cấu trúc draft chống trùng canonical event ID, canonical opportunity ID và denominator membership; 3 kiểm thử âm mới đã chạy qua GitHub Actions run #61.
- Production validator/schema v0.4.0 không thay đổi; typed draft v0.5.0 chưa được đưa vào CLI/CI như contract sản xuất.
- Coverage CI đã xác minh: 7/67 scenario rows có fixture + production CLI; 17/67 ở mức typed draft partial; 43/67 design-only. CC-01 qua CI #114; CC-03 intentional release qua CI #119. FT vẫn chờ domain/measurement review.
- CC-05 tracking dropout đã có fixture và 3 kiểm thử riêng; GitHub Actions #122 đang chờ runner. Fixture giữ hai quan sát hợp lệ, endpoint cuối PARTIAL với missingness marker null/DROPPED và opportunity PARTIAL; chưa tính vào coverage executable cho đến khi CI thành công. Lần kiểm thử đầu phát hiện xung đột schema/validator đối với CENSORED; đã tránh thay đổi contract sản xuất.
- Không có thay đổi điểm thuộc tính, OVR/G10 hoặc runtime gameplay.

## 4.2 Cập nhật AUD-002 W1 — FT dedup assertion

- Draft v0.5 bổ sung kiểm tra tham chiếu annotation khử trùng lặp cho nhóm First Touch: tham chiếu phải tồn tại, target đúng first-contact event, các sự kiện bằng chứng hợp lệ và đúng thứ tự.
- Hai kiểm thử âm mới và toàn bộ CI #69 đã thành công.
- Đây chưa phải cơ chế nhận diện hai event ID khác nhau nhưng cùng mô tả một lần chạm vật lý. Quy tắc identity/dedup ở tầng nguồn vẫn cần được phê duyệt.
- Production v0.4.0 không thay đổi; FT vẫn là typed draft partial, không có thay đổi điểm, OVR/G10 hoặc gameplay runtime.

## 4.3 AUD-002 W1 — source event identity

- Workbook AUD-002 đã được đọc trực tiếp. SC-018 nêu yêu cầu event import idempotency và UNIQUE(source_event_id) trong MatchState.
- Đã bổ sung identity pair theo namespace `source_system_id + source_event_id` trong schema v0.5 draft và các semantic guards: đủ cặp, unique trong cùng namespace, không nhầm hai producer khác nhau khi local ID trùng.
- CI #74 SUCCESS. Đây chỉ là kiểm soát định danh khi nhập nguồn; chưa tự nhận diện cùng một cú chạm vật lý giữa các nguồn telemetry khác nhau.
- FT vẫn draft partial; production v0.4.0, scoring, OVR/G10 và gameplay không đổi.

## 4.4 AUD-002 W1 — First-touch observation reference integrity

- Đã bổ sung ba kiểm thử draft-only: observation trỏ nhầm opportunity bị từ chối; event reference của observation không resolve bị từ chối; observation reference bị dangling bị từ chối.
- GitHub Actions [#110](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51024065958) SUCCESS trên commit `4fa5808aad542968a0ad6a5594142f3657fdff33`. Toàn bộ workflow pass: compile, W0 tests, registry 88 thuộc tính, W1 schema/semantic tests và năm fixture PHY_03.
- Đây là kiểm chứng integrity của tham chiếu trong v0.5 draft, không phải xác nhận domain validity hoặc tăng row-specific executable coverage. Production v0.4.0, DEC-027, source definitions, scoring, OVR/G10 và gameplay runtime không đổi.
- Coverage W1 giữ nguyên 5/67 executable, 17/67 typed-draft partial, 45/67 design-only.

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
Đã tiếp nhận bản lộ trình 10 giai đoạn, PSCIS, Player DNA, AI nhận thức, Box Draw và kinh tế cày chay. Chi tiết nằm trong DOC-005 và DOC-011 đến DOC-013. DEC-014 đến DEC-026 đã được người dùng duyệt theo biên bản trong QLDA-002; phạm vi và các điều kiện chờ prototype vẫn áp dụng.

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


## 10. Cập nhật sau phiên nạp nguồn và tiếp tục AUD-002 — 2026-12-22

### Nguồn đã đối chiếu
- README, QLDA-002 sổ quyết định, QLDA-005 nhật ký thay đổi, danh mục tài liệu và workbook AUD-002 V2.1 trong Project.
- Workbook được kiểm tra trực tiếp: 39 sheet; các sheet 33–35 mô tả 28 ràng buộc khái niệm, 22 fixture/kịch bản tham chiếu và giới hạn kiểm thử; sheet 36–38 ánh xạ 88 thuộc tính, truy vết subsystem và đối chiếu cấu trúc.
- GitHub hiện có DOC-035 đến DOC-043 cho overlap review; DOC-043 là phân tích OVL-008.

### Tiến độ AUD-002
- 88/88 thuộc tính có candidate brief coverage; 14 cụm overlap được ghi nhận.
- Đã có review ranh giới chi tiết cho OVL-001 đến OVL-014 (DOC-036 đến DOC-049); trạng thái toàn bộ là hồ sơ dự thảo chờ domain acceptance.
- Các tài liệu review vẫn là đề xuất domain-review; chưa phê duyệt merge/keep-distinct cuối cùng hoặc measurement contract.
- Không có tuyên bố kiểm chứng thực nghiệm, calibration 0–99, DB integration hay runtime/gameplay binding từ các tài liệu này.

### Trạng thái sản phẩm và quyết định
- DEC-011/DEC-026: Unreal Engine 5.9, C++/Blueprint/Motion Matching được duyệt cho thử nghiệm prototype; Unity dự phòng; engine sản phẩm cuối chưa khóa.
- Repository vẫn ở tiền sản xuất; chưa xác minh project Unreal, build hoặc prototype chạy được.
- Workbook AUD-002 V2.1 là nguồn Project; chưa được commit nhị phân lên GitHub.
- OVR/G10 và runtime binding vẫn khóa theo các cổng bằng chứng đã quy định.

### Ưu tiên tiếp theo
1. Tiếp tục review cụm cuối OVL-014; sau đó tổng hợp toàn bộ quyết định domain cần người dùng duyệt.
2. Sau khi hoàn tất 14 cụm, tổng hợp quyết định domain-review theo từng thuộc tính và cặp overlap để người dùng duyệt.
3. Chuyển các construct được duyệt thành measurement contract; mở rộng validator và fixtures.
4. Thiết kế/kiểm thử physical schema và DB integration bằng dữ liệu SAMPLE; chưa nhập dữ liệu cầu thủ chưa xác minh.
5. Tiếp tục chuẩn bị prototype theo DEC-026, nhưng không báo cáo build/test cho tới khi thực sự chạy và có bằng chứng.


### Ghi nhận phiên tiếp tục — sau DOC-044
- DOC-043 (OVL-008) và DOC-044 (OVL-009) đã được tạo, đăng ký trong danh mục và ghi nhật ký thay đổi trên GitHub.
- OVL-008 tách cue acquisition, spatial representation, prediction, pressing/marking/shape và execution; OVL-009 tách challenge timing, sliding technique và standing technique.
- Cả hai tài liệu đều ở trạng thái đề xuất chờ domain review; không có thuộc tính nào được gộp/xóa và không có measure ID/scoring/runtime binding nào được cấp.
- Điểm tiếp tục kế tiếp: OVL-010 — goalkeeper high-ball control (GK_03, GK_07, GK_08, GK_10).


### Ghi nhận phiên tiếp tục — sau DOC-045
- DOC-045 (OVL-010) đã được tạo, đăng ký trong danh mục và ghi nhật ký thay đổi trên GitHub.
- Đối chiếu trực tiếp workbook sheets 04, 23, 27, 36 và 37: GK_03 bắt bóng; GK_07 kiểm soát bóng bổng; GK_08 đấm bóng; GK_10 quyết định băng ra.
- Bảo toàn phân lớp nguồn: GK_07 vẫn BASELINE_COMPOSITE_PENDING_ABLATION; không được tự chuyển thành scalar ability hoặc bật OVR/runtime.
- Tách cơ hội catchable, punch-appropriate, claim/command, stay/hold, sweeper-go, sweeper-stay và no-valid-intervention; tách quyết định, di chuyển, tiếp xúc và outcome.
- Điểm tiếp tục kế tiếp: OVL-014 — final cross-cluster consistency and boundary review; sau đó tổng hợp các điểm cần domain approval.


### Ghi nhận phiên tiếp tục — sau DOC-046
- DOC-046 (OVL-011) đã được tạo, đăng ký trong danh mục và ghi CHG-072 trên GitHub.
- Đối chiếu trực tiếp workbook sheets 04, 23, 27, 36 và 37: GK_05 phán đoán trước cú sút; GK_01 phản xạ sau tín hiệu; GK_02 thực thi bay người; GK_06 xử lý 1v1 dạng composite.
- Bảo toàn phân lớp nguồn: GK_06 vẫn BASELINE_COMPOSITE_PENDING_ABLATION và disabled; không cộng trùng với GK_01/GK_02/GK_05/GK_04/GK_10.
- Thiết lập ranh giới thời gian trước/sau khi bóng rời chân, chống temporal leakage, phân loại cơ hội cứu bóng và xử lý dữ liệu phản ứng bị kiểm duyệt/censored.
- Điểm tiếp tục kế tiếp: OVL-012 — cognitive constructs (ATTR_MENTAL_02, _03, _05, _06, _07, _08, _10).


### Ghi nhận phiên tiếp tục — sau DOC-047
- DOC-047 (OVL-012) đã được tạo, đăng ký trong danh mục và ghi CHG-073 trên GitHub.
- Đối chiếu trực tiếp workbook sheets 04, 20, 27, 36 và 37: phân biệt bảy cấu trúc nhận thức từ thu nhận tín hiệu đến biểu diễn không gian, dự báo, đánh giá rủi ro, lựa chọn, vận dụng chiến thuật và thích nghi.
- Không suy diễn trạng thái nội tâm từ tỷ lệ thành công hoặc kết quả trận; yêu cầu information envelope hợp lệ, ground truth/feasible-action set, uncertainty và opportunity denominator.
- Giữ nguyên bảy thuộc tính BASELINE_ABILITY theo nguồn; không merge, không tạo scoring, không OVR/runtime binding.
- Điểm tiếp tục kế tiếp: tổng hợp gói quyết định domain acceptance và lập thứ tự ưu tiên hoàn thiện 82 validator còn thiếu.


### Ghi nhận phiên tiếp tục — sau DOC-048
- DOC-048 (OVL-013) đã được tạo, đăng ký trong danh mục và ghi CHG-074 trên GitHub.
- Đối chiếu trực tiếp workbook sheets 04, 21, 27, 36 và 37: tách chất lượng vị trí, quỹ đạo di chuyển không bóng, di chuyển trong vòng cấm, thời điểm chạy chỗ và nhận diện/khai thác khoảng trống.
- Bổ sung kiểm soát phối hợp để tránh nhiều cầu thủ cùng lao vào một khoảng trống; tính đến decoy/pinning, vai trò, chỉ dẫn chiến thuật, offside timestamp, teammate attribution và khả năng thể chất.
- Giữ nguyên năm thuộc tính BASELINE_ABILITY; không merge, không tạo scoring, không OVR/runtime binding.
- Điểm tiếp tục kế tiếp: OVL-014 — final cross-cluster consistency and boundary review.


### Ghi nhận phiên tiếp tục — sau DOC-049
- DOC-049 (OVL-014) đã được tạo, đăng ký trong danh mục và ghi CHG-075 trên GitHub.
- Hoàn tất lượt rà soát tài liệu 14/14 cụm OVL ở mức dự thảo; không đồng nghĩa 14/14 đã được domain phê duyệt.
- Crosswalk kiểm tra: 88/88 ID khớp giữa sheet 04, 36 và 37; 88/88 lớp lưu trữ khớp data layer trace; 88/88 chiều giá trị khớp ma trận đo lường.
- Ghi nhận các tồn đọng ưu tiên: 53/88 phép đo còn generic/underspecified; 6/88 thuộc tính có pilot validator, 82/88 chưa có; 0/88 được empirical validation; chưa có DDL/DB integration.
- Giữ 88/88 thuộc tính OVR excluded by default; 88/88 runtime binding proposed only. Hai composite vẫn chờ ablation; các lớp risk/state/profile/descriptive/response tiếp tục tách biệt.
- Bước kế tiếp: chuẩn bị gói domain acceptance, thống nhất authority hierarchy của định nghĩa, duyệt/hoàn trả 14 review, và ưu tiên validator coverage cho 82 thuộc tính chưa có.


### Ghi nhận phiên tiếp tục — sau DOC-050
- DOC-050 (AUD-002 Domain Acceptance Decision Pack) đã được tạo, đăng ký trong danh mục và ghi CHG-076 trên GitHub.
- Gói này đưa ra sáu quyết định chờ project owner review: D-01 authority hierarchy/versioning; D-02 trạng thái 14 boundary reviews; D-03 safeguards cho data class đặc biệt; D-04 nguyên tắc ưu tiên validator; D-05 trình tự measurement/cohort; D-06 tiếp tục khóa OVR/G10 và runtime binding.
- Các khuyến nghị mặc định không tự thay đổi thuộc tính, không đánh dấu cổng nghiệm thu và không mở gameplay binding.
- Điểm tiếp tục kế tiếp: sau khi project owner duyệt DOC-050, lập inventory validator 88 thuộc tính và đề xuất first-wave coverage dựa trên gameplay criticality, measurement readiness, overlap risk và khả năng tạo ground truth.


### Ghi nhận phiên tiếp tục — sau DOC-051
- Project owner đã duyệt toàn bộ D-01..D-06 trong DOC-050.
- DOC-051 xác lập thứ tự validator: W0 gồm 6 pilot hiện hữu; W1 gồm 21 thuộc tính gameplay cốt lõi; W2 gồm 55 baseline còn lại; W3 gồm 6 thuộc tính lớp đặc biệt cần kiểm soát riêng.
- Đã thêm `data/measurement_contract/validator_backlog.csv` với 88/88 ID và trạng thái ưu tiên; đây là backlog, không phải bằng chứng 88 validator đã được triển khai.
- Đã mở rộng `registry_validator.py` để kiểm tra 88 dòng backlog, pilot coverage, phân bổ wave và cấm mở OVR/runtime; thêm `test_validator_backlog.py`.
- Hiện chỉ 6 thuộc tính W0 có validator logic pilot. 82 thuộc tính còn lại chưa có validator đo lường riêng; CI xác minh thay đổi đang chờ chạy.
- Điểm tiếp tục kế tiếp: xác minh CI, sau đó harden W0 và bắt đầu W1 theo nhóm kỹ thuật/tương tác bóng.


### Ghi nhận xác minh CI — W0 pilot validator
- GitHub Actions run #22 (commit `59314258`) hoàn tất SUCCESS: 43/43 unit tests PASS.
- Structural validator xác nhận: attribute registry 88/88; candidate brief coverage 88/88; overlap review 14/14; validator backlog 88/88 với W0=6, W1=21, W2=55, W3=6.
- W0 đã được gia cố bằng measure-to-attribute ownership, timestamp ISO-8601 có timezone và kiểm tra số hữu hạn cho raw values/rate denominators.
- Đây là bằng chứng kiểm thử logic phần mềm, không phải empirical validation, calibration, fairness, ablation hoặc DB integration.
- Điểm tiếp tục kế tiếp: đặc tả hợp đồng đo W1 theo nhóm kỹ thuật và tương tác bóng; chưa tạo 0–99 anchors hay runtime bindings.


### Ghi nhận phiên tiếp tục — W1-A
- DOC-052 đã được tạo và đăng ký: hợp đồng đo ứng viên cho 11 thuộc tính kỹ thuật/tương tác bóng.
- Phân tách event window và ownership cho first touch, close control, dribbling, short/long pass, through ball, crossing, finishing, contact quality, first-touch direction và shielding.
- Đặc biệt giữ cờ review cho overlap TECH_02 với BALL_01/BALL_02; không tự tạo measure ID hoặc gộp/đổi thuộc tính.
- W1-A mới là thiết kế hợp đồng ứng viên; chưa phải 11 validator đã được code hoặc phép đo đã được kiểm chứng.
- Điểm tiếp tục kế tiếp: W1-B — đặc tả hợp đồng đo cho 10 thuộc tính còn lại của W1 (physical movement, attacking movement, defence and goalkeeper), rồi chuyển các contract đã review thành validator fixtures.

### Ghi nhận phiên tiếp tục — hoàn tất thiết kế ứng viên W1
- DOC-053 đã được tạo và đăng ký cho 10 thuộc tính W1-B: PHY_02/03, ATTACK_01/02/04/05, DEF_01/02, GK_01/03.
- W1-A (DOC-052: 11 thuộc tính) và W1-B (DOC-053: 10 thuộc tính) hiện bao phủ đủ 21/21 thuộc tính W1 ở mức candidate measurement contract.
- DOC-053 giữ rõ ranh giới giữa vận tốc tối đa và tăng tốc; vị trí tấn công và di chuyển không bóng; nhận diện khoảng trống và chạy chỗ; nhận thức phòng ngự và thực thi cắt bóng; phản xạ và bay người; bắt bóng và quyết định/kiểm soát bóng bổng.
- Có yêu cầu actor-observation envelope cho các phép đo nhận thức/khai thác khoảng trống; không chấm theo thông tin toàn tri mà tác nhân không thể quan sát.
- Cả DOC-052 và DOC-053 đều chưa tạo formal measure IDs, chưa xác lập thresholds/0–99, chưa thay đổi data class, OVR hay runtime binding.
- Bước tiếp theo: rà soát tính nhất quán giữa 21 candidate contracts với workbook (đặc biệt đơn vị, cửa sổ sự kiện, opportunity denominator và các cặp overlap); sau đó chuyển từng nhóm đã đủ định nghĩa thành measure registry và validator fixtures. Chỉ code những hợp đồng đã có căn cứ, không tự điền giả định vào các trường TBD.

### Ghi nhận audit nhất quán W1 — DOC-054
- Đối chiếu backlog, DOC-052, DOC-053 và workbook AUD-002 V2.1 sheet 27: 21/21 ID W1 được bao phủ đúng một lần, không trùng.
- Phát hiện 16/21 dòng ma trận đo W1 còn generic/underspecified; năm dòng có wording cụ thể hơn nhưng vẫn chưa phải measurement contract được duyệt.
- Hai mismatch cần project owner review: ATTR_PHY_02 có construct là tốc độ tối đa nhưng method text nghiêng về hiệu suất/chi phí vận động; ATTR_ATTACK_04 có construct là canh thời điểm chạy nhưng method text lại lặp mô tả duy trì/chi phí thể chất.
- DOC-054 ghi nhận đề xuất làm rõ; chưa tự sửa workbook nguồn và chưa tạo formal measure IDs.
- Điểm tiếp tục kế tiếp: lập source correction proposal có kiểm soát cho hai mismatch, đồng thời làm rõ 16 dòng generic theo từng construct; chỉ sau khi các trường measure/event/opportunity/unit/annotation được chốt mới tạo registry và validator W1.

### Ghi nhận DOC-055 — đề xuất hiệu chỉnh source matrix
- DOC-055 đề xuất wording thay thế cho ATTR_PHY_02 và ATTR_ATTACK_04 sau khi DOC-054 phát hiện construct-to-measure mismatch.
- PHY_02 được đề xuất lấy peak running velocity (m/s) làm raw measure chính; running economy/energy cost không được dùng thay cho maximum velocity.
- ATTACK_04 được đề xuất đo run-initiation timing offset, arrival-time/space error và onside margin; không dùng mô tả maintenance/cost thể chất.
- Đây là đề xuất thay đổi nguồn chuẩn, chưa được áp dụng vào workbook. Cần project owner duyệt rõ trước khi chỉnh workbook canonical.
- Trong khi chờ duyệt, các hợp đồng W1 vẫn là candidate; chưa tạo formal measure IDs hoặc validator cho các phép đo đang mơ hồ.


### Ghi nhận DOC-057 — W1 measurement gap resolution
- Tạo DOC-057 với operational protocols ứng viên cho 14 thuộc tính W1 còn generic/underspecified sau DOC-056: TECH_02, TECH_03, TECH_04, TECH_08, TECH_09, TECH_11, BALL_01, BALL_03, PHY_03, ATTACK_01, ATTACK_02, ATTACK_05, DEF_01 và GK_03.
- Mỗi contract candidate làm rõ raw observations, event window, eligible opportunity, exclusions, controls, fixtures và ranh giới với construct lân cận.
- DOC-057 và DOC-009 đã được cập nhật trên GitHub; CHG-084 được ghi vào nhật ký thay đổi.
- Trạng thái vẫn là candidate chờ domain/measurement review. Chưa tạo formal measure IDs, chưa sửa workbook V2.1/V2.2, chưa thay data class/taxonomy, chưa mở scoring/OVR/G10/runtime binding.
- Việc tiếp theo: kiểm tra consistency từng candidate với định nghĩa gốc và overlap dossiers DOC-036..049; sau review mới lập change proposal cho workbook và triển khai validator W1 theo batch.


### Ghi nhận DOC-058/DOC-059 — W1 cross-contract review
- Đã đối chiếu 14 candidate protocols DOC-057 với workbook AUD-002 V2.1 (39 sheet), gồm source definitions và measurement matrix.
- Blocker chính: ATTR_TECH_02 và ATTR_BALL_01 có định nghĩa nguồn chồng lấn đáng kể về first contact và favorable post-contact state. Phân chia "contact cleanliness" vs "controllable outcome" trong DOC-057 chưa được source hỗ trợ và không được coi là approved distinction.
- Các gap cần làm rõ tiếp: TECH_08/09/11, PHY_03, ATTACK_02/05, DEF_01, GK_03 và chi tiết protocol TECH_03. DOC-058 ghi nhận findings; DOC-059 trình bày ba lựa chọn xử lý overlap, khuyến nghị tạm thời Option C (giữ nguyên cả hai, chưa scoring riêng cho đến khi có bằng chứng).
- DOC-009 đã đăng ký DOC-058 và DOC-059; CHG-085 đã ghi vào nhật ký.
- Giới hạn kiểm tra: workbook V2.2 được DOC-056 mô tả nhưng binary V2.2 chưa hiện diện trong Project; lần review này kiểm tra trực tiếp V2.1 và ghi nhận V2.2 theo DOC-056, không tuyên bố tái kiểm chứng V2.2.
- Không sửa workbook hoặc source definitions; chưa tạo formal measure IDs/validators cho các hợp đồng còn mơ hồ; OVR/G10/runtime vẫn khóa.
- Chờ project owner chọn Option A/B/C trong DOC-059 trước khi lập change proposal liên quan TECH_02/BALL_01. Các gap còn lại có thể tiếp tục được làm rõ trong DOC-060 mà không sửa source baseline.


### Cập nhật DEC-027 / DOC-060 — 2026-12-22
- Project owner đã chọn Option C trong DOC-059: giữ nguyên source definitions và IDs ATTR_TECH_02 / ATTR_BALL_01; ghi nhận overlap chưa giải quyết; không chấm điểm độc lập cho hai thuộc tính cho đến khi có bằng chứng phân biệt construct.
- Quyết định đã được ghi chính thức thành DEC-027 trong QLDA-002; DOC-059 chuyển trạng thái OWNER DECISION RECORDED — OPTION C APPROVED.
- DOC-060 đã được tạo để cụ thể hóa yêu cầu chỉnh lý các protocol còn gap: TECH_08/09/11, ATTACK_02/05, GK_03; đồng thời làm chặt TECH_03, PHY_03 và DEF_01.
- DOC-009 cập nhật lên v1.4.0, đăng ký DOC-060 và phản ánh trạng thái DEC-027/DOC-059; CHG-086 ghi nhật ký.
- Chưa sửa workbook, source definitions, data class, schema, formal measure IDs, validators, scoring, OVR/G10 hoặc runtime. Các hợp đồng W1 vẫn là ứng viên; cần controlled fixtures, reliability, discriminant/incremental validity và domain approval trước khi promotion.


### Cập nhật DOC-061/DOC-062 — 2026-12-22
- DOC-061 hợp nhất 14 candidate protocols W1 sau cross-contract review; DOC-057 được thay thế ở phần candidate wording, không thay đổi source definitions/IDs/taxonomy/data class.
- DEC-027 được áp dụng: TECH_02 và BALL_01 cùng shared first-touch research track; không independent score/duplicate ability credit trong khi overlap chưa được chứng minh phân biệt.
- DOC-062 đặc tả fixture scenarios cho cả 14 thuộc tính, gồm expected classification và các trạng thái NOT_ASSESSED, INVALID, CENSORED, OCCLUDED, AMBIGUOUS, duplicate event và missing denominator.
- DOC-009 cập nhật v1.4.1, CHG-087 đã ghi nhật ký.
- Trạng thái vẫn là candidate/test-design; chưa có formal measure IDs, production validators, CI run cho fixture suite, scientific reliability/validity, workbook V2.3 hoặc runtime binding. Workbook V2.2 binary chưa được kiểm tra độc lập.


### Ghi nhận DOC-063 — chuẩn hóa cấu trúc fixture W1
- Tạo DOC-063 v0.1.0 đề xuất envelope JSON có version cho 14 protocol candidate W1 trong DOC-061 và test scenarios DOC-062.
- Schema tách riêng source/protocol provenance, scenario/environment, opportunity eligibility, event identity, raw observation, annotation, expected structural assertion và uncertainty/censoring; định nghĩa các trạng thái không được đánh đồng (NOT_ASSESSED, INVALID, PARTIAL, CENSORED, UNAVAILABLE, AMBIGUOUS).
- Kiểm tra kiến trúc GitHub hiện có: `tools/measurement_contract/validator.py` và unit tests là validator dự thảo cho sáu W0 pilot; workflow `.github/workflows/measurement-contract-tests.yml` chạy unit tests và registry structural check. Chúng chưa triển khai 14 fixture W1. Tài liệu lịch sử ghi nhận W0 validator 43/43 unit tests PASS và bộ contract validator 20/20 PASS ở các lần chạy trước; không có test run mới cho DOC-063/W1 trong lượt này.
- Chưa sửa code hoặc CI, chưa biến schema đề xuất thành production contract; chưa sửa workbook V2.1/V2.2, định nghĩa nguồn, taxonomy, measure IDs, scoring, OVR/G10 hay runtime binding.
- DOC-063 và metadata đã được đăng ký; bước kế tiếp là rà soát mapping từng fixture DOC-062 vào schema và xác định những trường còn thiếu trước khi đề xuất triển khai additive lên validator W0.


### Hiệu chỉnh coverage DOC-062 — BALL_03
- Rà soát danh sách 14 attribute IDs trong DOC-061 với fixture matrix DOC-062 phát hiện thiếu ATTR_BALL_03 (Che chắn bóng), dù phạm vi tài liệu ghi đủ 14 thuộc tính.
- DOC-062 được cập nhật lên v0.2.0, bổ sung năm fixture SH-01..SH-05 cho áp lực tranh chấp hợp lệ, bóng ở gần nhưng bị đối thủ tiếp cận, không có cơ hội che chắn, chủ động chuyền bóng và sự kiện gián đoạn/telemetry không đủ để quy trách nhiệm.
- Sau hiệu chỉnh, fixture matrix có nhóm riêng cho cả 14 attribute IDs; TECH_02/BALL_01 vẫn dùng shared first-touch research track theo DEC-027.
- Đây là kiểm tra coverage tài liệu, không phải thực thi validator hoặc xác nhận scientific validity. Không sửa workbook, source definitions, schema production, scoring, OVR/G10 hay runtime.


### DOC-064 — kiểm toán mapping fixture W1 sang schema
- Kiểm kê DOC-062 v0.2.0: 67 dòng kịch bản trên 13 nhóm fixture, bao phủ 14 attribute IDs; TECH_02/BALL_01 là một shared first-touch research track theo DEC-027.
- DOC-062 hiện là mô tả tình huống và expected handling bằng văn bản, chưa phải 67 JSON fixture và chưa có dữ liệu thực thi đầy đủ. DOC-063 v0.1.0 còn thiếu extension chi tiết cho nhiều thuộc tính và chưa chuyển các mô tả thành event/opportunity/observation/expected assertion có định danh.
- DOC-064 ghi nhận mapping status theo nhóm trường, extension cần thiết cho từng thuộc tính, các rủi ro hindsight/circular ground truth, denominator, duplicate event, attribution, intentional release và censoring.
- Chưa tạo JSON fixture giả bằng placeholder; chưa triển khai validator W1/CI; không sửa workbook V2.1/V2.2, source definitions, scoring, OVR/G10 hoặc runtime.
- Bước kế tiếp: cập nhật DOC-063 v0.2.0 theo các extension trong DOC-064, sau đó chọn một vertical slice deterministic để tạo JSON fixture mẫu và kiểm tra thủ công trước khi viết code validator.


### Cập nhật DOC-063 v0.2.0 — sau mapping audit DOC-064
- Nâng DOC-063 lên v0.2.0: tách rõ `expected_execution` (tính hợp lệ/khả năng nạp fixture) và `expected_assessment` (trạng thái cơ hội/đánh giá); không cho phép nhầm VALID fixture với ASSESSED hoặc INVALID assessment với INVALID_FIXTURE.
- Bổ sung extension candidate có namespace/version cho đủ 14 attribute IDs: first-touch shared track, close control, dribbling, through ball, crossing, finishing, shielding, agility, attacking positioning, off-ball movement, exploiting space, defensive awareness và catching.
- Thêm yêu cầu evidence/rubric provenance cho eligibility, intent, actor visibility, catchability và attribution; tách pre-action feasibility/intent khỏi downstream execution/outcome; thiếu evidence không tự động thành zero/failure.
- Đồng bộ JSON envelope example, DOC-009 và CHG-091. DOC-063 vẫn là schema proposal chờ review; DOC-062 vẫn là 67 scenario rows dạng prose, chưa phải JSON fixtures.
- Chưa tạo fixture giả hoặc validator W1; chưa thay đổi code/CI, workbook V2.1/V2.2, source definitions, formal measure IDs, thresholds, scoring, OVR/G10 hay runtime.
- Bước kế tiếp: chọn vertical slice deterministic có thể tạo fixture cấu trúc mà không bịa ground truth. Ưu tiên PHY_03 PREPLANNED chỉ khi protocol/fixture DOC-061/062 cung cấp đủ controlled inputs; nếu thiếu, chọn TECH_03 boundary fixture có dữ liệu giả lập được gắn nhãn synthetic và chỉ assert cấu trúc/handling.


### DOC-063 v0.3.0 và vertical slice PHY_03 — 2026-12-22
- Nâng DOC-063 lên v0.3.0: bổ sung provenance có phiên bản cho event-type vocabulary và observation-variable measurement dictionary; mỗi event/observation trong fixture thực thi phải tham chiếu đúng registry đã khai báo.
- Tạo ba JSON fixture tổng hợp trong `fixtures/aud002_w1/phy_03/`: AG-01 (ELIGIBLE/ASSESSED), AG-03 (INELIGIBLE/INVALID, không vào denominator) và AG-05 (ELIGIBLE/CENSORED, không tạo dữ liệu stabilization giả).
- Tạo DOC-065 ghi nhận kết quả rà soát thủ công: 3/3 file parse JSON và 3/3 vượt qua kiểm tra cấu trúc giới hạn gồm unique IDs, liên kết event/opportunity, vocabulary/dictionary refs và expected namespaces.
- Đây không phải W1 validator, JSON Schema execution, CI run, domain approval hoặc empirical validation. Toàn bộ actor, số liệu, event, label và vocabulary đều synthetic; không phải benchmark hay ngưỡng đo. Source/workbook provenance explicit unavailable.
- Đã đăng ký DOC-065, DOC-063 v0.3.0 trong DOC-009 và ghi CHG-092/093. Không sửa code/CI, workbook V2.1/V2.2, source definitions, formal measure IDs, thresholds, scoring, OVR/G10 hoặc runtime.
- Bước tiếp theo: rà soát DOC-065 và chuẩn hóa quy tắc denominator/censoring cho PHY_03 với domain owner; sau đó mới xem xét JSON Schema và validator W1 additive, bảo toàn toàn bộ W0 tests/behavior.


### DOC-063 v0.4.0 — tách mẫu số cơ hội và mẫu số endpoint
- Rà soát DOC-061/062 phát hiện một boolean `denominator_membership` duy nhất chưa đủ: nó trộn lẫn số cơ hội đủ điều kiện với số quan sát endpoint thực sự assessable.
- DOC-063 v0.4.0 thay boolean đó bằng `denominator_memberships` có `denominator_id`, `denominator_scope`, inclusion, reason và rule version; thêm `endpoint_assessments` để một trial có thể vừa có endpoint ASSESSED vừa có endpoint CENSORED.
- Điều chỉnh AG-05: cơ hội vẫn ELIGIBLE và được giữ trong eligible-opportunity cohort; các quan sát approach/turn đã có vẫn ASSESSED; riêng stabilization_time là CENSORED và không vào complete-case assessable denominator. Không bịa thời gian ổn định.
- AG-01 và AG-03 cũng được chuyển sang scoped denominator representation. Ba fixture được fetch lại và kiểm tra thủ công: 3/3 parse JSON, 3/3 đạt consistency checks gồm absence of deprecated boolean, parity của expected-vs-actual scoped denominators/endpoints, reference checks và censoring semantics.
- Đây là đề xuất biểu diễn dữ liệu và quy tắc complete-case trong fixture tổng hợp, không phải quyết định estimand/phương pháp thống kê đã được domain owner duyệt. Nếu sau này chọn censoring-aware estimator, cần khai báo estimand, method, assumptions và version riêng.
- Cập nhật DOC-065, README, DOC-009 và CHG-094. Chưa sửa validator/CI, code gameplay, workbook/source definitions, thresholds/scoring, OVR/G10 hoặc runtime.
- Gate kế tiếp: domain/measurement review xác nhận định nghĩa eligible opportunity, endpoint completeness và cách báo cáo censoring cho PHY_03; chỉ sau đó mới đặc tả JSON Schema/validator W1.


### DOC-066 — kế hoạch triển khai W1 JSON Schema và validator
- Đã tạo DOC-066 v0.1.0 làm kế hoạch kỹ thuật cho bước chuyển DOC-063 v0.4.0 sang kiểm tra bằng máy.
- Kiến trúc đề xuất có ba phần độc lập: JSON Schema kiểm tra cấu trúc; semantic validator kiểm tra tham chiếu và bất biến liên bản ghi; CLI W1 riêng. W0 validator/tests/registry validator giữ nguyên.
- Chưa thêm thư viện ngoài, chưa tạo JSON Schema, chưa viết W1 validator, chưa thêm test hoặc sửa CI. Lý do: Python standard library không cung cấp JSON Schema engine đầy đủ; cần quyết định rõ giữa dependency được pin cho W1 và structural validator standard-library-only (không được tự nhận là JSON Schema compliant).
- Kế hoạch test bao gồm schema/version, ID/reference, vocabulary/dictionary, assessment namespaces, scoped denominators, endpoint censoring/partial states, duplicate/shared events, DEC-027 và actor-visible evidence; bắt buộc chạy lại W0 suite nguyên trạng.
- DOC-066 là implementation plan, không phải implementation result. DOC-061/062 vẫn chờ domain/measurement approval; complete-case/censoring-aware estimand chưa được chuyên gia phê duyệt; V2.2 workbook chưa được kiểm tra độc lập.
- Đã đăng ký DOC-066 và CHG-095. Không sửa workbook/source definitions, gameplay, scoring, OVR/G10 hoặc runtime.
- Gate tiếp theo: kiểm tra cấu trúc thư mục/dependency policy của repository, chốt phương án JSON Schema engine, rồi mới triển khai schema và W1 validator theo hướng additive.


## Cập nhật trạng thái AUD-002 — W1 validator implementation candidate

- Đã triển khai JSON Schema Draft 2020-12 candidate tại `schemas/aud002_w1/fixture.schema.json`, W1 package độc lập tại `tools/measurement_contract/w1/`, CLI và bộ test.
- Dependency `jsonschema==4.23.0` được pin riêng trong `requirements-w1.txt`; W0 tiếp tục standard-library-only, không sửa module/test W0.
- GitHub Actions run [51004438026](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51004438026) SUCCESS: compileall, W0 unit tests, 88-attribute registry validator, W1 schema/semantic tests và CLI trên 3 fixture PHY_03 synthetic.
- Workflow được cập nhật để chạy lại W1 khi W1 package, schema, dependency hoặc fixture W1 thay đổi.
- DOC-067 ghi nhận implementation và giới hạn. DOC-063 vẫn là schema candidate; DOC-061/062 và denominator/estimand policy vẫn cần domain/measurement approval.
- Chỉ có 3/67 scenario rows và 1/14 fixture groups được kiểm tra bằng máy. Không suy rộng kết quả này sang 88 thuộc tính hoặc toàn bộ W1.
- Source workbook V2.2/provenance chưa được xác minh độc lập trong lượt này; production vocabulary/dictionary, DB/DDL, migration, import/telemetry integration chưa có.
- OVR/G10, scoring, thresholds, measure IDs và runtime binding tiếp tục khóa; DEC-027 vẫn cấm independent scoring cho TECH_02/BALL_01 shared track.

**Ưu tiên tiếp theo:** (1) review domain/measurement cho PHY_03 eligibility, endpoint completeness và denominator/estimand; (2) mở rộng validator tests theo DOC-063 cross-record rules và các negative fixtures; (3) chọn fixture group tiếp theo sau khi protocol cung cấp đủ evidence, không tự tạo ground truth; (4) sau đó mới thiết kế DB integration/migration.


## Cập nhật mới nhất — DOC-068 W1 implementation gap audit

- Rà soát lại implementation hiện tại so với DOC-063 v0.4.0 cho thấy W1 validator chưa bao phủ toàn bộ normative contract. Tạo DOC-068 để ghi rõ 10 khoảng trống, tránh hiểu nhầm 3 fixture PHY_03 PASS đồng nghĩa toàn bộ schema đã được triển khai.
- Đã siết semantic validator: event timestamp và observation timestamp phải xác định UTC tường minh; timestamp không timezone hoặc offset khác UTC bị từ chối. Bổ sung 4 negative tests tương ứng.
- GitHub Actions run [#34](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51004992650) SUCCESS trên commit chứa validator và 4 negative tests UTC; toàn bộ 9 bước chính thành công gồm W0 unit tests, registry validator, W1 schema/semantic tests và CLI trên 3 fixture PHY_03. Các commit sau đó chỉ cập nhật tài liệu, không thay đổi code đã được run #34 kiểm thử.
- Các gap còn đáng chú ý: assertion/evidence references; actor-visible evidence cho nhận thức; chronology/cycle của event; tính nhất quán đầy đủ giữa endpoint state và denominator; lineage của derived observations; kiểm chứng estimand refs; DEC-027 cho shared TECH_02/BALL_01; xác minh source/vocabulary/dictionary provenance.
- DOC-068 đã được đăng ký trong danh mục tài liệu và CHG-097 trong nhật ký thay đổi. DOC-063 vẫn là candidate; DOC-067 là implementation candidate, không phải production approval.
- **Vai trò project owner:** chỉ cần hỗ trợ các quyết định bóng đá khi có ví dụ rõ ràng (ví dụ tình huống có thực sự là cơ hội tranh chấp, thủ môn có thể bắt bóng, cầu thủ có quyền lựa chọn vị trí hay không). Không yêu cầu project owner đọc code, tự kiểm tra CI hoặc thực hiện thao tác kỹ thuật.
- Gate kế tiếp: xác nhận CI cho HEAD; sau đó ưu tiên các kiểm tra assertion/evidence và chronology có thể suy ra trực tiếp từ DOC-063. Các quy tắc cần phán đoán bóng đá sẽ được chuyển thành câu hỏi ngắn, có tình huống minh họa và đề xuất mặc định để project owner duyệt.


## Bổ sung W1 — kiểm tra thứ tự sự kiện và CI run #37

- Thêm kiểm tra parent event không được xảy ra sau child event; event parent graph không được có chu trình; annotation evidence window không được đảo thời gian.
- Bổ sung 3 negative tests cho ba điều kiện trên. Giữ nguyên quy tắc cho phép sự kiện cùng timestamp khi độ chính xác khai báo không phân biệt được thứ tự.
- GitHub Actions [run #37](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51005254533) SUCCESS, commit `21837e03b1e1f1068844e629677fee8a21bc53e4`; cả 9 bước chính đều thành công. Run bao gồm W0 unit tests, registry 88 thuộc tính, W1 schema/semantic tests và CLI ba fixture PHY_03.
- DOC-068 cập nhật GAP-04: structural chronology đã được thực thi; actor-visible evidence và causal/domain interpretation vẫn cần review. CI pass chỉ áp dụng cho code tại commit nêu trên; các commit tiếp theo trong lượt này chỉ cập nhật tài liệu.


## W1 — assertion contract guard (CI run #40)

- JSON Schema hiện chỉ chấp nhận bốn comparison mode được DOC-063 khai báo: EXACT, SET_MEMBERSHIP, REFERENCE_EQUALITY, MUST_BE_ABSENT. Bổ sung hỗ trợ trường evidence_refs và adjudication_ref tùy chọn.
- Semantic validator kiểm tra assertion_id không trùng trong từng namespace expected_execution/expected_assessment; mọi evidence_refs/adjudication_ref nếu được khai báo phải trỏ tới event, opportunity, observation hoặc annotation có thật trong fixture.
- Bổ sung 3 negative tests: comparison mode ngoài danh sách, evidence ref không tồn tại, assertion ID trùng. GitHub Actions [run #40](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51006400931) SUCCESS trên commit `7d4b0234fd988b598689907be35e110a76880b3a`; đủ 9 bước chính.
- Phạm vi còn mở: validator chưa tự phân loại assertion nào phụ thuộc domain adjudication để bắt buộc evidence; chưa xác thực semantic target path. Không tuyên bố full conformance DOC-063.


## W1 — endpoint/raw observation state consistency (CI run #42)

- Validator đối chiếu trạng thái đánh giá của endpoint với trạng thái của raw observation mà endpoint tham chiếu; ví dụ endpoint ASSESSED không được trỏ tới observation PARTIAL.
- Thêm negative test cho trường hợp hai trạng thái lệch nhau.
- GitHub Actions [run #42](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51006545488) SUCCESS trên commit `219fa3f5a07cb483888a43a3c35f2302df913e0e`; cả 9 bước chính hoàn thành.
- DOC-068 cập nhật GAP-05; các quy tắc denominator còn lại chỉ được bổ sung khi DOC-063 định nghĩa rõ, không tự suy diễn.


## Cập nhật mới nhất — DOC-069 cognition visibility và DEC-027 shared first-touch

- Đã đối chiếu DOC-061/062/063 với schema và semantic validator hiện tại cho hai invariant ưu tiên: actor-visible cognition (ATTACK_05/DEF_01) và shared first-touch (TECH_02/BALL_01).
- Tạo DOC-069: nguyên tắc nghiệp vụ đã rõ nhưng schema extension chưa định nghĩa đủ cấu trúc JSON có kiểu, requiredness theo scenario, enum, reference path và vị trí score output bị cấm. Nếu tự đoán field path lúc này sẽ tạo validator có vẻ đúng nhưng không thực sự chứng minh được invariant.
- DOC-069 đã được đăng ký trong DOC-009 và CHG-101. Không thay đổi code hoặc CI trong lượt này; đây là audit contract để tránh triển khai sai. DOC-063 v0.4.0 vẫn là candidate.
- **Bước kỹ thuật kế tiếp:** chuẩn hóa extension schema có version cho cognition visibility và shared first-touch; sau đó mới thêm semantic guards cùng negative fixtures cho cue bị che khuất, hindsight leakage, duplicate reception/event/opportunity và independent score output.
- DEC-027 vẫn giữ nguyên: TECH_02/BALL_01 dùng chung research track, không có independent score, OVR/G10 contribution hay runtime modifier.


## Cập nhật tiếp theo — DOC-070 typed extension contract proposal

- Đã kiểm tra workbook AUD-002 V2.1 được gắn trong phiên làm việc để đối chiếu đúng định nghĩa nguồn của ATTR_TECH_02, ATTR_BALL_01, ATTR_ATTACK_05 và ATTR_DEF_01. Không dùng workbook V2.1 để tuyên bố đã xác minh V2.2.
- Tạo DOC-070 đề xuất cấu trúc typed extension: actor_view, cue_window, detection_response, decision_response và shared_first_touch track. Tách bằng chứng nhận thức khỏi hành động/kết quả; đề xuất kiểm tra chronology, hindsight leakage, cue eligibility, canonical reception/event/opportunity, duplicate denominator và cấm independent score theo DEC-027.
- Đã đăng ký DOC-070 trong danh mục và CHG-102. Chưa sửa schema v0.4.0, code, fixture hay CI: các visibility state và field contract vẫn là candidate, cần domain review trước khi đóng thành machine contract.
- **Gate kế tiếp:** đối chiếu DOC-070 với DOC-061/062 từng trường và hoàn thiện bản contract review; sau khi contract được khóa mới nâng schema version và triển khai validator. Không ảnh hưởng các fixture PHY_03 hiện có.
- DEC-027 tiếp tục khóa independent scoring cho TECH_02/BALL_01; scoring, OVR/G10 và runtime vẫn ngoài phạm vi.


## Cập nhật tiếp theo — DOC-071 typed extension traceability review

- Đã đối chiếu DOC-070 với DOC-061 v0.2.0, DOC-062 v0.2.0 và DOC-063 v0.4.0 theo từng nhóm fixture và từng field.
- Xác nhận DOC-062 có **67 scenario rows / 13 fixture groups / 14 attribute IDs**. TECH_02 và BALL_01 chủ ý dùng chung nhóm FT-01..FT-07 theo DEC-027, không phải thiếu fixture group.
- Mapping field-level đã được ghi cho actor cognition ATTACK_05/DEF_01 và shared first-touch. Các gap cần khóa trước khi code gồm partial occlusion eligibility, view evidence basis, cue/response timeout, false-alarm opportunity, feasible action set, timestamp authority, shared denominator representation và canonical score-output namespace.
- 11 fixture groups còn lại không thuộc phạm vi DOC-070; không suy rộng traceability này thành full W1 coverage. Executable CI slice hiện tại vẫn chỉ có 3 fixture PHY_03 synthetic.
- Tạo DOC-071, đăng ký trong catalog và ghi CHG-103. Không sửa schema v0.4.0, validator, fixture, code hoặc CI. Không có CI run mới trong lượt này vì không có thay đổi executable.
- **Bước tiếp theo:** hoàn thiện field decision table cho các gap của cognition và DEC-027, kiểm tra exact reference namespaces/timestamp semantics trong schema và validator hiện hành; chỉ sau khi contract được khóa mới triển khai schema version mới và test additive.
- Không cần project owner hỗ trợ kỹ thuật. Nếu một quy tắc visibility/actionability cần phán đoán bóng đá, t sẽ đưa ví dụ cụ thể kèm phương án mặc định để duyệt.


### DOC-071 bổ sung — đối chiếu schema/validator thực thi hiện tại

- Kiểm tra trực tiếp `fixture.schema.json` Draft 2020-12 và `semantic_validator.py` thay vì chỉ dựa trên mô tả tài liệu.
- Xác nhận các namespace dùng chung đã có: actor.actor_id; event_id; opportunity_id; observation_id; annotation_id; vocabulary/dictionary refs; và denominator_memberships[] có scope/rule/version. Đây là các namespace phải được extension mới tái sử dụng.
- Phát hiện `extensions` hiện chỉ là object mở; schema không định nghĩa typed properties cho cognition/shared-first-touch. Semantic validator chưa kiểm tra extension, actor visibility, cue/detection/decision, reception deduplication, hindsight leakage hoặc independent score outputs.
- W1 envelope hiện chưa có canonical score-output namespace. Vì vậy chưa thể viết guard chống independent score bằng một field path tự đoán.
- Đã bổ sung DOC-071 §8 và CHG-104. Không thay schema, validator, fixtures hoặc CI; không có CI run mới.
- **Kết luận kỹ thuật:** đã xác định được các namespace nền để triển khai additive, nhưng vẫn phải giải quyết field decision table ở cognition và DEC-027 trước khi viết schema/validator chuyên biệt.


### DOC-072 — typed extension decision register

- Tạo DOC-072, phân loại 27 quyết định/field cho hai vùng mở rộng: actor-visible cognition (ATTACK_05/DEF_01) và shared first touch (TECH_02/BALL_01 theo DEC-027).
- Đã tách rõ quy tắc cấu trúc có thể kiểm định an toàn khỏi quy tắc cần domain/measurement approval và các quyết định kiến trúc cần namespace chuẩn.
- Quy tắc cấu trúc đã đủ căn cứ: dùng chung actor/event/opportunity/observation/annotation IDs; event là nguồn thời gian chuẩn; denominator_memberships chỉ lưu tại opportunity chung; extension bắt buộc extension_id/version/protocol_ref; shared first-contact event và opportunity chỉ có một định danh; intent chỉ có declaration ref khi DECLARED; không dùng hindsight.
- Các điểm chưa được tự ý quyết định: partial-occlusion eligibility, cue taxonomy, timeout/closure boundary, false-alarm exposure, feasible action set, first-touch reachability, track lifecycle, post-contact horizon và canonical score-output namespace.
- Bổ sung DOC-070 §9 để sửa cách biểu diễn candidate: loại bỏ canonical_opportunity_id song song, tránh timestamp trùng với event và bổ sung metadata extension còn thiếu.
- DOC-063 v0.4.0, schema thực thi, validator, fixtures và CI giữ nguyên. Không có CI run mới trong lượt này.
- **Bước tiếp theo:** xây dựng schema draft mới theo các structural rules đã chốt, không hard-code domain vocabularies còn mở; tạo fixture synthetic chỉ kiểm tra reference integrity, chronology, hindsight leakage, shared identity và intent availability. Chưa đưa score guard vào code khi chưa có output namespace chuẩn.


### DOC-073 — schema v0.5.0 typed extension draft

- Tạo schema draft riêng `schemas/aud002_w1/fixture.schema.v0.5.0.draft.json`; schema v0.4.0 đang chạy và các fixture hiện tại không bị sửa.
- Draft thêm typed shapes cho ATTACK_05, DEF_01 và `shared_first_touch`, yêu cầu metadata extension theo DOC-063, tái sử dụng actor/event/opportunity/observation IDs và denominator store hiện có.
- Đã bổ sung cấu trúc non-cue opportunity để có thể biểu diễn tình huống false alarm DA-03 mà không tự định nghĩa false-alarm denominator; intent declaration ref được yêu cầu khi intent_state là DECLARED.
- Các vocabularies và ranh giới chuyên môn còn mở được để dạng string/versioned reference, không hard-code ngưỡng hay kết luận bóng đá.
- Tạo DOC-073 và ghi CHG-106. Draft chưa được nối vào CLI, semantic validator, tests hoặc CI; chưa có CI run mới. Chưa tuyên bố schema meta-validation đã hoàn tất.
- **Bước tiếp theo:** rà soát meta-conformance và thiết kế fixture structural synthetic; sau đó mới thêm semantic checks cho reference resolution, chronology, hindsight và shared identity. Trước khi đưa vào CI cần hoàn tất review domain và kiểm tra toàn bộ 67 scenario rows.


### DOC-073 bổ sung — kiểm tra cấu trúc schema draft v0.5.0

- Đã bổ sung schema condition: một detection response có `response_state=DETECTED` bắt buộc tham chiếu `detection_event_id`, theo structural rule COG-06 trong DOC-072.
- Tạo test file độc lập `tools/measurement_contract/w1/tests/test_v050_draft_schema.py`. GitHub Actions run #46 SUCCESS, bao gồm Draft 2020-12 meta-schema validation và 6 kiểm tra cấu trúc dương/âm; các kiểm tra gồm envelope compatibility, detection event, non-cue opportunity, cặp ATTR_TECH_02/ATTR_BALL_01 và intent declaration.
- Đã bổ sung baseline-diff guard để xác nhận common required fields và các $defs hiện hữu của schema v0.4.0 không bị thay đổi. GitHub Actions run #47 SUCCESS; baseline-diff guard xác nhận common required fields và toàn bộ $defs đã tồn tại trong v0.4.0 không bị thay đổi.
- **Ranh giới quan trọng:** schema v0.4.0 và production CLI/semantic validator không đổi. Schema v0.5.0 vẫn là draft riêng; CI hiện chỉ kiểm tra structural draft tests cùng pipeline cũ, chưa có semantic checks cho cross-record IDs, chronology, hindsight leakage, reachability hoặc full 67 scenario rows.
- **Bước tiếp theo:** xác nhận run #47; sau đó hoàn thiện semantic reference/chronology test harness ở chế độ draft-only, tiếp tục giữ domain vocabulary và ngưỡng đo ở trạng thái mở cho tới khi được duyệt.


### DOC-073 bổ sung — draft-only semantic reference/chronology harness

- Tạo `tools/measurement_contract/w1/draft_v050_semantic_validator.py`, không import vào production CLI và không thay đổi semantic validator v0.4.0.
- Guard hiện có: actor identity nhất quán; event/cue/non-cue/actor-view/detection/decision references phải resolve; detection/decision không xảy ra trước cue onset; evidence không được nằm sau event mốc để tránh hindsight; shared first-touch phải trỏ đúng opportunity, first-contact event và observation cùng opportunity với thứ tự incoming trước contact, contact không sau contact, post-contact sau contact.
- Test synthetic gồm positive cognition/non-cue/shared reception và negative dangling cue, actor mismatch, hindsight, wrong opportunity observation, post-contact chronology.
- GitHub Actions run #50 SUCCESS; 40 W1 tests pass cùng các bước registry 88 thuộc tính và 3 fixture PHY_03 synthetic. Run #49 từng fail vì test case wrong-opportunity không tạo sai opportunity thật; đã sửa test fixture và run #50 pass. Không che giấu lần fail này trong changelog.
- **Ranh giới:** chưa khóa partial occlusion, cue taxonomy, response timeout/closure, false-alarm denominator, feasible action set, reachability, reception lifecycle, post-contact horizon hay score output. Các temporal checks là structural consistency trên dữ liệu được cung cấp, không phải phê duyệt domain protocol.
- **Bước tiếp theo:** mở rộng test cho decision response và các tổ hợp reference/chronology; sau đó đối chiếu đầy đủ 67 scenario rows trước khi đề xuất promotion. Không cần project owner hỗ trợ kỹ thuật ở bước này.


### DOC-073 bổ sung — decision-response và uniqueness guards

- Bổ sung kiểm tra ID duy nhất cho actor-view/cue/detection-response/decision-response/non-cue trong từng extension namespace.
- Bổ sung detection event không được xảy ra trước non-cue opportunity event; decision response phải resolve cue/event/evidence, cùng actor và không trước cue onset.
- CI run #52 SUCCESS: 44 W1 tests pass; toàn bộ pipeline gồm registry 88 thuộc tính và 3 fixture PHY_03 synthetic đều pass. Run #51 bị hủy do push tiếp theo thay thế; không dùng run này làm bằng chứng pass.
- Feasible action set vẫn chỉ là reference opaque; chưa xác nhận selected action thuộc tập khả thi vì thiếu canonical action-set namespace/contract. Không tự tạo taxonomy hoặc luật gameplay.
- **Bước tiếp theo:** tiếp tục traceability từng trường sang DOC-061/062, rồi lập coverage matrix 67 scenario rows/13 fixture groups để xác định extension/test nào còn thiếu. Chỉ promotion sau domain/measurement review và coverage gate.


## Cập nhật phiên nạp nguồn và coverage audit — 2026-12-22

- Đã đối chiếu README, quy chế QLDA-001, báo cáo trạng thái, sổ quyết định, DOC-009, DOC-011, DOC-061 đến DOC-073 và lịch sử commit trên nhánh main.
- Xác nhận repository chính thức là `nguyennhk04work-prog/Football-Simulation-Game`; HEAD tại thời điểm rà soát là `b93452500fb36a2f0f3cadd8a4c8c225ba8f6eb9`.
- Đọc lại workbook AUD-002 V2.1 trong Project: 39 sheet; 88/88 ID mapping và traceability logic. Workbook V2.2 binary chưa được kiểm tra độc lập trong lượt này.
- Tạo DOC-074 và `data/measurement_contract/w1/coverage_matrix.csv`, kiểm kê 67/67 scenario rows thuộc 13 fixture groups/14 source attribute IDs.
- Coverage hiện tại: 3/67 scenario rows có fixture JSON + production W1 v0.4 validator/CLI evidence (AG-01/03/05); 17/67 có typed representation trong v0.5 draft và representative tests nhưng chưa được production CLI thực thi; 47/67 mới ở mức design/prose, chưa có row-specific executable fixture coverage.
- GitHub Actions run #52 là bằng chứng W1 CI gần nhất được xác minh trong tài liệu: 44 W1 tests pass cùng registry và 3 fixture PHY_03. Không suy rộng thành full W1, empirical validation, DB integration hay gameplay readiness.
- DEC-027 được bảo toàn: TECH_02/BALL_01 là shared research track; không independent score/OVR/G10/runtime contribution.
- Không thay source workbook, source definitions, taxonomy, data classes, scoring, OVR/G10, production schema v0.4.0 hoặc runtime binding.
- **Bước tiếp theo:** bổ sung AG-04 synthetic multi-endpoint fixture/test theo DOC-061/062, bảo toàn course-time và route-error độc lập; sau đó xem xét AG-02 reactive stratum chỉ khi cue/visibility evidence contract đủ rõ. Tiếp tục giữ FT/ES/DA draft-only cho đến khi các domain semantics cần thiết được review.


### Xác minh CI sau DOC-074 — run #53
- Thay đổi coverage CSV kích hoạt GitHub Actions run #53 (51011837145) và hoàn tất SUCCESS.
- Đã kiểm tra job/steps: compileall, W0 unit tests, registry validator 88 thuộc tính, cài dependency W1, 44 W1 schema/semantic tests và CLI trên ba fixture PHY_03 đều SUCCESS.
- Run #53 xác nhận pipeline hiện hữu không bị phá vỡ bởi thay đổi CSV; nó không chạy test trực tiếp trên 67 dòng coverage matrix và không làm tăng số scenario W1 có fixture/validator.


## 11. Cập nhật AUD-002 — AG-04 multi-endpoint fixture và CI #55

- Đã thêm fixture tổng hợp `fixtures/aud002_w1/phy_03/AG-04_fast_time_route_deviation_synthetic.json` cho tình huống hoàn thành đường chạy nhanh nhưng độ lệch đường chạy vượt mức dung sai chỉ dùng trong fixture.
- Thêm test kiểm tra course_completion_time (giây) và route_deviation (mét) được lưu/đánh giá độc lập; không tạo composite score hoặc kết luận năng lực tổng hợp.
- GitHub Actions run #55 (`51012504940`) SUCCESS: compileall, W0 tests, registry 88 thuộc tính, W1 tests và CLI bốn fixture PHY-03 đều SUCCESS. W1 unit tests tăng từ 44 lên 45.
- Coverage DOC-074: 4/67 executable synthetic rows (6.0%); 17/67 typed draft partial; 46/67 design-only. AG group: 4/5 executable, AG-02 còn thiếu.
- Production schema/CLI v0.4.0, source definitions, measurement approval, calibration, scoring, OVR/G10, DB integration và gameplay runtime không thay đổi.


## 12. Cập nhật AUD-002 — AG-02 reactive cue fixture và CI #58

- Đã thêm `fixtures/aud002_w1/phy_03/AG-02_visible_unexpected_cue_synthetic.json`: tín hiệu bất ngờ, trạng thái nhìn thấy được ghi bằng annotation riêng, sự kiện cue và bắt đầu chuyển động có timestamp riêng.
- Thêm test xác nhận stratum REACTIVE, tham chiếu annotation visibility và observation `cue_to_movement_latency` (giây); không trộn với course time/stabilization của bài preplanned và không tạo điểm năng lực.
- GitHub Actions run #58 (`51013259235`) SUCCESS: compileall, W0 tests, registry 88 thuộc tính, 46 W1 tests và CLI năm fixture PHY-03 đều SUCCESS. Run #57 bị hủy do hai lần push liên tiếp; run #58 trên commit đầy đủ đã pass.
- DOC-074 coverage: 5/67 executable synthetic rows (7.5%); 17/67 typed draft partial; 45/67 design-only. Nhóm AG: 5/5 fixture rows có kiểm thử chạy được.
- Giới hạn: annotation nhìn thấy trong fixture chỉ là dữ liệu giả lập. Chưa có mô hình/chuẩn thực nghiệm về hướng nhìn, che khuất một phần, độ nổi bật tín hiệu, thời điểm cảm nhận hoặc missed cue.
- Production schema/CLI v0.4.0, source definitions, measurement approval, calibration, scoring, OVR/G10, DB integration và gameplay runtime không thay đổi.


### AUD-002 W1 — source identity input hardening
- Siết semantic draft guard: `source_system_id` và `source_event_id` không được rỗng hoặc chỉ gồm khoảng trắng; không tự trim/normalize giá trị nguồn.
- Thêm một negative test tổng hợp cho khóa nguồn chỉ có whitespace.
- Chỉ tác động schema v0.5.0 draft và harness kiểm thử riêng; production v0.4.0, CLI, OVR/G10 và gameplay runtime không đổi. Coverage giữ nguyên 5/67 executable, 17 typed-draft partial, 45 design-only.


### AUD-002 W1 — shared reception phase integrity
- Bổ sung guard draft-only: một observation ID không được đồng thời nằm trong nhiều nhóm incoming-state/contact/post-contact.
- Guard vẫn hoạt động khi thiếu timestamp; thêm 1 negative test tổng hợp.
- Đây chỉ là tính nhất quán phân loại observation, không tự chốt vòng đời reception hay post-contact horizon. Production v0.4.0 và gameplay runtime không đổi.


### Ghi nhận AUD-002 W1 — reception phase-reference uniqueness
- Bổ sung guard draft-only từ chối một observation ID bị lặp trong cùng danh sách phase incoming-state/contact/post-contact; guard chặn trùng giữa các phase vẫn được giữ.
- Thêm negative test tổng hợp. GitHub Actions run #81 (51019361773) SUCCESS: W0 unit tests, registry 88 thuộc tính, W1 schema/semantic tests và CLI năm fixture PHY_03 đều PASS.
- Thay đổi chỉ củng cố identity/representation; không định nghĩa reception lifecycle, cross-source physical alias, reachability hoặc post-contact horizon. Production v0.4.0, coverage 5/67, OVR/G10 và gameplay runtime không đổi.
- Commit code: f4a68cefef5bfe69489c2a4baf932aaed9539c01; commit test: 0b0862fadfe81a6eb52090a7498d611dd0c5cb1d.


### AUD-002 W1 — cognition response cue-closure chronology
- CI run #104 xác nhận SUCCESS cho guard decision không xảy ra sau cue closure đã biết.
- Bổ sung draft-only guard tương tự cho detection response: detection không được xảy ra sau closure event đã được ghi nhận; thời điểm bằng closure vẫn được chấp nhận bởi order guard.
- Thêm bốn test tổng hợp cho detection/decision sau closure và equality tại closure.
- Không suy diễn cue timeout/closure, không đặt reaction-time threshold; production v0.4.0, source definitions, scoring, OVR/G10 và gameplay runtime không đổi. Chờ CI xác minh thay đổi mới.


### AUD-002 W1 — CI verification of cognition cue-closure chronology
- GitHub Actions run #106 (51023071405) completed SUCCESS on test commit f1789cec61d8bf442819421f1e9d1ac5630b0c8e.
- All configured steps passed: Python compile, W0 unit tests, 88-attribute registry structure validation, isolated W1 schema/semantic tests and five PHY_03 synthetic CLI fixtures.
- Draft-only guard now rejects detection and decision after an explicitly recorded cue closure; equality at closure is accepted. Four synthetic tests cover these boundaries.
- Coverage remains 5/67 executable, 17/67 typed-draft partial, 45/67 design-only. The shared semantic tests do not increase row-specific fixture coverage. No cue timeout/closure is inferred; production v0.4.0, source definitions, scoring, OVR/G10 and gameplay runtime remain unchanged.


### AUD-002 W1 — shared first-touch phase chronology boundary tests
- Thêm ba test tổng hợp cho các biên đã được semantic validator triển khai: incoming observation đúng thời điểm first contact bị từ chối; contact observation sau first contact bị từ chối; post-contact observation sau first contact được chấp nhận.
- Đây là kiểm thử boundary cho quy tắc ordering hiện hữu, không phải định nghĩa mới về reception lifecycle/post-contact horizon. CI đang chờ; production v0.4.0, DEC-027, source definitions, scoring, OVR/G10 và gameplay runtime không đổi.


## 10. AUD-002 W1 — first-touch observation boundary verification

- GitHub Actions #107 completed SUCCESS on 2026-12-22 (commit `a7a739d9f9448456541866cd853700e87120e003`), verifying three synthetic chronology boundary tests.
- A further two synthetic tests now cover equality at canonical first contact: contact-phase observation at the same timestamp is accepted; post-contact-phase observation at the same timestamp is rejected.
- The new increment is committed to GitHub; CI #108 completed SUCCESS on commit `b53b4cde407d648fd2e43c554b0bbf5b5bb6e032`. No production v0.4.0, source definition, scoring, OVR/G10 or gameplay runtime changes.
- This remains draft-only software verification. It does not increase row-specific W1 fixture coverage or approve reception lifecycle/domain semantics.


### AUD-002 W1 — Close Control CC-01 fixture increment — CI #114 SUCCESS
- Thêm fixture tổng hợp CC-01 cho ATTR_TECH_03: ba sự kiện chạm bóng và ba quan sát khoảng cách bóng-người chơi được gắn vào đúng một opportunity cấp chuỗi.
- Thêm ba kiểm thử tập trung: fixture hợp lệ với validator v0.4.0; ba lần chạm không bị đếm thành ba opportunity; giữ đơn vị mét và không mã hóa ngưỡng close-control hay composite score.
- Bổ sung CI step riêng để chạy thư mục TECH_03. GitHub Actions [#114](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51025340781) SUCCESS trên commit `0dfda8f3511fe4d3b517fc7e65539c8965933c97`; tất cả bước compile, W0, registry, W1, năm fixture PHY_03 và fixture TECH_03 đều pass. Coverage xác minh là 6/67 executable, 17/67 typed-draft partial, 44/67 design-only.
- CC-02..05 vẫn chưa được triển khai. Chưa chốt sequence closure, deliberate release, opponent challenge/interruption, playable-envelope/loss attribution hay tracking censoring. Không thay production schema/validator, source definitions, scoring, OVR/G10 hoặc gameplay runtime.


### AUD-002 W1 — Close Control CC-03 intentional release (pending CI)
- Bổ sung fixture CC-03: chuỗi close-control kết thúc bằng sự kiện chuyền bóng có chủ đích, được khai báo rõ bằng annotation INTENT gắn trực tiếp với event chuyền.
- Thêm hai kiểm thử: fixture qua CLI v0.4.0 và kiểm tra intentional release không bị gán nhầm thành uncontrolled loss; ý định không được suy ra từ quỹ đạo bóng.
- CC-03 đang chờ CI xác minh. Coverage đã xác minh vẫn là 6/67 executable, 17/67 typed-draft partial, 43/67 design-only; một row pending CI được theo dõi riêng. Không thay production schema/validator, scoring, OVR/G10 hoặc gameplay runtime.


## 13. Xác minh tiếp nối — CC-05 và GitHub Actions #128 (2026-12-22)

- Đã đối chiếu HEAD trực tiếp trên nhánh main: `33a6a58f1c867f397113519f5464b72d0f108204` — commit “Resolve CC-05 cloned annotation references”.
- GitHub Actions run [#128](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51026856360) hoàn tất SUCCESS. Job Python unit tests và tất cả bước: compile, W0 tests, registry 88 thuộc tính, W1 schema/semantic tests, PHY_03 CLI và TECH_03 CLI đều SUCCESS.
- CC-05 tracking-dropout fixture đã qua TECH_03 CLI. Fixture giữ hai quan sát khoảng cách hợp lệ; endpoint cuối là PARTIAL với null/DROPPED marker, không impute số đo và không suy diễn mất kiểm soát.
- Đã xác nhận commit #128 sửa annotation ID/target bị sao chép từ CC-01 sang CC-05; target hiện thuộc đúng opportunity CC-05.
- Coverage scenario sau xác minh: **8/67 executable synthetic, 17/67 typed-draft partial, 42/67 design-only**. CC-02 và CC-04 vẫn chưa có fixture/validator riêng.
- Đã cập nhật DOC-074 lên v0.2.2 và companion coverage matrix để phản ánh CI #128. Đây chỉ là bằng chứng cấu trúc/kiểm thử tổng hợp, không phải domain approval, empirical validation hay gameplay validation.
- Production schema/validator v0.4.0, draft v0.5.0, source attribute definitions, scoring, OVR/G10 và runtime gameplay không thay đổi.
- **Điểm tiếp tục:** xử lý CC-02/CC-04 hoặc chuyển sang nhóm DR-01..05 theo DOC-062; ưu tiên hoàn thiện scenario-level fixture/test theo từng nhóm, không mở score/runtime binding khi chưa có domain review.


### Xác minh CI cho coverage matrix — run #129

- Việc cập nhật companion `data/measurement_contract/w1/coverage_matrix.csv` kích hoạt GitHub Actions [run #129](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51027631717) trên commit `28254211213bda083083a44497fbacb34ff48ea9`; run hoàn tất SUCCESS.
- Pipeline compile, W0 unit tests, registry 88 thuộc tính, W1 schema/semantic tests, PHY_03 CLI và TECH_03 CLI đều pass.
- Run #129 xác nhận thay đổi coverage matrix không phá pipeline hiện hữu; bản thân pipeline không kiểm thử logic tính tổng 67 hàng trong CSV.
- DOC-074 đã được cập nhật riêng lên v0.2.2, thống nhất số liệu 8/67 executable (11.9%), 17/67 typed-draft partial và 42/67 design-only.


## 14. Xác minh tiếp nối — hoàn tất fixture CC-01..CC-05 (2026-12-22)

- Bổ sung `CC-02_playable_envelope_loss_synthetic.json`: giữ các quan sát ball-player distance làm dữ liệu hình học thô, sau đó ghi riêng event BALL_EXIT_PLAYABLE_ENVELOPE và CONTROL_LOST; không có ngưỡng khoảng cách hoặc điểm số.
- Bổ sung `CC-04_opponent_challenge_preemption_synthetic.json`: tackle xảy ra trước challenge window; opportunity INELIGIBLE / NOT_ASSESSED, excluded khỏi eligible cohort, không gán lỗi Close Control.
- Bổ sung hai focused tests trong `test_close_control_fixtures.py`. Lần CI đầu phát hiện mismatch rule_id trong expected denominator của CC-04; đã sửa fixture để expected/actual nhất quán, không nới validator.
- GitHub Actions [run #133](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51028825130) SUCCESS trên commit `f935911a73eea6355768acd3b8acb8d4ab1413e2`; compile, W0 tests, registry 88 thuộc tính, W1 schema/semantic tests, PHY_03 CLI và TECH_03 CLI đều pass.
- CC-01..CC-05 hiện có fixture/test/CLI evidence. Scenario coverage tổng: **10/67 executable synthetic (14.9%), 17/67 typed-draft partial, 40/67 design-only**.
- Đây chỉ là technical synthetic evidence; domain/measurement approval, empirical validation, football realism, database integration và runtime gameplay chưa được xác nhận. Production v0.4.0, source definitions, scoring, OVR/G10 và gameplay không đổi.
- Bước tiếp theo: nhóm TECH_04 Dribbling (DR-01..DR-05), bắt đầu bằng eligibility/attempt taxonomy và opponent/lane feasibility; chỉ triển khai fixture theo common envelope hiện có nếu không cần invent domain threshold.


## 15. Xác minh tiếp nối — hoàn tất TECH_04 Dribbling DR-01..DR-05 (2026-12-22)

- Bổ sung năm fixture tổng hợp theo DOC-062 §3.3: DR-01 vượt đối thủ và giữ bóng; DR-02 vượt đối thủ nhưng mất bóng; DR-03 defender inactive/out-of-reach nên không đủ điều kiện; DR-04 chọn chuyền nên không có take-on attempt; DR-05 attempt bị foul/contact interruption trước outcome.
- DR-05 giữ opportunity trong eligible attempt cohort nhưng endpoint take_on_outcome ở trạng thái CENSORED, không tạo observation giả và không gán nhãn thành công/thất bại. Contract v0.4.0 yêu cầu observation_id có mặt trong endpoint object nhưng chấp nhận null; semantic validator yêu cầu null cho CENSORED. Fixture đáp ứng cả hai mà không sửa schema/validator.
- CI #144 SUCCESS xác nhận DR-01..DR-04. Lần CI tiếp theo phát hiện tên file DR-05 không khớp test helper và sau đó phát hiện observation_id chưa được khai báo null; cả hai lỗi fixture được sửa. GitHub Actions [run #151](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51029977662) SUCCESS xác nhận compile, W0 unit tests, registry 88 thuộc tính, W1 schema/semantic tests, PHY_03 CLI, TECH_03 CLI và TECH_04 CLI.
- Coverage đã xác minh: **15/67 executable synthetic (22.4%), 17/67 typed-draft partial, 35/67 design-only**. AG-01..05, CC-01..05 và DR-01..05 đều có fixture/test/CLI evidence. Toàn bộ vẫn chờ domain/measurement approval và empirical validation.
- Không thay production schema/validator v0.4.0, nguồn định nghĩa thuộc tính, threshold, scoring, OVR/G10, DB integration hoặc runtime gameplay.
- Bước tiếp theo: TECH_08 Through Ball (TB-01..TB-05), bắt đầu bằng tách corridor feasibility, receiver run feasibility, passer delivery và defender access; giữ outcome receiver/team riêng, không tạo ngưỡng mới nếu chưa được duyệt.


## 16. Xác minh tiếp nối — hoàn tất TECH_08 Through Ball TB-01..TB-05 (2026-12-22)

- Bổ sung năm fixture tổng hợp: TB-01 corridor/run/trajectory phù hợp; TB-02 release pace không phù hợp; TB-03 passer delivery chính xác nhưng receiver chạy muộn; TB-04 hậu vệ có access cắt bóng dù delivery khả thi; TB-05 không có receiver corridor khả thi tại release nên không có execution opportunity.
- Năm focused tests kiểm tra phân tách passer delivery, receiver timing, defender access và eligibility. Không quy lỗi người chuyền cho người nhận; không tự động coi interception là lỗi chuyền.
- CI đầu tiên phát hiện thiếu trường `status` trong measurement dictionary reference; đã bổ sung metadata ở cả năm fixture. Không sửa production schema/validator. GitHub Actions [run #164](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51030560713) SUCCESS trên compile, W0 tests, registry 88 thuộc tính, W1 schema/semantic tests, PHY_03 CLI, TECH_03 CLI, TECH_04 CLI và TECH_08 CLI.
- Coverage đã xác minh: **20/67 executable synthetic (29.9%), 17/67 typed-draft partial, 30/67 design-only**. AG, CC, DR và TB đều có fixture/test/CLI evidence cho toàn bộ scenario rows.
- Toàn bộ TECH_08 vẫn chờ domain/measurement approval và empirical validation. Không thêm corridor geometry, pass-speed, timing thresholds, score, OVR/G10, DB integration hay runtime gameplay.
- Bước tiếp theo: TECH_09 Crossing (CR-01..CR-05), tách open-play/set-piece/cut-back và blocked-before-release; không trộn các delivery family hoặc gán execution khi chưa có release.


## 17. Xác minh tiếp nối — hoàn tất TECH_09 Crossing CR-01..CR-05 (2026-12-22)

- Bổ sung năm fixture tổng hợp: CR-01 open-play cross tới target corridor khai báo trước; CR-02 delivery tới target nhưng receiver không thể contest; CR-03 set-piece; CR-04 low cut-back; CR-05 bị chặn trước khi release.
- Delivery geometry và receiver contest feasibility được lưu riêng. SET_PIECE và CUT_BACK có denominator stratum riêng; không gộp với OPEN_PLAY một cách mặc định. CR-05 không tạo release, opportunity hoặc execution denominator.
- Năm focused tests và bước TECH_09 CLI được thêm vào GitHub Actions. [Run #172](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51030884830) SUCCESS trên compile, W0 tests, registry 88 thuộc tính, W1 schema/semantic tests, PHY_03 CLI, TECH_03 CLI, TECH_04 CLI, TECH_08 CLI và TECH_09 CLI.
- Coverage đã xác minh: **25/67 executable synthetic (37.3%), 17/67 typed-draft partial, 25/67 design-only**. AG, CC, DR, TB và CR đều có fixture/test/CLI evidence cho toàn bộ scenario rows.
- Domain/measurement approval và empirical validation vẫn pending. Không thêm target geometry, trajectory, pace, receiver-contest threshold, score, OVR/G10, DB integration hay runtime gameplay.
- Bước tiếp theo: TECH_11 Finishing (FN-01..FN-05 theo DOC-062), tách target intent, strike execution, goalkeeper save, block/deflection và outcome attribution; không suy ra target intent khi không được khai báo trước.


## 18. Xác minh tiếp nối — hoàn tất TECH_11 Finishing FN-01..FN-05 (2026-12-22)

- Bổ sung năm fixture: FN-01 controlled shot có target khai báo trước strike; FN-02 không có target intent nên target-plane metric UNAVAILABLE; FN-03 execution descriptor tách khỏi goalkeeper save; FN-04 poor target-plane descriptor không được đổi thành accurate chỉ vì có goal sau keeper error/deflection; FN-05 defender block trước shooter contact nên BLOCKED_BEFORE_CONTACT.
- Năm focused tests và bước TECH_11 CLI được thêm vào workflow. FN-05 expected denominator rule ID được căn chỉnh với actual exclusion rule trước khi xác minh cuối; không nới validator.
- GitHub Actions [run #181](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51031296510) SUCCESS trên compile, W0 tests, registry 88 thuộc tính, W1 schema/semantic tests, PHY_03 CLI, TECH_03 CLI, TECH_04 CLI, TECH_08 CLI, TECH_09 CLI và TECH_11 CLI.
- Coverage đã xác minh: **30/67 executable synthetic (44.8%), 17/67 typed-draft partial, 20/67 design-only**. AG, CC, DR, TB, CR và FN đều có fixture/test/CLI evidence cho toàn bộ scenario rows.
- Domain/measurement approval và empirical validation vẫn pending. Không thêm target-intent inference, target-plane threshold, accuracy score, goalkeeper rating, OVR/G10, DB integration hay runtime gameplay.
- Bước tiếp theo: BALL_03 Shielding (SH-01..SH-05), tách pressure eligibility, exposed-ball/access path, intentional release và interruption/censoring; không suy diễn mất bóng do shielding khi nguyên nhân không quy được.


## 19. Xác minh tiếp nối — hoàn tất BALL_03 Shielding SH-01..SH-05 (2026-12-22)

- Bổ sung năm fixture: SH-01 eligible challenge và giữ bóng; SH-02 bóng gần nhưng đối thủ có clear access path và giành bóng; SH-03 đối thủ gần nhưng không thể reach/challenge; SH-04 intentional pass release; SH-05 tracking dropout khiến control-loss attribution PARTIAL.
- Các test giữ pressure eligibility, ball-player proximity, opponent access, control outcome, intentional release và tracking missingness tách biệt. Không dùng proximity đơn độc để kết luận shielding thành công và không quy mất bóng khi thiếu bằng chứng attribution.
- GitHub Actions [run #189](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51031675285) SUCCESS trên compile, W0 tests, registry 88 thuộc tính, W1 schema/semantic tests, PHY_03 CLI, TECH_03 CLI, TECH_04 CLI, TECH_08 CLI, TECH_09 CLI, TECH_11 CLI và BALL_03 CLI.
- Coverage đã xác minh: **35/67 executable synthetic (52.2%), 17/67 typed-draft partial, 15/67 design-only**. AG, CC, DR, TB, CR, FN và SH đều có fixture/test/CLI evidence cho toàn bộ scenario rows.
- Domain/measurement approval và empirical validation vẫn pending. Không thêm pressure radius/force/duration threshold, control score, OVR/G10, DB integration hay runtime gameplay.
- Bước tiếp theo: ATTACK_01 Attacking Positioning (AP-01..AP-04), tập trung snapshot unit, role/instruction provenance, feasible position choices và no-choice state; không suy ra lựa chọn cầu thủ khi không có cơ hội hành động.


## 20. Xác minh tiếp nối — hoàn tất ATTACK_01 Attacking Positioning AP-01..AP-04 (2026-12-22)

- Bổ sung bốn fixture: AP-01 snapshot role/phase có nhiều feasible position choices; AP-02 cùng endpoint position với AP-01 nhưng khác movement path; AP-03 fixed set-piece assignment không có quyền chọn vị trí; AP-04 vị trí hữu ích nhưng không nhận được pass.
- Position quality được giữ UNAVAILABLE do chưa có versioned rubric được duyệt; không tạo điểm chất lượng giả. Endpoint position không bị trộn với movement path; NO_RECEPTION không tự động làm positioning thành kém.
- GitHub Actions [run #196](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51032018580) SUCCESS trên compile, W0 tests, registry 88 thuộc tính, W1 schema/semantic tests, PHY_03 CLI, TECH_03 CLI, TECH_04 CLI, TECH_08 CLI, TECH_09 CLI, TECH_11 CLI, BALL_03 CLI và ATTACK_01 CLI.
- Coverage đã xác minh: **39/67 executable synthetic (58.2%), 17/67 typed-draft partial, 11/67 design-only**. AG, CC, DR, TB, CR, FN, SH và AP đều có fixture/test/CLI evidence cho toàn bộ scenario rows.
- Domain/measurement approval, role/phase provenance, feasible choice-set construction và position-quality rubric vẫn pending. Không đổi production schema, scoring, OVR/G10, DB integration hoặc runtime gameplay.
- Bước tiếp theo: ATTACK_02 Off-ball Movement (OM-01..OM-05), giữ team-space effect và individual credit riêng; xử lý multiple runners và stationary support mà không double-credit.


## 21. Xác minh tiếp nối — hoàn tất ATTACK_02 Off-ball Movement OM-01..OM-05 (2026-12-22)

- Bổ sung năm fixture: OM-01 short movement mở passing lane; OM-02 long run không tạo option mới; OM-03 decoy run pin defender và mở teammate space; OM-04 hai runner cùng tạo một space opening nhưng individual allocation unresolved; OM-05 stationary support HOLD_SUPPORT.
- Team-space effect và individual credit được tách riêng. OM-02 không suy ra utility từ distance; OM-04 không double-credit toàn bộ team outcome cho hai runner; OM-05 không yêu cầu movement distance.
- GitHub Actions [run #204](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51032379397) SUCCESS trên compile, W0 tests, registry 88 thuộc tính, W1 schema/semantic tests, PHY_03 CLI, TECH_03 CLI, TECH_04 CLI, TECH_08 CLI, TECH_09 CLI, TECH_11 CLI, BALL_03 CLI, ATTACK_01 CLI và ATTACK_02 CLI.
- Coverage đã xác minh: **44/67 executable synthetic (65.7%), 17/67 typed-draft partial, 6/67 design-only**. AG, CC, DR, TB, CR, FN, SH, AP và OM đều có fixture/test/CLI evidence cho toàn bộ scenario rows.
- Domain/measurement approval, movement utility rubric, team-space attribution/allocation và episode boundaries vẫn pending. Không tạo utility score, allocation weight, OVR/G10, DB integration hay runtime gameplay.
- Bước tiếp theo: DEF_01 Defensive Awareness (DA-01..DA-05) hoặc GK_03 Catching (GK-01..GK-06); ưu tiên xử lý nhóm DEF_01 theo v0.5 draft hiện có để tránh tạo duplicate schema semantics.


## 22. Xác minh tiếp nối — hoàn tất GK_03 Catching GK-01..GK-06 (2026-12-22)

- Bổ sung sáu case: GK-01 independent catchability + secure catch; GK-02 eligible ball spills after contact; GK-03 punch-appropriate + safe punch không phải failed catch; GK-04 outside catchable envelope; GK-05 circular catchability ground truth; GK-06 tracking/traffic ambiguity.
- Thêm semantic guard `SEM_CIRCULAR_CATCHABILITY_GROUND_TRUTH` để reject annotation khai báo catchability được suy ra từ eventual catch result. GK-05 được đặt trong negative-test directory và test xác nhận INVALID theo đúng kỳ vọng; không đưa fixture này vào positive CLI directory.
- GitHub Actions [run #214](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51032877448) SUCCESS trên compile, W0 tests, registry 88 thuộc tính, W1 schema/semantic tests và toàn bộ positive CLI directories PHY_03, TECH_03, TECH_04, TECH_08, TECH_09, TECH_11, BALL_03, ATTACK_01, ATTACK_02, GK_03.
- Coverage đã xác minh: **50/67 executable synthetic (74.6%), 17/67 typed-draft partial, 0/67 design-only**. Tất cả 67 DOC-062 scenarios đã có row-specific fixture/test path, nhưng 17 typed-draft rows chưa phải production v0.4 CLI coverage.
- Domain/measurement approval, independent catchability adjudication, punch-appropriate classification và uncertainty policy vẫn pending. Không thêm catchability threshold, keeper score, OVR/G10, DB integration hay runtime gameplay.
- Bước tiếp theo: xử lý 17 typed-draft partial rows FT/ES/DA bằng cách hoàn thiện draft schema/harness và kiểm thử per-row, nhưng giữ rõ ranh giới draft v0.5 với production v0.4.


## 23. Xác minh typed-draft scenario fixtures — GitHub Actions #243 (2026-12-22)

- GitHub Actions [run #243](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51033660878) SUCCESS. Step `Validate isolated v0.5 typed-draft scenario fixtures` PASS cùng compile, W0 tests, registry 88 thuộc tính, W1 schema/semantic tests và toàn bộ production v0.4.0 CLI fixture directories.
- 16 fixture draft được xác minh: FT-01..04, FT-06..07; ES-01..05; DA-01..05. Các fixture chạy bằng schema v0.5 draft và semantic harness tách biệt, không phải production v0.4 CLI coverage.
- FT-05 được ghi nhận DRAFT_TYPED_BLOCKED. Scenario opponent deflection trước first contact không thể dùng field bắt buộc `first_contact_event_id` mà không gán nhầm event của đối thủ thành player contact hoặc bịa event. Cần thiết kế state NO_PLAYER_CONTACT và reception termination event riêng trong draft revision; chưa thay production schema.
- Coverage phân loại rõ: 50/67 production-v0.4 executable; 16/17 typed-draft fixture-backed; 1/17 typed-draft blocked; 0 design-only. Tổng 67 rows, không tăng coverage production.
- Domain/measurement approval, empirical validation, reachability and visibility adjudication, reception lifecycle, response timeout and gameplay runtime validation remain pending.
- Tiếp theo: thiết kế additive v0.5 no-player-contact state cho FT-05; sau đó tăng negative semantic tests cho hindsight leakage và actor/cue consistency mà không thêm football judgment.


## 24. Thiết kế có kiểm soát cho FT-05 — 2026-12-22

- DOC-072 §10 ghi nhận đề xuất additive cho trường hợp opponent deflection trước player first contact: `contact_state`, `reception_terminal_event_id`, `first_contact_event_id` có điều kiện và contact observation refs có điều kiện.
- Danh sách kiểm thử bắt buộc gồm positive no-contact, negative contradictory refs, CONTACTED thiếu evidence, chronology, actor mismatch và unresolved tracking.
- Chưa thay schema v0.5.0 draft; đây là proposal cần thực thi và kiểm thử. FT-05 vẫn blocked, không tạo fixture giả.
- Không thay production v0.4.0, denominator/estimand approval, scoring, OVR/G10 hoặc gameplay runtime.


## 25. FT-05 conditional no-player-contact implementation — CI pending (2026-12-22)

- Schema v0.5.0 draft phân biệt CONTACTED / NO_PLAYER_CONTACT / UNRESOLVED và yêu cầu reception_terminal_event_id. Chỉ CONTACTED có first_contact_event_id và contact observation.
- Semantic harness kiểm tra terminal-event reference, first-contact/terminal identity, actor attribution, no-contact contradiction và incoming chronology.
- FT-04 được sửa: terminal event không còn bị gán nhầm là player contact. FT-05 có fixture riêng cho opponent deflection trước player contact.
- Cả hai giữ eligibility UNKNOWN và assessment NOT_ASSESSED; không tự suy ra failed touch, exclusion khỏi denominator hay điểm kỹ năng.
- CI verification pending. Production v0.4.0 và gameplay runtime không đổi.


## 26. FT-05 implementation verified — GitHub Actions #246 SUCCESS (2026-12-22)

- GitHub Actions [run #246](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51035073250) SUCCESS on commit `4f68692a41d3838d72d4eeffc8b42df67cfa3c0a`.
- W1 schema/semantic tests, all 17 isolated v0.5 typed-draft fixtures, compile, W0 unit tests, 88-attribute registry validation and all existing production v0.4 CLI fixture directories passed.
- All FT-01..FT-07 now have dedicated v0.5 draft fixtures. FT-04 and FT-05 model no-player-contact without fabricating first contact; FT-05 terminal event is opponent deflection.
- Coverage classification: **50/67 production-v0.4 executable synthetic; 17/17 v0.5 typed-draft fixture-backed; 0 design-only**. The 17 draft rows are not production v0.4 CLI coverage.
- FT-04/FT-05 preserve UNKNOWN eligibility and NOT_ASSESSED outcome. Domain/estimand decisions, empirical validation and gameplay runtime validation remain pending. Production v0.4.0 remains unchanged.


## 27. C++ Simulation Core M0 — GitHub Actions SUCCESS (2026-12-22)

- Tạo C++20 library độc lập engine tại `Source/FootballSimCore/`, CMake root và test executable tại `Tests/FootballSimCore/`.
- PlayerMotionSimulator dùng semi-implicit Euler, giới hạn acceleration/speed theo cấu hình tường minh; kiểm tra input/timestep và phát hiện state không hữu hạn.
- Unit tests: integration order, acceleration clamp, speed cap, momentum khi không có input, deterministic replay và invalid-input rejection.
- GitHub Actions [C++ Simulation Core run #1](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51035503321) SUCCESS: Configure, Build và CTest.
- Đây chỉ là M0 portable simulation kernel. Chưa có Unreal project/editor integration, collision, animation, ball physics, possession, player attributes mapping, 22-player scale test hoặc playable match.
- Bước tiếp theo: mở rộng locomotion kernel có hướng thân/turn-rate và braking dưới config rõ ràng; tạo scenario tests trước khi nối Unreal. Không tự gán thông số gameplay thực tế từ test fixture.


## 28. Player locomotion foundation — heading/turn-rate slice CI SUCCESS (2026-12-22)

- Mở rộng PlayerMotionState với `headingRadians`; MovementInput có `desiredHeadingRadians` optional; MovementConfig có `maxTurnRateRadiansPerSecond`.
- Hướng quay đi theo angular path ngắn nhất qua biên ±π và bị giới hạn bởi turn rate config; không có target thì giữ heading.
- Bổ sung tests shortest-path wrap, turn-rate cap, no-target và non-finite heading.
- GitHub Actions [C++ Simulation Core run #2](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51035865602) SUCCESS: Configure, Build, CTest.
- Đây là một slice kinematic, không phải locomotion hoàn chỉnh: chưa có braking/traction, acceleration curve, foot planting, collision, ball possession, animation hoặc Unreal integration. Chưa dùng thông số tuning cầu thủ thật.
- Bước tiếp theo: mô hình braking/deceleration có tham số tường minh và scenario tests; sau đó mới xem xét coupled movement/turning và Unreal adapter.


## 29. Player locomotion foundation — bounded braking CI SUCCESS (2026-12-22)

- MovementInput có `brakingIntensity` chuẩn hóa [0,1]; MovementConfig có `maxBrakingDeceleration` tường minh.
- Braking tác động ngược hướng vận tốc sau bước acceleration, giảm tốc theo deceleration × intensity × dt, không đảo chiều khi tốc độ chạm 0.
- Tests: full braking, partial braking, stop-without-reversal, intensity ngoài [0,1], config âm.
- GitHub Actions [C++ Simulation Core run #3](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51036276523) SUCCESS: Configure, Build, CTest.
- Đây là kinematic braking rule đơn giản; chưa có ground friction/traction, gait, foot planting, đổi hướng dưới tải, fatigue hoặc calibration theo cầu thủ.
- Bước tiếp theo: kiểm soát input acceleration/braking để có semantics rõ, xây scenario locomotion và sau đó mới mô hình tương tác bóng.


## 30. Ball Motion Kernel M0 — GitHub Actions #5 SUCCESS (2026-12-22)

- Tạo `Vec3`, `BallMotionState`, `BallMotionConfig`, `BallMotionSimulator` trong C++ core.
- Mô phỏng free-flight semi-implicit Euler với gravity cấu hình tường minh; phản hồi một mặt phẳng sân ngang: chặn xuyên mặt phẳng, restitution cho vận tốc pháp tuyến và tangential retention cho vận tốc tiếp tuyến.
- Thêm unit tests cho free-flight, ground impact/bounce, tangential retention, zero restitution, deterministic replay và invalid inputs.
- Đăng ký riêng `ball_motion_tests` trong CMake/CTest; [GitHub Actions C++ Simulation Core #5](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51036729818) SUCCESS: Configure, Build, cả player và ball test suites.
- Giới hạn: chưa có spin/Magnus/drag/rolling resistance/sân dốc/cột dọc-lưới/va chạm cầu thủ/kick/trap/possession. Chưa phải mô hình vật lý bóng hoàn chỉnh.
- Bước tiếp theo: xác định mô hình lăn và ma sát tiếp xúc theo tham số có thể hiệu chỉnh; sau đó xây các interaction impulses cho kick/trap nhưng không gán giá trị thực khi chưa có nguồn đo kiểm.


## 31. Ball rolling resistance — GitHub Actions #6 SUCCESS (2026-12-22)

- Thêm `rollingDeceleration` vào BallMotionConfig.
- Khi bóng đang resting trên mặt phẳng sân: giữ z tại groundHeight, loại bỏ vận tốc dọc âm do tiếp xúc ổn định, giảm tốc độ ngang theo rollingDeceleration × dt và clamp ở 0.
- Khi bóng đang bay: không áp dụng rolling deceleration.
- Tách resting contact khỏi impact để tránh trọng lực tạo bounce giả lặp lại ở mỗi fixed step.
- Tests bao phủ giảm tốc lăn, dừng không đảo chiều, không ảnh hưởng bóng bay và config âm.
- [GitHub Actions C++ Simulation Core #6](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51037578445) SUCCESS: Configure, Build, CTest.
- Giới hạn: chưa có spin/Magnus/drag, ma sát lăn phụ thuộc mặt sân/tốc độ, contact manifold, sân không phẳng, vật liệu hoặc validation thực nghiệm.


## 32. Ball contact-event output — GitHub Actions #7 SUCCESS (2026-12-22)

- Thêm `BallMotionStepResult` với `state`, `groundImpact`, `restingContact`.
- Thêm `stepWithEvents()` cho lớp gameplay nhận biết impact và trạng thái tiếp xúc ổn định; giữ nguyên `step()` trả BallMotionState để không phá API hiện tại.
- Tests xác minh ground impact khác resting contact và bước bóng bay không phát sinh ground-contact event.
- [GitHub Actions C++ Simulation Core #7](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51037861322) SUCCESS: Configure, Build, CTest.
- Giới hạn: event mới chỉ phân loại mặt sân phẳng; chưa có surface ID, impact point/normal, impulse report, cột dọc/lưới hoặc va chạm cầu thủ.


## 33. Ground impact geometry — GitHub Actions #9 SUCCESS (2026-12-22)

- `GroundImpactEvent` báo contact point trên ground plane, normal (0,0,1), incoming/outgoing velocity và normal velocity change; không gọi đại lượng này là physical impulse.
- Sửa edge case bóng đến đúng mặt phẳng sân: contact được ghi nhận và restitution được áp dụng.
- GitHub Actions [C++ Simulation Core #9](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51038445435) SUCCESS: Configure, Build, CTest.
- Phạm vi vẫn là một mặt phẳng sân ngang; chưa có collision surface khác, player contact hoặc continuous collision detection.

## 34. Generic ball impulse API — CI pending (2026-12-22)

- Thêm `applyImpulse(state, impulse, mass)`: vận tốc mới bằng vận tốc cũ cộng impulse/mass; vị trí không đổi.
- Caller phải cung cấp impulse, mass và velocity theo cùng hệ đơn vị tương thích. Không gán sẵn khối lượng bóng hoặc lực sút.
- Tests mới bao phủ impulse theo ba trục, tỷ lệ nghịch với khối lượng, zero impulse và invalid input.
- Đây là generic momentum primitive, chưa phải kick/pass/trap gameplay; CI đang chờ xác minh.


## 35. Generic ball impulse API — GitHub Actions #10 SUCCESS (2026-12-22)

- GitHub Actions [C++ Simulation Core run #10](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51038978280) SUCCESS on commit `127ad2ca93ce863128bd8814533474d71b2f7cfb`.
- `BallMotionSimulator::applyImpulse(state, impulse, mass)` được kiểm thử với impulse ba trục, tỷ lệ nghịch khối lượng, zero impulse, mass không hợp lệ, vector không hữu hạn và overflow velocity.
- CMake configure/build và cả hai CTest suites (player motion, ball motion) đều PASS.
- Kết quả chỉ xác nhận generic momentum primitive; chưa phải kick/pass/trap, chưa có contact geometry, collision filtering, CCD hoặc thông số gameplay đã hiệu chuẩn.
- Bước kỹ thuật kế tiếp: đặc tả và kiểm thử contact geometry/collision filtering cho bóng với vật thể/cầu thủ; giữ tham số caller-supplied và chưa gán dữ liệu tuning thực tế.


## 36. Portable collision query primitives — GitHub Actions #14 SUCCESS (2026-12-22)

- Thêm `Collision.h/.cpp`: mutual category/mask filtering, sphere/sphere và sphere/capsule contact queries.
- Contact output có normal (hướng từ shape thứ hai tới shape thứ nhất), điểm tiếp xúc trên shape thứ hai và penetration không âm; exact touch được tính là contact.
- Degenerate center/axis cases dùng fallback normal +X xác định; hình học không hữu hạn hoặc radius không dương bị từ chối.
- Thêm `CollisionTests.cpp` và đăng ký `collision_tests` vào CMake/CTest.
- GitHub Actions [C++ Simulation Core run #14](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51039789236) SUCCESS trên commit `7729d494efe503afa0fa9d2d01907852d688e9cb`: CMake Configure, warning-as-error Build và toàn bộ CTest (player, ball, collision) đều pass.
- Giới hạn: chưa có collision response/impulse, CCD/swept query, broad phase, world manager, capsule-capsule/mesh/post/net, player limb colliders hoặc Unreal integration. Không có kích thước collider gameplay được hiệu chuẩn.
- Hồ sơ kỹ thuật: DOC-077.


## 37. Swept sphere CCD query — GitHub Actions #17 SUCCESS (2026-12-22)

- Bổ sung `sweepSphereAgainstSphere(startCenter, endCenter, movingRadius, target)`: truy vấn earliest time-of-impact trên khoảng thời gian chuẩn hóa [0,1] cho sphere chuyển động tuyến tính và target sphere đứng yên.
- Kết quả gồm timeFraction, normal hướng từ target tới moving sphere, contact point trên bề mặt target và penetration; initial overlap trả time=0; exact tangency được tính là hit.
- Dùng extended intermediate precision cho phương trình bậc hai; public API vẫn double.
- Tests bao phủ fast pass-through, TOI, initial overlap, stationary miss, miss, tangency và invalid inputs.
- GitHub Actions [C++ Simulation Core run #17](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51040157251) SUCCESS trên commit `0574d18ba9dc8dd955a82a78d33984d6800072cd`: Configure, warning-as-error Build và toàn bộ CTest pass; #15 và #16 cũng SUCCESS.
- Giới hạn: target sphere đứng yên, tuyến tính, query-only; chưa swept sphere-capsule, accelerated/rotational sweep, response, broad phase, pair cache, event lifecycle hay world integration. Không tuyên bố loại bỏ toàn bộ tunneling.
- Hồ sơ kỹ thuật: DOC-078.


## 38. Swept sphere versus capsule CCD — GitHub Actions #21 SUCCESS (2026-12-22)

- Mở rộng `sweepSphereAgainstCapsule()` cho bóng dạng sphere di chuyển tuyến tính va chạm capsule đứng yên, gồm cylinder body và hai spherical end caps; chọn time-of-impact sớm nhất.
- Xử lý initial overlap trước khi sweep; zero-length capsule segment được hỗ trợ thông qua endpoint sphere query.
- Tests bổ sung: fast crossing cylinder, end-cap hit, initial overlap và miss ngoài capsule.
- GitHub Actions [run #21](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51040537581) SUCCESS trên commit `f484dd0eeed1086429c7153cc7aa70f6702ebeb3`: Configure, warning-as-error Build và toàn bộ CTest pass. Run #17 trước đó đã xác nhận sphere/sphere CCD.
- Chưa có capsule target chuyển động, acceleration/rotation, collision response, broad phase, world integration hay hiệu chuẩn collider cầu thủ.
- Hồ sơ mở rộng tại DOC-078.


## 39. Capsule CCD test-fixture correction — GitHub Actions #20 failure / #21 SUCCESS (2026-12-22)

- Run #20: CMake Configure and C++ Build passed; CTest failed only `collision_tests` assertion "sweep outside capsule radius misses".
- Investigation of geometry: test path y=3.0 was exactly tangent to the capsule endpoint (capsule radius 0.5 + moving sphere radius 0.5, endpoint center y=2.0), so the CCD hit was correct under the documented exact-tangency rule. This was a fixture expectation error, not evidence of a production algorithm defect.
- Corrected miss fixture to y=3.1, strictly outside combined radius; GitHub Actions [run #21](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51040537581) SUCCESS, including Configure, Build and all CTest suites. Capsule CCD query is CI-verified as a geometry query; world-level integration and physics validation remain open.


## 40. Normal collision response and positional correction — GitHub Actions #27 SUCCESS (2026-12-22)

- Thêm `CollisionBodyState` (velocity, inverseMass), `CollisionImpulseResult` và `resolveNormalImpulse()`: normal impulse cho một contact, restitution [0,1] do caller cung cấp; inverse mass 0 là static; không tác động pair đang tách nhau; không mutate input.
- Thêm `computePositionalCorrection()`: trả offset tách hai body theo inverse mass, có penetration slop và correction percentage do caller cung cấp; caller tự áp dụng vào position.
- Tests bổ sung: elastic head-on equal mass, momentum component conservation, inelastic/static, separating/static pair no-op, mass-weighted correction, slop và invalid input.
- GitHub Actions [run #27](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51041042513) SUCCESS trên commit `e4726a8874408c6b6ef63817c647cd00ad12c7d4`: Configure, warning-as-error Build và toàn bộ CTest 3/3 pass. Run #26 đã thất bại do test thiếu include CollisionResponse.h; đã bổ sung include/using và run #27 xác nhận pass.
- Chưa có friction, angular impulse/spin, inertia, manifold/iterative solver, multi-contact, world integration, CCD scheduling hoặc calibration gameplay.
- Hồ sơ kỹ thuật: DOC-079.


## 41. Coulomb tangential friction impulse — GitHub Actions #34 SUCCESS (2026-12-22)

- Bổ sung `resolveFrictionImpulse()` cho một contact: tách tangential relative velocity bằng cách loại bỏ normal component; tính impulse giảm trượt và clamp độ lớn theo `frictionCoefficient * normalImpulseMagnitude`.
- Dùng inverse mass để phân bổ vận tốc thay đổi; API không mutate input; zero normal impulse, zero coefficient, không có tangential speed và cặp static đều no-op.
- Đổi tên scalar output chung thành `impulseMagnitude` để dùng đúng cho cả normal và friction impulse.
- Tests bổ sung: Coulomb clamp, unconstrained tangential cancellation, bảo toàn normal velocity component, zero-normal/static no-op và invalid coefficient.
- GitHub Actions [run #34](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51041466137) SUCCESS trên commit `4964a1cb4eb44813b441685c4921665d3be28444`: Configure, warning-as-error Build và toàn bộ CTest 3/3 pass. Run #33 fail do thiếu using declaration trong test; đã bổ sung và run #34 xác nhận pass.
- Giới hạn: chưa angular friction, spin, rolling torque, static/dynamic friction split, iterative solver, multi-contact hoặc material calibration.
- Hồ sơ kỹ thuật: DOC-080.


## 42. Ball–Player Capsule Contact Response — GitHub Actions #39 SUCCESS (2026-12-22)

- Added `BallPlayerContact.h/.cpp` to combine ball sphere versus player capsule geometry, normal impulse, Coulomb-limited friction using post-normal velocities, and mass-weighted positional correction.
- The function returns updated velocities and correction offsets without mutating input states; the caller applies offsets to world positions. No-contact pairs retain original velocities.
- Dedicated `ball_player_contact_tests` covers approaching overlap, separated pair, separating contact, static player, tangential friction, and invalid coefficients.
- GitHub Actions [run #39](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51042057508) SUCCESS on commit `181cb5858c944cd15a46caceba66404138f8d634`: CMake Configure, warning-as-error Build and all CTest suites passed.
- Run #38 failed at test compilation due to a multi-character newline literal in the new test file; fixed in the test fixture only, then #39 passed. Production response logic did not need a correction for this issue.
- Remaining limits: no angular dynamics/spin, limb animation colliders, static/dynamic friction split, iterative multi-contact solver, moving-player CCD scheduling, world/event integration, Unreal integration, or empirical calibration. All collider sizes and response coefficients remain caller supplied.
- Technical record: DOC-081.


## 43. Kick, Pass and Trap Action Primitives — GitHub Actions #43 SUCCESS (2026-12-22)

- Added `BallInteraction.h/.cpp` and dedicated `ball_interaction_tests`.
- Kick/pass apply caller-supplied impulse divided by ball mass; Pass remains a distinct action identity but shares the strike physics primitive. Targeting, pass assistance and tactical selection are not included.
- Trap damps ball velocity relative to player velocity using caller-supplied retention [0,1].
- GitHub Actions [run #43](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51042536070) SUCCESS on commit `6bacfe5578188b3f19179011009dac00adb3b4e7`: CMake Configure, warning-as-error Build and all CTest suites passed.
- All tests for kick impulse/mass, pass identity, zero impulse, full/partial trap, no-op and invalid parameters passed.
- No calibration, foot-contact geometry, animation sync, spin/curve, pass targeting/interception or player decision system is claimed. Technical record: DOC-082.


## 44. Contact-Gated Ball–Foot Actions — GitHub Actions #47 SUCCESS (2026-12-22)

- Added `BallFootAction.h/.cpp` to connect the existing kick/pass/trap action API to a geometric ball-sphere versus foot-sphere contact query.
- A kick/pass/trap only changes ball velocity when the ball and foot proxy overlap or exactly touch. Without contact, the ball state remains unchanged.
- Added `ball_foot_action_tests`: overlap kick, separated pass rejection, exact-touch trap, contact-normal direction and invalid radius.
- The foot is represented by a simple caller-positioned sphere, not an animated/anatomical foot. No strike-swing model, spin, aiming or empirical calibration is claimed.
- GitHub Actions [run #47](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51043351727) SUCCESS on commit `852603d3f2ebcbce25e8d226135396a77fb35f71`; Configure, warning-as-error Build and all CTest suites passed.
- Technical record: DOC-083.


## 45. Capsule Foot Contact Proxy — GitHub Actions #51 SUCCESS (2026-12-22)

- Upgraded the ball-foot gate from a spherical foot proxy to a caller-positioned capsule segment, using the existing sphere/capsule query.
- Added a test for contact along the segment and contact-normal direction; existing kick, separated-pass and exact-touch cases retained.
- Runs #48–#50 failed only on the newly added test's expected contact-normal direction for a centerline-degenerate setup; the test fixture was moved off the capsule axis and its expected +Y normal corrected. No production collision algorithm change was required for this test correction.
- GitHub Actions [run #51](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51047311802) SUCCESS on commit `9e24b23f35fda612d43ec1efe4999359205059b5`: CMake Configure, warning-as-error Build and all CTest suites passed, including `ball_foot_action_tests`.
- This is still a simplified geometric proxy, not an animated foot or calibrated anatomical model.
- Technical record: DOC-083.

 
## 46. Swept Ball–Foot Contact Gate — GitHub Actions #52/#53 SUCCESS (2026-12-22)

- Added `applySweptBallFootAction()` to sweep a ball sphere along a linear start-to-end path against a stationary capsule foot proxy.
- Earliest contact time is reported; kick/pass/trap is evaluated at the interpolated impact position. A miss rejects the action, preserves velocity and returns the end-of-step position.
- Added fast pass-through and clear-miss tests. GitHub Actions [run #52](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51048068611) SUCCESS on implementation commit `f2503fb03d8563e1346a317a6e74a1ba6ea6cb85`; [run #53](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51048098387) SUCCESS on test commit `7facf5b273f25690ea94e48a13a3f68615f736e7`. Configure, warning-as-error Build and all CTest suites passed.
- Scope remains linear ball sweep versus stationary capsule; moving/rotating foot, accelerated trajectories, full contact solver and empirical calibration are not included.
- Technical record: DOC-084.

 
## 47. Translating Foot Capsule CCD — GitHub Actions #54/#55 SUCCESS (2026-12-22)

- Extended the swept ball-foot gate to support linear foot-capsule translation via relative-motion CCD; the ball and capsule may both move linearly during the normalized step.
- Contact point is transformed back to world space at time of impact. Added tests for a translating foot reaching a stationary ball and for a foot moving away without false contact.
- GitHub Actions [run #54](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51048487893) SUCCESS on commit `3dde28f10e610da508408e502e76402afe00ce66`; [run #55](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51048518569) SUCCESS on commit `21f7c8cd6f6fa3e1302c46369c222601d2a1108f`. Configure, warning-as-error Build and all CTest suites passed.
- Added validation test rejecting non-finite foot translation. GitHub Actions [run #56](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51048752156) SUCCESS on commit `f0c83c207d882216c85af2972fdcbc021ae24954`; Configure, warning-as-error Build and all CTest suites passed.
- Scope remains constant linear translation; rotation, deformation, accelerated motion and empirical calibration are not included.
- Technical record: DOC-085.

 
## 48. Swept Ball–Player Contact Response — GitHub Actions #57/#58 SUCCESS (2026-12-22)

- Added `resolveSweptBallPlayerContact()`: continuous sphere/capsule time-of-impact detection followed by normal impulse and Coulomb friction response.
- Handles both fast ball motion into a stationary player capsule and linear player-capsule translation into a stationary ball. A clear miss leaves body velocities unchanged.
- GitHub Actions [run #57](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51049189116) SUCCESS on commit `523bc0642d8f45fedbc9005fa422df10189b8941`; [run #58](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51049231462) SUCCESS on commit `2a6ce8e7ff701caf3a22e048758a45ba007491b2`. Configure, warning-as-error Build and all CTest suites passed.
- Added swept-impact friction coverage, confirming tangential friction follows the normal impulse and transfers tangential velocity. GitHub Actions [run #59](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51049532245) SUCCESS on commit `a3872e518baa0343086088f1675107742f69681f`; Configure, warning-as-error Build and all CTest suites passed.
- Added a nonzero-restitution test against a static player. GitHub Actions [run #60](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51049704538) SUCCESS on commit `6670f0684bd902f52f93c839881d0cdb6eaf945e`; Configure, warning-as-error Build and all CTest suites passed.
- This is a single-contact primitive at earliest TOI; no positional correction or remainder-of-step integration is performed. Caller must keep body velocities consistent with displacement/time interval.
- Multi-contact, angular/rotational response, animation integration and empirical calibration remain open. Technical record: DOC-086.

 
## 49. World-Step Contact Scheduling — DOC-087 proposal (2026-12-22)

- Added an architecture proposal for a world-step coordinator that sequences prediction, earliest time-of-impact selection, response, remaining-step integration and ordered contact events.
- DOC-087 is **PROPOSAL — NOT APPROVED**. It does not implement a runtime coordinator or choose timestep/units, iteration limits, material coefficients, entity identity policy or 2D-to-3D player capsule mapping.
- The existing C++ motion and collision primitives remain independent and CI-verified; world orchestration is still an open integration layer.


## 50. World-Step Coordinator V1 — DOC-088 (2026-12-22)

- Người dùng đã duyệt DOC-087. Đã triển khai lớp điều phối C++ engine-independent cho một quả bóng sphere và N capsule cầu thủ tịnh tiến tuyến tính.
- API: WorldStepInput, WorldPlayerBody, WorldContactEvent, WorldStepResult và stepWorld(). Có collision filtering, earliest TOI scheduling, tie-break theo player ID, normal/friction response, advance phần thời gian còn lại và sự kiện va chạm có timestamp.
- Caller cung cấp duration, restitution, friction, inverse mass/velocity, geometry, filter và maximum contact iterations; không nhúng hệ số vật lý mặc định. Hết budget trả remainingSeconds rõ ràng.
- GitHub Actions #73 SUCCESS: Configure, warning-as-error Build và 7/7 CTest pass, gồm world_step_tests. Run #74 và #75 SUCCESS sau khi bổ sung stable ball ID vào contact event; kiểm thử assertion riêng cho ball ID cũng SUCCESS tại #76. Configure, warning-as-error Build và 7/7 CTest suites đều pass.
- Hai run #71/#72 thất bại ở assertion của fixture iteration-budget; đã sửa fixture để tạo hai impact liên tiếp. Không có compile failure. #73 xác nhận fixture sửa đã pass.
- Chưa nghiệm thu gameplay realism. V1 không có force/gravity integration, rotation, angular response/spin, simultaneous contact manifold, pitch/goal collision, 2D-to-3D rig mapping hoặc empirical calibration.
- Technical record: DOC-088; roadmap section 12.


## 11.1 Cập nhật kiểm thử World-Step — 2026-12-22

- Commit `16163e28143460052506b3a02ad2158e5c8204cb` bổ sung kiểm thử độc lập cho tính ổn định khi hoán vị thứ tự cầu thủ và việc advance capsule trong free-flight.
- GitHub Actions run #77 SUCCESS: Configure, warning-as-error Build và 7/7 CTest suites PASS.
- Đây là tăng cường kiểm thử của World-Step V1; không thay đổi thuật toán production, hệ số vật lý, runtime binding hoặc trạng thái hiệu chuẩn.
- Bước tiếp theo vẫn phải mở rộng mô phỏng có kiểm soát: ground/pitch interaction, force integration và scenario validation; mọi giả định vật lý mới phải được ghi rõ và kiểm chứng trước khi dùng làm mặc định gameplay.


## 11.2 Kiểm thử bổ sung World-Step — 2026-12-22

- Commit `642a55d82cb5faf9071feb040c96c7e014792e4e` bổ sung kiểm thử va chạm với player tĩnh, tính bất biến input và bảo toàn thời gian khi hoàn tất hoặc hết contact budget.
- GitHub Actions run #78 SUCCESS: Configure, warning-as-error Build và 7/7 CTest suites PASS.
- Không thay đổi runtime production hoặc tham số vật lý; đây là tăng cường regression coverage cho DOC-088.


## 11.3 Primitive va chạm sphere-plane — 2026-12-22

- Đã bổ sung `PlaneCollider` và swept sphere-plane query độc lập, hỗ trợ mặt phẳng bất kỳ với normal đơn vị và offset do caller cung cấp.
- Test bao phủ crossing, initial overlap, trường hợp tâm cầu nằm phía sau mặt phẳng, miss, mặt phẳng nghiêng, input sai và numeric overflow.
- CI #79–#83 SUCCESS, bao gồm numeric-overflow hardening và deep-initial-penetration regression; Configure, warning-as-error Build và 7/7 CTest suites đều PASS.
- Chưa nối primitive vào World-Step; chưa có gravity/force integration, ground response trong coordinator, pitch boundary hoặc tham số vật lý được hiệu chuẩn.
- Roadmap đã sửa lệch version header/body và phân biệt rõ portable C++ prototype với playable game build/Unreal integration.


## 11.4 World-Step static-plane scheduling — 2026-12-22

- World-Step hiện nhận optional static infinite plane, so sánh thời điểm tiếp xúc sớm nhất với player capsule và xử lý normal/friction response bằng plane có inverse mass 0.
- Contact event phân biệt target Player/StaticPlane; quy tắc tie-break xác định: plane thắng khi TOI bằng chính xác với player; giữa player dùng ascending stable ID.
- Test cover plane bounce, advance phần thời gian còn lại, mixed plane/player tie và plane normal không hợp lệ.
- CI #84/#85 SUCCESS; #86 phát hiện test fixture dự đoán sai thứ tự va chạm (player thực tế va chạm trước); đã sửa fixture và CI #87 SUCCESS. Build cảnh báo như lỗi và 7/7 CTest suites PASS.
- Chưa có gravity integration, rolling deceleration, sân hữu hạn, khung thành hoặc gameplay hoàn chỉnh. DOC-088 ghi rõ hợp đồng và giới hạn.


## 11.5 Constant-acceleration integration primitive — 2026-12-22

- Thêm hàm độc lập `integrateConstantAcceleration` cho chuyển động tự do dưới gia tốc không đổi, tính vị trí theo p + v·dt + ½a·dt² và vận tốc theo v + a·dt.
- Test kiểm tra công thức ba trục, tính nhất quán khi chia timestep, dt=0, input không hợp lệ và overflow.
- CI #90 phát hiện hai expected value trong test fixture sai; đã sửa và CI #91 SUCCESS. Configure, warning-as-error Build, 7/7 CTest suites PASS.
- Chưa tích hợp primitive vào World-Step; chưa thể tuyên bố va chạm trong thế giới có trọng lực đã hoàn chỉnh. DOC-076 ghi rõ phạm vi và giới hạn.


## 11.6 Accelerated sphere-plane TOI query — 2026-12-22

- Bổ sung `sweepAcceleratedSphereAgainstPlane`: giải phương trình bậc hai theo thời gian để tìm va chạm đầu tiên của quả cầu chịu gia tốc không đổi với mặt phẳng tĩnh.
- Test gồm va chạm do trọng lực, quỹ đạo có hai nghiệm, trường hợp bay ra xa, xuyên lấn ban đầu, thời gian âm và pháp tuyến không chuẩn hóa.
- CI #92 SUCCESS; Configure, warning-as-error Build và 7/7 CTest suites PASS.
- Chưa nối query vào World-Step; va chạm capsule cầu thủ dưới quỹ đạo cong vẫn là phần việc tiếp theo. DOC-089 ghi rõ giới hạn.


## 11.7 Regression coverage cho accelerated sphere-plane CCD — 2026-12-22

- Bổ sung test nghiệm kép tiếp tuyến và tương đương với linear sweep khi gia tốc bằng 0.
- CI #95 SUCCESS: Configure, warning-as-error Build, 7/7 CTest suites PASS.
- Đây là xác nhận bổ sung cho geometry primitive; gravity-aware World-Step và va chạm bóng/capsule trên quỹ đạo cong vẫn chưa được triển khai.


## 11.8 Regression cho biên khoảng thời gian của accelerated plane CCD — 2026-12-22

- Bổ sung test va chạm đúng tại thời điểm kết thúc khoảng mô phỏng và test duration bằng 0.
- CI #96 SUCCESS: Configure, warning-as-error Build và 7/7 CTest suites PASS.
- Không thay đổi runtime production; chưa tích hợp gravity-aware World-Step hoặc va chạm capsule theo quỹ đạo cong.


## 11.9 Kiểm thử ổn định nghiệm gần tuyến tính — 2026-12-22

- Bổ sung trường hợp gia tốc rất nhỏ nhưng khác 0 để kiểm tra bộ giải TOI không mất nghiệm do hệ số bậc hai gần bằng 0.
- CI #97 SUCCESS: Configure, warning-as-error Build và 7/7 CTest suites PASS.
- Đây là kiểm thử độ ổn định số học; gravity-aware World-Step vẫn chưa được triển khai.

## 11.10 Tích hợp gia tốc bóng có kiểm soát vào World-Step — 2026-12-22

- World-Step đã nhận gia tốc không đổi cho bóng. Trong trường hợp không có cầu thủ, bóng được tích phân theo công thức chính xác và va chạm mặt phẳng được dò bằng accelerated TOI; phản hồi sử dụng vận tốc ngay tại thời điểm va chạm.
- Hỗ trợ phát hiện va chạm lại sau khi bóng nảy trong cùng một bước mô phỏng và bảo toàn tổng thời gian đã xử lý/còn lại.
- Có guardrail: từ chối gia tốc khi có cầu thủ trong world step (vì chưa có curved ball-player CCD) và từ chối trạng thái tiếp xúc nghỉ ban đầu khi gia tốc hướng vào mặt phẳng.
- CI #98 phát hiện lỗi kiểm thử vị trí cuối; đã sửa. CI #99 SUCCESS: Configure, warning-as-error Build và 7/7 CTest suites PASS.
- Chưa có gravity-aware ball-player collision, resting-contact solver, rolling resistance, sân hữu hạn/khung thành, spin hoặc hiệu chuẩn gameplay.


## 11.11 Đề xuất CCD bóng gia tốc – capsule cầu thủ — DOC-092 (2026-12-22)

- Đã tạo DOC-092 v0.1.0 để đặc tả hướng xử lý CCD cho bóng chuyển động với gia tốc không đổi va chạm capsule cầu thủ tịnh tiến tuyến tính.
- Đề xuất phân miền closest-point (start cap / cylinder / end cap), lập đa thức bậc bốn theo từng miền và cô lập nghiệm sớm nhất có xét nghiệm tiếp xúc tiếp tuyến; chưa chốt solver, tolerance hoặc semantics số học.
- DOC-092 có trạng thái PROPOSAL — NOT APPROVED. Đây là tài liệu thiết kế, không có thay đổi runtime/code vật lý.
- Guard trong World-Step từ chối accelerated ball step khi danh sách cầu thủ không rỗng phải được giữ nguyên cho tới khi query, kiểm thử độc lập và integration gate đạt yêu cầu.
- Không có thay đổi OVR/G10, dữ liệu cầu thủ, tham số hiệu chuẩn hoặc gameplay binding.

## 11.12 CCD bóng gia tốc – capsule và tích hợp World-Step — DOC-092 / DEC-028 (2026-12-22)

- Project owner đã duyệt hướng kỹ thuật DOC-092; DEC-028 ghi rõ đây là phê duyệt hướng triển khai, không phải nghiệm thu độ bền số học hay gameplay realism.
- Đã triển khai query `sweepAcceleratedSphereAgainstTranslatingCapsule()` trong `AcceleratedCapsuleCCD.cpp`. Mô hình hỗ trợ bóng gia tốc không đổi và capsule tịnh tiến tuyến tính; xử lý ba vùng closest-point (start cap/cylinder/end cap) bằng đa thức bậc bốn.
- Đã tích hợp vào World-Step: so sánh earliest TOI giữa player capsule và static plane, phản hồi bằng vận tốc bóng tại TOI, tiếp tục phần thời gian còn lại với gia tốc không đổi.
- Đã bỏ guard tổng quát từ chối accelerated ball khi có player list. Vẫn fail-fast nếu contact không tạo impulse nhưng gia tốc hướng vào contact normal; vẫn giữ guard resting ball/plane ở đầu bước.
- CI #111 SUCCESS cho CCD query; CI #114 SUCCESS cho World-Step integration; CI #115 SUCCESS sau khi bổ sung test mixed plane/player earliest-event, collision filter và stable ID. Các run đều Configure, warning-as-error Build và 7/7 CTest PASS.
- **Trạng thái:** IMPLEMENTED CANDIDATE. Long-double root isolation và epsilon-scaled near-zero check chưa có formal interval proof; API chưa trả uncertainty/bounded TOI; thiếu adversarial scale/overflow/regime-transition tests và resting-contact/manifold solver. Chưa có calibration hoặc gameplay/Unreal validation.
- Không thay đổi OVR/G10, workbook Player DNA, schema dữ liệu, card economy hoặc runtime attribute binding.
- Tài liệu chuẩn: DOC-092; quyết định phê duyệt hướng kỹ thuật: DEC-028.

## 11.13 Bổ sung regression CCD gia tốc capsule — CI #117 (2026-12-22)

- Bổ sung kiểm thử initial touch khi approaching, separating, separating rồi tái tiếp xúc; gia tốc rất nhỏ khác 0; tọa độ world dịch lớn (cỡ 1e9); từ chối acceleration/capsule velocity không hữu hạn.
- CI #117 SUCCESS: Configure, warning-as-error Build và 7/7 CTest suites PASS.
- Các kiểm thử này tăng coverage; không thay thế formal interval proof, uncertainty result, exhaustive regime-boundary tests hoặc resting-contact solver.

## 11.14 Kiểm thử guard resting-contact dưới gia tốc — CI #118 (2026-12-22)

- Bổ sung test xác nhận World-Step fail-fast khi bóng đang chạm cầu thủ, không có impulse response và gia tốc hướng vào contact normal; đồng thời xác nhận bóng đang chạm nhưng gia tốc hướng ra ngoài được phép rời tiếp xúc.
- CI #118 SUCCESS: Configure, warning-as-error Build và 7/7 CTest suites PASS.
- Đây là guard an toàn tạm thời, không phải resting-contact solver; trạng thái DOC-092 vẫn IMPLEMENTED CANDIDATE.

## 11.15 Đề xuất DOC-093 — numerical certification cho accelerated CCD (2026-12-22)

- Đã review `AcceleratedCapsuleCCD.cpp`, World-Step, API và regression tests. Giới hạn chính: epsilon heuristic chưa chứng nhận NoHit; API optional không thể biểu diễn Uncertain hoặc bounded TOI; cross-platform strict floating-point contract chưa được xác lập.
- Tạo DOC-093 đề xuất interval arithmetic outward-rounded, conservative root isolation, TOI bracket và kết quả Hit/NoHit/Uncertain/InvalidInput; World-Step phải fail-closed khi uncertainty hoặc TOI intervals chồng lấn không phân định được.
- **Trạng thái:** PROPOSAL — CHỜ PROJECT OWNER DUYỆT; chỉ thay đổi tài liệu, chưa sửa runtime/API/behavior.


## 12. Ghi nhận nạp lại dự án — 2026-12-23

- Đã kiểm tra repository `main`, README, sổ quyết định, roadmap, kiến trúc kỹ thuật, kế hoạch prototype, đặc tả AI, trạng thái dự án và lịch sử commit gần nhất.
- Đã mở workbook AUD-002 V2.1 trong Project: 39 sheet; 88 thuộc tính/88 mapping; đối chiếu cấu trúc 88/88; 0/88 empirical validation; chưa có DDL/DB integration và runtime binding vẫn khóa. Workbook chưa được xác nhận là binary đã commit lên GitHub.
- Trạng thái kỹ thuật mới nhất trên `main`: DOC-092/DEC-028 đã triển khai accelerated ball–translating capsule CCD và World-Step ở mức IMPLEMENTED CANDIDATE; CI #111/#114/#115/#117/#118 được ghi nhận SUCCESS, 7/7 CTest suites.
- Điểm dừng hiện tại là DOC-093 v0.1.0 — đề xuất numerical certification, trạng thái PROPOSAL — CHỜ PROJECT OWNER DUYỆT. Chưa thay đổi runtime/API/behavior; không được triển khai interval solver hoặc đổi hợp đồng World-Step trước khi có phê duyệt rõ.
- Phần ngữ cảnh hội thoại dự án đang hiển thị đã được đối chiếu; không tuyên bố đã đọc toàn văn các cuộc trò chuyện cũ không được cung cấp trong ngữ cảnh.
- Bước tiếp theo: project owner quyết định bốn điểm trong Mục 8 DOC-093. Sau khi được duyệt mới lập implementation plan chi tiết, cập nhật DOC-092/DOC-093 và triển khai theo từng lát có kiểm thử.

## 13. Snapshot nhánh công việc Phase D11 — PR #18 (2026-12-23)

Đã kiểm tra trực tiếp PR #18 trên GitHub trong phiên lập DOC-094:

- **Tiêu đề:** DOC-100 Phase D11: restitution in oblique mixed target network.
- **Trạng thái:** OPEN, DRAFT, chưa merge.
- **Base branch:** `feat/doc100-phase-d10-oblique-mixed-network`.
- **Head branch:** `feat/doc100-phase-d11-restitution-mixed-network`.
- **Head SHA ban đầu đã xác minh:** `8a535bf5f1d389db1e9e5b985b9a671bcdaae2c6`; sau audit bổ sung assertion restitution từng contact, head hiện tại là `aaf93b5a5391dd939e7e96ebfb774212fe09ef60`.
- **Phạm vi thay đổi:** một file test; bổ sung regression restitution 0.35 cho mạng contact oblique mixed shared/distinct target, kiểm tra permutation invariance, shared-target velocity aggregation, identity-stable outputs, momentum conservation, non-negative impulses và không tăng kinetic energy.
- **CI đã kiểm tra lại ngày 2026-12-23:** run #441 (`51218857354`) COMPLETED / SUCCESS trên GCC, Clang và MSVC cho head cũ `8a535bf5f1d389db1e9e5b985b9a671bcdaae2c6`. Sau đó audit phát hiện test D11 chưa khẳng định từng contact đạt restitution target; đã thêm assertion `v_rel,n(final) = -0.35 × v_rel,n(initial)` cho từng contact trên head mới `aaf93b5a5391dd939e7e96ebfb774212fe09ef60`. Commit mới chưa có workflow run/status; không được lấy run #441 làm bằng chứng CI cho head mới.
- **Giới hạn:** bounded deterministic synthetic solver regression; không chứng minh friction, positional correction, external forces, arbitrary contact graphs hoặc empirical gameplay calibration.

Đây là trạng thái của workstream Phase D11 trên branch/PR riêng. Không được nhầm với snapshot DOC-093 ở mục 12 trên `main`, cũng không được suy ra PR #18 đã được merge vào `main`. Phiên mới phải truy vấn lại PR, branch, head SHA và CI trước khi tiếp tục.

**Bước tiếp theo đã xác định:** kiểm tra CI/checks mới nhất của PR #18; nếu còn pending thì chờ kết quả. Khi CI hoàn tất, đọc lại diff và các kết quả kiểm thử, xử lý lỗi nếu có, rồi báo cáo để project owner quyết định bước review/merge. Không tự merge PR.


## 14. Rà soát bổ sung AUD-002 và xác minh CI PR #18 — 2026-12-23

- Workbook V2.1 được kiểm tra trực tiếp từ tệp Project: 39 sheet; 88 ID nguồn, 88 ID ở ma trận đo, 88 ID logical mapping và 88 ID subsystem trace; bốn tập ID trùng khớp hoàn toàn, không có ID trùng trong từng tập.
- Workbook không có công thức Excel hoặc ô lỗi kiểu Excel error; điều này chỉ xác nhận cấu trúc workbook, không xác nhận nội dung nghiệp vụ hoặc độ đúng khoa học.
- Sheet 33 có 28 constraint ở trạng thái Đề xuất; sheet 34 có 22 test reference PASS; sheet 35 xác nhận 0 DB-specific test. Sheet 38 ghi 0/88 empirical validation, 0 DDL/DB integration; sheet 37 giữ 88/88 binding ở trạng thái PROPOSED.
- Không phát hiện sai lệch tập ID giữa sheet 04, 27, 36 và 37. Các kết quả PASS trong workbook là structural/reference checks, không được nâng thành nghiệm thu production.
- PR #18 đã được kiểm tra lại: vẫn OPEN, DRAFT, chưa merge; CI run #441 đã SUCCESS trên GCC, Clang và MSVC. Không tự merge PR.
- Giới hạn rà soát: tệp workbook đã được đọc trực tiếp; mã nguồn và PR được kiểm tra qua GitHub. Chưa có bản build Unreal, DB integration hoặc empirical telemetry để kiểm chứng gameplay/data quality.


## 15. Audit dependency graph và test gap của workstream vật lý — 2026-12-23

### Chuỗi PR đang mở
- PR #3 (DOC-094) dựa trên `feat/doc093-interval-certified-ccd`; PR #4 dựa trên head PR #3; PR #5 dựa trên head PR #4; PR #6 dựa trên head PR #5.
- PR #9 (DOC-100 Phase D2) dựa trên head PR #6; PR #10 → #11 → #12 → #13 → #14 → #15 → #16 → #17 → #18 là chuỗi stacked PR liên tiếp. Các PR này hiện OPEN/DRAFT, chưa merge.
- PR #8 (Phase D foundation) là nhánh sibling, cùng base `proposal/doc100-football-scenario-validation` với PR #9; PR #9 không kế thừa thay đổi riêng của PR #8. Cần review và quyết định cách tích hợp trước khi xem Phase D foundation là đã nằm trong chuỗi D2–D11.
- PR #7 (DOC-093 interval primitives) là nhánh riêng dựa trực tiếp trên `main`, không phải base branch của PR #3. PR #3 dùng `feat/doc093-interval-certified-ccd`. Hai nhánh DOC-093 có cấu trúc CMake và ownership CCD khác nhau: nhánh cũ dùng `CertifiedCollision.cpp`; nhánh PR #7 tách `CertifiedPlaneCCD.cpp` và `CertifiedCapsuleCCD.cpp`, đồng thời cả hai nhánh đều thay đổi `WorldStep.cpp`. Đây là integration conflict risk cần giải quyết trước merge; không được merge riêng lẻ theo thứ tự tùy tiện.

### CI đã truy vấn theo head SHA
- PR #6 Phase C: run #346 SUCCESS; PR #8: #422 SUCCESS; PR #9: #425 SUCCESS; PR #10: #426 SUCCESS; PR #11: #428 SUCCESS; PR #12: #429 SUCCESS; PR #13: #432 SUCCESS; PR #14: #434 SUCCESS; PR #15: #436 SUCCESS; PR #16: #438 SUCCESS; PR #17: #440 SUCCESS; PR #18 head cũ: #441 SUCCESS.
- PR #7 head hiện tại chưa có workflow run và combined status không có check; strict floating-point flags correction chưa được xác minh CI.
- PR #18 head mới sau assertion per-contact restitution chưa có workflow run/status. CI #441 chỉ áp dụng cho head SHA cũ.

### Test gap được phát hiện và xử lý
- Test D11 trước đó kiểm tra convergence, permutation invariance, shared target state, momentum, non-negative impulses và không tăng kinetic energy, nhưng không khẳng định mỗi contact đạt restitution target; test có thể vẫn pass nếu hệ số restitution không được áp dụng đúng.
- Đã bổ sung assertion theo từng contact trên PR #18 để so sánh vận tốc tương đối theo pháp tuyến sau solve với `-0.35` lần vận tốc ban đầu. Thay đổi nằm trên PR branch, không thay đổi runtime solver.
- Trạng thái: TEST FIX COMMITTED; CI #471 PASS trên đúng head SHA. PR vẫn OPEN/DRAFT, chưa merge; chỉ xác nhận regression test/build matrix, không phải nghiệm thu gameplay.


## 16. Xác minh CI cho assertion restitution từng contact — 2026-12-23

- GitHub Actions run #471 (`51226198449`) chạy đúng PR #18 head `aaf93b5a5391dd939e7e96ebfb774212fe09ef60` và COMPLETED / SUCCESS.
- Ba job đều PASS: Ubuntu/GCC, Ubuntu/Clang và Windows/MSVC; mỗi job Configure, Build và Test đều SUCCESS.
- Đọc lại PR patch: test mới xác nhận từng contact có incoming normal speed âm và final relative normal speed bằng `-0.35` lần initial speed; giữ permutation invariance, shared-target aggregation, identity-stable impulses, momentum conservation và không tăng kinetic energy.
- PR #18 vẫn OPEN/DRAFT, chưa merge. Không thay đổi runtime solver; chưa có bằng chứng gameplay calibration hoặc formal proof.
- PR #7 DOC-093 interval primitives vẫn không có workflow run trên head `6da9e97bb5348f050132c052506b016d08da5a02`; strict floating-point flags correction chưa được CI xác minh. Đây là blocker riêng cần giải quyết trước tích hợp.


## 17. CMake cleanup trên DOC-093 branch và CI gate — 2026-12-23

- Trên PR #7 branch `feature/doc093-interval-primitives`, `CMakeLists.txt` có hai lần khai báo strict floating-point compile options cho `football_sim_core`; block thứ hai lặp lại chính các cờ đã có trong block đầu.
- Đã xóa block lặp, giữ nguyên `-fno-fast-math`, `-ffp-contract=off` và `/fp:strict` trong khai báo compile options chính của library. Thay đổi không đổi semantics/build contract; chỉ loại bỏ khai báo dư thừa.
- Commit cleanup: `b43bed75c5454e779eb506759cf27ad71a10797a`.
- Sau commit, đã truy vấn workflow runs cho cả `pull_request` và `push`, cùng combined status; hiện chưa có run/check nào cho head mới. Không được tuyên bố CI PASS. PR #7 vẫn Draft.
- Do PR #7 head chưa được CI xác minh, integration vào chuỗi DOC-094 / DOC-100 vẫn bị chặn; cần có CI ba compiler và review numerical contract trước khi merge.


## 10. Snapshot điều phối và liên tục phiên — 2026-12-23

Bộ tài liệu đề xuất DOC-095 đến DOC-098 đã được tạo trên branch `docs/project-source-of-truth-and-continuity`:
- DOC-095: nguồn sự thật, tầm nhìn, trạng thái baseline và nguyên tắc tự chủ kỹ thuật.
- DOC-096: quy trình bắt buộc để mọi phiên mới nạp tài liệu, xác minh GitHub và bàn giao.
- DOC-097: lộ trình thực thi theo vertical slice, từ first playable match tới release.
- DOC-098: mẫu handoff độc lập cho phiên tiếp theo.

**GitHub snapshot đã xác minh:** default branch `main`, HEAD `49773f7f51d3a85d21612cf36a34d1d087d45bf5` tại thời điểm tạo tài liệu. `main` có CMake C++ simulation core và các test suites; chưa thấy Unreal `.uproject`, packaged game hoặc bằng chứng trận đấu hoàn chỉnh có thể chơi. Các PR physics đang mở là branch/PR riêng, không được tính là đã tích hợp vào main.

**Trạng thái thay đổi tài liệu:** branch DOC-095–098 đã có commit GitHub; README, danh mục và nhật ký thay đổi được cập nhật trên branch. Chưa merge vào `main`; chưa chạy CI cho thay đổi chỉ gồm Markdown. Việc tiếp theo là review tính nhất quán, tạo PR, kiểm tra CI/checks và chỉ merge theo quy chế phê duyệt hiện hành.


## 18. Snapshot GitHub và xác nhận bộ tài liệu điều phối — 2026-12-23

### 18.1 Repository và nhánh mặc định
- Repository: [Football-Simulation-Game](https://github.com/nguyennhk04work-prog/Football-Simulation-Game), private; default branch: `main`.
- Main HEAD đã truy vấn trực tiếp: `49773f7f51d3a85d21612cf36a34d1d087d45bf5`. Đây là snapshot tại thời điểm cập nhật; phiên sau phải truy vấn lại, không mặc định SHA này vẫn là HEAD.
- Combined commit status của main tại SHA trên trả về `state=pending`, `total_count=0`, không có status context. Điều này có nghĩa chưa có status/check được báo cáo qua endpoint đó; không được diễn giải thành PASS hoặc FAIL.

### 18.2 Pull request đang mở
- Có **31 PR đang mở**, từ #2 đến #32. Phần lớn workstream kỹ thuật đang ở trạng thái Draft và một số PR phụ thuộc theo chuỗi base branch; phải kiểm tra lại base/head/SHA và dependency trước khi tích hợp.
- PR #32 — [docs: establish project source of truth and cross-session continuity](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/32): OPEN, không phải Draft, base `main`, head branch `docs/project-source-of-truth-and-continuity`, head SHA `d2019dfdb5a3778c172f8629df2f59baeb3c074e`, GitHub báo mergeable=true tại lần truy vấn. Check-runs trên head SHA trả về danh sách rỗng; không tuyên bố CI PASS. PR chưa merge.
- PR #20 — [fix(physics): fail closed on unresolved initial capsule overlap](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/20): OPEN/DRAFT, base `feature/doc093-interval-primitives`, head `4d9dac797668c67f0fff272d11bc6dae4528ff20`.
- PR #7 DOC-093, PR #2–#6 và chuỗi PR #8–#18 cùng các PR physics #21–#31 vẫn phải được xem là nhánh/PR độc lập hoặc stacked theo base branch; không được tính là đã tích hợp vào main chỉ vì đang mở hoặc có CI.

### 18.3 CI và giới hạn bằng chứng
- GitHub Actions run **#580** (`51273653876`) COMPLETED/SUCCESS trên đúng head SHA `4d9dac797668c67f0fff272d11bc6dae4528ff20`, thuộc **PR #20**. Đây không phải run của main hoặc PR #32.
- PR #32 hiện không có check-run trên head SHA `d2019dfdb5a3778c172f8629df2f59baeb3c074e`; đây là thay đổi tài liệu, nhưng việc không có check-run không đồng nghĩa kiểm thử đã PASS.
- Chưa có bằng chứng từ snapshot này rằng main đã tích hợp toàn bộ các PR physics, có Unreal project/package, hoặc có trận đấu hoàn chỉnh có thể chơi. C++ simulation core và test/CI không đồng nghĩa sản phẩm playable.

### 18.4 Bộ tài liệu điều phối DOC-095 đến DOC-098
- DOC-095 — `docs/PROJECT_SOURCE_OF_TRUTH.md`: nguồn sự thật và baseline dự án.
- DOC-096 — `docs/SESSION_CONTINUITY_PROTOCOL.md`: quy trình khởi động, xác minh GitHub, thực thi và bàn giao.
- DOC-097 — `docs/PRODUCT_EXECUTION_ROADMAP.md`: lộ trình sản phẩm theo vertical slice và acceptance gates.
- DOC-098 — `docs/PROJECT_HANDOFF_TEMPLATE.md`: mẫu bàn giao phiên.
- README đã có liên kết tới cả bốn tài liệu; DOC-009 đã đăng ký đủ bốn mã. Chúng vẫn nằm trên branch PR #32, chưa được merge vào main và không thay thế QLDA-001 hoặc sổ đăng ký quyết định.

### 18.5 Quy tắc tiếp tục
1. Mỗi phiên phải fetch lại main HEAD, open PRs, base/head SHA, mergeability và checks trước khi sửa.
2. Không dùng CI của một PR để chứng minh trạng thái main hoặc PR khác.
3. Không merge/đóng PR hoặc push trực tiếp main nếu chưa có phê duyệt theo quy chế.
4. Tiếp tục theo DOC-096; khi PR #32 được review/merge, cập nhật lại snapshot và trạng thái tài liệu theo SHA thực tế.
