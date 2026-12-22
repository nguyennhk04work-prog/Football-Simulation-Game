<!-- DOC-004 | Mô hình dữ liệu | Phiên bản 1.0.5 | BASELINE KHÁI NIỆM ĐÃ DUYỆT | Cập nhật 2026-12-22. Trạng thái quyết định cụ thể theo sổ QLDA-002. -->

# Data Model — Baseline

## Trạng thái quyết định
Baseline khái niệm được người dùng duyệt ngày 2026-12-22 theo QLDA-002 và AUD-001. PK nội bộ dùng opaque ID; mã hiển thị và external/source ID tách riêng. UUIDv7 hay ULID, engine/database mapping và schema vật lý vẫn chờ đánh giá kỹ thuật.

## Quy tắc định danh
ID thực thể dài hạn ổn định qua mùa và thay đổi nghề nghiệp. Dữ liệu mùa/nhiệm kỳ có ID riêng, tham chiếu thực thể gốc. Không dùng tên, số áo, CLB hiện tại hoặc mùa hiện tại làm khóa.

## Thực thể chính
| Entity | Ý nghĩa | ID |
|---|---|---|
| Player | Danh tính dài hạn cầu thủ | Player ID |
| Player Season Profile | Hồ sơ/thẻ cầu thủ theo giai đoạn | ID riêng + Player ID |
| Manager | Danh tính dài hạn HLV | Manager ID |
| Manager Season Profile | Profile HLV theo mùa/nhiệm kỳ | ID riêng + Manager ID |
| Club | CLB | Club ID |
| Competition | Giải đấu | Competition ID |
| Season | Mùa giải | Season ID |
| Manager Tenure | Nhiệm kỳ HLV tại CLB | Tenure ID |
| Match | Trận đấu | Match ID |

## Manager
manager_id, thông tin nhận diện cơ bản và liên kết đến các profile mùa/nhiệm kỳ.

## Manager Tenure
tenure_id, manager_id, club_id, start_date, end_date. HLV trở lại CLB ở giai đoạn khác phải có tenure riêng; không ghi đè lịch sử.

## Manager Season Profile
Các trường nền dự kiến: manager_season_profile_id, manager_id, season_id, tenure_id, club_id, tactical_philosophy, formation_preferences, build_up_profile, pressing_profile, defensive_block_profile, transition_profile, team_organization_profile, data_version. Trường chi tiết và enum còn mở. Profile phản ánh HLV trong giai đoạn cụ thể.

## Player và Player Season Profile
Player giữ identity khi đổi CLB/sang mùa mới. Player Season Profile tham chiếu Player ID và mô tả dữ liệu/thẻ theo mùa. Phát hành thẻ mới không tạo cầu thủ mới.

## Quan hệ
Manager 1:N ManagerTenure; Manager 1:N ManagerSeasonProfile; Club 1:N ManagerTenure; Season 1:N ManagerSeasonProfile; Tenure 1:N ManagerSeasonProfile; Player 1:N PlayerSeasonProfile.

## Versioning/integrity
Schema có version; ID không tái sử dụng; kiểm tra tham chiếu khi import; giữ profile mùa cũ; migration khi đổi cấu trúc; trường chiến thuật dùng schema validation.

## Các vấn đề kỹ thuật còn mở
Profile mùa/giải đã được chốt ở mức khái niệm theo Q-001; còn mở cách triển khai vật lý và kế thừa. Các vấn đề còn lại: dữ liệu hư cấu/bản quyền; độ chi tiết chỉ số; HLV dẫn dắt nhiều đội trong cùng mùa; lịch sử chuyển nhượng/đăng ký; UUIDv7/ULID; DB và migration.

## PSCIS — Mô hình bốn tầng đã duyệt
Tham chiếu đặc tả DOC-011. Dữ liệu được phân tách thành Player (identity), Player Season Profile (năng lực theo mùa), Card Variant (mẫu phát hành) và Card Inventory (bản ghi thẻ người chơi sở hữu). Player Season Profile không đồng nhất với Card Variant; Card Inventory không phải nguồn dữ liệu cầu thủ gốc. Mô hình bốn tầng đã được duyệt theo DEC-018. Schema chi tiết, cách tổ chức vật lý theo mùa/giải, validation và quyền dữ liệu vẫn cần thiết kế/kiểm thử.

## Player DNA — taxonomy chín nhóm đã duyệt
Chín nhóm: Kỹ thuật, Thể chất, Tư duy, Tấn công, Phòng ngự, Thủ môn, Tương tác bóng, Chuyển động và Phong độ. Đây là taxonomy cấp cao; cần từ điển thuộc tính con, định nghĩa, đơn vị/thang đo, nguồn, công thức và quy tắc tránh trùng lặp trước khi tạo schema sản xuất. Tham chiếu DOC-011.

## CardVariant, CardInventory và SaveProfile
CardVariant dùng một bảng chung cho player/manager variant, bắt buộc XOR giữa player_season_profile_id và manager_season_profile_id. CardInventory là từng bản sở hữu riêng, thuộc đúng một SaveProfile; SaveProfile là slot tiến trình offline độc lập, hỗ trợ nhiều slot. Cơ chế kinh tế/Box Draw được duyệt ở mức nguyên tắc trong DOC-013; tỷ lệ, công thức và cân bằng vẫn chờ mô phỏng.


## Phạm vi đã duyệt và còn chờ
- Đã duyệt khái niệm: Q-001 đến Q-007; opaque internal ID; PSCIS bốn tầng; CardVariant chung với XOR; MatchParticipant hỗ trợ Club/NationalTeam; NationalTeam và Stadium metadata tối thiểu trong data foundation V1.
- Chờ thiết kế/kiểm thử: UUIDv7 hay ULID; SQL/asset serialization; physical PK/FK; index; check/unique constraints; migration; import pipeline; schema validation; workbook normalization.
- Không coi tài liệu khái niệm hoặc workbook hiện tại là schema sản xuất đã nghiệm thu.


## AUD-002 — Lưu trữ Player DNA (bản nháp khái niệm)

DOC-016 mục 24 và workbook AUD-002 V1.9 bổ sung mô hình lưu trữ theo vòng đời:
- PlayerSeasonProfile giữ baseline theo mùa; PlayerCompetitionProfile chỉ lưu delta/override sparse khi cần và tham chiếu profile mùa theo Q-001.
- PlayerAttributeValue lưu giá trị theo attribute definition version, phân biệt raw/normalized, missingness, confidence/uncertainty và provenance.
- MatchState giữ state runtime theo trận/thời điểm; không ghi ngược vào profile mùa.
- InjuryRiskProfile giữ dự báo xác suất có horizon, exposure denominator và model version; tách khỏi injury state thực tế.
- PlayerFootAbilityOverride chỉ lưu khác biệt theo chân/hành động khi có bằng chứng; dùng fallback về giá trị chung, không nhân đôi 88 thuộc tính.
- PlayerBodyProfile và AttributeEvidence tách riêng dữ liệu mô tả và nguồn chứng cứ.
- AttributeGameplayBinding là cấu hình versioned, mặc định khóa cho composite/chưa qua ablation.

Đây là baseline schema khái niệm đề xuất, chưa phải schema vật lý. Chưa khóa UUIDv7/ULID, SQL type, index, serialization, migration hay gameplay mapping. G02 chưa được đánh dấu đạt cho đến khi review và kiểm thử constraint; G10 OVR/gameplay tiếp tục khóa. Tham chiếu DOC-016 mục 24; workbook V1.9 sheet 30–32.


## AUD-002 — Ràng buộc schema và kiểm thử tham chiếu

Workbook V2.0 bổ sung 28 invariant đề xuất: uniqueness cho player-season/profile-competition/value/override; FK và kiểm tra cùng player/season ở quan hệ cha–con; immutable definition version; consistency giữa value_status và value; provenance có điều kiện; foot override chỉ LEFT/RIGHT; monotonic match clock và idempotent event; risk bounds/horizon/exposure; temporal validity; append-only evidence; gameplay gate và revision monotonicity.

22 fixture test logic tham chiếu đạt 22/22 kết quả mong đợi. Đây không phải DB integration/concurrency/migration test. Chưa khóa engine, chưa sinh SQL DDL. G02 chờ review và kiểm thử trên implementation; G10 tiếp tục khóa.


## AUD-002 — ánh xạ logic Player DNA (bản nháp)

Workbook V2.1 bổ sung ma trận ánh xạ 88 thuộc tính tới thực thể logic và subsystem. Quy tắc lưu trữ:
- PlayerSeasonProfile/PlayerAttributeValue là nguồn baseline theo mùa; PlayerCompetitionProfile chỉ lưu sparse delta, fallback về profile mùa cùng definition version.
- MatchState chứa giá trị ngắn hạn có timestamp; InjuryRiskProfile lưu xác suất rủi ro theo loại/horizon/exposure/model version; không trộn hai lớp này vào baseline.
- PlayerFootAbilityOverride là sparse theo chân × hành động; PlayerBodyProfile/LocomotionProfile là đề xuất mở rộng cho dữ liệu mô tả.
- Composite chờ ablation không được xuất hoặc cộng vào gameplay; mọi binding mặc định tắt.
- MISSING/UNKNOWN không đồng nghĩa 0; mọi value phải giữ definition version và provenance.

Đây là logical mapping, chưa phải DDL/schema vật lý, chưa xác nhận bằng DB integration/concurrency/migration test và không tự cấp quyền gameplay/OVR. Chi tiết 88 dòng và truy vết nằm trong workbook V2.1, sheets 36–38.
